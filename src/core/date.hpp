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
	//
	//	>>> IsoDate::Parse("2026-10-20")
	//	2026-10-20
	//	>>> IsoDate::Parse("2026-10-20T08:15:00Z")
	//	2026-10-20
	//
	// MyAnimeList writes 0000-00-00 for no date:
	//
	//	>>> IsoDate::Parse("0000-00-00")
	//	std::nullopt
	//	>>> IsoDate::Parse("2026-02-30")
	//	std::nullopt
	//	>>> IsoDate::Parse("20/10/2026")
	//	std::nullopt
	static std::optional<IsoDate> Parse(std::string_view date_str);

	// The day, if there is one.
	//
	//	>>> IsoDate::FromParts(2024, 2, 29)
	//	2024-02-29
	//	>>> IsoDate::FromParts(2026, 2, 29)
	//	std::nullopt
	//	>>> IsoDate::FromParts(2026, 13, 1)
	//	std::nullopt
	static std::optional<IsoDate> FromParts(int year, int month, int day);

	// The day of a local time.
	//
	//	>>> std::tm local{.tm_min = 30, .tm_hour = 21, .tm_mday = 20, .tm_mon = 9, .tm_year = 126};
	//	>>> IsoDate::FromLocalTm(local)
	//	2026-10-20
	static IsoDate FromLocalTm(const std::tm& local);

	// YYYY-MM-DD.
	//
	//	>>> IsoDate::FromParts(2026, 1, 5)->ToString()
	//	"2026-01-05"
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
//
//	>>> std::tm local{.tm_min = 30, .tm_hour = 21, .tm_mday = 20, .tm_mon = 9, .tm_year = 126};
//	>>> StampOf(local)
//	"2026-10-20 21:30:00"
[[nodiscard]] std::string StampOf(const std::tm& local);

}  // namespace catalist

#endif  // CATALIST_CORE_DATE_HPP_
