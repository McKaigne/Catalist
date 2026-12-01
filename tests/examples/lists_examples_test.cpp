#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "core/lists.hpp"
#include "support/show.hpp"

// Every >>> example in src/core/lists.hpp, run.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "SortEntries examples") {
	using namespace catalist;
	[[maybe_unused]] std::vector<Entry> list = {
	        {.title = "Odd Taxi", .status = WatchStatus::kWatching, .score = 8, .progress = 5,
	         .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")},
	        {.title = "Sousou no Frieren", .status = WatchStatus::kCompleted, .score = 10,
	         .progress = 28, .total_units = 28, .rewatched = 1},
	        {.title = "Dandadan", .status = WatchStatus::kPlanToWatch}};
	SortEntries(list, SortKey::kScore);
	EXAMPLE(list, "{{\"Sousou no Frieren\" completed 28/28, score 10, again 1}, {\"Odd Taxi\" watching 5/13, score 8, started 2026-10-01}, {\"Dandadan\" planned 0/?}}");
	SortEntries(list, SortKey::kTitle);
	EXAMPLE(list, "{{\"Dandadan\" planned 0/?}, {\"Odd Taxi\" watching 5/13, score 8, started 2026-10-01}, {\"Sousou no Frieren\" completed 28/28, score 10, again 1}}");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "CountByStatus examples") {
	using namespace catalist;
	[[maybe_unused]] std::vector<Entry> list = {
	        {.title = "Odd Taxi", .status = WatchStatus::kWatching, .score = 8, .progress = 5,
	         .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")},
	        {.title = "Sousou no Frieren", .status = WatchStatus::kCompleted, .score = 10,
	         .progress = 28, .total_units = 28, .rewatched = 1},
	        {.title = "Dandadan", .status = WatchStatus::kPlanToWatch}};
	EXAMPLE(CountByStatus(list, WatchStatus::kWatching), "1");
	EXAMPLE(CountByStatus(list, WatchStatus::kDropped), "0");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "AverageScore examples") {
	using namespace catalist;
	[[maybe_unused]] std::vector<Entry> list = {
	        {.title = "Odd Taxi", .status = WatchStatus::kWatching, .score = 8, .progress = 5,
	         .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")},
	        {.title = "Sousou no Frieren", .status = WatchStatus::kCompleted, .score = 10,
	         .progress = 28, .total_units = 28, .rewatched = 1},
	        {.title = "Dandadan", .status = WatchStatus::kPlanToWatch}};
	EXAMPLE(AverageScore(list), "9");
	EXAMPLE(AverageScore({}), "0");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "TotalProgress examples") {
	using namespace catalist;
	[[maybe_unused]] std::vector<Entry> list = {
	        {.title = "Odd Taxi", .status = WatchStatus::kWatching, .score = 8, .progress = 5,
	         .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")},
	        {.title = "Sousou no Frieren", .status = WatchStatus::kCompleted, .score = 10,
	         .progress = 28, .total_units = 28, .rewatched = 1},
	        {.title = "Dandadan", .status = WatchStatus::kPlanToWatch}};
	EXAMPLE(TotalProgress(list), "33");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "TotalVolumes examples") {
	using namespace catalist;
	[[maybe_unused]] std::vector<Entry> list = {
	        {.title = "Odd Taxi", .status = WatchStatus::kWatching, .score = 8, .progress = 5,
	         .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")},
	        {.title = "Sousou no Frieren", .status = WatchStatus::kCompleted, .score = 10,
	         .progress = 28, .total_units = 28, .rewatched = 1},
	        {.title = "Dandadan", .status = WatchStatus::kPlanToWatch}};
	EXAMPLE(TotalVolumes(list), "0");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "TotalRewatched examples") {
	using namespace catalist;
	[[maybe_unused]] std::vector<Entry> list = {
	        {.title = "Odd Taxi", .status = WatchStatus::kWatching, .score = 8, .progress = 5,
	         .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")},
	        {.title = "Sousou no Frieren", .status = WatchStatus::kCompleted, .score = 10,
	         .progress = 28, .total_units = 28, .rewatched = 1},
	        {.title = "Dandadan", .status = WatchStatus::kPlanToWatch}};
	EXAMPLE(TotalRewatched(list), "1");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "DaysSpent examples") {
	using namespace catalist;
	[[maybe_unused]] std::vector<Entry> list = {
	        {.title = "Odd Taxi", .status = WatchStatus::kWatching, .score = 8, .progress = 5,
	         .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")},
	        {.title = "Sousou no Frieren", .status = WatchStatus::kCompleted, .score = 10,
	         .progress = 28, .total_units = 28, .rewatched = 1},
	        {.title = "Dandadan", .status = WatchStatus::kPlanToWatch}};
	EXAMPLE(DaysSpent(list), "0.55");
}
