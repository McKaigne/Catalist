#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "menu/output.hpp"
#include "system.hpp"
#include "menu/common.hpp"
#include "support/show.hpp"

// Every >>> example in src/menu/common.hpp, run.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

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

TEST_CASE_FIXTURE(catalist::test::InTempDir, "DrawLogo examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	t.app.columns = 80;
	DrawLogo(t.app);
	EXAMPLE(t.Printed().contains("/::\\:\\__\\"), "true");
	t.app.columns = 79;
	DrawLogo(t.app);
	EXAMPLE(t.Printed(), "\"\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "DrawHeading examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	t.app.columns = 30;
	DrawHeading(t.app, "Catalist / Anime");
	EXAMPLE_PRINTS(t.Printed(), R"ex(Catalist / Anime
------------------------------

)ex");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "DrawOption examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	DrawOption(t.app, 3, 2, "Sort");
	EXAMPLE(t.Printed(), "\"   3  Sort\\n\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "DrawOptions examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	DrawOptions(t.app, {"Anime", "Manga"}, "Exit");
	EXAMPLE_PRINTS(t.Printed(), R"ex(  1  Anime
  2  Manga
  0  Exit

)ex");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "DrawMenu examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	t.app.columns = 30;
	DrawMenu(t.app, "Catalist / Import & Export", {"Import Anime XML", "Export Anime XML"});
	EXAMPLE_PRINTS(t.Printed(), R"ex(Catalist / Import & Export
------------------------------

  1  Import Anime XML
  2  Export Anime XML
  0  Back

)ex");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "CardRow examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	CardRow(t.app, "Status", "[W] Watching");
	EXAMPLE(t.Printed(), "\"  Status        [W] Watching\\n\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "StatusColor examples") {
	using namespace catalist;
	EXAMPLE(StatusColor(WatchStatus::kDropped) == output::kRed, "true");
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
	catalist::test::Terminal t("2\n");
	t.app.columns = 30;
	EXAMPLE(AskStatus(t.app, "Catalist / Anime / Add", 5, MediaType::kAnime), "WatchStatus::kWatching");
	EXAMPLE_PRINTS(t.Printed(), R"ex(Catalist / Anime / Add
------------------------------

  1  [P] Plan to Watch
  2  [W] Watching
  3  [C] Completed
  4  [H] On Hold
  5  [D] Dropped
  0  Back

> Enter choice [0-5]: )ex");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "ChangeTitle examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	Entry taxi{.title = "Odd Taxi", .progress = 12, .total_units = 13};
	taxi.id = t.db.AddEntry(taxi);
	ChangeTitle(t.app, taxi, StepProgress(taxi, 1, t.app.Today()));
	EXAMPLE_PRINTS(t.Printed(), R"ex(OK Odd Taxi  progress 12 -> 13/13
OK Odd Taxi  status watching -> completed
OK Odd Taxi  started - -> 2026-10-20
OK Odd Taxi  finished - -> 2026-10-20
)ex");
	ChangeTitle(t.app, taxi, taxi);
	EXAMPLE(t.Printed(), "\"- Nothing changed.\\n\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "ListScreen examples") {
	using namespace catalist;
	catalist::test::Terminal t("0\n");
	t.app.columns = 40;
	t.db.AddEntry({.title = "Odd Taxi", .score = 8, .progress = 5, .total_units = 13});
	ListScreen(t.app, MediaType::kAnime);
	EXAMPLE_PRINTS(t.Printed(), R"ex(Catalist / Anime
----------------------------------------

  1 of 1 titles   Sorted by Last Updated

  1  [W]  Odd Taxi  -  ****-  5/13

  1  Open a Title         6  Add
  2  Search               7  Stats
  3  Filter               8  Next Page
  4  Sort                 9  Previous Page
  5  Clear Search/Filter  0  Back

> Enter choice [0-9]: )ex");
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

TEST_CASE_FIXTURE(catalist::test::InTempDir, "TransferScreen examples") {
	using namespace catalist;
	catalist::test::Terminal t("3\nanimelist.xml\n\n0\n");
	t.db.AddEntry({.mal_id = 46102, .title = "Odd Taxi"});
	TransferScreen(t.app);
	EXAMPLE(ReadFile("animelist.xml")->contains("<series_title><![CDATA[Odd Taxi]]></series_title>"), "true");
}
