// Printing: ANSI colours, stars for a score, bars and rules. Used by the
// screens and menu/common.cpp and menu/input.cpp.

#ifndef CATALIST_MENU_OUTPUT_HPP_
#define CATALIST_MENU_OUTPUT_HPP_

#include <optional>
#include <string>

#include "core/date.hpp"

namespace catalist {

// A date as the screen shows it: YYYY-MM-DD, or "-".
std::string DateText(const std::optional<IsoDate>& value);

// A score out of 10 as five stars, each worth two points: * full, + half
// and - empty, rounded to the nearest half. "-" for no score.
std::string Stars(double out_of_ten);

// value in the color or style sgr when color is on, else as it is.
std::string Paint(const std::string& value, const char* sgr, bool color);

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
std::string Bar(int done, int total, int width, bool color);

// A line of dashes `width` wide.
std::string Rule(int width, bool color);

}  // namespace catalist

#endif  // CATALIST_MENU_OUTPUT_HPP_
