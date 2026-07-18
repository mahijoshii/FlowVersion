#include "flowversion/loader.h"

#include <gtest/gtest.h>

namespace flowversion {

TEST(MigrationTest, ConvertsVersionOneWorkflowToVersionTwo) {
  WorkflowEnvelope envelope;
  envelope.set_schema_version(1);
  auto* workflow = envelope.mutable_v1();
  workflow->set_workflow_id("wf");
  workflow->set_name("Workflow");
  workflow->add_actions()->set_id("read")->mutable_read_file()->set_path("input.txt");
  workflow->add_actions()->set_id("summary")->mutable_summarize_text();
  workflow->add_actions()->set_id("write")->mutable_write_file()->set_path("out.txt");

  const auto migrated = migrate_v1_to_v2(envelope);
  ASSERT_EQ(migrated.schema_version(), 2);
  ASSERT_TRUE(migrated.has_v2());
  EXPECT_EQ(migrated.v2().actions(1).summarize_text().sentence_count(), 2);
  EXPECT_EQ(migrated.v2().actions(2).write_file().mode(), v2::WRITE_MODE_OVERWRITE);
}

}  // namespace flowversion
