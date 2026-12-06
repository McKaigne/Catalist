// App, what every screen is given: the lists and the screen settings.
// Screens read from std::cin and print to std::cout. RunMenu (menu/menu.cpp) is the main
// menu. Used by main.cpp and, through common.hpp and input.hpp, every screen.

#ifndef CATALIST_MENU_APP_HPP_
#define CATALIST_MENU_APP_HPP_

#include <iostream>
#include <string>

#include "core/date.hpp"
#include "storage/catalogue.hpp"
#include "system.hpp"

namespace catalist {

// What the menus run on: the lists, and how the terminal draws.

struct App {
	Catalogue& db;
	int columns = 80;
	bool color = false;
	bool clear_screen = false;

	// Today, by the computer's clock.
	[[nodiscard]] IsoDate Today() const { return IsoDate::FromLocalTm(LocalTime()); }

	// Now, as a saved change is stamped.
	[[nodiscard]] std::string Stamp() const { return StampOf(LocalTime()); }
};

// The main menu, until the user chooses Exit or the input ends. Gives the
// exit code, 0.
int RunMenu(App& app);

}  // namespace catalist

#endif  // CATALIST_MENU_APP_HPP_
