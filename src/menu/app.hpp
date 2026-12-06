// App, what every screen is given: the lists, where it reads and prints,
// the clock and the screen settings. RunMenu (menu/menu.cpp) is the main
// menu. Used by main.cpp and, through common.hpp and input.hpp, every screen.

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
	[[nodiscard]] IsoDate Today() const { return IsoDate::FromLocalTm(clock()); }

	// Now, as a saved change is stamped.
	[[nodiscard]] std::string Stamp() const { return StampOf(clock()); }
};

// The main menu, until the user chooses Exit or the input ends. Gives the
// exit code, 0.
int RunMenu(App& app);

}  // namespace catalist

#endif  // CATALIST_MENU_APP_HPP_
