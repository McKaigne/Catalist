#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "storage/mal_xml.hpp"
#include "support/show.hpp"

// Every >>> example in src/storage/mal_xml.hpp, run.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "mal_xml::Parse examples") {
	using namespace catalist;
	std::string xml =
	        "<myanimelist><anime>"
	        "<series_animedb_id>46102</series_animedb_id>"
	        "<series_title><![CDATA[Odd Taxi]]></series_title>"
	        "<series_type>TV</series_type><series_episodes>13</series_episodes>"
	        "<my_watched_episodes>5</my_watched_episodes><my_score>8</my_score>"
	        "<my_status>Watching</my_status><my_start_date>0000-00-00</my_start_date>"
	        "</anime></myanimelist>";
	EXAMPLE(mal_xml::Parse(xml), "{{\"Odd Taxi\" watching 5/13, mal 46102, score 8, TV}}");
	EXAMPLE(mal_xml::Parse("<myanimelist></myanimelist>"), "{}");
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "mal_xml::Exported examples") {
	using namespace catalist;
}

TEST_CASE_FIXTURE(catalist::test::InTempDir, "mal_xml::Write examples") {
	using namespace catalist;
	auto out = mal_xml::Write({{.mal_id = 46102, .title = "Odd Taxi", .score = 8,
	                                 .progress = 5, .total_units = 13, .format = MediaFormat::kTv},
	                                {.title = "My Own Show"}},
	                               MediaType::kAnime);
	EXAMPLE(out.skipped, "1");
	EXAMPLE_PRINTS(out.xml, R"ex(<?xml version="1.0" encoding="UTF-8" ?>
<myanimelist>
	<myinfo>
		<user_export_type>1</user_export_type>
	</myinfo>
	<anime>
		<series_animedb_id>46102</series_animedb_id>
		<series_title><![CDATA[Odd Taxi]]></series_title>
		<series_type>TV</series_type>
		<series_episodes>13</series_episodes>
		<my_watched_episodes>5</my_watched_episodes>
		<my_times_watched>0</my_times_watched>
		<my_rewatching>0</my_rewatching>
		<my_score>8</my_score>
		<my_status>Watching</my_status>
		<update_on_import>1</update_on_import>
	</anime>
</myanimelist>
)ex");
}
