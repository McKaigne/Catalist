// 6 Add on a list: asks for the name, the total, a status and the
// progress. A title already in the list is named, and nothing is added.

#include <format>

#include "menu/common.hpp"
#include "menu/input.hpp"
#include "menu/output.hpp"

namespace catalist {

namespace {

// A prompt with a > in front.
std::string Prompt(App& app, const std::string& text) {
	return std::format("{} {}: ", output::Paint(">", output::kPink, app.color), text);
}

// Nothing on an empty answer; asks again until the answer is a whole number.
std::optional<int> AskCount(App& app, const std::string& text, int highest = 0) {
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
		Note(app, std::format("{} is in your {} list already ({}).", DisplayName(*mine),
		                      TypeKey(type), StatusLabel(mine->status, type)));
		Pause(app);
		return;
	}
	Entry added;
	added.type = type;
	added.title = *name;
	added.status = WatchStatus::kPlanToWatch;
	added.total_units =
	    AskCount(app, std::format("{} in all (Enter if unknown)", anime ? "Episodes" : "Chapters"))
	        .value_or(0);

	ClearScreen(app);
	auto status = AskStatus(app, std::format("{} / {}", crumb, *name), kStatusesForNewTitle, type);
	if (not status)
		return;
	if (AsksProgress(*status))
		added.progress = AskCount(app,
		                          std::format("{} so far (Enter for none)",
		                                      anime ? "Episodes watched" : "Chapters read"),
		                          added.total_units)
		                     .value_or(0);
	if (AsksProgress(*status) and AtTotal(added))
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
