// IsoDate, one calendar day, read and written YYYY-MM-DD, and StampOf, the time a
// saved change gets. Used by core/entry.hpp, menu/app.hpp, menu/output.hpp
// and system.hpp.

#ifndef CATALIST_CORE_DATE_HPP_
#define CATALIST_CORE_DATE_HPP_

#include <ctime>
#include <optional>
#include <string>
#include <string_view>

namespace catalist {

// One calendar day.
struct IsoDate {
	int year = 0;
	int month = 0;
	int day = 0;

	auto operator<=>(const IsoDate&) const = default;
};

// The date at the start of text written YYYY-MM-DD, alone or followed by a
// time, if it is a real day.
std::optional<IsoDate> ParseDate(std::string_view text);

// The day of a local time.
IsoDate DateOf(const std::tm& local);

// YYYY-MM-DD, or empty for no date, as the CSV file holds it.
std::string FormatDate(const std::optional<IsoDate>& date);

// A local time as YYYY-MM-DD HH:MM:SS, the stamp a saved change gets.
std::string StampOf(const std::tm& local);

}  // namespace catalist

#endif  // CATALIST_CORE_DATE_HPP_
