// What the screens share: messages (Fail, Done, Warn, Note), headings,
// numbered menus, card rows and status marks, and the entry point of each
// screen. Used by the screens: add, list, menu, title and transfer.cpp.

#ifndef CATALIST_MENU_COMMON_HPP_
#define CATALIST_MENU_COMMON_HPP_

#include <optional>
#include <string>
#include <vector>

#include "core/entry.hpp"
#include "menu/app.hpp"

namespace catalist {

inline constexpr size_t kPageSize = 20;
inline constexpr int kStatusCount = 6;
inline constexpr int kStatusesForNewTitle = 5;

// Says what went wrong.
void Fail(App& app, const std::string& message);

// Says what was done.
void Done(App& app, const std::string& message);

// Says an answer was not one the prompt takes.
void Warn(App& app, const std::string& message);

// Says something worth knowing that is neither done nor wrong.
void Note(App& app, const std::string& message);

// Clears the terminal, when the App clears screens.
void ClearScreen(App& app);

// The big logo when the terminal is at least 106 columns wide, the small one
// from 80, or none.
void DrawLogo(App& app);

// A screen's breadcrumbs, joined by " / ", the last in bold, over a rule
// as wide as the terminal or the small logo, whichever is less.
void DrawHeading(App& app, const std::string& heading);

// A menu line, its number right-aligned in `digits` columns.
void DrawOption(App& app, int number, int digits, const std::string& label);

// Menu lines numbered from 1, then 0 for `leave`.
void DrawOptions(App& app, const std::vector<std::string>& items,
                 const std::string& leave = "Back");

// A heading, then its options and 0 Back.
void DrawMenu(App& app, const std::string& heading, const std::vector<std::string>& items);

// A label in a dim column `width` wide, then the value.
void CardRow(App& app, const std::string& label, const std::string& value, int width = 14);

// The color a status is painted.
[[nodiscard]] const char* StatusColor(WatchStatus status);

// [W] Watching, [C] Completed, [H] On Hold, [D] Dropped, [P] Planned and
// [R] Rewatching.
[[nodiscard]] std::string StatusMark(WatchStatus status);

// What progress counts in: episodes or chapters, one or more.
[[nodiscard]] std::string UnitName(MediaType type, int count = 2);

// done/total, with ? for no total.
[[nodiscard]] std::string OutOf(int done, int total);

// Asks for one of the first `count` statuses, numbered from 1 in the order
// Plan to Watch, Watching, Completed, On Hold, Dropped, Rewatching. Nothing
// when the user goes back.
[[nodiscard]] std::optional<WatchStatus> AskStatus(App& app, const std::string& heading, int count,
                                                   MediaType type);

// Saves the changed title and prints what changed.
void ChangeTitle(App& app, const Entry& before, const Entry& after);

// A list a page at a time, with its menu: open, search, filter, sort, add,
// stats, and the pages. 0 goes back.
void ListScreen(App& app, MediaType type);

// One title's card and what can be done to it, until the user goes back or
// removes it. Each change is saved as it is made.
void TitleScreen(App& app, const Entry& title);

// Asks for a new title's name, total, status and progress, then adds and
// saves it. A name already on the list is not added again.
void AddScreen(App& app, MediaType type);

// Imports a MyAnimeList XML file into a list, or exports a list as one.
void TransferScreen(App& app);

}  // namespace catalist

#endif  // CATALIST_MENU_COMMON_HPP_
