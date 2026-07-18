#include <filesystem>
#include <fstream>

#include "flowversion/action.h"

namespace flowversion {
namespace {

class WriteFileAction final : public IAction {
 public:
  std::string name() const override { return "WriteFile"; }
  ActionResult execute(const ActionConfig& config, ExecutionContext& context) const override {
    const auto parent = config.path.parent_path();
    if (!parent.empty()) {
      std::error_code ec;
      std::filesystem::create_directories(parent, ec);
      if (ec) return {false, "Could not create output directory: " + ec.message()};
    }
    const auto mode = config.write_mode == WriteMode::Append ? std::ios::app : std::ios::trunc;
    std::ofstream output(config.path, mode);
    if (!output) return {false, "Could not write file: " + config.path.string()};
    output << context.current_text;
    if (!output) return {false, "Failed while writing file: " + config.path.string()};
    context.last_output_path = config.path;
    return {true, "Wrote " + config.path.string()};
  }
};

}  // namespace

std::unique_ptr<IAction> make_write_file_action() { return std::make_unique<WriteFileAction>(); }

}  // namespace flowversion
