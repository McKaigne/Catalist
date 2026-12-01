#ifndef CATALIST_CORE_TEXT_HPP_
#define CATALIST_CORE_TEXT_HPP_

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace catalist::utf8 {

// The characters of UTF-8 text, each as the one to four bytes that
// encode it.
//
//	>>> SplitGlyphs("Mob")
//	{"M", "o", "b"}
//	>>> SplitGlyphs("進撃")
//	{"進", "撃"}
//	>>> SplitGlyphs("")
//	{}
[[nodiscard]] std::vector<std::string> SplitGlyphs(const std::string& text);

// How many columns text takes in a terminal: two for a wide East Asian
// character or an emoji, none for a mark drawn over the one before.
//
//	>>> Width("Frieren")
//	7
//	>>> Width("進撃の巨人")
//	10
//	>>> Width("Pokémon")
//	7
[[nodiscard]] int Width(const std::string& text);

// text padded with spaces to exactly `columns` columns, or cut short with
// "..." when it is wider.
//
//	>>> Fit("Odd Taxi", 10)
//	"Odd Taxi  "
//	>>> Fit("Sousou no Frieren", 10)
//	"Sousou ..."
//	>>> Fit("進撃の巨人", 8)
//	"進撃... "
[[nodiscard]] std::string Fit(const std::string& text, int columns);

// text with A to Z made lower case. Other letters stay as they are.
//
//	>>> Lowercase("HUNTER x HUNTER")
//	"hunter x hunter"
//	>>> Lowercase("ÉCOLE")
//	"École"
[[nodiscard]] std::string Lowercase(std::string text);

// For matching names: lower case, apostrophes gone, other punctuation a
// single space.
//
//	>>> Folded("Frieren: Beyond Journey's End")
//	"frieren beyond journeys end"
//	>>> Folded("HUNTER×HUNTER")
//	"hunter x hunter"
//	>>> Folded("  Re:Zero  ")
//	"re zero"
[[nodiscard]] std::string Folded(const std::string& text);

// The words of text, folded as Folded folds them.
//
//	>>> Words("Re:Zero - Starting Life")
//	{"re", "zero", "starting", "life"}
//	>>> Words(" -- ")
//	{}
[[nodiscard]] std::vector<std::string> Words(const std::string& text);

}  // namespace catalist::utf8

namespace catalist {

// The number in text: digits only, at most `most` of them, with no sign,
// space or other character.
//
//	>>> ParseNumber("28")
//	28
//	>>> ParseNumber("007")
//	7
//	>>> ParseNumber("-1")
//	std::nullopt
//	>>> ParseNumber(" 5")
//	std::nullopt
//	>>> ParseNumber("")
//	std::nullopt
//	>>> ParseNumber("1234567", 6)
//	std::nullopt
[[nodiscard]] std::optional<int> ParseNumber(std::string_view text, size_t most = 9);

}  // namespace catalist

#endif  // CATALIST_CORE_TEXT_HPP_
