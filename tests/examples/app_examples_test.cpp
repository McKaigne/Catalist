#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "menu/common.hpp"
#include "menu/app.hpp"
#include "support/show.hpp"

// Every >>> example in src/menu/app.hpp, run.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "App::Today examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	EXAMPLE(t.app.Today(), "2026-10-20");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "App::Stamp examples") {
	using namespace catalist;
	catalist::test::Terminal t;
	EXAMPLE(t.app.Stamp(), "\"2026-10-20 21:30:00\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "RunMenu examples") {
	using namespace catalist;
	catalist::test::Terminal t("0\n");
	t.app.columns = 60;
	EXAMPLE(RunMenu(t.app), "0");
	EXAMPLE_PRINTS(t.Printed(), R"ex(  0 anime    0 manga    0 in progress
------------------------------------------------------------

- Your lists are empty. Open Anime or Manga and choose 6 to add a title, or import a list.

  1  Anime
  2  Manga
  3  Import & Export
  0  Exit

> Enter choice [0-3]: Goodbye!
)ex");
}
