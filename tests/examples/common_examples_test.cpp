#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "menu/common.hpp"
#include "support/everything.hpp"
#include "support/show.hpp"

// Examples of the functions in src/menu/common.hpp.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Fail examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	Fail(t.app, "could not save catalist.csv");
	EXAMPLE(t.Printed(), "\"Error: could not save catalist.csv\\n\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Done examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	Done(t.app, "Odd Taxi added as Watching.");
	EXAMPLE(t.Printed(), "\"OK Odd Taxi added as Watching.\\n\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Warn examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	Warn(t.app, "Enter a whole number.");
	EXAMPLE(t.Printed(), "\"! Enter a whole number.\\n\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Note examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	Note(t.app, "Nothing changed.");
	EXAMPLE(t.Printed(), "\"- Nothing changed.\\n\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "ClearScreen examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	ClearScreen(t.app);
	EXAMPLE(t.Printed(), "\"\"");
	t.app.clear_screen = true;
	ClearScreen(t.app);
	EXAMPLE(t.Printed(), "\"\\x1b[H\\x1b[2J\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "DrawOption examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	DrawOption(t.app, 3, 2, "Sort");
	EXAMPLE(t.Printed(), "\"   3  Sort\\n\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "CardRow examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	CardRow(t.app, "Status", "[W] Watching");
	EXAMPLE(t.Printed(), "\"  Status        [W] Watching\\n\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "StatusColor examples") {
	using namespace catalist;
	EXAMPLE(std::string(StatusColor(WatchStatus::kDropped)) == output::kRed, "true");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "StatusMark examples") {
	using namespace catalist;
	EXAMPLE(StatusMark(WatchStatus::kOnHold), "\"[H]\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "UnitName examples") {
	using namespace catalist;
	EXAMPLE(UnitName(MediaType::kManga), "\"chapters\"");
	EXAMPLE(UnitName(MediaType::kAnime, 1), "\"episode\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "OutOf examples") {
	using namespace catalist;
	EXAMPLE(OutOf(5, 13), "\"5/13\"");
	EXAMPLE(OutOf(5, 0), "\"5/?\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "AskStatus examples") {
	using namespace catalist;
	catalist::test::Terminal t("2\n0\n");
	EXAMPLE(AskStatus(t.app, "Catalist / Anime / Add", 5, MediaType::kAnime), "WatchStatus::kWatching");
	EXAMPLE(AskStatus(t.app, "Catalist / Anime / Add", 5, MediaType::kAnime), "std::nullopt");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "ChangeTitle examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	Entry taxi{.title = "Odd Taxi", .total_units = 13};
	taxi.id = t.db.AddEntry(taxi);
	ChangeTitle(t.app, taxi, SetScore(taxi, 8, t.app.Today()));
	EXAMPLE(t.Printed(), "\"OK Odd Taxi  score 0 -> 8\\n\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "TitleScreen examples") {
	using namespace catalist;
	catalist::test::Terminal t("1\n\n0\n");
	int id = t.db.AddEntry({.title = "Odd Taxi", .progress = 12, .total_units = 13});
	TitleScreen(t.app, *t.db.GetById(MediaType::kAnime, id));
	EXAMPLE(t.db.GetById(MediaType::kAnime, id), "{\"Odd Taxi\" completed 13/13, id 1, started 2026-10-20, finished 2026-10-20, updated 2026-10-20, changed 2026-10-20 21:30:00}");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "AddScreen examples") {
	using namespace catalist;
	catalist::test::Terminal t("Dandadan\n12\n2\n3\n\n");
	AddScreen(t.app, MediaType::kAnime);
	EXAMPLE(t.db.GetEntries(MediaType::kAnime), "{{\"Dandadan\" watching 3/12, id 1, started 2026-10-20, updated 2026-10-20, changed 2026-10-20 21:30:00}}");
}
