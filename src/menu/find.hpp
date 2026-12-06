// TitleHolds, the search match: every typed word in the name, in any order.
// Used by menu/list.cpp.

#ifndef CATALIST_MENU_FIND_HPP_
#define CATALIST_MENU_FIND_HPP_

#include <string>

#include "core/entry.hpp"

namespace catalist {

// Whether the title or the English title holds every word of text, in any
// order, ignoring case and punctuation.
[[nodiscard]] bool TitleHolds(const Entry& shown, const std::string& text);

}  // namespace catalist

#endif  // CATALIST_MENU_FIND_HPP_
