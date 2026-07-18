#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include "flowversion/model.h"
#include "proto/envelope.pb.h"

namespace flowversion {

struct LoadResult {
  bool success = false;
  Workflow workflow;
  WorkflowEnvelope envelope;
  std::vector<std::string> errors;
};

LoadResult load_workflow_file(const std::filesystem::path& path);
Workflow to_canonical(const WorkflowEnvelope& envelope);
WorkflowEnvelope migrate_v1_to_v2(const WorkflowEnvelope& envelope);
bool write_envelope_textproto(const WorkflowEnvelope& envelope, const std::filesystem::path& output);

}  // namespace flowversion
