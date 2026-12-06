// The printing helpers menu/output.hpp declares.

#include "menu/output.hpp"

#include <algorithm>
#include <cmath>
#include <format>

namespace catalist {

std::string DateText(const std::optional<IsoDate>& value) {
	return value ? FormatDate(value) : "-";
}

std::string Stars(double out_of_ten) {
	int halves = std::clamp(static_cast<int>(std::lround(out_of_ten)), 0, 10);
	if (halves == 0)
		return "-";
	std::string row;
	for (int star = 0; star < 5; ++star) {
		int left = halves - star * 2;
		row += left >= 2 ? '*' : left == 1 ? '+' : '-';
	}
	return row;
}

std::string Bar(int done, int total, int width, bool color) {
	if (total <= 0 or width <= 0)
		return "";
	int filled = static_cast<int>(
	    std::lround(width * std::clamp(done, 0, total) / static_cast<double>(total)));
	return "[" + Paint(std::string(static_cast<size_t>(filled), '#'), kGreen, color) +
	       Paint(std::string(static_cast<size_t>(width - filled), '-'), kGray, color) + "]";
}

std::string Rule(int width, bool color) {
	return Paint(std::string(static_cast<size_t>(std::max(width, 0)), '-'), kGray, color);
}

std::string Paint(const std::string& value, const char* sgr, bool color) {
	return color and sgr ? std::format("\x1b[{}m{}\x1b[0m", sgr, value) : value;
}

}  // namespace catalist
