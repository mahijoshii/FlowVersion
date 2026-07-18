#include <chrono>
#include <thread>

#include "flowversion/action.h"

namespace flowversion {
namespace {

class DelayAction final : public IAction {
 public:
  std::string name() const override { return "Delay"; }
  ActionResult execute(const ActionConfig& config, ExecutionContext&) const override {
    std::this_thread::sleep_for(std::chrono::milliseconds(config.delay_ms));
    return {true, "Delayed for " + std::to_string(config.delay_ms) + " ms"};
  }
};

}  // namespace

std::unique_ptr<IAction> make_delay_action() { return std::make_unique<DelayAction>(); }

std::unique_ptr<IAction> make_read_file_action();
std::unique_ptr<IAction> make_summarize_text_action();
std::unique_ptr<IAction> make_write_file_action();

ActionRegistry create_default_registry() {
  ActionRegistry registry;
  registry.register_action(ActionType::ReadFile, make_read_file_action());
  registry.register_action(ActionType::SummarizeText, make_summarize_text_action());
  registry.register_action(ActionType::WriteFile, make_write_file_action());
  registry.register_action(ActionType::Delay, make_delay_action());
  return registry;
}

}  // namespace flowversion
