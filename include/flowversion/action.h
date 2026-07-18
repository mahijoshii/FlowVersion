#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "flowversion/model.h"

namespace flowversion {

class IAction {
 public:
  virtual ~IAction() = default;
  virtual std::string name() const = 0;
  virtual ActionResult execute(const ActionConfig& config, ExecutionContext& context) const = 0;
};

class ActionRegistry {
 public:
  void register_action(ActionType type, std::unique_ptr<IAction> action);
  const IAction* find(ActionType type) const;
  std::vector<std::string> action_names() const;

 private:
  std::map<ActionType, std::unique_ptr<IAction>> actions_;
};

ActionRegistry create_default_registry();

}  // namespace flowversion
