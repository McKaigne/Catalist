// 3 Import & Export: reads a MyAnimeList XML export, asking whether a title
// matched only by name is the same work and about each title that clashes
// with yours, and writes one.

#include <algorithm>
#include <filesystem>
#include <format>
#include <set>
#include <string_view>
#include <utility>

#include "core/text.hpp"
#include "menu/common.hpp"
#include "menu/input.hpp"
#include "menu/output.hpp"
#include "storage/mal_xml.hpp"
#include "system.hpp"

namespace catalist {

namespace {

struct Clash {
	std::string field;
	std::string yours;
	std::string file;
};

// Adds a clash when both counts are set (not 0) and differ, shown as
// yours_text and file_text.
void AddCountClash(std::vector<Clash>& clashes, const std::string& field, int yours, int in_file,
                   const std::string& yours_text, const std::string& file_text) {
	if (yours != 0 and in_file != 0 and yours != in_file)
		clashes.push_back({field, yours_text, file_text});
}

// Adds a clash when both dates are set and differ.
void AddDateClash(std::vector<Clash>& clashes, const std::string& field,
                  const std::optional<IsoDate>& yours, const std::optional<IsoDate>& in_file) {
	if (yours and in_file and yours != in_file)
		clashes.push_back({field, FormatDate(yours), FormatDate(in_file)});
}

// Where both hold a value and the values differ. A value only one of them has
// is no clash: an import fills in what is empty.
std::vector<Clash> ClashesOf(const Entry& mine, const Entry& file) {
	std::vector<Clash> clashes;
	int total = file.total_units > 0 ? file.total_units : mine.total_units;
	if (mine.status != file.status)
		clashes.push_back({"status", StatusKey(mine.status), StatusKey(file.status)});
	AddCountClash(clashes, "score", mine.score, file.score, std::to_string(mine.score),
	              std::to_string(file.score));
	AddCountClash(clashes, "progress", mine.progress, file.progress, OutOf(mine.progress, total),
	              OutOf(file.progress, total));
	AddCountClash(clashes, "volumes", mine.volumes, file.volumes, std::to_string(mine.volumes),
	              std::to_string(file.volumes));
	AddCountClash(clashes, "rewatched", mine.rewatched, file.rewatched,
	              std::to_string(mine.rewatched), std::to_string(file.rewatched));
	AddDateClash(clashes, "started", mine.start_date, file.start_date);
	AddDateClash(clashes, "finished", mine.finish_date, file.finish_date);
	return clashes;
}

// A title's clashes: each field, your value and the file's, lined up.
void PrintClashes(App& app, const Entry& mine, const std::vector<Clash>& clashes) {
	size_t width = 0;
	size_t field_width = 9;
	for (const auto& each : clashes) {
		width = std::max(width, each.yours.size());
		field_width = std::max(field_width, each.field.size() + 1);
	}
	std::cout << std::format("{} ({})\n",
	                         output::Paint(DisplayName(mine), output::kBold, app.color),
	                         TypeKey(mine.type));
	for (const auto& each : clashes)
		std::cout << std::format("  {:<{}} yours {:<{}}   file {}\n", each.field, field_width,
		                         each.yours, width, each.file);
	std::cout << "\n";
}

// k keeps yours, f takes the file's, r and t do the same for every title left,
// q stops.
char AskClash(App& app) {
	std::string keys;
	for (auto [key, label] : {std::pair{'k', "Keep"},
	                          {'f', "File"},
	                          {'r', "Keep Rest"},
	                          {'t', "File Rest"},
	                          {'q', "Quit"}})
		keys += std::format("{} {}  ",
		                    output::Paint(std::string(1, key), output::kPurple, app.color), label);
	while (true) {
		auto answer = ReadLine(keys.substr(0, keys.size() - 2) + ": ");
		if (not answer)
			return 'q';
		std::string word = utf8::Lowercase(*answer);
		if (word.size() == 1 and std::string_view("kfrtq").contains(word[0]))
			return word[0];
	}
}

// Asks, for each imported title with a MyAnimeList id that would join one of
// yours by name alone (one added by hand, with no id), whether they are the
// same work: two works can share a name. Gives the titles to add as new ones.
std::set<const Entry*> AskSameWork(App& app, const std::vector<Entry>& titles) {
	std::set<const Entry*> separate;
	std::set<int> joined;  // ids of your titles a file title already joins
	for (const auto& title : titles) {
		if (title.mal_id == 0 or app.db.FindByMalId(title.type, title.mal_id))
			continue;
		auto mine = app.db.FindImported(title);
		if (not mine)
			continue;
		if (joined.contains(mine->id)) {
			separate.insert(&title);
			continue;
		}
		std::string total;
		if (title.total_units > 0)
			total = std::format(", {} {}", title.total_units,
			                    title.type == MediaType::kAnime ? "episodes" : "chapters");
		if (AskYes(app, std::format("{} ({}) in your list has no MyAnimeList id. Is it the "
		                            "file's (id {}{})?",
		                            DisplayName(*mine), TypeKey(mine->type), title.mal_id, total)))
			joined.insert(mine->id);
		else
			separate.insert(&title);
	}
	return separate;
}

// Asks, for each imported title that clashes with yours, whose values to
// keep. The titles in `separate` are added as new ones, so they clash with
// nothing. Gives the titles to take from the file, or nothing when the user
// quits.
std::optional<std::set<const Entry*>> AskClashes(App& app, const std::vector<Entry>& titles,
                                                 const std::set<const Entry*>& separate) {
	std::set<const Entry*> take_file;
	std::optional<char> rest;
	for (const auto& title : titles) {
		if (separate.contains(&title))
			continue;
		auto mine = app.db.FindImported(title);
		auto clashes = mine ? ClashesOf(*mine, title) : std::vector<Clash>{};
		if (clashes.empty())
			continue;
		char answer = rest.value_or('\0');
		if (not rest) {
			PrintClashes(app, *mine, clashes);
			answer = AskClash(app);
		}
		if (answer == 'q')
			return std::nullopt;
		if (answer == 'r' or answer == 't')
			rest = answer;
		if (answer == 'f' or answer == 't')
			take_file.insert(&title);
	}
	return take_file;
}

// The file name MyAnimeList gives an export, as an example.
std::string ExampleFile(MediaType type) {
	return std::format("{}list.xml", TypeKey(type));
}

// text in gray.
std::string Gray(const App& app, const std::string& text) {
	return output::Paint(text, output::kGray, app.color);
}

// How a typed path is read, with examples that would all work here.
void ShowPathHelp(App& app, MediaType type) {
	std::error_code ignored;
	std::string name = ExampleFile(type);
	std::cout << std::format("  A name alone means this folder: {}\n",
	                         Gray(app, std::filesystem::current_path(ignored).string()))
	          << std::format("  ~ means your home folder: {}\n\n", Gray(app, ExpandHome("~")))
	          << "  For example:\n";
	for (const auto& path : {name, "~/Downloads/" + name, ExpandHome("~/Downloads/" + name)})
		std::cout << "    " << output::Paint(path, output::kPurple, app.color) << "\n";
	std::cout << "\n";
}

// A typed path made absolute, with ~ expanded.
std::string FullPath(const std::string& typed) {
	std::error_code ignored;
	auto full = std::filesystem::absolute(ExpandHome(typed), ignored);
	return full.empty() ? typed : full.lexically_normal().string();
}

// False when the user went back without choosing a file.
bool ImportFile(App& app, MediaType type, const std::string& heading) {
	ClearScreen(app);
	DrawHeading(app, heading);
	std::cout << std::format(
	    "  Choose the {} list you exported from MyAnimeList, an .xml file.\n"
	    "  If it ends in .xml.gz, unpack it first: gunzip {}.gz\n\n",
	    TypeKey(type), ExampleFile(type));
	ShowPathHelp(app, type);
	auto typed = AskText(Prompt(app, "File to import (Enter to go back)"));
	if (not typed)
		return false;
	std::string path = FullPath(*typed);
	auto content = ReadFile(path);
	if (not content) {
		Fail(app, std::format("cannot read {}", path));
		return true;
	}
	if (content->starts_with("\x1f\x8b")) {
		Fail(app, std::format("{} is compressed; unpack it first with gunzip", path));
		return true;
	}
	// The titles of this type; the file may hold the other type instead.
	std::vector<Entry> titles;
	size_t others = 0;
	for (const auto& title : mal_xml::Parse(*content)) {
		if (title.type == type)
			titles.push_back(title);
		else
			++others;
	}
	if (titles.empty()) {
		MediaType other = type == MediaType::kAnime ? MediaType::kManga : MediaType::kAnime;
		Fail(app, others > 0 ? std::format("{} holds {}, not {}; choose Import {} XML for it", path,
		                                   TypeKey(other), TypeKey(type), TypeToString(other))
		                     : std::format("no {} found in {}", TypeKey(type), path));
		return true;
	}
	auto separate = AskSameWork(app, titles);
	auto take_file = AskClashes(app, titles, separate);
	if (not take_file) {
		Note(app, "Cancelled. Nothing was imported.");
		return true;
	}

	size_t added = 0;
	for (const auto& title : titles) {
		size_t before = app.db.GetEntries(title.type).size();
		if (separate.contains(&title)) {
			app.db.AddEntry(title);
			++added;
			continue;
		}
		int id = app.db.ImportEntry(title);
		added += app.db.GetEntries(title.type).size() - before;
		if (take_file->contains(&title))
			app.db.UpdateEntry(TakeImported(*app.db.GetById(title.type, id), title));
	}
	if (not app.db.Save(app.Stamp())) {
		Fail(app, std::format("could not save {}", app.db.file().string()));
		return true;
	}
	Done(app, std::format("{}: {} titles, {} added, {} in your {} list already.", path,
	                      titles.size(), added, titles.size() - added, TypeKey(type)));
	return true;
}

// Asks where to save a list as MyAnimeList XML and saves it. False when the
// user goes back without trying.
bool ExportList(App& app, MediaType type, const std::string& heading) {
	ClearScreen(app);
	DrawHeading(app, heading);
	std::cout << std::format(
	    "  Saves your {} list as MyAnimeList XML, which AniList and MyAnimeList import.\n\n",
	    TypeKey(type));
	ShowPathHelp(app, type);
	auto typed = AskText(Prompt(app, "File to save (Enter to go back)"));
	if (not typed)
		return false;
	std::string path = FullPath(*typed);
	std::error_code ignored;
	if (std::filesystem::exists(path, ignored) and
	    not AskYes(app, std::format("{} exists. Replace it?", path))) {
		Note(app, "Nothing was saved.");
		return true;
	}
	auto written = mal_xml::Write(app.db.GetEntries(type), type);
	if (not WriteFile(path, written.xml)) {
		Fail(app, std::format("could not write {}", path));
		return true;
	}
	Done(app, std::format("Saved {}.", path));
	if (written.skipped > 0)
		Note(app, std::format("{} without a MyAnimeList id left out.", written.skipped));
	return true;
}

}  // namespace

void TransferScreen(App& app) {
	const std::string crumb = "Catalist / Import & Export";
	int choice = 0;
	do {
		ClearScreen(app);
		DrawHeading(app, crumb);
		std::cout << Option(app, 1, "Import Anime XML")
		          << Option(app, 2, "Import Manga XML")
		          << Option(app, 3, "Export Anime XML")
		          << Option(app, 4, "Export Manga XML")
		          << Option(app, 0, "Back") << "\n";
		choice = ReadChoice(app, 4);
		bool acted = false;
		switch (choice) {
			case 1:
				acted = ImportFile(app, MediaType::kAnime, crumb + " / Import Anime XML");
				break;
			case 2:
				acted = ImportFile(app, MediaType::kManga, crumb + " / Import Manga XML");
				break;
			case 3:
				acted = ExportList(app, MediaType::kAnime, crumb + " / Export Anime XML");
				break;
			case 4:
				acted = ExportList(app, MediaType::kManga, crumb + " / Export Manga XML");
				break;
			default:
				break;
		}
		if (acted)
			Pause(app);
	} while (choice != 0);
}

}  // namespace catalist
