// IsoDate, one calendar day written YYYY-MM-DD, and StampOf, the time a
// saved change gets. Used by core/entry.hpp, menu/app.hpp, menu/output.hpp
// and system.hpp.

#ifndef CATALIST_CORE_DATE_HPP_
#define CATALIST_CORE_DATE_HPP_

#include <ctime>
#include <optional>
#include <string>
#include <string_view>

namespace catalist {

class IsoDate {
public:
	// The date at the start of text written YYYY-MM-DD, alone or followed by
	// a time, if it is a real day.
	static std::optional<IsoDate> Parse(std::string_view date_str);

	// The day, if there is one.
	static std::optional<IsoDate> FromParts(int year, int month, int day);

	// The day of a local time.
	static IsoDate FromLocalTm(const std::tm& local);

	// YYYY-MM-DD.
	[[nodiscard]] std::string ToString() const;

	bool operator==(const IsoDate& other) const {
		return year_ == other.year_ and month_ == other.month_ and day_ == other.day_;
	}

private:
	IsoDate() = default;

	int year_ = 0;
	int month_ = 0;
	int day_ = 0;
};

// A local time as YYYY-MM-DD HH:MM:SS, the stamp a saved change gets.
[[nodiscard]] std::string StampOf(const std::tm& local);

}  // namespace catalist

#endif  // CATALIST_CORE_DATE_HPP_
