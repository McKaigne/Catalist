#include "core/date.hpp"

#include <doctest/doctest.h>

using catalist::IsoDate;

TEST_CASE("isoDate parses a valid date") {
	auto parsed = IsoDate::Parse("2024-03-22");
	REQUIRE(parsed.has_value());
	CHECK(parsed->ToString() == "2024-03-22");
}

TEST_CASE("isoDate rejects days that are not on the calendar") {
	CHECK_FALSE(IsoDate::Parse("2024-13-45").has_value());
	CHECK_FALSE(IsoDate::Parse("2024-00-10").has_value());
	CHECK_FALSE(IsoDate::Parse("2023-02-29").has_value());
	CHECK_FALSE(IsoDate::Parse("2024-04-31").has_value());
	CHECK(IsoDate::Parse("2024-02-29").has_value());
	CHECK(IsoDate::Parse("2000-02-29").has_value());
	CHECK_FALSE(IsoDate::Parse("1900-02-29").has_value());
}
