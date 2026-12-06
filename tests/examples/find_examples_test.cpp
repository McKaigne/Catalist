#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "menu/find.hpp"
#include "support/everything.hpp"
#include "support/show.hpp"

// Examples of the functions in src/menu/find.hpp.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "TitleHolds examples") {
	using namespace catalist;
	Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End"};
	EXAMPLE(TitleHolds(frieren, "beyond frieren"), "true");
	EXAMPLE(TitleHolds(frieren, "SOUSOU"), "true");
	EXAMPLE(TitleHolds(frieren, "frieren 2"), "false");
}
