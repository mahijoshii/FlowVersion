#include <filesystem>
#include <iostream>
#include <string>

#include "flowversion/action.h"
#include "flowversion/engine.h"
#include "flowversion/loader.h"

namespace {

void print_errors(const std::vector<std::string>& errors) {
  std::cout << "Workflow validation failed:\n";
  for (const auto& error : errors) std::cout << "- " << error << "\n";
}

void print_usage() {
  std::cout << "Usage:\n"
            << "  flowversion validate <workflow.textproto>\n"
            << "  flowversion run <workflow.textproto>\n"
            << "  flowversion migrate <workflow.textproto> --output <workflow_v2.textproto>\n"
            << "  flowversion list-actions\n";
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2) {
    print_usage();
    return 1;
  }
  const std::string command = argv[1];
  const auto registry = flowversion::create_default_registry();

  if (command == "list-actions") {
    for (const auto& name : registry.action_names()) std::cout << name << "\n";
    return 0;
  }
  if ((command == "validate" || command == "run") && argc >= 3) {
    const auto loaded = flowversion::load_workflow_file(argv[2]);
    if (!loaded.success) {
      print_errors(loaded.errors);
      return 1;
    }
    if (command == "validate") {
      std::cout << "Workflow is valid: " << loaded.workflow.name << "\n";
      return 0;
    }
    const flowversion::WorkflowEngine engine(registry);
    const auto result = engine.run(loaded.workflow);
    flowversion::print_execution_summary(result);
    return result.success ? 0 : 1;
  }
  if (command == "migrate" && argc == 5 && std::string(argv[3]) == "--output") {
    const auto loaded = flowversion::load_workflow_file(argv[2]);
    if (!loaded.success) {
      print_errors(loaded.errors);
      return 1;
    }
    if (loaded.envelope.schema_version() != 1) {
      std::cerr << "Only schema version 1 workflows can be migrated.\n";
      return 1;
    }
    const auto migrated = flowversion::migrate_v1_to_v2(loaded.envelope);
    if (!flowversion::write_envelope_textproto(migrated, argv[4])) {
      std::cerr << "Could not write migrated workflow: " << argv[4] << "\n";
      return 1;
    }
    std::cout << "Migrated workflow written to " << argv[4] << "\n";
    return 0;
  }
  print_usage();
  return 1;
}
