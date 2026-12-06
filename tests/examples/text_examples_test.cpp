#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "core/text.hpp"
#include "support/everything.hpp"
#include "support/show.hpp"

// Examples of the functions in src/core/text.hpp.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "utf8::SplitGlyphs examples") {
	using namespace catalist;
	using namespace catalist::utf8;
	EXAMPLE(SplitGlyphs("Mob"), "{\"M\", \"o\", \"b\"}");
	EXAMPLE(SplitGlyphs("進撃"), "{\"進\", \"撃\"}");
	EXAMPLE(SplitGlyphs(""), "{}");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "utf8::Width examples") {
	using namespace catalist;
	using namespace catalist::utf8;
	EXAMPLE(Width("Frieren"), "7");
	EXAMPLE(Width("進撃の巨人"), "10");
	EXAMPLE(Width("Pokémon"), "7");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "utf8::Fit examples") {
	using namespace catalist;
	using namespace catalist::utf8;
	EXAMPLE(Fit("Odd Taxi", 10), "\"Odd Taxi  \"");
	EXAMPLE(Fit("Sousou no Frieren", 10), "\"Sousou ...\"");
	EXAMPLE(Fit("進撃の巨人", 8), "\"進撃... \"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "utf8::Lowercase examples") {
	using namespace catalist;
	using namespace catalist::utf8;
	EXAMPLE(Lowercase("HUNTER x HUNTER"), "\"hunter x hunter\"");
	EXAMPLE(Lowercase("ÉCOLE"), "\"École\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "utf8::Folded examples") {
	using namespace catalist;
	using namespace catalist::utf8;
	EXAMPLE(Folded("Frieren: Beyond Journey's End"), "\"frieren beyond journeys end\"");
	EXAMPLE(Folded("HUNTER×HUNTER"), "\"hunter x hunter\"");
	EXAMPLE(Folded("  Re:Zero  "), "\"re zero\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "utf8::Words examples") {
	using namespace catalist;
	using namespace catalist::utf8;
	EXAMPLE(Words("Re:Zero - Starting Life"), "{\"re\", \"zero\", \"starting\", \"life\"}");
	EXAMPLE(Words(" -- "), "{}");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "ParseNumber examples") {
	using namespace catalist;
	EXAMPLE(ParseNumber("28"), "28");
	EXAMPLE(ParseNumber("007"), "7");
	EXAMPLE(ParseNumber("-1"), "std::nullopt");
	EXAMPLE(ParseNumber(" 5"), "std::nullopt");
	EXAMPLE(ParseNumber(""), "std::nullopt");
	EXAMPLE(ParseNumber("1234567", 6), "std::nullopt");
}
