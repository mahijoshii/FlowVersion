#pragma once

#include <chrono>
#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace flowversion {

enum class ActionType { ReadFile, SummarizeText, WriteFile, Delay };
enum class WriteMode { Overwrite, Append };

struct ActionConfig {
  std::string id;
  std::string display_name;
  ActionType type;
  std::filesystem::path path;
  int sentence_count = 2;
  WriteMode write_mode = WriteMode::Overwrite;
  int delay_ms = 0;
  int retry_count = 0;
};

struct Workflow {
  int schema_version = 1;
  std::string id;
  std::string name;
  std::string description;
  std::map<std::string, std::string> metadata;
  std::vector<ActionConfig> actions;
};

struct ExecutionContext {
  std::string current_text;
  std::optional<std::filesystem::path> last_output_path;
};

struct ActionResult {
  bool success = false;
  std::string message;
};

struct ActionExecution {
  std::string id;
  std::string name;
  bool success = false;
  int attempts = 0;
  std::string message;
  std::chrono::milliseconds elapsed{0};
};

struct ExecutionResult {
  bool success = false;
  std::string workflow_name;
  int schema_version = 1;
  std::vector<ActionExecution> actions;
  std::optional<std::filesystem::path> output_path;
  std::chrono::milliseconds elapsed{0};
};

}  // namespace flowversion
