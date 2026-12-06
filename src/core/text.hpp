// Text helpers: UTF-8 characters and how wide they print, cutting a name to
// fit, folding names so searches ignore case and punctuation, and reading a
// typed number. Used across core, menu and storage.

#ifndef CATALIST_CORE_TEXT_HPP_
#define CATALIST_CORE_TEXT_HPP_

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace catalist {

// The characters of UTF-8 text, each as the one to four bytes that
// encode it.
std::vector<std::string> SplitGlyphs(const std::string& text);

// How many columns text takes in a terminal: two for a wide East Asian
// character or an emoji, none for a mark drawn over the one before.
int Width(const std::string& text);

// text padded with spaces to exactly `columns` columns, or cut short with
// "..." when it is wider.
std::string Fit(const std::string& text, int columns);

// text with A to Z made lower case. Other letters stay as they are.
std::string Lowercase(std::string text);

// For matching names: lower case, apostrophes gone, other punctuation a
// single space.
std::string Folded(const std::string& text);

// The words of text, folded as Folded folds them.
std::vector<std::string> Words(const std::string& text);

// The number in text: digits only, at most `most` of them, with no sign,
// space or other character.
std::optional<int> ParseNumber(std::string_view text, size_t most = 9);

}  // namespace catalist

#endif  // CATALIST_CORE_TEXT_HPP_
