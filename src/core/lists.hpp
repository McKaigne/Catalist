#ifndef CATALIST_CORE_LISTS_HPP_
#define CATALIST_CORE_LISTS_HPP_

#include <cstddef>
#include <vector>

#include "core/entry.hpp"

namespace catalist {

// Sorting and counting a list. The examples use this one:
//
//	>>> std::vector<Entry> list = {
//	...     {.title = "Odd Taxi", .status = WatchStatus::kWatching, .score = 8, .progress = 5,
//	...      .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")},
//	...     {.title = "Sousou no Frieren", .status = WatchStatus::kCompleted, .score = 10,
//	...      .progress = 28, .total_units = 28, .rewatched = 1},
//	...     {.title = "Dandadan", .status = WatchStatus::kPlanToWatch}};

enum class SortKey { kUpdated, kTitle, kStatus, kScore, kProgress, kStartDate };

// Sorts entries in place. The latest change, the highest score, the most
// progress and the latest start come first; titles A to Z; statuses in
// progress first, planned last. Ties go by name.
//
//	>>> SortEntries(list, SortKey::kScore);
//	>>> list
//	{{"Sousou no Frieren" completed 28/28, score 10, again 1}, {"Odd Taxi" watching 5/13, score 8, started 2026-10-01}, {"Dandadan" planned 0/?}}
//	>>> SortEntries(list, SortKey::kTitle);
//	>>> list
//	{{"Dandadan" planned 0/?}, {"Odd Taxi" watching 5/13, score 8, started 2026-10-01}, {"Sousou no Frieren" completed 28/28, score 10, again 1}}
void SortEntries(std::vector<Entry>& entries, SortKey key);

// How many titles have the status.
//
//	>>> CountByStatus(list, WatchStatus::kWatching)
//	1
//	>>> CountByStatus(list, WatchStatus::kDropped)
//	0
[[nodiscard]] size_t CountByStatus(const std::vector<Entry>& list, WatchStatus status);

// The mean of the scores given, leaving out titles with none; 0 if none
// has one.
//
//	>>> AverageScore(list)
//	9
//	>>> AverageScore({})
//	0
[[nodiscard]] double AverageScore(const std::vector<Entry>& list);

// Episodes or chapters, all told.
//
//	>>> TotalProgress(list)
//	33
[[nodiscard]] int TotalProgress(const std::vector<Entry>& list);

// Volumes read, all told.
//
//	>>> TotalVolumes(list)
//	0
[[nodiscard]] int TotalVolumes(const std::vector<Entry>& list);

// Rewatches or rereads, all told.
//
//	>>> TotalRewatched(list)
//	1
[[nodiscard]] int TotalRewatched(const std::vector<Entry>& list);

// Days spent on the list, counting 24 minutes an episode and 5 a chapter.
//
//	>>> DaysSpent(list)
//	0.55
[[nodiscard]] double DaysSpent(const std::vector<Entry>& list);

}  // namespace catalist

#endif  // CATALIST_CORE_LISTS_HPP_
