#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "menu/app.hpp"
#include "support/everything.hpp"
#include "support/show.hpp"

// Examples of the functions in src/menu/app.hpp.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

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
