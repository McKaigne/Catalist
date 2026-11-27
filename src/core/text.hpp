#ifndef CATALIST_CORE_TEXT_HPP_
#define CATALIST_CORE_TEXT_HPP_

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace catalist::utf8 {

[[nodiscard]] std::vector<std::string> SplitGlyphs(const std::string& text);

[[nodiscard]] int Width(const std::string& text);

[[nodiscard]] std::string Fit(const std::string& text, int columns);

[[nodiscard]] std::string Lowercase(std::string text);

// For matching names: lower case, apostrophes gone, other punctuation a
// single space.
[[nodiscard]] std::string Folded(const std::string& text);
[[nodiscard]] std::vector<std::string> Words(const std::string& text);

}  // namespace catalist::utf8

namespace catalist {

// Digits only, at most `most` of them: no sign, space or other character.
[[nodiscard]] std::optional<int> ParseNumber(std::string_view text, size_t most = 9);

}  // namespace catalist

#endif  // CATALIST_CORE_TEXT_HPP_
