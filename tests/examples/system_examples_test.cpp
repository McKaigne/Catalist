#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "system.hpp"
#include "support/show.hpp"

// Every >>> example in src/system.hpp, run.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "ReadFile examples") {
	using namespace catalist;
	(void)WriteFile("notes.txt", "Odd Taxi\n");
	EXAMPLE(ReadFile("notes.txt"), "\"Odd Taxi\\n\"");
	EXAMPLE(ReadFile("missing.txt"), "std::nullopt");
	EXAMPLE(ReadFile("."), "std::nullopt");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "WriteFile examples") {
	using namespace catalist;
	EXAMPLE(WriteFile("notes.txt", "Odd Taxi\n"), "true");
	EXAMPLE(WriteFile("no/such/folder/notes.txt", ""), "false");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "ExpandHome examples") {
	using namespace catalist;
	EXAMPLE(ExpandHome("~/Downloads") == std::getenv("HOME") + std::string("/Downloads"), "true");
	EXAMPLE(ExpandHome("animelist.xml"), "\"animelist.xml\"");
	EXAMPLE(ExpandHome("~ana/list.xml"), "\"~ana/list.xml\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "LocalTime examples") {
	using namespace catalist;
	EXAMPLE(LocalTime().tm_year + 1900 >= 2026, "true");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "IsInteractive examples") {
	using namespace catalist;
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "TerminalColumns examples") {
	using namespace catalist;
}
