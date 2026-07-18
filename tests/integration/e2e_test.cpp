#include "flowversion/action.h"
#include "flowversion/engine.h"
#include "flowversion/loader.h"

#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>

namespace flowversion {
namespace {

std::filesystem::path temp_dir() {
  auto path = std::filesystem::temp_directory_path() / "flowversion_e2e";
  std::filesystem::create_directories(path);
  return path;
}

}  // namespace

TEST(EndToEndTest, RunsVersionOneOnNewestEngine) {
  const auto dir = temp_dir();
  const auto input = dir / "input.txt";
  const auto output = dir / "summary.txt";
  std::ofstream(input) << "Alpha workflows are small. Alpha schema compatibility matters. Other text.";

  Workflow workflow{.schema_version = 1, .id = "wf", .name = "E2E"};
  workflow.actions.push_back({.id = "read", .type = ActionType::ReadFile, .path = input});
  workflow.actions.push_back({.id = "summary", .type = ActionType::SummarizeText});
  workflow.actions.push_back({.id = "write", .type = ActionType::WriteFile, .path = output});

  const auto registry = create_default_registry();
  const WorkflowEngine engine(registry);
  const auto result = engine.run(workflow);
  EXPECT_TRUE(result.success);
  EXPECT_TRUE(std::filesystem::exists(output));
}

TEST(EndToEndTest, RetriesVersionTwoActions) {
  const auto dir = temp_dir();
  const auto missing_then_existing = dir / "missing.txt";
  Workflow workflow{.schema_version = 2, .id = "wf", .name = "Retry"};
  workflow.actions.push_back({.id = "read", .type = ActionType::ReadFile, .path = missing_then_existing});
  workflow.actions.front().retry_count = 2;

  const auto registry = create_default_registry();
  const WorkflowEngine engine(registry);
  const auto result = engine.run(workflow);
  ASSERT_FALSE(result.success);
  ASSERT_EQ(result.actions.size(), 1);
  EXPECT_EQ(result.actions[0].attempts, 3);
}

}  // namespace flowversion
