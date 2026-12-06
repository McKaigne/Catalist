#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "core/date.hpp"
#include "support/everything.hpp"
#include "support/show.hpp"

// Examples of the functions in src/core/date.hpp.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "IsoDate::Parse examples") {
	using namespace catalist;
	EXAMPLE(IsoDate::Parse("2026-10-20"), "2026-10-20");
	EXAMPLE(IsoDate::Parse("2026-10-20T08:15:00Z"), "2026-10-20");
	EXAMPLE(IsoDate::Parse("0000-00-00"), "std::nullopt");
	EXAMPLE(IsoDate::Parse("2026-02-30"), "std::nullopt");
	EXAMPLE(IsoDate::Parse("20/10/2026"), "std::nullopt");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "IsoDate::FromParts examples") {
	using namespace catalist;
	EXAMPLE(IsoDate::FromParts(2024, 2, 29), "2024-02-29");
	EXAMPLE(IsoDate::FromParts(2026, 2, 29), "std::nullopt");
	EXAMPLE(IsoDate::FromParts(2026, 13, 1), "std::nullopt");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "IsoDate::FromLocalTm examples") {
	using namespace catalist;
	std::tm local{.tm_min = 30, .tm_hour = 21, .tm_mday = 20, .tm_mon = 9, .tm_year = 126};
	EXAMPLE(IsoDate::FromLocalTm(local), "2026-10-20");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "IsoDate::ToString examples") {
	using namespace catalist;
	EXAMPLE(IsoDate::FromParts(2026, 1, 5)->ToString(), "\"2026-01-05\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "StampOf examples") {
	using namespace catalist;
	std::tm local{.tm_min = 30, .tm_hour = 21, .tm_mday = 20, .tm_mon = 9, .tm_year = 126};
	EXAMPLE(StampOf(local), "\"2026-10-20 21:30:00\"");
}
