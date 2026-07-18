#include "flowversion/action.h"
#include "flowversion/summarizer.h"

namespace flowversion {
namespace {

class SummarizeTextAction final : public IAction {
 public:
  std::string name() const override { return "SummarizeText"; }
  ActionResult execute(const ActionConfig& config, ExecutionContext& context) const override {
    if (context.current_text.empty()) return {false, "No text is available to summarize"};
    context.current_text = summarize_text(context.current_text, config.sentence_count);
    return {true, "Summary generated"};
  }
};

}  // namespace

std::unique_ptr<IAction> make_summarize_text_action() {
  return std::make_unique<SummarizeTextAction>();
}

}  // namespace flowversion
