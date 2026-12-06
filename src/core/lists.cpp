// Sorting (std::stable_sort; titles that tie go by name) and the counts
// core/lists.hpp declares, each a loop over the list.

#include "core/lists.hpp"

#include <algorithm>
#include <string>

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
// punctuation, then by the name as written.
bool GoesBefore(const Entry& a, const Entry& b, SortKey key) {
	int order = Compare(a, b, key);
	if (order != 0)
		return order < 0;
	std::string a_name = utf8::Folded(DisplayName(a));
	std::string b_name = utf8::Folded(DisplayName(b));
	if (a_name != b_name)
		return a_name < b_name;
	return DisplayName(a) < DisplayName(b);
}

// The three totals the stats show.
enum class Counted { kProgress, kVolumes, kRewatched };

// The sum of one count over the list.
int Sum(const std::vector<Entry>& list, Counted counted) {
	int total = 0;
	for (const auto& e : list) {
		if (counted == Counted::kProgress)
			total += e.progress;
		else if (counted == Counted::kVolumes)
			total += e.volumes;
		else
			total += e.rewatched;
	}
	return total;
}

}  // namespace

void SortEntries(std::vector<Entry>& entries, SortKey key) {
	// stable_sort keeps titles that tie in the order they had.
	std::stable_sort(entries.begin(), entries.end(),
	                 [key](const Entry& a, const Entry& b) { return GoesBefore(a, b, key); });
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
	return Sum(list, Counted::kProgress);
}

int TotalVolumes(const std::vector<Entry>& list) {
	return Sum(list, Counted::kVolumes);
}

int TotalRewatched(const std::vector<Entry>& list) {
	return Sum(list, Counted::kRewatched);
}

double DaysSpent(const std::vector<Entry>& list) {
	constexpr double kMinutesPerDay = 1440.0;
	double minutes = 0.0;
	for (const auto& e : list)
		minutes += e.progress * (e.type == MediaType::kAnime ? 24.0 : 5.0);
	return minutes / kMinutesPerDay;
}

}  // namespace catalist
