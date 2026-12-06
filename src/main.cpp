// Where Catalist starts: finds catalist.csv, loads it (exit 1 when it is
// damaged), works out colour and width, and runs the menu in menu/menu.cpp.

#include <clocale>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

#include "menu/app.hpp"
#include "storage/catalogue.hpp"
#include "system.hpp"

namespace {

// Where the list is kept: catalist.csv in the build folder, or in the folder
// Catalist is run from when that is gone.
std::filesystem::path ListFile() {
	// The tests point this at a temporary file, away from the real list.
	if (const char* test_file = std::getenv("CATALIST_CSV"))
		return test_file;
	// An installed copy's build folder is gone: use the folder it is run from.
	std::filesystem::path home = CATALIST_HOME;
	std::error_code ignored;
	if (not std::filesystem::is_directory(home, ignored))
		home = std::filesystem::current_path();
	return home / "catalist.csv";
}

}  // namespace

// Loads the list and runs the menu. Exits 1 on a damaged list and 2 when
// given arguments.
int main(int argc, char*[]) {
	std::setlocale(LC_ALL, "");
	if (argc > 1) {
		std::cerr << "Catalist takes no arguments. Run it and use the menu.\n";
		return 2;
	}

	catalist::Catalogue db(ListFile());
	std::string error;
	if (not db.Load(error)) {
		std::cerr << "Error: " << error << "\n";
		return 1;
	}

	catalist::App app{db, std::cin, std::cout, catalist::LocalTime};
	int columns = catalist::TerminalColumns();
	const char* term = std::getenv("TERM");
	bool plain = term and std::string(term) == "dumb";
	app.columns = columns > 0 ? columns : 80;
	app.color = columns > 0 and not plain and std::getenv("NO_COLOR") == nullptr;
	app.clear_screen = catalist::IsInteractive() and not plain;
	return catalist::RunMenu(app);
}
