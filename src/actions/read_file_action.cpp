#include <fstream>
#include <sstream>

#include "flowversion/action.h"

namespace flowversion {
namespace {

class ReadFileAction final : public IAction {
 public:
  std::string name() const override { return "ReadFile"; }
  ActionResult execute(const ActionConfig& config, ExecutionContext& context) const override {
    std::ifstream input(config.path);
    if (!input) return {false, "Could not read file: " + config.path.string()};
    std::ostringstream buffer;
    buffer << input.rdbuf();
    context.current_text = buffer.str();
    return {true, "Read " + std::to_string(context.current_text.size()) + " bytes"};
  }
};

}  // namespace

std::unique_ptr<IAction> make_read_file_action() { return std::make_unique<ReadFileAction>(); }

}  // namespace flowversion
