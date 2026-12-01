#ifndef CATALIST_MENU_OUTPUT_HPP_
#define CATALIST_MENU_OUTPUT_HPP_

#include <optional>
#include <string>
#include <vector>

#include "core/date.hpp"

namespace catalist::output {

// A date as the screen shows it: YYYY-MM-DD, or "-".
//
//	>>> DateText(IsoDate::Parse("2026-10-20"))
//	"2026-10-20"
//	>>> DateText(std::nullopt)
//	"-"
[[nodiscard]] std::string DateText(const std::optional<IsoDate>& value);

// A score out of 10 as five stars, each worth two points: * full, + half
// and - empty, rounded to the nearest half. "-" for no score.
//
//	>>> Stars(7)
//	"***+-"
//	>>> Stars(10)
//	"*****"
//	>>> Stars(8.6)
//	"****+"
//	>>> Stars(0)
//	"-"
[[nodiscard]] std::string Stars(double out_of_ten);

// value in the color or style sgr when color is on, else as it is.
//
//	>>> Paint("OK", kGreen, true)
//	"\x1b[38;2;97;255;202mOK\x1b[0m"
//	>>> Paint("OK", kGreen, false)
//	"OK"
//	>>> Paint("OK", nullptr, true)
//	"OK"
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
//
//	>>> Bar(5, 13, 10, false)
//	"[####------]"
//	>>> Bar(13, 13, 10, false)
//	"[##########]"
//	>>> Bar(5, 0, 10, false)
//	""
[[nodiscard]] std::string Bar(int done, int total, int width, bool color);

// A line of dashes `width` wide.
//
//	>>> Rule(8, false)
//	"--------"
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
//
//	>>> std::vector<TableColumn> columns = {{}, {.flexible = true}, {.align_right = true}};
//	>>> std::vector<std::vector<Styled>> rows = {{{"[W]"}, {"Odd Taxi"}, {"5/13"}},
//	...                                          {{"[C]"}, {"Sousou no Frieren"}, {"28/28"}}};
//	>>> std::cout << Rows(columns, rows, 80, false);
//	[W]  Odd Taxi            5/13
//	[C]  Sousou no Frieren  28/28
//	>>> std::cout << Rows(columns, rows, 24, false);
//	[W]  Odd Taxi       5/13
//	[C]  Sousou no...  28/28
[[nodiscard]] std::string Rows(const std::vector<TableColumn>& columns,
                               const std::vector<std::vector<Styled>>& rows, int width, bool color);

}  // namespace catalist::output

#endif  // CATALIST_MENU_OUTPUT_HPP_
