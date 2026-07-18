#pragma once

#include <string>
#include <vector>

#include "flowversion/model.h"
#include "proto/envelope.pb.h"

namespace flowversion {

struct ValidationResult {
  bool ok() const { return errors.empty(); }
  std::vector<std::string> errors;
};

ValidationResult validate_envelope(const WorkflowEnvelope& envelope);
ValidationResult validate_workflow(const Workflow& workflow);

}  // namespace flowversion
