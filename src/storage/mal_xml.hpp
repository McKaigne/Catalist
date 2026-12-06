// Reading and writing a MyAnimeList XML export, anime or manga. Used by
// menu/transfer.cpp.

#ifndef CATALIST_STORAGE_MAL_XML_HPP_
#define CATALIST_STORAGE_MAL_XML_HPP_

#include <cstddef>
#include <string>
#include <vector>

#include "core/entry.hpp"

namespace catalist::mal_xml {

// The titles in a MyAnimeList export, anime and manga. A block with no
// title is skipped; counts stop at six digits.
[[nodiscard]] std::vector<Entry> Parse(const std::string& xml);

// An export: the XML, and how many titles were left out.
struct Exported {
	std::string xml;
	size_t skipped = 0;
};

// The titles of one type as a MyAnimeList export, which AniList and
// MyAnimeList import. Titles with no MyAnimeList id are left out and
// counted, as MyAnimeList could not tell what they are.
[[nodiscard]] Exported Write(const std::vector<Entry>& entries, MediaType type);

}  // namespace catalist::mal_xml

#endif  // CATALIST_STORAGE_MAL_XML_HPP_
