#include "core/entry.hpp"

#include <doctest/doctest.h>

#include "support/test_support.hpp"

using catalist::WatchStatus;

using catalist::CountField;
using catalist::Entry;
using catalist::FormatDate;
using catalist::IsoDate;
using catalist::WatchStatus;
using catalist::test::MakeEntry;
using catalist::test::RequireDate;

namespace {

const IsoDate kToday = RequireDate("2026-10-20");

Entry Watching(int progress, int total) {
	return MakeEntry()
	    .Id(1)
	    .Title("Show")
	    .Status(WatchStatus::kWatching)
	    .Progress(progress)
	    .TotalUnits(total)
	    .StartDate("2026-01-01");
}

}  // namespace

TEST_CASE("stepProgress forward to the total completes with a finish date") {
	auto finished = catalist::StepProgress(Watching(11, 12), 1, kToday);
	CHECK(finished.status == WatchStatus::kCompleted);
	CHECK(FormatDate(finished.finish_date) == "2026-10-20");
	CHECK(FormatDate(finished.start_date) == "2026-01-01");
}

TEST_CASE("setStatus to completed fills progress and finish date") {
	auto done = catalist::SetStatus(Watching(4, 12), WatchStatus::kCompleted, kToday);
	CHECK(done.status == WatchStatus::kCompleted);
	CHECK(done.progress == 12);
	CHECK(FormatDate(done.finish_date) == "2026-10-20");
}

TEST_CASE("a status a title cannot take is refused") {
	Entry done = MakeEntry().Title("Done").Status(WatchStatus::kCompleted);
	CHECK(catalist::StatusRefusal(done, WatchStatus::kWatching).has_value());
	CHECK_FALSE(catalist::StatusRefusal(done, WatchStatus::kRewatching).has_value());
	Entry open = MakeEntry().Title("Open").Status(WatchStatus::kOnHold);
	CHECK(catalist::StatusRefusal(open, WatchStatus::kRewatching).has_value());
	CHECK_FALSE(catalist::StatusRefusal(open, WatchStatus::kWatching).has_value());
}

TEST_CASE("setScore stays within zero and ten") {
	CHECK(catalist::SetScore(MakeEntry().Score(9), 12, kToday).score == 10);
	CHECK(catalist::SetScore(MakeEntry().Score(1), -2, kToday).score == 0);
	CHECK(FormatDate(catalist::SetScore(MakeEntry(), 1, kToday).updated_at) == "2026-10-20");
	CHECK_FALSE(catalist::SetScore(MakeEntry().Score(10), 11, kToday).updated_at.has_value());
}

TEST_CASE("mergeImported refreshes totals and fills only what the user left empty") {
	Entry mine = MakeEntry()
	                 .MalId(5)
	                 .Status(WatchStatus::kCompleted)
	                 .Score(8)
	                 .Progress(3)
	                 .TotalUnits(0)
	                 .StartDate("2026-01-01");
	Entry imported = MakeEntry()
	                     .MalId(5)
	                     .Score(2)
	                     .Progress(9)
	                     .TotalUnits(12)
	                     .TotalVolumes(3)
	                     .StartDate("2020-01-01")
	                     .FinishDate("2020-02-02");
	auto merged = catalist::MergeImported(mine, imported);
	CHECK(merged.score == 8);
	CHECK(merged.progress == 3);
	CHECK(merged.total_units == 12);
	CHECK(merged.total_volumes == 3);
	CHECK(FormatDate(merged.start_date) == "2026-01-01");
	CHECK(FormatDate(merged.finish_date) == "2020-02-02");
	mine.status = WatchStatus::kWatching;
	CHECK_FALSE(catalist::MergeImported(mine, imported).finish_date.has_value());
}

TEST_CASE("setCount lowering the total to the progress completes a watched title") {
	auto done = catalist::SetCount(Watching(10, 12), CountField::kTotalUnits, 8, kToday);
	CHECK(done.progress == 8);
	CHECK(done.status == WatchStatus::kCompleted);
	CHECK(FormatDate(done.finish_date) == "2026-10-20");
	Entry paused = Watching(10, 12);
	paused.status = WatchStatus::kOnHold;
	CHECK(catalist::SetCount(paused, CountField::kTotalUnits, 8, kToday).status ==
	      WatchStatus::kOnHold);
}

TEST_CASE("a finish date needs a completed title and comes after the start") {
	Entry open = Watching(4, 12);
	CHECK(catalist::DateRefusal(open, false, RequireDate("2026-02-01")).has_value());
	CHECK_FALSE(catalist::DateRefusal(open, false, std::nullopt).has_value());
	Entry done = catalist::SetStatus(open, WatchStatus::kCompleted, kToday);
	CHECK_FALSE(catalist::DateRefusal(done, false, RequireDate("2026-02-01")).has_value());
	CHECK(catalist::DateRefusal(done, false, RequireDate("2025-12-31")).has_value());
	CHECK(catalist::DateRefusal(done, true, RequireDate("2026-10-21")).has_value());
	CHECK_FALSE(catalist::DateRefusal(done, true, RequireDate("2026-10-20")).has_value());
}
