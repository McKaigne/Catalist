#include "core/text.hpp"

#include <doctest/doctest.h>

#include <string>

using catalist::Folded;
using catalist::Words;

TEST_CASE("utf8 folded ignores case and punctuation") {
	CHECK(Folded("Frieren: Beyond Journey's End") == "frieren beyond journeys end");
	CHECK(Folded("  Re:ZERO -Starting Life-  ") == "re zero starting life");
	CHECK(Folded("Journey\u2019s \u2014 End") == "journeys end");
	CHECK(Folded("HUNTER×HUNTER") == "hunter x hunter");
	CHECK(Folded("葬送のフリーレン") == "葬送のフリーレン");
	CHECK(Folded("!?-").empty());
	CHECK(Words("Odd, Taxi") == std::vector<std::string>{"odd", "taxi"});
	CHECK(Words("--").empty());
}

TEST_CASE("parse number takes only digits, up to a limit") {
	CHECK(catalist::ParseNumber("0") == 0);
	CHECK(catalist::ParseNumber("123456789") == 123456789);
	CHECK_FALSE(catalist::ParseNumber("1234567890"));
	CHECK_FALSE(catalist::ParseNumber("1234567", 6));
	CHECK_FALSE(catalist::ParseNumber(""));
	CHECK_FALSE(catalist::ParseNumber("-1"));
	CHECK_FALSE(catalist::ParseNumber(" 1"));
}
