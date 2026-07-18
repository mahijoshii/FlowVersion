#pragma once

#include "flowversion/action.h"
#include "flowversion/model.h"

namespace flowversion {

class WorkflowEngine {
 public:
  explicit WorkflowEngine(const ActionRegistry& registry);
  ExecutionResult run(const Workflow& workflow) const;

 private:
  const ActionRegistry& registry_;
};

void print_execution_summary(const ExecutionResult& result);

}  // namespace flowversion
