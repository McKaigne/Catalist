// One title's screen: its card, counting progress, score, status, Edit
// Details and Remove.

#include <format>

#include "menu/common.hpp"
#include "menu/input.hpp"
#include "menu/output.hpp"

namespace catalist {

namespace {

// An id as the card shows it: "-" for none.
std::string IdText(int id) {
	return id > 0 ? std::to_string(id) : "-";
}

// A title's card: status, score, progress, dates and the rest.
void PrintCard(App& app, const Entry& e) {
	bool anime = e.type == MediaType::kAnime;

	if (not e.english_title.empty())
		CardRow(app, "Romaji", e.title);
	if (anime)
		CardRow(app, "Format", MediaFormatLabel(e.format));
	CardRow(app, "Status",
	        output::Paint(std::format("{} {}", StatusMark(e.status), StatusLabel(e.status, e.type)),
	                      StatusColor(e.status), app.color));
	CardRow(app, "Score",
	        e.score > 0
	            ? std::format("{}  {}/10",
				              output::Paint(output::Stars(e.score), output::kOrange, app.color),
				              e.score)
				: "-");
	std::string bar = output::Bar(e.progress, e.total_units, 20, app.color);
	CardRow(app, "Progress",
	        std::format("{}{}{} {}", bar, bar.empty() ? "" : "  ", OutOf(e.progress, e.total_units),
	                    UnitName(e.type)));
	if (not anime)
		CardRow(app, "Volumes", OutOf(e.volumes, e.total_volumes));
	CardRow(app, anime ? "Rewatched" : "Reread", std::to_string(e.rewatched));
	CardRow(app, "Started", output::DateText(e.start_date));
	CardRow(app, "Finished", output::DateText(e.finish_date));
	CardRow(app, "Updated", output::DateText(e.updated_at));
	CardRow(app, "MyAnimeList", IdText(e.mal_id));
}

// Counts one more episode or chapter, unless the title is at its total.
void CountOne(App& app, const Entry& title) {
	if (AtTotal(title)) {
		Note(app, std::format("{} is at its total, {} {}. If there are more, set the total in "
		                      "Edit Details.",
		                      DisplayName(title), title.total_units,
		                      UnitName(title.type, title.total_units)));
		return;
	}
	ChangeTitle(app, title, StepProgress(title, 1, app.Today()));
}

// Asks for a number and sets the count to it.
void AskCount(App& app, const Entry& title, const std::string& prompt, CountField field) {
	auto text = AskText(std::format("{} (Enter to go back): ", prompt));
	if (not text)
		return;
	auto number = ParseTyped(*text);
	if (not number) {
		Warn(app, "Enter a whole number.");
		return;
	}
	ChangeTitle(app, title, SetCount(title, field, *number, app.Today()));
}

// Asks for a score from 0 to 10 and sets it.
void AskScore(App& app, const Entry& title) {
	auto text = AskText("Score from 0 to 10 (Enter to go back): ");
	if (not text)
		return;
	auto number = ParseTyped(*text);
	if (not number or *number > 10) {
		Warn(app, "Enter a number from 0 to 10.");
		return;
	}
	ChangeTitle(app, title, SetScore(title, *number, app.Today()));
}

// The status menu. A status the title cannot take is refused with the
// reason.
void AskNewStatus(App& app, const Entry& title, const std::string& crumb) {
	ClearScreen(app);
	auto status = AskStatus(app, crumb + " / Set Status", kStatusCount, title.type);
	if (not status)
		return;
	if (auto reason = StatusRefusal(title, *status)) {
		Fail(app, *reason);
		return;
	}
	ChangeTitle(app, title, SetStatus(title, *status, app.Today()));
}

// Asks for the start date, or the finish date: YYYY-MM-DD, today or none.
void AskDate(App& app, const Entry& title, bool start) {
	auto text = AskText("Date as YYYY-MM-DD, today, or none (Enter to go back): ");
	if (not text)
		return;
	IsoDate today = app.Today();
	std::optional<IsoDate> day;
	if (*text == "today")
		day = today;
	else if (*text != "none")
		day = IsoDate::Parse(*text);
	if (*text != "none" and not day) {
		Warn(app, "Enter a real date such as 2026-10-20.");
		return;
	}
	ChangeTitle(app, title,
	            start ? SetStartDate(title, day, today) : SetFinishDate(title, day, today));
}

// Asks for the name to show and sets it.
void AskName(App& app, const Entry& title) {
	auto name = AskText("New name (Enter to go back): ");
	if (not name)
		return;
	ChangeTitle(app, title, SetTitle(title, *name, app.Today()));
}

// Manga have one more option, Set Volumes Read, as 2.
void EditDetails(App& app, const Entry& title, const std::string& crumb) {
	bool manga = title.type == MediaType::kManga;
	while (true) {
		auto current = app.db.GetById(title.type, title.id);
		if (not current)
			return;
		ClearScreen(app);
		DrawHeading(app, crumb + " / Edit Details");
		if (manga)
			std::cout << Option(app, 1, "Set Total")
			          << Option(app, 2, "Set Volumes Read")
			          << Option(app, 3, "Set Start Date")
			          << Option(app, 4, "Set Finish Date")
			          << Option(app, 5, "Rename");
		else
			std::cout << Option(app, 1, "Set Total")
			          << Option(app, 2, "Set Start Date")
			          << Option(app, 3, "Set Finish Date")
			          << Option(app, 4, "Rename");
		std::cout << Option(app, 0, "Back") << "\n";
		int choice = ReadChoice(app, manga ? 5 : 4);
		if (not manga and choice >= 2)
			++choice;
		switch (choice) {
			case 1:
				AskCount(app, *current, "New total", CountField::kTotalUnits);
				break;
			case 2:
				AskCount(app, *current, "Volumes read", CountField::kVolumes);
				break;
			case 3:
				AskDate(app, *current, true);
				break;
			case 4:
				AskDate(app, *current, false);
				break;
			case 5:
				AskName(app, *current);
				break;
			default:
				return;
		}
		Pause(app);
	}
}

// Asks to make sure, then removes the title and saves. True if it is gone.
bool Remove(App& app, const Entry& title) {
	if (not AskYes(app, std::format("Remove {} from your {} list?", DisplayName(title),
	                                TypeKey(title.type)))) {
		Note(app, "Nothing was removed.");
		return false;
	}
	app.db.RemoveEntry(title.type, title.id);
	if (not app.db.Save(app.Stamp())) {
		Fail(app, std::format("could not save {}", app.db.file().string()));
		return false;
	}
	Done(app, std::format("{} removed.", DisplayName(title)));
	return true;
}

}  // namespace

void TitleScreen(App& app, const Entry& title) {
	while (true) {
		auto current = app.db.GetById(title.type, title.id);
		if (not current)
			return;
		std::string crumb =
		    std::format("Catalist / {} / {}", TypeToString(title.type), DisplayName(*current));
		ClearScreen(app);
		DrawHeading(app, crumb);
		PrintCard(app, *current);
		std::cout << "\n";
		std::cout << Option(app, 1, title.type == MediaType::kAnime ? "+1 Episode" : "+1 Chapter")
		          << Option(app, 2, "Set Progress")
		          << Option(app, 3, "Set Status")
		          << Option(app, 4, "Set Score")
		          << Option(app, 5, "Edit Details")
		          << Option(app, 6, "Remove")
		          << Option(app, 0, "Back") << "\n";
		switch (ReadChoice(app, 6)) {
			case 1:
				CountOne(app, *current);
				break;
			case 2:
				AskCount(app, *current, "New progress", CountField::kProgress);
				break;
			case 3:
				AskNewStatus(app, *current, crumb);
				break;
			case 4:
				AskScore(app, *current);
				break;
			case 5:
				EditDetails(app, *current, crumb);
				continue;
			case 6:
				if (Remove(app, *current)) {
					Pause(app);
					return;
				}
				break;
			default:
				return;
		}
		Pause(app);
	}
}

}  // namespace catalist
