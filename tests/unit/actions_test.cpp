#include "flowversion/action.h"

#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>

namespace flowversion {
namespace {

std::filesystem::path temp_file(const std::string& name) {
  return std::filesystem::temp_directory_path() / ("flowversion_" + name);
}

}  // namespace

TEST(ActionsTest, ReadsAndWritesFiles) {
  const auto registry = create_default_registry();
  const auto input = temp_file("input.txt");
  const auto output = temp_file("output.txt");
  std::ofstream(input) << "first sentence. second sentence.";

  ExecutionContext context;
  ActionConfig read{.id = "read", .type = ActionType::ReadFile, .path = input};
  EXPECT_TRUE(registry.find(ActionType::ReadFile)->execute(read, context).success);
  EXPECT_EQ(context.current_text, "first sentence. second sentence.");

  ActionConfig write{.id = "write", .type = ActionType::WriteFile, .path = output};
  EXPECT_TRUE(registry.find(ActionType::WriteFile)->execute(write, context).success);
  EXPECT_TRUE(std::filesystem::exists(output));
}

TEST(ActionsTest, SupportsAppendMode) {
  const auto registry = create_default_registry();
  const auto output = temp_file("append.txt");
  std::ofstream(output) << "existing ";
  ExecutionContext context{.current_text = "new"};
  ActionConfig write{.id = "write", .type = ActionType::WriteFile, .path = output};
  write.write_mode = WriteMode::Append;
  EXPECT_TRUE(registry.find(ActionType::WriteFile)->execute(write, context).success);
  std::ifstream input(output);
  std::string contents((std::istreambuf_iterator<char>(input)), {});
  EXPECT_EQ(contents, "existing new");
}

}  // namespace flowversion
