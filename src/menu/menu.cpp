// The home screen and the main menu loop: 1 Anime, 2 Manga, 3 Import &
// Export, 0 Exit.

#include <algorithm>
#include <format>

#include "core/lists.hpp"
#include "menu/common.hpp"
#include "menu/input.hpp"
#include "menu/output.hpp"

namespace catalist {

namespace {

// A count in bold, then its label.
std::string Total(const App& app, size_t count, const char* label) {
	return std::format("{} {}", output::Paint(std::to_string(count), output::kBold, app.color),
	                   label);
}

// The home screen: the logo, how many titles each list has and how many are
// in progress.
void DrawHome(App& app) {
	ClearScreen(app);
	DrawLogo(app);
	const auto& anime = app.db.GetEntries(MediaType::kAnime);
	const auto& manga = app.db.GetEntries(MediaType::kManga);
	size_t open = 0;
	for (const auto* list : {&anime, &manga})
		open += CountByStatus(*list, WatchStatus::kWatching) +
		        CountByStatus(*list, WatchStatus::kRewatching);
	std::cout << std::format("  {}    {}    {}\n", Total(app, anime.size(), "anime"),
	                         Total(app, manga.size(), "manga"), Total(app, open, "in progress"))
	          << output::Rule(std::min(app.columns, 80), app.color) << "\n\n";
	if (anime.empty() and manga.empty())
		Note(app,
		     "Your lists are empty. Open Anime or Manga and choose 6 to add a title, or "
		     "import a list.\n");
}

}  // namespace

int RunMenu(App& app) {
	int choice = 0;
	do {
		DrawHome(app);
		std::cout << Option(app, 1, "Anime")
		          << Option(app, 2, "Manga")
		          << Option(app, 3, "Import & Export")
		          << Option(app, 0, "Exit") << "\n";
		choice = ReadChoice(app, 3);
		switch (choice) {
			case 1:
				ListScreen(app, MediaType::kAnime);
				break;
			case 2:
				ListScreen(app, MediaType::kManga);
				break;
			case 3:
				TransferScreen(app);
				break;
			default:
				break;
		}
	} while (choice != 0);
	std::cout << output::Paint("Goodbye!", output::kPink, app.color) << "\n";
	return 0;
}

}  // namespace catalist
