#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "core/entry.hpp"
#include "support/show.hpp"

// Every >>> example in src/core/entry.hpp, run.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "StatusLabel examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(StatusLabel(WatchStatus::kWatching, MediaType::kAnime), "\"Watching\"");
	EXAMPLE(StatusLabel(WatchStatus::kWatching, MediaType::kManga), "\"Reading\"");
	EXAMPLE(StatusLabel(WatchStatus::kOnHold, MediaType::kManga), "\"On Hold\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "StatusKey examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(StatusKey(WatchStatus::kOnHold), "\"on-hold\"");
	EXAMPLE(StatusKey(WatchStatus::kPlanToWatch), "\"planned\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "ParseStatus examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(ParseStatus("Plan to Read"), "WatchStatus::kPlanToWatch");
	EXAMPLE(ParseStatus("REPEATING"), "WatchStatus::kRewatching");
	EXAMPLE(ParseStatus("on hold"), "WatchStatus::kOnHold");
	EXAMPLE(ParseStatus("ptw"), "std::nullopt");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "MediaFormatLabel examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(MediaFormatLabel(MediaFormat::kOva), "\"OVA\"");
	EXAMPLE(MediaFormatLabel(MediaFormat::kUnknown), "\"-\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "MediaFormatKey examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(MediaFormatKey(MediaFormat::kTvShort), "\"tv-short\"");
	EXAMPLE(MediaFormatKey(MediaFormat::kUnknown), "\"\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "ParseMediaFormat examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(ParseMediaFormat("movie"), "MediaFormat::kMovie");
	EXAMPLE(ParseMediaFormat(""), "MediaFormat::kUnknown");
	EXAMPLE(ParseMediaFormat("Movie"), "std::nullopt");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "TypeToString examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(TypeToString(MediaType::kManga), "\"Manga\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "TypeKey examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(TypeKey(MediaType::kManga), "\"manga\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "DisplayName examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(DisplayName(Entry{.title = "Shingeki no Kyojin", .english_title = "Attack on Titan"}), "\"Attack on Titan\"");
	EXAMPLE(DisplayName(Entry{.title = "Dandadan"}), "\"Dandadan\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "FormatDate examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(FormatDate(IsoDate::Parse("2026-10-20")), "\"2026-10-20\"");
	EXAMPLE(FormatDate(std::nullopt), "\"\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "AtTotal examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(AtTotal(taxi), "false");
	EXAMPLE(AtTotal(frieren), "true");
	EXAMPLE(AtTotal(Entry{.progress = 1100}), "false");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "StatusRefusal examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(StatusRefusal(frieren, WatchStatus::kWatching), "\"Frieren: Beyond Journey's End is completed; choose Rewatching to start it again\"");
	EXAMPLE(StatusRefusal(taxi, WatchStatus::kRewatching), "\"Odd Taxi is not completed; choose Watching to carry on\"");
	EXAMPLE(StatusRefusal(taxi, WatchStatus::kDropped), "std::nullopt");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "StepProgress examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(StepProgress(taxi, 1, today), "{\"Odd Taxi\" completed 13/13, started 2026-10-01, finished 2026-10-20, updated 2026-10-20}");
	EXAMPLE(StepProgress(taxi, -1, today), "{\"Odd Taxi\" watching 11/13, started 2026-10-01, updated 2026-10-20}");
	EXAMPLE(StepProgress(dandadan, 1, today), "{\"Dandadan\" watching 1/12, started 2026-10-20, updated 2026-10-20}");
	EXAMPLE(StepProgress(frieren, 1, today) == frieren, "true");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "SetStatus examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(SetStatus(taxi, WatchStatus::kCompleted, today), "{\"Odd Taxi\" completed 13/13, started 2026-10-01, finished 2026-10-20, updated 2026-10-20}");
	EXAMPLE(SetStatus(dandadan, WatchStatus::kWatching, today), "{\"Dandadan\" watching 0/12, started 2026-10-20, updated 2026-10-20}");
	Entry again = SetStatus(frieren, WatchStatus::kRewatching, today);
	EXAMPLE(again, "{\"Frieren: Beyond Journey's End\" rewatching 0/28, score 10, started 2026-10-20, finished 2024-03-22, updated 2026-10-20}");
	EXAMPLE(SetStatus(again, WatchStatus::kDropped, today), "{\"Frieren: Beyond Journey's End\" completed 28/28, score 10, started 2026-10-20, finished 2024-03-22, updated 2026-10-20}");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "SetScore examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(SetScore(taxi, 8, today), "{\"Odd Taxi\" watching 12/13, score 8, started 2026-10-01, updated 2026-10-20}");
	EXAMPLE(SetScore(taxi, 15, today).score, "10");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "CountField examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "CountOf examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(CountOf(taxi, CountField::kTotalUnits), "13");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "SetCount examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(SetCount(taxi, CountField::kProgress, 13, today), "{\"Odd Taxi\" completed 13/13, started 2026-10-01, finished 2026-10-20, updated 2026-10-20}");
	EXAMPLE(SetCount(taxi, CountField::kTotalUnits, 10, today), "{\"Odd Taxi\" watching 10/10, started 2026-10-01, updated 2026-10-20}");
	Entry berserk{.title = "Berserk", .type = MediaType::kManga, .volumes = 41, .total_volumes = 42};
	EXAMPLE(SetCount(berserk, CountField::kVolumes, 50, today).volumes, "42");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "SetTitle examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(SetTitle(dandadan, "DAN DA DAN", today), "{\"DAN DA DAN\" planned 0/12, updated 2026-10-20}");
	EXAMPLE(SetTitle(dandadan, "Dandadan", today) == dandadan, "true");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "SetStartDate examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(SetStartDate(taxi, IsoDate::Parse("2026-09-28"), today), "{\"Odd Taxi\" watching 12/13, started 2026-09-28, updated 2026-10-20}");
	EXAMPLE(SetStartDate(taxi, std::nullopt, today), "{\"Odd Taxi\" watching 12/13, updated 2026-10-20}");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "SetFinishDate examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	EXAMPLE(SetFinishDate(frieren, IsoDate::Parse("2024-03-23"), today), "{\"Frieren: Beyond Journey's End\" completed 28/28, score 10, finished 2024-03-23, updated 2026-10-20}");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "MergeImported examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	Entry file{.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kCompleted,
	              .score = 9, .progress = 13, .total_units = 13, .format = MediaFormat::kTv};
	EXAMPLE(MergeImported(taxi, file), "{\"Odd Taxi\" watching 12/13, mal 46102, score 9, TV, started 2026-10-01}");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "TakeImported examples") {
	using namespace catalist;
	[[maybe_unused]] IsoDate today = *IsoDate::Parse("2026-10-20");
	[[maybe_unused]] Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
	               .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
	[[maybe_unused]] Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
	                  .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
	                  .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
	[[maybe_unused]] Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};
	Entry file{.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kCompleted,
	              .score = 9, .progress = 13, .total_units = 13, .format = MediaFormat::kTv};
	EXAMPLE(TakeImported(taxi, file), "{\"Odd Taxi\" completed 13/13, mal 46102, score 9, TV, started 2026-10-01}");
}
