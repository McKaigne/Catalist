// 6 Add on a list: asks for the name, the total, a status and the
// progress. A title already in the list is named, and added only if the
// user says it is another work with the same name.

#include <format>

#include "menu/common.hpp"
#include "menu/input.hpp"
#include "menu/output.hpp"

namespace catalist {

namespace {

// Nothing on an empty answer; asks again until the answer is a whole number.
std::optional<int> AskNumber(App& app, const std::string& text, int highest = 0) {
	while (auto answer = AskText(app, Prompt(app, text))) {
		auto number = ParseTyped(*answer);
		if (number and (highest == 0 or *number <= highest))
			return number;
		Warn(app, highest == 0
		              ? "Enter a whole number, or press Enter to skip."
					  : std::format("Enter a number up to {}, or press Enter to skip.", highest));
	}
	return std::nullopt;
}

// Whether a new title with this status gets asked how far along it is.
bool AsksProgress(WatchStatus status) {
	return status == WatchStatus::kWatching or status == WatchStatus::kOnHold or
	       status == WatchStatus::kDropped;
}

}  // namespace

void AddScreen(App& app, MediaType type) {
	std::string crumb = std::format("Catalist / {} / Add", TypeToString(type));
	bool anime = type == MediaType::kAnime;
	ClearScreen(app);
	DrawHeading(app, crumb);
	auto name = AskText(app, Prompt(app, "Title (Enter to go back)"));
	if (not name)
		return;
	if (auto mine = app.db.FindByName(type, *name)) {
		// Two different works can share a name, so the user decides.
		Note(app, std::format("{} is in your {} list already ({}).", DisplayName(*mine),
		                      TypeKey(type), StatusLabel(mine->status, type)));
		if (not AskYes(app, "Add another with this name?")) {
			Note(app, "Nothing was added.");
			Pause(app);
			return;
		}
	}
	Entry added;
	added.type = type;
	added.title = *name;
	added.status = WatchStatus::kPlanToWatch;
	added.total_units =
	    AskNumber(app, std::format("{} in all (Enter if unknown)", anime ? "Episodes" : "Chapters"))
	        .value_or(0);

	ClearScreen(app);
	auto status = AskStatus(app, std::format("{} / {}", crumb, *name), kStatusesForNewTitle, type);
	if (not status)
		return;
	if (AsksProgress(*status))
		added.progress = AskNumber(app,
		                           std::format("{} so far (Enter for none)",
		                                       anime ? "Episodes watched" : "Chapters read"),
		                           added.total_units)
		                     .value_or(0);
	// Watching up to the total is Completed; On Hold and Dropped stay as chosen.
	if (*status == WatchStatus::kWatching and AtTotal(added))
		status = WatchStatus::kCompleted;

	IsoDate today = app.Today();
	added.updated_at = today;
	added = SetStatus(added, *status, today);
	app.db.AddEntry(added);
	if (not app.db.Save(app.Stamp())) {
		Fail(app, std::format("could not save {}", app.db.file().string()));
		Pause(app);
		return;
	}
	Done(app, std::format("{} added as {}.", DisplayName(added), StatusLabel(added.status, type)));
	Pause(app);
}

}  // namespace catalist
