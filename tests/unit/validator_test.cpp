#include "flowversion/validator.h"

#include <gtest/gtest.h>

namespace flowversion {

TEST(ValidatorTest, ReportsMissingParametersAndDuplicateIds) {
  Workflow workflow{.schema_version = 1, .id = "id", .name = "name"};
  workflow.actions.push_back({.id = "a", .type = ActionType::ReadFile});
  workflow.actions.push_back({.id = "a", .type = ActionType::WriteFile});
  const auto result = validate_workflow(workflow);
  EXPECT_GE(result.errors.size(), 3);
}

TEST(ValidatorTest, RejectsInvalidCounts) {
  Workflow workflow{.schema_version = 2, .id = "id", .name = "name"};
  workflow.actions.push_back({.id = "s", .type = ActionType::SummarizeText, .sentence_count = 0});
  workflow.actions.push_back({.id = "d", .type = ActionType::Delay, .delay_ms = 90000});
  const auto result = validate_workflow(workflow);
  EXPECT_EQ(result.errors.size(), 2);
}

}  // namespace flowversion
