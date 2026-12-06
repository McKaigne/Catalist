// Printing: ANSI colours, stars for a score, bars, rules and aligned
// tables. Used by the screens and menu/common.cpp and menu/input.cpp.

#ifndef CATALIST_MENU_OUTPUT_HPP_
#define CATALIST_MENU_OUTPUT_HPP_

#include <optional>
#include <string>
#include <vector>

#include "core/date.hpp"

namespace catalist::output {

// A date as the screen shows it: YYYY-MM-DD, or "-".
[[nodiscard]] std::string DateText(const std::optional<IsoDate>& value);

// A score out of 10 as five stars, each worth two points: * full, + half
// and - empty, rounded to the nearest half. "-" for no score.
[[nodiscard]] std::string Stars(double out_of_ten);

// value in the color or style sgr when color is on, else as it is.
[[nodiscard]] std::string Paint(const std::string& value, const char* sgr, bool color);

inline const char* const kBold = "1";
inline const char* const kDim = "2";
// The Aura theme's colors.
inline const char* const kPurple = "38;2;162;119;255";
inline const char* const kGreen = "38;2;97;255;202";
inline const char* const kOrange = "38;2;255;202;133";
inline const char* const kPink = "38;2;246;148;255";
inline const char* const kRed = "38;2;255;103;103";
inline const char* const kGray = "38;2;109;109;109";

// A bar `width` wide of # for what is done and - for what is left, in
// brackets. Empty when there is no total.
[[nodiscard]] std::string Bar(int done, int total, int width, bool color);

// A line of dashes `width` wide.
[[nodiscard]] std::string Rule(int width, bool color);

// How a column of Rows lines up. A flexible column narrows, down to ten
// columns, when the table is too wide.
struct TableColumn {
	bool align_right = false;
	bool flexible = false;
};

// A table cell, and the color it is painted.
struct Styled {
	std::string text;
	const char* sgr = nullptr;
};

// rows as a table, each column as wide as its widest cell and two spaces
// between them. A table wider than width narrows its flexible column,
// cutting long cells short.
[[nodiscard]] std::string Rows(const std::vector<TableColumn>& columns,
                               const std::vector<std::vector<Styled>>& rows, int width, bool color);

}  // namespace catalist::output

#endif  // CATALIST_MENU_OUTPUT_HPP_
