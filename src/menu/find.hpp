#ifndef CATALIST_MENU_FIND_HPP_
#define CATALIST_MENU_FIND_HPP_

#include <string>

#include "core/entry.hpp"

namespace catalist {

// Whether the title or the English title holds every word of text, in any
// order, ignoring case and punctuation.
//
//	>>> Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End"};
//	>>> TitleHolds(frieren, "beyond frieren")
//	true
//	>>> TitleHolds(frieren, "SOUSOU")
//	true
//	>>> TitleHolds(frieren, "frieren 2")
//	false
[[nodiscard]] bool TitleHolds(const Entry& shown, const std::string& text);

}  // namespace catalist

#endif  // CATALIST_MENU_FIND_HPP_
