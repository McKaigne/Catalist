#include <doctest/doctest.h>

#include <algorithm>
#include <filesystem>
#include <format>

#include "support/menu_fixture.hpp"

using catalist::MediaType;
using catalist::WatchStatus;
using catalist::test::Has;
using catalist::test::MenuFixture;

namespace {

// What follows the last time `part` was drawn.
std::string After(const std::string& text, const std::string& part) {
	auto at = text.rfind(part);
	return at == std::string::npos ? "" : text.substr(at);
}

// The list as it was drawn last.
std::string LastList(const std::string& text) {
	auto anime = text.rfind("Catalist / Anime\n");
	auto manga = text.rfind("Catalist / Manga\n");
	if (anime == std::string::npos)
		return manga == std::string::npos ? "" : text.substr(manga);
	return text.substr(manga == std::string::npos ? anime : std::max(anime, manga));
}

}  // namespace

TEST_CASE_FIXTURE(MenuFixture, "menu shows the main menu and exits with 0") {
	Seed();
	CHECK(Run("0\n") == 0);
	CHECK(out.starts_with("    ___       ___"));
	CHECK(Has(out, "  1  Anime\n  2  Manga\n  3  Import & Export\n  0  Exit\n"));
	CHECK(Has(out, "> Enter choice [0-3]: "));
	CHECK(Has(out, "  2 anime    2 manga    2 in progress\n"));
	CHECK(Has(out, "Goodbye!\n"));
}

TEST_CASE_FIXTURE(MenuFixture, "menu asks again after a choice that is not on it") {
	Seed();
	CHECK(Run("9\nabc\n-1\n\n0\n") == 0);
	CHECK(Has(out, "! Enter a number from 0 to 3.\n"));
	CHECK(Has(out, "Goodbye!\n"));
}

TEST_CASE_FIXTURE(MenuFixture, "menu searches the list, and says when nothing matches") {
	Seed();
	CHECK(Run("1\n2\ntaxi odd\n0\n0\n") == 0);
	CHECK(Has(LastList(out),
	          "titles: 'taxi odd'   Sorted by Last Updated\n\n"
	          "  1  [W]  Odd Taxi  TV  ****-  5/13\n"));
	CHECK(Run("1\n2\ntaxo\n0\n0\n") == 0);
	CHECK(Has(out, "! Nothing matches 'taxo'.\n"));
	CHECK(Run("1\n2\nnaruto\n0\n0\n") == 0);
	CHECK(Has(out, "! Nothing matches 'naruto'.\n"));
}

TEST_CASE_FIXTURE(MenuFixture, "menu sorts six ways and reverses") {
	Seed();
	CHECK(Run("1\n4\n0\n0\n0\n") == 0);
	CHECK(Has(out,
	          "  1  Last Updated\n  2  Title\n  3  Status\n  4  Score\n  5  Progress\n"
	          "  6  Start Date\n  7  Reverse Order\n  0  Back\n"));
	CHECK(Run("1\n4\n5\n0\n0\n") == 0);
	auto list = After(out, "Sorted by");
	CHECK(list.starts_with("Sorted by Progress\n"));
	CHECK(list.find("Sousou") < list.find("Odd Taxi"));
	CHECK(Run("1\n4\n5\n4\n7\n0\n0\n") == 0);
	list = After(out, "Sorted by");
	CHECK(list.starts_with("Sorted by Progress, reversed\n"));
	CHECK(list.find("Odd Taxi") < list.find("Sousou"));
}

TEST_CASE_FIXTURE(MenuFixture, "menu edits a title from its page") {
	Seed();
	CHECK(
	    Run("1\n1\n1\n2\n10\n\n4\n9\n\n5\n1\n20\n\n2\n2026-01-02\n\n4\nOdd Cab\n\n0\n0\n0\n0\n") ==
	    0);
	CHECK(Has(out,
	          "  1  Set Total\n  2  Set Start Date\n  3  Set Finish Date\n  4  Rename\n"
	          "  0  Back\n"));
	auto taxi = SavedTitle(MediaType::kAnime, "Odd Cab");
	CHECK(taxi.progress == 10);
	CHECK(taxi.score == 9);
	CHECK(taxi.total_units == 20);
	CHECK(catalist::FormatDate(taxi.start_date) == "2026-01-02");
	CHECK(taxi.title == "Odd Taxi");
	CHECK(Run("2\n1\n1\n5\n2\n4\n\n0\n0\n0\n0\n") == 0);
	CHECK(Has(out, "  1  Set Total\n  2  Set Volumes Read\n"));
	CHECK(SavedTitle(MediaType::kManga, "Berserk").volumes == 4);
}

TEST_CASE_FIXTURE(MenuFixture, "menu removes a title only when confirmed") {
	Seed();
	CHECK(Run("1\n1\n1\n6\nn\n\n0\n0\n0\n") == 0);
	CHECK(Has(out, "Remove Odd Taxi from your anime list? (y/n): "));
	CHECK(Has(out, "- Nothing was removed.\n"));
	CHECK(Saved(MediaType::kAnime).size() == 2);
	CHECK(Run("1\n1\n1\n6\ny\n\n0\n0\n") == 0);
	CHECK(Has(out, "OK Odd Taxi removed.\n"));
	CHECK(Has(LastList(out), "1 of 1 titles"));
	CHECK(Saved(MediaType::kAnime).size() == 1);
}

TEST_CASE_FIXTURE(MenuFixture, "menu adds a title by hand") {
	CHECK(Run("1\n6\nDandadan\n12\n2\n3\n\n0\n0\n") == 0);
	CHECK(Has(out, "> Title (Enter to go back): "));
	CHECK(Has(out, "> Episodes in all (Enter if unknown): "));
	CHECK(Has(out, "Catalist / Anime / Add / Dandadan\n"));
	CHECK(Has(out, "> Episodes watched so far (Enter for none): "));
	CHECK(Has(out, "OK Dandadan added as Watching.\n"));
	auto added = SavedTitle(MediaType::kAnime, "Dandadan");
	CHECK(added.status == WatchStatus::kWatching);
	CHECK(added.total_units == 12);
	CHECK(added.progress == 3);
	CHECK(added.mal_id == 0);
	CHECK(catalist::FormatDate(added.start_date) == "2026-10-20");
	CHECK(Has(LastList(out), "1 of 1 titles"));

	CHECK(Run("1\n6\ndandadan!\nn\n\n0\n0\n") == 0);
	CHECK(Has(out, "- Dandadan is in your anime list already (Watching).\n"));
	CHECK(Has(out, "Add another with this name? (y/n): "));
	CHECK(Has(out, "- Nothing was added.\n"));
	CHECK(Saved(MediaType::kAnime).size() == 1);

	CHECK(Run("1\n6\nDandadan\ny\n\n1\n\n0\n0\n") == 0);
	CHECK(Has(out, "OK Dandadan added as Plan to Watch.\n"));
	CHECK(Saved(MediaType::kAnime).size() == 2);
}
