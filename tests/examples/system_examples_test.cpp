#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "system.hpp"
#include "support/everything.hpp"
#include "support/show.hpp"

// Examples of the functions in src/system.hpp.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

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
