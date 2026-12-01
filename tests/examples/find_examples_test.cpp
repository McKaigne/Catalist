#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "menu/find.hpp"
#include "support/show.hpp"

// Every >>> example in src/menu/find.hpp, run.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "TitleHolds examples") {
	using namespace catalist;
	Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End"};
	EXAMPLE(TitleHolds(frieren, "beyond frieren"), "true");
	EXAMPLE(TitleHolds(frieren, "SOUSOU"), "true");
	EXAMPLE(TitleHolds(frieren, "frieren 2"), "false");
}
