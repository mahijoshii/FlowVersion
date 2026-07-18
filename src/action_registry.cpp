#include "flowversion/action.h"

namespace flowversion {

void ActionRegistry::register_action(ActionType type, std::unique_ptr<IAction> action) {
  actions_[type] = std::move(action);
}

const IAction* ActionRegistry::find(ActionType type) const {
  const auto it = actions_.find(type);
  return it == actions_.end() ? nullptr : it->second.get();
}

std::vector<std::string> ActionRegistry::action_names() const {
  std::vector<std::string> names;
  for (const auto& [_, action] : actions_) names.push_back(action->name());
  return names;
}

}  // namespace flowversion
