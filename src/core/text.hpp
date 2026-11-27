#ifndef CATALIST_CORE_TEXT_HPP_
#define CATALIST_CORE_TEXT_HPP_

#include <optional>
#include <string>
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

// Digits only, at most nine of them: no sign, space or other character.
[[nodiscard]] std::optional<int> ParseNumber(const std::string& text);

}  // namespace catalist

#endif  // CATALIST_CORE_TEXT_HPP_
