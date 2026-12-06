#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "storage/catalogue.hpp"
#include "support/everything.hpp"
#include "support/show.hpp"

// Examples of the functions in src/storage/catalogue.hpp.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Catalogue::AddEntry examples") {
	using namespace catalist;
	Catalogue db("catalist.csv");
	db.AddEntry({.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kWatching});
	db.AddEntry({.title = "Dandadan", .status = WatchStatus::kPlanToWatch});
	EXAMPLE(db.AddEntry({.title = "Kaiju No. 8"}), "3");
	EXAMPLE(db.AddEntry({.title = "Berserk", .type = MediaType::kManga}), "1");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Catalogue::ImportEntry examples") {
	using namespace catalist;
	Catalogue db("catalist.csv");
	db.AddEntry({.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kWatching});
	db.AddEntry({.title = "Dandadan", .status = WatchStatus::kPlanToWatch});
	EXAMPLE(db.ImportEntry({.mal_id = 46102, .title = "Odd Taxi", .total_units = 13}), "1");
	EXAMPLE(db.GetById(MediaType::kAnime, 1), "{\"Odd Taxi\" watching 0/13, id 1, mal 46102}");
	EXAMPLE(db.ImportEntry({.mal_id = 52991, .title = "Sousou no Frieren"}), "3");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Catalogue::FindImported examples") {
	using namespace catalist;
	Catalogue db("catalist.csv");
	db.AddEntry({.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kWatching});
	db.AddEntry({.title = "Dandadan", .status = WatchStatus::kPlanToWatch});
	EXAMPLE(db.FindImported({.mal_id = 46102, .title = "Odd Taxi (TV)"}), "{\"Odd Taxi\" watching 0/?, id 1, mal 46102}");
	EXAMPLE(db.FindImported({.mal_id = 57334, .title = "DANDADAN"}), "{\"Dandadan\" planned 0/?, id 2}");
	EXAMPLE(db.FindImported({.mal_id = 1, .title = "Cowboy Bebop"}), "std::nullopt");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Catalogue::GetEntries examples") {
	using namespace catalist;
	Catalogue db("catalist.csv");
	db.AddEntry({.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kWatching});
	db.AddEntry({.title = "Dandadan", .status = WatchStatus::kPlanToWatch});
	EXAMPLE(db.GetEntries(MediaType::kAnime), "{{\"Odd Taxi\" watching 0/?, id 1, mal 46102}, {\"Dandadan\" planned 0/?, id 2}}");
	EXAMPLE(db.GetEntries(MediaType::kManga), "{}");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Catalogue::GetById examples") {
	using namespace catalist;
	Catalogue db("catalist.csv");
	db.AddEntry({.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kWatching});
	db.AddEntry({.title = "Dandadan", .status = WatchStatus::kPlanToWatch});
	EXAMPLE(db.GetById(MediaType::kAnime, 2), "{\"Dandadan\" planned 0/?, id 2}");
	EXAMPLE(db.GetById(MediaType::kAnime, 9), "std::nullopt");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Catalogue::FindByMalId examples") {
	using namespace catalist;
	Catalogue db("catalist.csv");
	db.AddEntry({.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kWatching});
	db.AddEntry({.title = "Dandadan", .status = WatchStatus::kPlanToWatch});
	EXAMPLE(db.FindByMalId(MediaType::kAnime, 46102), "{\"Odd Taxi\" watching 0/?, id 1, mal 46102}");
	EXAMPLE(db.FindByMalId(MediaType::kAnime, 0), "std::nullopt");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Catalogue::FindByName examples") {
	using namespace catalist;
	Catalogue db("catalist.csv");
	db.AddEntry({.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kWatching});
	db.AddEntry({.title = "Dandadan", .status = WatchStatus::kPlanToWatch});
	EXAMPLE(db.FindByName(MediaType::kAnime, "odd-taxi"), "{\"Odd Taxi\" watching 0/?, id 1, mal 46102}");
	EXAMPLE(db.FindByName(MediaType::kManga, "Odd Taxi"), "std::nullopt");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Catalogue::UpdateEntry examples") {
	using namespace catalist;
	Catalogue db("catalist.csv");
	db.AddEntry({.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kWatching});
	db.AddEntry({.title = "Dandadan", .status = WatchStatus::kPlanToWatch});
	Entry taxi = *db.GetById(MediaType::kAnime, 1);
	taxi.score = 9;
	EXAMPLE(db.UpdateEntry(taxi), "true");
	EXAMPLE(db.GetById(MediaType::kAnime, 1), "{\"Odd Taxi\" watching 0/?, id 1, mal 46102, score 9}");
	EXAMPLE(db.UpdateEntry({.id = 9, .title = "Gone"}), "false");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Catalogue::RemoveEntry examples") {
	using namespace catalist;
	Catalogue db("catalist.csv");
	db.AddEntry({.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kWatching});
	db.AddEntry({.title = "Dandadan", .status = WatchStatus::kPlanToWatch});
	EXAMPLE(db.RemoveEntry(MediaType::kAnime, 1), "true");
	EXAMPLE(db.RemoveEntry(MediaType::kAnime, 1), "false");
	EXAMPLE(db.GetEntries(MediaType::kAnime), "{{\"Dandadan\" planned 0/?, id 2}}");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Catalogue::Load examples") {
	using namespace catalist;
	Catalogue db("catalist.csv");
	db.AddEntry({.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kWatching});
	db.AddEntry({.title = "Dandadan", .status = WatchStatus::kPlanToWatch});
	std::string error;
	EXAMPLE(db.Load(error), "true");
	EXAMPLE(db.GetEntries(MediaType::kAnime), "{}");
	(void)WriteFile("catalist.csv", std::string(csv_codec::kHeader) + "\n1,anime,Odd Taxi\n");
	EXAMPLE(db.Load(error), "false");
	EXAMPLE(error, "\"catalist.csv: row 1 is damaged; fix it or restore the file\"");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "Catalogue::Save examples") {
	using namespace catalist;
	Catalogue db("catalist.csv");
	db.AddEntry({.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kWatching});
	db.AddEntry({.title = "Dandadan", .status = WatchStatus::kPlanToWatch});
	EXAMPLE(db.Save("2026-10-20 21:30:00"), "true");
	std::string error;
	EXAMPLE(db.Load(error), "true");
	EXAMPLE(db.GetById(MediaType::kAnime, 2), "{\"Dandadan\" planned 0/?, id 2, changed 2026-10-20 21:30:00}");
}
