// The Anime or Manga list screen: the rows, page by page, and its menu: 1
// Open a Title, 2 Search, 3 Filter, 4 Sort, 5 Clear Search/Filter, 6 Add,
// 7 Stats, 8 Next Page, 9 Previous Page, 0 Back.

#include <algorithm>
#include <format>

#include "core/lists.hpp"
#include "menu/common.hpp"
#include "menu/find.hpp"
#include "menu/input.hpp"
#include "menu/output.hpp"

namespace catalist {

namespace {

struct SortChoice {
	SortKey key;
	const char* label;
};

constexpr SortChoice kSorts[] = {
    {SortKey::kUpdated, "Last Updated"}, {SortKey::kTitle, "Title"},
    {SortKey::kStatus, "Status"},        {SortKey::kScore, "Score"},
    {SortKey::kProgress, "Progress"},    {SortKey::kStartDate, "Start Date"},
};

constexpr MediaFormat kFormats[] = {
    MediaFormat::kTv,      MediaFormat::kTvShort, MediaFormat::kTvSpecial, MediaFormat::kMovie,
    MediaFormat::kSpecial, MediaFormat::kOva,     MediaFormat::kOna,       MediaFormat::kMusic,
};

struct ListView {
	MediaType type = MediaType::kAnime;
	std::string search;
	std::optional<WatchStatus> status;
	// 0 is no score.
	std::optional<int> score;
	std::optional<MediaFormat> format;
	SortKey sort = SortKey::kUpdated;
	bool reversed = false;
	size_t page = 0;
};

// Whether the title passes the view's status, score and format filters and
// its search.
bool Shows(const ListView& view, const Entry& e) {
	return (not view.status or e.status == *view.status) and
	       (not view.score or e.score == *view.score) and
	       (not view.format or e.format == *view.format) and
	       (view.search.empty() or TitleHolds(e, view.search));
}

// The titles the view shows, in its order.
std::vector<Entry> Shown(const App& app, const ListView& view) {
	std::vector<Entry> shown;
	for (const auto& each : app.db.GetEntries(view.type))
		if (Shows(view, each))
			shown.push_back(each);
	SortEntries(shown, view.sort);
	if (view.reversed)
		std::reverse(shown.begin(), shown.end());
	return shown;
}

// The name of a sort, as the list's header shows it.
std::string SortLabel(SortKey key) {
	for (const auto& each : kSorts)
		if (each.key == key)
			return each.label;
	return "";
}

// Adds part to text, after a comma when text is not empty.
void AddPart(std::string& text, const std::string& part) {
	if (not text.empty())
		text += ", ";
	text += part;
}

// What the list is narrowed to, and how it is sorted.
std::string Narrowed(const ListView& view) {
	std::string text;
	if (not view.search.empty())
		AddPart(text, std::format("'{}'", view.search));
	if (view.status)
		AddPart(text, StatusLabel(*view.status, view.type));
	if (view.score)
		AddPart(text, *view.score == 0 ? "no score" : std::format("score {}", *view.score));
	if (view.format)
		AddPart(text, MediaFormatLabel(*view.format));
	return text;
}

void PrintRows(App& app, const ListView& view, const std::vector<Entry>& shown, size_t first,
               size_t last) {
	bool anime = view.type == MediaType::kAnime;
	int digits = static_cast<int>(std::to_string(last - first).size());
	std::vector<std::vector<output::Styled>> rows;
	for (size_t i = first; i < last; ++i) {
		const Entry& e = shown[i];
		std::vector<output::Styled> row = {
		    {std::format("  {:>{}}", i - first + 1, digits), output::kPurple},
		    {StatusMark(e.status), StatusColor(e.status)},
		    {DisplayName(e)}};
		if (anime)
			row.push_back({MediaFormatLabel(e.format)});
		row.push_back({output::Stars(e.score), output::kOrange});
		row.push_back({OutOf(e.progress, e.total_units), output::kPurple});
		rows.push_back(row);
	}
	std::vector<output::TableColumn> columns = {{}, {}, {.flexible = true}};
	if (anime)
		columns.push_back({});
	columns.push_back({});
	columns.push_back({.align_right = true});
	std::cout << output::Rows(columns, rows, app.columns, app.color);
}

constexpr const char* kListOptions[] = {
    "Open a Title", "Search", "Filter",    "Sort",          "Clear Search/Filter",
    "Add",          "Stats",  "Next Page", "Previous Page",
};

// A menu number, in purple.
std::string MenuNumber(const App& app, int n) {
	return output::Paint(std::to_string(n), output::kPurple, app.color);
}

// Two columns: 1 to 5, and 6 to 9 then 0 Back.
void PrintListMenu(App& app) {
	constexpr int kRows = 5;
	constexpr int kLabelWidth = 19;
	std::cout << "\n";
	for (int row = 1; row <= kRows; ++row) {
		int right = row < kRows ? row + kRows : 0;
		std::cout << std::format("  {}  {:<{}}  {}  {}\n", MenuNumber(app, row),
		                         kListOptions[row - 1], kLabelWidth, MenuNumber(app, right),
		                         right == 0 ? "Back" : kListOptions[right - 1]);
	}
	std::cout << "\n";
}

// One row of the stats, its label in a column 22 wide.
void StatsRow(App& app, const std::string& label, const std::string& value) {
	constexpr int kLabelWidth = 22;
	CardRow(app, label, value, kLabelWidth);
}

// A list's counts by status, mean score, totals and days spent.
void PrintStats(App& app, MediaType type) {
	constexpr int kBarWidth = 20;
	const auto& list = app.db.GetEntries(type);
	bool anime = type == MediaType::kAnime;
	double mean = AverageScore(list);
	int count = static_cast<int>(list.size());
	StatsRow(app, "Titles", std::to_string(count));
	for (WatchStatus status :
	     {WatchStatus::kWatching, WatchStatus::kCompleted, WatchStatus::kOnHold,
	      WatchStatus::kDropped, WatchStatus::kPlanToWatch, WatchStatus::kRewatching}) {
		int some = static_cast<int>(CountByStatus(list, status));
		StatsRow(app, std::format("{} {}", StatusMark(status), StatusLabel(status, type)),
		         std::format("{:<7}{}", some, output::Bar(some, count, kBarWidth, app.color)));
	}
	StatsRow(app, "Mean score",
	         mean > 0.0
	             ? std::format("{:.2f}  {}", mean,
				               output::Paint(output::Stars(mean), output::kOrange, app.color))
				 : "-");
	StatsRow(app, anime ? "Episodes" : "Chapters", std::to_string(TotalProgress(list)));
	if (not anime)
		StatsRow(app, "Volumes", std::to_string(TotalVolumes(list)));
	StatsRow(app, anime ? "Rewatched" : "Reread", std::to_string(TotalRewatched(list)));
	StatsRow(app, "Days spent", std::format("{:.1f}", DaysSpent(list)));
}

// Asks for a score to show only, 0 for unscored titles.
void AskScoreFilter(App& app, ListView& view) {
	auto text = AskText("Score from 1 to 10, or 0 for no score (Enter to go back): ");
	if (not text)
		return;
	auto number = ParseTyped(*text);
	if (not number or *number > 10) {
		Warn(app, "Enter a number from 0 to 10.");
		Pause(app);
		return;
	}
	view.score = *number;
}

// Asks for a format to show only.
void AskFormatFilter(App& app, ListView& view, const std::string& heading) {
	ClearScreen(app);
	DrawHeading(app, heading);
	std::cout << Option(app, 1, "TV")
	          << Option(app, 2, "TV Short")
	          << Option(app, 3, "TV Special")
	          << Option(app, 4, "Movie")
	          << Option(app, 5, "Special")
	          << Option(app, 6, "OVA")
	          << Option(app, 7, "ONA")
	          << Option(app, 8, "Music")
	          << Option(app, 0, "Back") << "\n";
	int choice = ReadChoice(app, 8);
	if (choice > 0)
		view.format = kFormats[choice - 1];
}

// Drops the status, score and format filters. The search stays.
void ClearFilters(ListView& view) {
	view.status.reset();
	view.score.reset();
	view.format.reset();
}

// The filter menu: by status, by score, by format (anime only), or clear.
void AskFilter(App& app, ListView& view, const std::string& crumb) {
	bool anime = view.type == MediaType::kAnime;
	std::string heading = crumb + " / Filter";
	ClearScreen(app);
	DrawHeading(app, heading);
	if (anime)
		std::cout << Option(app, 1, "By Status")
		          << Option(app, 2, "By Score")
		          << Option(app, 3, "By Format")
		          << Option(app, 4, "Clear Filters");
	else
		std::cout << Option(app, 1, "By Status")
		          << Option(app, 2, "By Score")
		          << Option(app, 3, "Clear Filters");
	std::cout << Option(app, 0, "Back") << "\n";
	int choice = ReadChoice(app, anime ? 4 : 3);
	if (not anime and choice == 3)
		choice = 4;
	switch (choice) {
		case 1:
			ClearScreen(app);
			if (auto status = AskStatus(app, heading + " / By Status", kStatusCount, view.type))
				view.status = status;
			break;
		case 2:
			AskScoreFilter(app, view);
			break;
		case 3:
			AskFormatFilter(app, view, heading + " / By Format");
			break;
		case 4:
			ClearFilters(view);
			break;
		default:
			return;
	}
	view.page = 0;
}

// The sort menu: each sort, or the current one reversed.
void AskSort(App& app, ListView& view, const std::string& crumb) {
	ClearScreen(app);
	DrawHeading(app, crumb + " / Sort");
	std::cout << Option(app, 1, "Last Updated")
	          << Option(app, 2, "Title")
	          << Option(app, 3, "Status")
	          << Option(app, 4, "Score")
	          << Option(app, 5, "Progress")
	          << Option(app, 6, "Start Date")
	          << Option(app, 7, "Reverse Order")
	          << Option(app, 0, "Back") << "\n";
	int choice = ReadChoice(app, 7);
	if (choice == 0)
		return;
	if (choice == 7) {
		view.reversed = not view.reversed;
	} else {
		view.sort = kSorts[choice - 1].key;
		view.reversed = false;
	}
	view.page = 0;
}

// The stats screen, until Enter.
void ShowStats(App& app, MediaType type, const std::string& crumb) {
	ClearScreen(app);
	DrawHeading(app, crumb + " / Stats");
	PrintStats(app, type);
	Pause(app);
}

}  // namespace

void ListScreen(App& app, MediaType type) {
	ListView view;
	view.type = type;
	std::string crumb = std::format("Catalist / {}", TypeToString(type));
	std::string notice;
	while (true) {
		auto shown = Shown(app, view);
		size_t total = app.db.GetEntries(type).size();
		size_t pages = std::max<size_t>(1, (shown.size() + kPageSize - 1) / kPageSize);
		view.page = std::min(view.page, pages - 1);
		size_t first = view.page * kPageSize;
		size_t last = std::min(shown.size(), first + kPageSize);

		ClearScreen(app);
		DrawHeading(app, crumb);
		std::string narrowed = Narrowed(view);
		std::cout << output::Paint(
		                 std::format("  {} of {} titles{}   Sorted by {}{}", shown.size(), total,
						             narrowed.empty() ? "" : ": " + narrowed, SortLabel(view.sort),
						             view.reversed ? ", reversed" : ""),
		                 output::kGray, app.color)
		          << "\n\n";
		if (shown.empty()) {
			if (total == 0)
				Note(app,
				     std::format("Your {} list is empty. Choose 6 to add a title.", TypeKey(type)));
			else
				Note(app, "No titles match. Choose 5 to clear the search and filters.");
		} else {
			PrintRows(app, view, shown, first, last);
		}
		if (pages > 1)
			std::cout << output::Paint(std::format("\n  Page {} of {}", view.page + 1, pages),
			                           output::kGray, app.color)
			          << "\n";
		PrintListMenu(app);
		if (not notice.empty()) {
			Warn(app, notice);
			notice.clear();
		}

		switch (ReadChoice(app, static_cast<int>(std::size(kListOptions)))) {
			case 0:
				return;
			case 1: {
				if (shown.empty()) {
					notice = "There are no titles to open.";
					break;
				}
				auto text = AskText(Prompt(app, "Title number (Enter to go back)"));
				if (not text)
					break;
				auto row = ParseTyped(*text);
				if (row and *row > 0 and static_cast<size_t>(*row) <= last - first)
					TitleScreen(app, shown[first + static_cast<size_t>(*row) - 1]);
				else
					notice = std::format("There is no title {} on this page.", *text);
				break;
			}
			case 2: {
				auto text = AskText(
				    Prompt(app, std::format("Search {} (Enter to go back)", TypeKey(type))));
				if (not text)
					break;
				ListView searched = view;
				searched.search = *text;
				searched.page = 0;
				if (Shown(app, searched).empty())
					notice = std::format("Nothing matches '{}'.", *text);
				else
					view = searched;
				break;
			}
			case 3:
				AskFilter(app, view, crumb);
				break;
			case 4:
				AskSort(app, view, crumb);
				break;
			case 5:
				view.search.clear();
				ClearFilters(view);
				view.page = 0;
				break;
			case 6:
				AddScreen(app, type);
				break;
			case 7:
				ShowStats(app, type, crumb);
				break;
			case 8:
				if (view.page + 1 < pages)
					++view.page;
				else
					notice = "This is the last page.";
				break;
			case 9:
				if (view.page > 0)
					--view.page;
				else
					notice = "This is the first page.";
				break;
		}
	}
}

}  // namespace catalist
