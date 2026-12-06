#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "menu/input.hpp"
#include "support/everything.hpp"
#include "support/show.hpp"

// Examples of the functions in src/menu/input.hpp.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "ReadLine examples") {
	using namespace catalist;
	catalist::test::Terminal t("  Odd Taxi  \n");
	EXAMPLE(ReadLine(t.app, "Title: "), "\"Odd Taxi\"");
	EXAMPLE(ReadLine(t.app, "Title: "), "std::nullopt");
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
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "ReadChoice examples") {
	using namespace catalist;
	catalist::test::Terminal t("9\nabc\n2\n");
	EXAMPLE(ReadChoice(t.app, 3), "2");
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
