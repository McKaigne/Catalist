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
//
//	>>> catalist::test::Terminal t;
//	>>> Fail(t.app, "could not save catalist.csv");
//	>>> t.Printed()
//	"Error: could not save catalist.csv\n"
void Fail(App& app, const std::string& message);

// Says what was done.
//
//	>>> catalist::test::Terminal t;
//	>>> Done(t.app, "Odd Taxi added as Watching.");
//	>>> t.Printed()
//	"OK Odd Taxi added as Watching.\n"
void Done(App& app, const std::string& message);

// Says an answer was not one the prompt takes.
//
//	>>> catalist::test::Terminal t;
//	>>> Warn(t.app, "Enter a whole number.");
//	>>> t.Printed()
//	"! Enter a whole number.\n"
void Warn(App& app, const std::string& message);

// Says something worth knowing that is neither done nor wrong.
//
//	>>> catalist::test::Terminal t;
//	>>> Note(t.app, "Nothing changed.");
//	>>> t.Printed()
//	"- Nothing changed.\n"
void Note(App& app, const std::string& message);

// Clears the terminal, when the App clears screens.
//
//	>>> catalist::test::Terminal t;
//	>>> ClearScreen(t.app);
//	>>> t.Printed()
//	""
//	>>> t.app.clear_screen = true;
//	>>> ClearScreen(t.app);
//	>>> t.Printed()
//	"\x1b[H\x1b[2J"
void ClearScreen(App& app);

// The big logo when the terminal is 106 columns wide, the small one from
// 80, or none.
//
//	>>> catalist::test::Terminal t;
//	>>> t.app.columns = 80;
//	>>> DrawLogo(t.app);
//	>>> t.Printed().contains("/::\\:\\__\\")
//	true
//	>>> t.app.columns = 79;
//	>>> DrawLogo(t.app);
//	>>> t.Printed()
//	""
void DrawLogo(App& app);

// A screen's breadcrumbs, joined by " / ", the last in bold, over a rule
// as wide as the terminal or the small logo, whichever is less.
//
//	>>> catalist::test::Terminal t;
//	>>> t.app.columns = 30;
//	>>> DrawHeading(t.app, "Catalist / Anime");
//	>>> std::cout << t.Printed();
//	Catalist / Anime
//	------------------------------
//
void DrawHeading(App& app, const std::string& heading);

// A menu line, its number right-aligned in `digits` columns.
//
//	>>> catalist::test::Terminal t;
//	>>> DrawOption(t.app, 3, 2, "Sort");
//	>>> t.Printed()
//	"   3  Sort\n"
void DrawOption(App& app, int number, int digits, const std::string& label);

// Menu lines numbered from 1, then 0 for `leave`.
//
//	>>> catalist::test::Terminal t;
//	>>> DrawOptions(t.app, {"Anime", "Manga"}, "Exit");
//	>>> std::cout << t.Printed();
//	  1  Anime
//	  2  Manga
//	  0  Exit
//
void DrawOptions(App& app, const std::vector<std::string>& items,
                 const std::string& leave = "Back");

// A heading, then its options and 0 Back.
//
//	>>> catalist::test::Terminal t;
//	>>> t.app.columns = 30;
//	>>> DrawMenu(t.app, "Catalist / Import & Export", {"Import Anime XML", "Export Anime XML"});
//	>>> std::cout << t.Printed();
//	Catalist / Import & Export
//	------------------------------
//
//	  1  Import Anime XML
//	  2  Export Anime XML
//	  0  Back
//
void DrawMenu(App& app, const std::string& heading, const std::vector<std::string>& items);

// A label in a dim column `width` wide, then the value.
//
//	>>> catalist::test::Terminal t;
//	>>> CardRow(t.app, "Status", "[W] Watching");
//	>>> t.Printed()
//	"  Status        [W] Watching\n"
void CardRow(App& app, const std::string& label, const std::string& value, int width = 14);

// The color a status is painted.
//
//	>>> StatusColor(WatchStatus::kDropped) == output::kRed
//	true
[[nodiscard]] const char* StatusColor(WatchStatus status);

// [W] Watching, [C] Completed, [H] On Hold, [D] Dropped, [P] Planned and
// [R] Rewatching.
//
//	>>> StatusMark(WatchStatus::kOnHold)
//	"[H]"
[[nodiscard]] std::string StatusMark(WatchStatus status);

// What progress counts in: episodes or chapters, one or more.
//
//	>>> UnitName(MediaType::kManga)
//	"chapters"
//	>>> UnitName(MediaType::kAnime, 1)
//	"episode"
[[nodiscard]] std::string UnitName(MediaType type, int count = 2);

// done/total, with ? for no total.
//
//	>>> OutOf(5, 13)
//	"5/13"
//	>>> OutOf(5, 0)
//	"5/?"
[[nodiscard]] std::string OutOf(int done, int total);

// A menu of the first `count` statuses. Nothing when the user goes back.
//
//	>>> catalist::test::Terminal t("2\n");
//	>>> t.app.columns = 30;
//	>>> AskStatus(t.app, "Catalist / Anime / Add", 5, MediaType::kAnime)
//	WatchStatus::kWatching
//	>>> std::cout << t.Printed();
//	Catalist / Anime / Add
//	------------------------------
//
//	  1  [P] Plan to Watch
//	  2  [W] Watching
//	  3  [C] Completed
//	  4  [H] On Hold
//	  5  [D] Dropped
//	  0  Back
//
//	> Enter choice [0-5]:
[[nodiscard]] std::optional<WatchStatus> AskStatus(App& app, const std::string& heading, int count,
                                                   MediaType type);

// Saves the changed title and prints what changed.
//
//	>>> catalist::test::Terminal t;
//	>>> Entry taxi{.title = "Odd Taxi", .progress = 12, .total_units = 13};
//	>>> taxi.id = t.db.AddEntry(taxi);
//	>>> ChangeTitle(t.app, taxi, StepProgress(taxi, 1, t.app.Today()));
//	>>> std::cout << t.Printed();
//	OK Odd Taxi  progress 12 -> 13/13
//	OK Odd Taxi  status watching -> completed
//	OK Odd Taxi  started - -> 2026-10-20
//	OK Odd Taxi  finished - -> 2026-10-20
//	>>> ChangeTitle(t.app, taxi, taxi);
//	>>> t.Printed()
//	"- Nothing changed.\n"
void ChangeTitle(App& app, const Entry& before, const Entry& after);

// A list a page at a time, with its menu: open, search, filter, sort, add,
// stats, and the pages. 0 goes back.
//
//	>>> catalist::test::Terminal t("0\n");
//	>>> t.app.columns = 40;
//	>>> t.db.AddEntry({.title = "Odd Taxi", .score = 8, .progress = 5, .total_units = 13});
//	>>> ListScreen(t.app, MediaType::kAnime);
//	>>> std::cout << t.Printed();
//	Catalist / Anime
//	----------------------------------------
//
//	  1 of 1 titles   Sorted by Last Updated
//
//	  1  [W]  Odd Taxi  -  ****-  5/13
//
//	  1  Open a Title         6  Add
//	  2  Search               7  Stats
//	  3  Filter               8  Next Page
//	  4  Sort                 9  Previous Page
//	  5  Clear Search/Filter  0  Back
//
//	> Enter choice [0-9]:
void ListScreen(App& app, MediaType type);

// One title's card and what can be done to it, until the user goes back or
// removes it. Each change is saved as it is made.
//
//	>>> catalist::test::Terminal t("1\n\n0\n");
//	>>> int id = t.db.AddEntry({.title = "Odd Taxi", .progress = 12, .total_units = 13});
//
// 1 counts an episode, Enter goes on past the message, 0 goes back:
//
//	>>> TitleScreen(t.app, *t.db.GetById(MediaType::kAnime, id));
//	>>> t.db.GetById(MediaType::kAnime, id)
//	{"Odd Taxi" completed 13/13, id 1, started 2026-10-20, finished 2026-10-20, updated 2026-10-20, changed 2026-10-20 21:30:00}
void TitleScreen(App& app, const Entry& title);

// Asks for a new title's name, total, status and progress, then adds and
// saves it. A name already on the list is not added again.
//
//	>>> catalist::test::Terminal t("Dandadan\n12\n2\n3\n\n");
//	>>> AddScreen(t.app, MediaType::kAnime);
//	>>> t.db.GetEntries(MediaType::kAnime)
//	{{"Dandadan" watching 3/12, id 1, started 2026-10-20, updated 2026-10-20, changed 2026-10-20 21:30:00}}
void AddScreen(App& app, MediaType type);

// Imports a MyAnimeList XML file into a list, or exports a list as one.
//
//	>>> catalist::test::Terminal t("3\nanimelist.xml\n\n0\n");
//	>>> t.db.AddEntry({.mal_id = 46102, .title = "Odd Taxi"});
//	>>> TransferScreen(t.app);
//	>>> ReadFile("animelist.xml")->contains("<series_title><![CDATA[Odd Taxi]]></series_title>")
//	true
void TransferScreen(App& app);

}  // namespace catalist

#endif  // CATALIST_MENU_COMMON_HPP_
