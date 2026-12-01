#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "menu/output.hpp"
#include "support/show.hpp"

// Every >>> example in src/menu/output.hpp, run.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "DateText examples") {
	using namespace catalist;
	using namespace catalist::output;
	EXAMPLE(DateText(IsoDate::Parse("2026-10-20")), "\"2026-10-20\"");
	EXAMPLE(DateText(std::nullopt), "\"-\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Stars examples") {
	using namespace catalist;
	using namespace catalist::output;
	EXAMPLE(Stars(7), "\"***+-\"");
	EXAMPLE(Stars(10), "\"*****\"");
	EXAMPLE(Stars(8.6), "\"****+\"");
	EXAMPLE(Stars(0), "\"-\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Paint examples") {
	using namespace catalist;
	using namespace catalist::output;
	EXAMPLE(Paint("OK", kGreen, true), "\"\\x1b[38;2;97;255;202mOK\\x1b[0m\"");
	EXAMPLE(Paint("OK", kGreen, false), "\"OK\"");
	EXAMPLE(Paint("OK", nullptr, true), "\"OK\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Bar examples") {
	using namespace catalist;
	using namespace catalist::output;
	EXAMPLE(Bar(5, 13, 10, false), "\"[####------]\"");
	EXAMPLE(Bar(13, 13, 10, false), "\"[##########]\"");
	EXAMPLE(Bar(5, 0, 10, false), "\"\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Rule examples") {
	using namespace catalist;
	using namespace catalist::output;
	EXAMPLE(Rule(8, false), "\"--------\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "TableColumn examples") {
	using namespace catalist;
	using namespace catalist::output;
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Styled examples") {
	using namespace catalist;
	using namespace catalist::output;
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Rows examples") {
	using namespace catalist;
	using namespace catalist::output;
	std::vector<TableColumn> columns = {{}, {.flexible = true}, {.align_right = true}};
	std::vector<std::vector<Styled>> rows = {{{"[W]"}, {"Odd Taxi"}, {"5/13"}},
	                                             {{"[C]"}, {"Sousou no Frieren"}, {"28/28"}}};
	EXAMPLE_PRINTS(Rows(columns, rows, 80, false), R"ex([W]  Odd Taxi            5/13
[C]  Sousou no Frieren  28/28
)ex");
	EXAMPLE_PRINTS(Rows(columns, rows, 24, false), R"ex([W]  Odd Taxi       5/13
[C]  Sousou no...  28/28
)ex");
}
