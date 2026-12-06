#include "core/text.hpp"

#include <doctest/doctest.h>

#include <string>

namespace utf8 = catalist::utf8;

TEST_CASE("utf8 folded ignores case and punctuation") {
	CHECK(utf8::Folded("Frieren: Beyond Journey's End") == "frieren beyond journeys end");
	CHECK(utf8::Folded("  Re:ZERO -Starting Life-  ") == "re zero starting life");
	CHECK(utf8::Folded("Journey\u2019s \u2014 End") == "journeys end");
	CHECK(utf8::Folded("HUNTER×HUNTER") == "hunter x hunter");
	CHECK(utf8::Folded("葬送のフリーレン") == "葬送のフリーレン");
	CHECK(utf8::Folded("!?-").empty());
	CHECK(utf8::Words("Odd, Taxi") == std::vector<std::string>{"odd", "taxi"});
	CHECK(utf8::Words("--").empty());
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
