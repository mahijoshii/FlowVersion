#include "flowversion/summarizer.h"

#include <algorithm>
#include <cctype>
#include <map>
#include <numeric>
#include <set>
#include <sstream>

namespace flowversion {
namespace {

const std::set<std::string>& stop_words() {
  static const std::set<std::string> words = {
      "a", "an", "and", "are", "as", "at", "be", "but", "by", "for", "from", "has",
      "in", "is", "it", "its", "of", "on", "or", "that", "the", "this", "to", "was", "with"};
  return words;
}

std::string trim(std::string value) {
  const auto begin = value.find_first_not_of(" \t\r\n");
  if (begin == std::string::npos) return "";
  const auto end = value.find_last_not_of(" \t\r\n");
  return value.substr(begin, end - begin + 1);
}

}  // namespace

std::vector<std::string> split_sentences(const std::string& text) {
  std::vector<std::string> sentences;
  std::string current;
  for (char ch : text) {
    current.push_back(ch);
    if (ch == '.' || ch == '!' || ch == '?') {
      auto sentence = trim(current);
      if (!sentence.empty()) sentences.push_back(sentence);
      current.clear();
    }
  }
  auto tail = trim(current);
  if (!tail.empty()) sentences.push_back(tail);
  return sentences;
}

std::vector<std::string> tokenize_words(const std::string& text) {
  std::vector<std::string> words;
  std::string current;
  for (unsigned char ch : text) {
    if (std::isalnum(ch)) {
      current.push_back(static_cast<char>(std::tolower(ch)));
    } else if (!current.empty()) {
      if (!stop_words().contains(current)) words.push_back(current);
      current.clear();
    }
  }
  if (!current.empty() && !stop_words().contains(current)) words.push_back(current);
  return words;
}

std::string summarize_text(const std::string& text, int sentence_count) {
  const auto sentences = split_sentences(text);
  if (sentence_count <= 0 || sentences.empty()) return "";
  if (static_cast<size_t>(sentence_count) >= sentences.size()) return text;

  std::map<std::string, int> frequencies;
  for (const auto& word : tokenize_words(text)) ++frequencies[word];

  struct ScoredSentence {
    size_t index;
    double score;
  };
  std::vector<ScoredSentence> scored;
  for (size_t i = 0; i < sentences.size(); ++i) {
    const auto words = tokenize_words(sentences[i]);
    const double total = std::accumulate(words.begin(), words.end(), 0.0,
                                         [&](double sum, const std::string& word) {
                                           return sum + frequencies[word];
                                         });
    scored.push_back({i, words.empty() ? 0.0 : total / words.size()});
  }
  std::stable_sort(scored.begin(), scored.end(), [](const auto& left, const auto& right) {
    return left.score > right.score;
  });
  scored.resize(static_cast<size_t>(sentence_count));
  std::sort(scored.begin(), scored.end(), [](const auto& left, const auto& right) {
    return left.index < right.index;
  });

  std::ostringstream output;
  for (size_t i = 0; i < scored.size(); ++i) {
    if (i > 0) output << ' ';
    output << sentences[scored[i].index];
  }
  return output.str();
}

}  // namespace flowversion
