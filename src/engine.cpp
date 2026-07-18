#include "flowversion/engine.h"

#include <chrono>
#include <iomanip>
#include <iostream>

namespace flowversion {

WorkflowEngine::WorkflowEngine(const ActionRegistry& registry) : registry_(registry) {}

ExecutionResult WorkflowEngine::run(const Workflow& workflow) const {
  using clock = std::chrono::steady_clock;
  const auto workflow_start = clock::now();
  ExecutionContext context;
  ExecutionResult result;
  result.workflow_name = workflow.name;
  result.schema_version = workflow.schema_version;

  for (const auto& config : workflow.actions) {
    const auto* action = registry_.find(config.type);
    ActionExecution execution;
    execution.id = config.id;
    execution.name = config.display_name.empty() ? (action ? action->name() : config.id) : config.display_name;
    const auto action_start = clock::now();
    const int max_attempts = std::max(1, config.retry_count + 1);
    for (int attempt = 1; attempt <= max_attempts; ++attempt) {
      execution.attempts = attempt;
      if (action == nullptr) {
        execution.message = "Unsupported action type";
        break;
      }
      const auto action_result = action->execute(config, context);
      execution.success = action_result.success;
      execution.message = action_result.message;
      if (action_result.success) break;
    }
    execution.elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(clock::now() - action_start);
    result.actions.push_back(execution);
    if (!execution.success) {
      result.success = false;
      result.elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(clock::now() - workflow_start);
      result.output_path = context.last_output_path;
      return result;
    }
  }
  result.success = true;
  result.output_path = context.last_output_path;
  result.elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(clock::now() - workflow_start);
  return result;
}

void print_execution_summary(const ExecutionResult& result) {
  std::cout << "FlowVersion\n";
  std::cout << "Workflow: " << result.workflow_name << "\n";
  std::cout << "Schema version: " << result.schema_version << "\n\n";
  for (size_t i = 0; i < result.actions.size(); ++i) {
    const auto& action = result.actions[i];
    std::cout << "[" << (i + 1) << "/" << result.actions.size() << "] " << std::left
              << std::setw(16) << action.name << (action.success ? "SUCCESS" : "FAILED");
    if (!action.success || action.attempts > 1) {
      std::cout << " (" << action.message << ", attempts: " << action.attempts << ")";
    }
    std::cout << "\n";
  }
  std::cout << "\nWorkflow " << (result.success ? "completed successfully" : "failed") << " in "
            << result.elapsed.count() << " ms.\n";
  if (result.output_path) std::cout << "Output: " << result.output_path->string() << "\n";
}

}  // namespace flowversion
