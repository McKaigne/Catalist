#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "support/show.hpp"
#include "menu/input.hpp"
#include "support/show.hpp"

// Every >>> example in src/menu/input.hpp, run.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "ReadLine examples") {
	using namespace catalist;
	catalist::test::Terminal t("  Odd Taxi  \n");
	EXAMPLE(ReadLine(t.app, "Title: "), "\"Odd Taxi\"");
	EXAMPLE(ReadLine(t.app, "Title: "), "std::nullopt");
	EXAMPLE(t.Printed(), "\"Title: Title: \\n\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "AskText examples") {
	using namespace catalist;
	catalist::test::Terminal t("\nDandadan\n");
	EXAMPLE(AskText(t.app, "Title: "), "std::nullopt");
	EXAMPLE(AskText(t.app, "Title: "), "\"Dandadan\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "AskYes examples") {
	using namespace catalist;
	catalist::test::Terminal t("Y\nnope\n");
	EXAMPLE(AskYes(t.app, "Remove Odd Taxi?"), "true");
	EXAMPLE(AskYes(t.app, "Remove Odd Taxi?"), "false");
	EXAMPLE(AskYes(t.app, "Remove Odd Taxi?"), "false");
	EXAMPLE(t.Printed(), "\"Remove Odd Taxi? (y/n): Remove Odd Taxi? (y/n): Remove Odd Taxi? (y/n): \\n\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "ReadChoice examples") {
	using namespace catalist;
	catalist::test::Terminal t("9\nabc\n2\n");
	EXAMPLE(ReadChoice(t.app, 3), "2");
	EXAMPLE_PRINTS(t.Printed(), R"ex(> Enter choice [0-3]: ! Enter a number from 0 to 3.
> Enter choice [0-3]: ! Enter a number from 0 to 3.
> Enter choice [0-3]: )ex");
	EXAMPLE(ReadChoice(t.app, 3), "0");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Pause examples") {
	using namespace catalist;
	catalist::test::Terminal t("\n");
	Pause(t.app);
	EXAMPLE(t.Printed(), "\"\\nPress Enter to continue...\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "ParseTyped examples") {
	using namespace catalist;
	EXAMPLE(ParseTyped("120"), "120");
	EXAMPLE(ParseTyped("1234567"), "std::nullopt");
	EXAMPLE(ParseTyped("12 "), "std::nullopt");
}
