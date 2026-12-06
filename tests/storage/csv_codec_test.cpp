#include "storage/csv_codec.hpp"

#include <doctest/doctest.h>

#include <string>
#include <vector>

#include "support/test_support.hpp"

using catalist::MediaType;
using catalist::WatchStatus;
using catalist::test::MakeEntry;
namespace csv_codec = catalist::csv_codec;

TEST_CASE("csvCodec writes a row and reads it back") {
	catalist::Entry original = MakeEntry()
	                               .Id(5)
	                               .MalId(6)
	                               .Title("R, \"t\"")
	                               .EnglishTitle("English")
	                               .Type(MediaType::kManga)
	                               .Status(WatchStatus::kOnHold)
	                               .Score(4)
	                               .Progress(3)
	                               .TotalUnits(9)
	                               .Volumes(1)
	                               .TotalVolumes(2)
	                               .Rewatched(1)
	                               .StartDate("2024-01-02")
	                               .UpdatedAt("2024-02-03");
	original.changed_at = "2024-02-03 10:00:00";
	original.format = catalist::MediaFormat::kTvShort;
	auto row = csv_codec::EncodeEntry(original);
	CHECK(row ==
	      "5,manga,\"R, \"\"t\"\"\",English,on-hold,4,3,9,1,2,1,2024-01-02,,2024-02-03,"
	      "2024-02-03 10:00:00,6,tv-short");
	auto copy = csv_codec::DecodeEntry(csv_codec::SplitFields(row));
	REQUIRE(copy.has_value());
	CHECK(*copy == original);
}

TEST_CASE("csvCodec refuses a damaged row instead of guessing") {
	const std::string good = "1,anime,T,,planned,0,0,0,0,0,0,,,,,0,";
	CHECK(csv_codec::DecodeEntry(csv_codec::SplitFields(good)).has_value());
	for (const char* bad :
	     {"1,2,3", "x,anime,T,,planned,0,0,0,0,0,0,,,,,0,", "1,book,T,,planned,0,0,0,0,0,0,,,,,0,",
	      "1,anime,,,planned,0,0,0,0,0,0,,,,,0,", "1,anime,T,,someday,0,0,0,0,0,0,,,,,0,",
	      "1,anime,T,,planned,11,0,0,0,0,0,,,,,0,", "1,anime,T,,planned,0,-1,0,0,0,0,,,,,0,",
	      "1,anime,T,,planned,0,0,0,0,0,0,2026-13-40,,,,0,"})
		CHECK_FALSE(csv_codec::DecodeEntry(csv_codec::SplitFields(bad)).has_value());
}
