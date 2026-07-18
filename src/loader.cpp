#include "flowversion/loader.h"

#include <fstream>
#include <google/protobuf/text_format.h>
#include <sstream>

#include "flowversion/validator.h"

namespace flowversion {
namespace {

ActionConfig from_v1_action(const v1::Action& action) {
  ActionConfig config;
  config.id = action.id();
  config.display_name = action.id();
  if (action.has_read_file()) {
    config.type = ActionType::ReadFile;
    config.path = action.read_file().path();
  } else if (action.has_summarize_text()) {
    config.type = ActionType::SummarizeText;
    config.sentence_count = 2;
  } else if (action.has_write_file()) {
    config.type = ActionType::WriteFile;
    config.path = action.write_file().path();
  } else if (action.has_delay()) {
    config.type = ActionType::Delay;
    config.delay_ms = action.delay().milliseconds();
  }
  return config;
}

ActionConfig from_v2_action(const v2::Action& action) {
  ActionConfig config;
  config.id = action.id();
  config.display_name = action.display_name().empty() ? action.id() : action.display_name();
  config.retry_count = action.retry_count();
  if (action.has_read_file()) {
    config.type = ActionType::ReadFile;
    config.path = action.read_file().path();
  } else if (action.has_summarize_text()) {
    config.type = ActionType::SummarizeText;
    config.sentence_count = action.summarize_text().sentence_count();
  } else if (action.has_write_file()) {
    config.type = ActionType::WriteFile;
    config.path = action.write_file().path();
    config.write_mode = action.write_file().mode() == v2::WRITE_MODE_APPEND ? WriteMode::Append
                                                                             : WriteMode::Overwrite;
  } else if (action.has_delay()) {
    config.type = ActionType::Delay;
    config.delay_ms = action.delay().milliseconds();
  }
  return config;
}

}  // namespace

LoadResult load_workflow_file(const std::filesystem::path& path) {
  std::ifstream input(path);
  if (!input) return {.errors = {"Could not open workflow file: " + path.string()}};
  std::ostringstream buffer;
  buffer << input.rdbuf();

  WorkflowEnvelope envelope;
  if (!google::protobuf::TextFormat::ParseFromString(buffer.str(), &envelope)) {
    return {.errors = {"Invalid workflow textproto: " + path.string()}};
  }
  auto validation = validate_envelope(envelope);
  if (!validation.ok()) return {.envelope = envelope, .errors = validation.errors};
  auto workflow = to_canonical(envelope);
  validation = validate_workflow(workflow);
  if (!validation.ok()) return {.workflow = workflow, .envelope = envelope, .errors = validation.errors};
  return {.success = true, .workflow = workflow, .envelope = envelope};
}

Workflow to_canonical(const WorkflowEnvelope& envelope) {
  Workflow workflow;
  workflow.schema_version = envelope.schema_version();
  if (envelope.has_v1()) {
    workflow.id = envelope.v1().workflow_id();
    workflow.name = envelope.v1().name();
    for (const auto& action : envelope.v1().actions()) workflow.actions.push_back(from_v1_action(action));
  } else if (envelope.has_v2()) {
    workflow.id = envelope.v2().workflow_id();
    workflow.name = envelope.v2().name();
    workflow.description = envelope.v2().description();
    for (const auto& [key, value] : envelope.v2().metadata().labels()) workflow.metadata[key] = value;
    if (!envelope.v2().metadata().owner().empty()) workflow.metadata["owner"] = envelope.v2().metadata().owner();
    for (const auto& action : envelope.v2().actions()) workflow.actions.push_back(from_v2_action(action));
  }
  return workflow;
}

bool write_envelope_textproto(const WorkflowEnvelope& envelope, const std::filesystem::path& output) {
  std::string text;
  if (!google::protobuf::TextFormat::PrintToString(envelope, &text)) return false;
  std::ofstream file(output);
  if (!file) return false;
  file << text;
  return static_cast<bool>(file);
}

}  // namespace flowversion
