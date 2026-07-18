#pragma once

#include <string>
#include <vector>

namespace flowversion {

std::vector<std::string> split_sentences(const std::string& text);
std::vector<std::string> tokenize_words(const std::string& text);
std::string summarize_text(const std::string& text, int sentence_count);

}  // namespace flowversion
