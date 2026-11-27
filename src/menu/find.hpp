#ifndef CATALIST_MENU_FIND_HPP_
#define CATALIST_MENU_FIND_HPP_

#include <string>

#include "core/entry.hpp"

namespace catalist {

[[nodiscard]] bool TitleHolds(const Entry& shown, const std::string& text);

}  // namespace catalist

#endif  // CATALIST_MENU_FIND_HPP_
