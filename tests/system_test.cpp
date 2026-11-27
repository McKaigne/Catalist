#include "system.hpp"

#include <doctest/doctest.h>

#include <filesystem>
#include <string>

#include "support/test_support.hpp"

using catalist::test::TempDirFixture;

TEST_CASE_FIXTURE(TempDirFixture, "readFile reads a file, and reports one that is missing") {
	catalist::test::WriteText(TempDir() / "file.txt", "content");
	CHECK(catalist::ReadFile(TempDir() / "file.txt") == "content");
	CHECK_FALSE(catalist::ReadFile(TempDir() / "missing.txt").has_value());
	std::filesystem::create_directories(TempDir() / "taken");
	CHECK_FALSE(catalist::ReadFile(TempDir() / "taken").has_value());
}

TEST_CASE("localTime follows the computer's calendar and clock") {
	auto date = catalist::IsoDate::FromLocalTm(catalist::LocalTime());
	CHECK(catalist::IsoDate::Parse(date.ToString()) == date);
	auto stamp = catalist::StampOf(catalist::LocalTime());
	REQUIRE(stamp.size() == 19);
	CHECK(catalist::IsoDate::Parse(stamp).has_value());
}

TEST_CASE("expandHome replaces only a leading ~ path") {
	std::string home = std::getenv("HOME");
	CHECK(home.find("catalist-tests-home-") != std::string::npos);
	CHECK(catalist::ExpandHome("~/list.xml") == home + "/list.xml");
	CHECK(catalist::ExpandHome("~") == home);
	CHECK(catalist::ExpandHome("~other/list.xml") == "~other/list.xml");
	CHECK(catalist::ExpandHome("list.xml") == "list.xml");
}
