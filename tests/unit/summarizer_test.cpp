#include "flowversion/summarizer.h"

#include <gtest/gtest.h>

namespace flowversion {

TEST(SummarizerTest, SplitsSentences) {
  const auto sentences = split_sentences("One. Two! Three?");
  ASSERT_EQ(sentences.size(), 3);
  EXPECT_EQ(sentences[0], "One.");
}

TEST(SummarizerTest, TokenizesAndRemovesStopWords) {
  const auto words = tokenize_words("The durable engine, and the schema.");
  EXPECT_EQ(words, (std::vector<std::string>{"durable", "engine", "schema"}));
}

TEST(SummarizerTest, SelectsHighestScoringSentencesInOriginalOrder) {
  const auto text = "Cats sleep. Workflow schema schema evolves. Workflow schema remains compatible.";
  EXPECT_EQ(summarize_text(text, 2),
            "Workflow schema schema evolves. Workflow schema remains compatible.");
}

}  // namespace flowversion
