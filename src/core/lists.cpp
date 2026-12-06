// Sorting (an insertion sort over keys worked out once; titles that tie go
// by name) and the counts core/lists.hpp declares, each a loop over the list.

#include "core/lists.hpp"

#include <string>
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

// What a title is sorted by, worked out once before sorting so that
// comparing two titles builds no new strings.
struct SortItem {
	Entry entry;
	std::string changed;  // LastChange
	std::string started;  // the start date as text, "" for none
	std::string name;     // the name folded: no case, no punctuation
};

SortItem MakeSortItem(const Entry& e) {
	SortItem item;
	item.entry = e;
	item.changed = LastChange(e);
	item.started = FormatDate(e.start_date);
	item.name = utf8::Folded(DisplayName(e));
	return item;
}

// Negative when a goes first, positive when b does, 0 for a tie.
int Compare(const SortItem& a, const SortItem& b, SortKey key) {
	switch (key) {
		case SortKey::kUpdated:
			return b.changed.compare(a.changed);
		case SortKey::kStatus:
			return StatusRank(a.entry.status) - StatusRank(b.entry.status);
		case SortKey::kScore:
			return b.entry.score - a.entry.score;
		case SortKey::kProgress:
			return b.entry.progress - a.entry.progress;
		case SortKey::kStartDate:
			return b.started.compare(a.started);
		case SortKey::kTitle:
			break;
	}
	return 0;
}

// Whether a goes before b: by the key, then by name ignoring case and
// punctuation, then by the name as written.
bool GoesBefore(const SortItem& a, const SortItem& b, SortKey key) {
	int order = Compare(a, b, key);
	if (order != 0)
		return order < 0;
	if (a.name != b.name)
		return a.name < b.name;
	return DisplayName(a.entry) < DisplayName(b.entry);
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
	std::vector<SortItem> items;
	for (const auto& e : entries)
		items.push_back(MakeSortItem(e));
	// Insertion sort: each title moves left past the ones it goes before.
	// Titles that tie keep the order they had.
	for (size_t i = 1; i < items.size(); ++i) {
		size_t j = i;
		while (j > 0 and GoesBefore(items[j], items[j - 1], key)) {
			std::swap(items[j], items[j - 1]);
			--j;
		}
	}
	for (size_t i = 0; i < items.size(); ++i)
		entries[i] = std::move(items[i].entry);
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
