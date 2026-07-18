#include "flowversion/loader.h"

namespace flowversion {

WorkflowEnvelope migrate_v1_to_v2(const WorkflowEnvelope& envelope) {
  WorkflowEnvelope migrated;
  migrated.set_schema_version(2);
  if (!envelope.has_v1()) return migrated;
  auto* v2_workflow = migrated.mutable_v2();
  v2_workflow->set_workflow_id(envelope.v1().workflow_id());
  v2_workflow->set_name(envelope.v1().name());
  v2_workflow->set_description("Migrated from FlowVersion schema v1.");
  v2_workflow->mutable_metadata()->set_created_by("flowversion migrate");

  for (const auto& old_action : envelope.v1().actions()) {
    auto* action = v2_workflow->add_actions();
    action->set_id(old_action.id());
    action->set_display_name(old_action.id());
    action->set_retry_count(0);
    if (old_action.has_read_file()) {
      action->mutable_read_file()->set_path(old_action.read_file().path());
    } else if (old_action.has_summarize_text()) {
      action->mutable_summarize_text()->set_sentence_count(2);
    } else if (old_action.has_write_file()) {
      action->mutable_write_file()->set_path(old_action.write_file().path());
      action->mutable_write_file()->set_mode(v2::WRITE_MODE_OVERWRITE);
    } else if (old_action.has_delay()) {
      action->mutable_delay()->set_milliseconds(old_action.delay().milliseconds());
    }
  }
  return migrated;
}

}  // namespace flowversion
