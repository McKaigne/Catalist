#include "storage/catalogue.hpp"

#include <doctest/doctest.h>

#include <filesystem>

#include "storage/csv_codec.hpp"
#include "support/test_support.hpp"

using catalist::Catalogue;
using catalist::MediaType;
using catalist::WatchStatus;
using catalist::test::MakeEntry;
using catalist::test::ReadText;
using catalist::test::TempDirFixture;
using catalist::test::WriteText;

namespace {

const char* const kStamp = "2026-11-24 10:00:00";

bool Has(const std::string& text, const std::string& part) {
	return text.find(part) != std::string::npos;
}

}  // namespace

TEST_CASE_FIXTURE(TempDirFixture, "catalogue saves both lists to one csv and reads them back") {
	auto file = TempDir() / "catalist.csv";
	Catalogue db(file);
	std::string error;
	CHECK(db.Load(error));
	CHECK(db.GetEntries(MediaType::kAnime).empty());
	CHECK_FALSE(std::filesystem::exists(file));
	db.AddEntry(MakeEntry()
	                .MalId(7)
	                .Title("Kept, \"quoted\"")
	                .EnglishTitle("English")
	                .Status(WatchStatus::kCompleted)
	                .Score(6)
	                .Progress(3)
	                .TotalUnits(12)
	                .StartDate("2026-01-02")
	                .FinishDate("2026-02-03"));
	db.AddEntry(MakeEntry().Title("Paper").Type(MediaType::kManga).Volumes(3).TotalVolumes(9));
	REQUIRE(db.Save(kStamp));

	auto text = ReadText(file);
	CHECK(text.starts_with(std::string(catalist::csv_codec::kHeader) + "\n"));
	CHECK(Has(text, "1,anime,\"Kept, \"\"quoted\"\"\",English,completed,6,3,12,"));
	CHECK(Has(text, "1,manga,Paper,"));
	CHECK_FALSE(std::filesystem::exists(TempDir() / "catalist.csv.tmp"));

	Catalogue again(file);
	CHECK(again.Load(error));
	CHECK(again.GetEntries(MediaType::kAnime) == db.GetEntries(MediaType::kAnime));
	CHECK(again.GetEntries(MediaType::kManga) == db.GetEntries(MediaType::kManga));
	CHECK(again.GetById(MediaType::kAnime, 1)->changed_at == kStamp);
}

TEST_CASE_FIXTURE(TempDirFixture, "catalogue refuses a damaged file and leaves it alone") {
	auto file = TempDir() / "catalist.csv";
	for (const std::string& text :
	     {std::string("not a list\n"),
	      std::string(catalist::csv_codec::kHeader) + "\n1,anime,T,,planned\n",
	      std::string(catalist::csv_codec::kHeader) +
	          "\n1,anime,T,,planned,0,0,0,0,0,0,,,,,0,\n1,anime,U,,planned,0,0,0,0,0,0,,,,,0,\n"}) {
		WriteText(file, text);
		Catalogue db(file);
		std::string error;
		CHECK_FALSE(db.Load(error));
		CHECK_FALSE(error.empty());
		CHECK(ReadText(file) == text);
	}
}

TEST_CASE_FIXTURE(TempDirFixture, "catalogue loads the layouts older versions saved") {
	auto file = TempDir() / "catalist.csv";
	for (const std::string& text :
	     {std::string(catalist::csv_codec::kHeaderWithAnilist) +
	          "\n1,anime,Odd Taxi,,watching,8,3,13,0,0,0,,,,,46102,128547,tv\n",
	      std::string(catalist::csv_codec::kHeaderWithoutFormat) +
	          "\n1,anime,Odd Taxi,,watching,8,3,13,0,0,0,,,,,46102,128547\n"}) {
		WriteText(file, text);
		Catalogue db(file);
		std::string error;
		REQUIRE(db.Load(error));
		auto taxi = db.GetById(MediaType::kAnime, 1);
		REQUIRE(taxi);
		CHECK(taxi->title == "Odd Taxi");
		CHECK(taxi->mal_id == 46102);
		CHECK(taxi->progress == 3);

		db.AddEntry(MakeEntry().Title("Pluto"));
		REQUIRE(db.Save(kStamp));
		CHECK(ReadText(file).starts_with(std::string(catalist::csv_codec::kHeader) + "\n"));
	}
}

TEST_CASE_FIXTURE(TempDirFixture, "catalogue goes back to what the file holds when a save fails") {
	Catalogue db(TempDir() / "no-such-dir" / "catalist.csv");
	db.AddEntry(MakeEntry().Title("Nowhere to go"));
	CHECK_FALSE(db.Save(kStamp));
	CHECK(db.GetEntries(MediaType::kAnime).empty());
}

TEST_CASE_FIXTURE(TempDirFixture, "catalogue merges a title known by its MyAnimeList id") {
	Catalogue db(TempDir() / "catalist.csv");
	int id = db.AddEntry(MakeEntry().MalId(100).Title("Blank").Status(WatchStatus::kCompleted));
	CHECK(db.ImportEntry(MakeEntry().MalId(100).Title("Other").Score(7).FinishDate("2024-01-01")) ==
	      id);
	REQUIRE(db.GetEntries(MediaType::kAnime).size() == 1);
	auto merged = *db.GetById(MediaType::kAnime, id);
	CHECK(merged.title == "Blank");
	CHECK(merged.score == 7);
	CHECK(catalist::FormatDate(merged.finish_date) == "2024-01-01");
	CHECK(db.FindByMalId(MediaType::kAnime, 100).has_value());
	CHECK_FALSE(db.FindByMalId(MediaType::kManga, 100).has_value());
	CHECK_FALSE(db.FindByMalId(MediaType::kAnime, 0).has_value());
}

TEST_CASE_FIXTURE(TempDirFixture, "catalogue imports a title without ids once, by its name") {
	Catalogue db(TempDir() / "catalist.csv");
	db.ImportEntry(MakeEntry().Title("No Id"));
	db.ImportEntry(MakeEntry().Title("no id").Score(5));
	REQUIRE(db.GetEntries(MediaType::kAnime).size() == 1);
	CHECK(db.GetEntries(MediaType::kAnime)[0].score == 5);
}

TEST_CASE_FIXTURE(TempDirFixture, "catalogue gives a title added by hand the id an import brings") {
	Catalogue db(TempDir() / "catalist.csv");
	int id = db.AddEntry(MakeEntry().Title("Odd Taxi").Progress(2));
	CHECK(db.ImportEntry(MakeEntry().Title("ODD TAXI").MalId(44265).Score(8)) == id);
	REQUIRE(db.GetEntries(MediaType::kAnime).size() == 1);
	auto merged = *db.GetById(MediaType::kAnime, id);
	CHECK(merged.mal_id == 44265);
	CHECK(merged.score == 8);
	CHECK(db.ImportEntry(MakeEntry().Title("Odd Taxi").MalId(1)) != id);
}

TEST_CASE_FIXTURE(TempDirFixture, "catalogue finds a title by either name, ignoring case") {
	Catalogue db(TempDir() / "catalist.csv");
	db.AddEntry(
	    MakeEntry().Title("Sousou no Frieren").EnglishTitle("Frieren: Beyond Journey's End"));
	CHECK(db.FindByName(MediaType::kAnime, "sousou no frieren").has_value());
	CHECK(db.FindByName(MediaType::kAnime, "frieren beyond journeys end").has_value());
	CHECK_FALSE(db.FindByName(MediaType::kManga, "Sousou no Frieren").has_value());
	CHECK_FALSE(db.FindByName(MediaType::kAnime, "Frieren").has_value());
}

TEST_CASE_FIXTURE(TempDirFixture, "catalogue stamps only the titles a save changed") {
	Catalogue db(TempDir() / "catalist.csv");
	db.AddEntry(MakeEntry().Title("A"));
	db.AddEntry(MakeEntry().Title("B"));
	REQUIRE(db.Save("2026-11-24 10:00:00"));
	auto b = *db.GetById(MediaType::kAnime, 2);
	b.score = 9;
	db.UpdateEntry(b);
	REQUIRE(db.Save("2026-11-24 11:00:00"));
	CHECK(db.GetById(MediaType::kAnime, 1)->changed_at == "2026-11-24 10:00:00");
	CHECK(db.GetById(MediaType::kAnime, 2)->changed_at == "2026-11-24 11:00:00");
}
