#include "menu/find.hpp"

#include <doctest/doctest.h>

#include "support/test_support.hpp"

using catalist::test::MakeEntry;

TEST_CASE("find takes any part of a title, words in any order") {
	catalist::Entry taxi = MakeEntry().Title("Odd Taxi");
	CHECK(catalist::TitleHolds(taxi, "taxi"));
	CHECK(catalist::TitleHolds(taxi, "TAXI odd"));
	CHECK(catalist::TitleHolds(taxi, "dd ax"));
	CHECK_FALSE(catalist::TitleHolds(taxi, "naruto"));
	CHECK_FALSE(catalist::TitleHolds(taxi, "taxi naruto"));
}
