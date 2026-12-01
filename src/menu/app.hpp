#ifndef CATALIST_MENU_APP_HPP_
#define CATALIST_MENU_APP_HPP_

#include <ctime>
#include <functional>
#include <istream>
#include <ostream>
#include <string>

#include "core/date.hpp"
#include "storage/catalogue.hpp"

namespace catalist {

// What the menus run on: the lists, where typing comes from and the screen
// goes, the clock, and how the terminal draws. The examples run on a
// Terminal from tests/support/show.hpp, whose typing is given, whose clock
// reads 2026-10-20 21:30, and whose Printed() is what was drawn.

struct App {
	Catalogue& db;
	std::istream& in;
	std::ostream& out;
	std::function<std::tm()> clock;
	int columns = 80;
	bool color = false;
	bool clear_screen = false;

	// Today, by the clock.
	//
	//	>>> catalist::test::Terminal t;
	//	>>> t.app.Today()
	//	2026-10-20
	[[nodiscard]] IsoDate Today() const { return IsoDate::FromLocalTm(clock()); }

	// Now, as a saved change is stamped.
	//
	//	>>> catalist::test::Terminal t;
	//	>>> t.app.Stamp()
	//	"2026-10-20 21:30:00"
	[[nodiscard]] std::string Stamp() const { return StampOf(clock()); }
};

// The main menu, until the user chooses Exit or the input ends. Gives the
// exit code, 0.
//
//	>>> catalist::test::Terminal t("0\n");
//	>>> t.app.columns = 60;
//	>>> RunMenu(t.app)
//	0
//	>>> std::cout << t.Printed();
//	  0 anime    0 manga    0 in progress
//	------------------------------------------------------------
//
//	- Your lists are empty. Open Anime or Manga and choose 6 to add a title, or import a list.
//
//	  1  Anime
//	  2  Manga
//	  3  Import & Export
//	  0  Exit
//
//	> Enter choice [0-3]: Goodbye!
int RunMenu(App& app);

}  // namespace catalist

#endif  // CATALIST_MENU_APP_HPP_
