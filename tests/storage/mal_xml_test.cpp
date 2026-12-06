#include "storage/mal_xml.hpp"

#include <doctest/doctest.h>

#include <format>

#include "support/test_support.hpp"

using catalist::MediaType;
using catalist::ParseMalXml;
using catalist::WatchStatus;
using catalist::WriteMalXml;

TEST_CASE("malXml reads an anime block the way MyAnimeList writes it") {
	auto titles = ParseMalXml(
	    "<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\n"
	    "<myanimelist>\n"
	    "  <myinfo><user_export_type>1</user_export_type></myinfo>\n"
	    "  <anime>\n"
	    "    <series_animedb_id>52991</series_animedb_id>\n"
	    "    <series_title><![CDATA[Sousou no Frieren]]></series_title>\n"
	    "    <series_type>TV</series_type>\n"
	    "    <series_episodes>28</series_episodes>\n"
	    "    <my_watched_episodes>27</my_watched_episodes>\n"
	    "    <my_start_date>2023-09-29</my_start_date>\n"
	    "    <my_finish_date>0000-00-00</my_finish_date>\n"
	    "    <my_score>10</my_score>\n"
	    "    <my_status>Watching</my_status>\n"
	    "    <my_comments><![CDATA[Not kept.]]></my_comments>\n"
	    "    <my_times_watched>2</my_times_watched>\n"
	    "  </anime>\n"
	    "</myanimelist>\n");

	REQUIRE(titles.size() == 1);
	const auto& frieren = titles[0];
	CHECK(frieren.type == MediaType::kAnime);
	CHECK(frieren.id == 0);
	CHECK(frieren.mal_id == 52991);
	CHECK(frieren.title == "Sousou no Frieren");
	CHECK(frieren.total_units == 28);
	CHECK(frieren.progress == 27);
	CHECK(frieren.rewatched == 2);
	CHECK(frieren.score == 10);
	CHECK(frieren.status == WatchStatus::kWatching);
	CHECK(catalist::FormatDate(frieren.start_date) == "2023-09-29");
	CHECK_FALSE(frieren.finish_date.has_value());
	CHECK(frieren.volumes == 0);
	CHECK(frieren.total_volumes == 0);
}

TEST_CASE("malXml reads back exactly what it wrote") {
	using catalist::test::MakeEntry;
	std::vector<catalist::Entry> entries = {
	    MakeEntry()
	        .MalId(1)
	        .Title("A <b> & ]]> \"title\"")
	        .TotalUnits(12)
	        .Progress(7)
	        .Rewatched(3)
	        .Score(8)
	        .Status(WatchStatus::kOnHold)
	        .StartDate("2020-01-02"),
	    MakeEntry().MalId(9).Title("Planned").Status(WatchStatus::kPlanToWatch),
	    MakeEntry().MalId(5).Title("Loved").Status(WatchStatus::kCompleted).Format(
	        catalist::MediaFormat::kTvSpecial),
	    MakeEntry().MalId(3).Title("Again").Progress(4).Status(WatchStatus::kRewatching),
	    MakeEntry()
	        .MalId(2)
	        .Title("Berserk")
	        .Type(MediaType::kManga)
	        .TotalUnits(380)
	        .Progress(364)
	        .TotalVolumes(41)
	        .Volumes(40)
	        .Rewatched(2)
	        .Score(10)
	        .Status(WatchStatus::kDropped),
	    MakeEntry()
	        .MalId(4)
	        .Type(MediaType::kManga)
	        .Title("Read again")
	        .Status(WatchStatus::kRewatching),
	};

	auto read_back = ParseMalXml(WriteMalXml(entries, MediaType::kAnime).xml +
	                             WriteMalXml(entries, MediaType::kManga).xml);
	REQUIRE(read_back.size() == entries.size());
	for (size_t i = 0; i < entries.size(); ++i) {
		CAPTURE(i);
		CHECK(read_back[i].type == entries[i].type);
		CHECK(read_back[i].mal_id == entries[i].mal_id);
		CHECK(read_back[i].title == entries[i].title);
		CHECK(read_back[i].status == entries[i].status);
		CHECK(read_back[i].score == entries[i].score);
		CHECK(read_back[i].progress == entries[i].progress);
		CHECK(read_back[i].total_units == entries[i].total_units);
		CHECK(read_back[i].volumes == entries[i].volumes);
		CHECK(read_back[i].total_volumes == entries[i].total_volumes);
		CHECK(read_back[i].rewatched == entries[i].rewatched);
		CHECK(read_back[i].format == entries[i].format);
		CHECK(read_back[i].start_date == entries[i].start_date);
		CHECK(read_back[i].finish_date == entries[i].finish_date);
	}
}
