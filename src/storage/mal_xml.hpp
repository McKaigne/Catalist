#ifndef CATALIST_STORAGE_MAL_XML_HPP_
#define CATALIST_STORAGE_MAL_XML_HPP_

#include <cstddef>
#include <string>
#include <vector>

#include "core/entry.hpp"

namespace catalist::mal_xml {

// The titles in a MyAnimeList export, anime and manga. A block with no
// title is skipped; counts stop at six digits.
//
//	>>> std::string xml =
//	...     "<myanimelist><anime>"
//	...     "<series_animedb_id>46102</series_animedb_id>"
//	...     "<series_title><![CDATA[Odd Taxi]]></series_title>"
//	...     "<series_type>TV</series_type><series_episodes>13</series_episodes>"
//	...     "<my_watched_episodes>5</my_watched_episodes><my_score>8</my_score>"
//	...     "<my_status>Watching</my_status><my_start_date>0000-00-00</my_start_date>"
//	...     "</anime></myanimelist>";
//	>>> mal_xml::Parse(xml)
//	{{"Odd Taxi" watching 5/13, mal 46102, score 8, TV}}
//	>>> mal_xml::Parse("<myanimelist></myanimelist>")
//	{}
[[nodiscard]] std::vector<Entry> Parse(const std::string& xml);

// An export: the XML, and how many titles were left out.
struct Exported {
	std::string xml;
	size_t skipped = 0;
};

// The titles of one type as a MyAnimeList export, which AniList and
// MyAnimeList import. Titles with no MyAnimeList id are left out and
// counted, as MyAnimeList could not tell what they are.
//
//	>>> auto out = mal_xml::Write({{.mal_id = 46102, .title = "Odd Taxi", .score = 8,
//	...                              .progress = 5, .total_units = 13, .format = MediaFormat::kTv},
//	...                             {.title = "My Own Show"}},
//	...                            MediaType::kAnime);
//	>>> out.skipped
//	1
//	>>> std::cout << out.xml;
//	<?xml version="1.0" encoding="UTF-8" ?>
//	<myanimelist>
//		<myinfo>
//			<user_export_type>1</user_export_type>
//		</myinfo>
//		<anime>
//			<series_animedb_id>46102</series_animedb_id>
//			<series_title><![CDATA[Odd Taxi]]></series_title>
//			<series_type>TV</series_type>
//			<series_episodes>13</series_episodes>
//			<my_watched_episodes>5</my_watched_episodes>
//			<my_times_watched>0</my_times_watched>
//			<my_rewatching>0</my_rewatching>
//			<my_score>8</my_score>
//			<my_status>Watching</my_status>
//			<update_on_import>1</update_on_import>
//		</anime>
//	</myanimelist>
[[nodiscard]] Exported Write(const std::vector<Entry>& entries, MediaType type);

}  // namespace catalist::mal_xml

#endif  // CATALIST_STORAGE_MAL_XML_HPP_
