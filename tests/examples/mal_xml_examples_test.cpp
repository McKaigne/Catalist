#include <doctest/doctest.h>

#include <cstdlib>
#include <iostream>

#include "storage/mal_xml.hpp"
#include "support/everything.hpp"
#include "support/show.hpp"

// Examples of the functions in src/storage/mal_xml.hpp.
// The examples set only the fields they need.
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

TEST_CASE_FIXTURE(catalist::test::InTempDir, "mal_xml::Parse examples") {
	using namespace catalist;
	using namespace catalist::mal_xml;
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

TEST_CASE_FIXTURE(catalist::test::InTempDir, "mal_xml::Write examples") {
	using namespace catalist;
	using namespace catalist::mal_xml;
	auto out = mal_xml::Write({{.mal_id = 46102, .title = "Odd Taxi"}, {.title = "My Own Show"}},
                          MediaType::kAnime);
	EXAMPLE(out.skipped, "1");
	EXAMPLE(mal_xml::Parse(out.xml), "{{\"Odd Taxi\" watching 0/?, mal 46102}}");
}
