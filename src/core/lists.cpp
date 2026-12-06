// Sorting (an insertion sort, so titles that tie keep their order) and the
// counts core/lists.hpp declares, each a loop over the list.

#include "core/lists.hpp"

#include <utility>

#include "core/text.hpp"

namespace catalist {

namespace {

// When the title last changed, for sorting: its save stamp, or else the day.
std::string LastChange(const Entry& e) {
	return e.changed_at.empty() ? FormatDate(e.updated_at) : e.changed_at;
}

// Where a status sorts: in progress first, planned last.
int StatusRank(WatchStatus status) {
	switch (status) {
		case WatchStatus::kWatching:
			return 0;
		case WatchStatus::kRewatching:
			return 1;
		case WatchStatus::kCompleted:
			return 2;
		case WatchStatus::kOnHold:
			return 3;
		case WatchStatus::kDropped:
			return 4;
		case WatchStatus::kPlanToWatch:
			return 5;
	}
	return 6;
}

// Negative when a goes first, positive when b does, 0 for a tie.
int Compare(const Entry& a, const Entry& b, SortKey key) {
	switch (key) {
		case SortKey::kUpdated:
			return LastChange(b).compare(LastChange(a));
		case SortKey::kStatus:
			return StatusRank(a.status) - StatusRank(b.status);
		case SortKey::kScore:
			return b.score - a.score;
		case SortKey::kProgress:
			return b.progress - a.progress;
		case SortKey::kStartDate:
			return FormatDate(b.start_date).compare(FormatDate(a.start_date));
		case SortKey::kTitle:
			break;
	}
	return 0;
}

// Whether a goes before b: by the key, then by name ignoring case and
// punctuation (name_a and name_b), then by the name as written.
bool GoesBefore(const Entry& a, const std::string& name_a, const Entry& b,
                const std::string& name_b, SortKey key) {
	int order = Compare(a, b, key);
	if (order != 0)
		return order < 0;
	if (name_a != name_b)
		return name_a < name_b;
	return DisplayName(a) < DisplayName(b);
}

}  // namespace

void SortEntries(std::vector<Entry>& entries, SortKey key) {
	// Each name folded once, kept beside its title as they move.
	std::vector<std::string> names;
	for (const auto& e : entries)
		names.push_back(utf8::Folded(DisplayName(e)));
	// Insertion sort: each title moves left past the ones it goes before.
	// Titles that tie keep the order they had.
	for (size_t i = 1; i < entries.size(); ++i) {
		size_t j = i;
		while (j > 0 and GoesBefore(entries[j], names[j], entries[j - 1], names[j - 1], key)) {
			std::swap(entries[j], entries[j - 1]);
			std::swap(names[j], names[j - 1]);
			--j;
		}
	}
}

size_t CountByStatus(const std::vector<Entry>& list, WatchStatus status) {
	size_t count = 0;
	for (const auto& e : list)
		if (e.status == status)
			++count;
	return count;
}

double AverageScore(const std::vector<Entry>& list) {
	int sum = 0;
	int rated = 0;
	for (const auto& e : list) {
		if (e.score > 0) {
			sum += e.score;
			++rated;
		}
	}
	return rated == 0 ? 0.0 : static_cast<double>(sum) / rated;
}

int TotalProgress(const std::vector<Entry>& list) {
	int total = 0;
	for (const auto& e : list)
		total += e.progress;
	return total;
}

int TotalVolumes(const std::vector<Entry>& list) {
	int total = 0;
	for (const auto& e : list)
		total += e.volumes;
	return total;
}

int TotalRewatched(const std::vector<Entry>& list) {
	int total = 0;
	for (const auto& e : list)
		total += e.rewatched;
	return total;
}

double DaysSpent(const std::vector<Entry>& list) {
	constexpr double kMinutesPerDay = 1440.0;
	double minutes = 0.0;
	for (const auto& e : list)
		minutes += e.progress * (e.type == MediaType::kAnime ? 24.0 : 5.0);
	return minutes / kMinutesPerDay;
}

}  // namespace catalist
