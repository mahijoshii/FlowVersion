#include "flowversion/validator.h"

#include <set>

namespace flowversion {
namespace {

void require(bool condition, std::vector<std::string>& errors, std::string message) {
  if (!condition) errors.push_back(std::move(message));
}

void validate_path(const std::filesystem::path& path, std::vector<std::string>& errors,
                   const std::string& action_label) {
  require(!path.empty(), errors, action_label + " is missing a file path");
  require(path.string().find('\0') == std::string::npos, errors,
          action_label + " contains an invalid file path");
}

}  // namespace

ValidationResult validate_envelope(const WorkflowEnvelope& envelope) {
  ValidationResult result;
  require(envelope.schema_version() == 1 || envelope.schema_version() == 2, result.errors,
          "Unsupported schema version: " + std::to_string(envelope.schema_version()));
#if !FLOWVERSION_ENABLE_V2
  require(envelope.schema_version() != 2, result.errors,
          "Schema version 2 workflows are disabled by FLOWVERSION_ENABLE_V2");
#endif
  require(envelope.has_v1() || envelope.has_v2(), result.errors, "Envelope is missing a workflow payload");
  if (envelope.schema_version() == 1) {
    require(envelope.has_v1(), result.errors, "Envelope schema version 1 must contain a v1 payload");
    require(!envelope.has_v2(), result.errors, "Envelope schema version 1 must not contain a v2 payload");
  }
  if (envelope.schema_version() == 2) {
    require(envelope.has_v2(), result.errors, "Envelope schema version 2 must contain a v2 payload");
    require(!envelope.has_v1(), result.errors, "Envelope schema version 2 must not contain a v1 payload");
  }
  return result;
}

ValidationResult validate_workflow(const Workflow& workflow) {
  ValidationResult result;
  require(!workflow.id.empty(), result.errors, "Workflow ID is required");
  require(!workflow.name.empty(), result.errors, "Workflow name is required");
  require(!workflow.actions.empty(), result.errors, "Workflow must contain at least one action");

  std::set<std::string> ids;
  for (size_t i = 0; i < workflow.actions.size(); ++i) {
    const auto& action = workflow.actions[i];
    const auto label = "Action " + std::to_string(i + 1);
    require(!action.id.empty(), result.errors, label + " is missing an action ID");
    if (!action.id.empty() && !ids.insert(action.id).second) {
      result.errors.push_back(label + " duplicates action ID '" + action.id + "'");
    }
    if (action.retry_count < 0 || action.retry_count > 5) {
      result.errors.push_back(label + " has an invalid retry count");
    }
    switch (action.type) {
      case ActionType::ReadFile:
        validate_path(action.path, result.errors, label + " ReadFile");
        break;
      case ActionType::SummarizeText:
        if (action.sentence_count < 1 || action.sentence_count > 10) {
          result.errors.push_back(label + " has an invalid summary sentence count");
        }
        break;
      case ActionType::WriteFile:
        validate_path(action.path, result.errors, label + " WriteFile");
        break;
      case ActionType::Delay:
        if (action.delay_ms < 0 || action.delay_ms > 60000) {
          result.errors.push_back(label + " has an invalid delay");
        }
        break;
    }
  }
  return result;
}

}  // namespace flowversion
