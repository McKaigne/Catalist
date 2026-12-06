#include "core/date.hpp"

#include <doctest/doctest.h>

using catalist::FormatDate;
using catalist::ParseDate;

TEST_CASE("isoDate parses a valid date") {
	auto parsed = ParseDate("2024-03-22");
	REQUIRE(parsed.has_value());
	CHECK(FormatDate(parsed) == "2024-03-22");
}

TEST_CASE("isoDate rejects days that are not on the calendar") {
	CHECK_FALSE(ParseDate("2024-13-45").has_value());
	CHECK_FALSE(ParseDate("2024-00-10").has_value());
	CHECK_FALSE(ParseDate("2023-02-29").has_value());
	CHECK_FALSE(ParseDate("2024-04-31").has_value());
	CHECK(ParseDate("2024-02-29").has_value());
	CHECK(ParseDate("2000-02-29").has_value());
	CHECK_FALSE(ParseDate("1900-02-29").has_value());
}
