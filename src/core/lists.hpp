// Whole lists: the six sorts, and the counts Stats shows (by status, mean
// score, episodes, volumes, rewatches, days spent). Used by menu/list.cpp and
// menu/menu.cpp.

#ifndef CATALIST_CORE_LISTS_HPP_
#define CATALIST_CORE_LISTS_HPP_

#include <cstddef>
#include <vector>

#include "core/entry.hpp"

namespace catalist {

// Sorting and counting a list.

enum class SortKey { kUpdated, kTitle, kStatus, kScore, kProgress, kStartDate };

// Sorts entries in place. The latest change, the highest score, the most
// progress and the latest start come first; titles A to Z; statuses in
// progress first, planned last. Ties go by name.
void SortEntries(std::vector<Entry>& entries, SortKey key);

// How many titles have the status.
[[nodiscard]] size_t CountByStatus(const std::vector<Entry>& list, WatchStatus status);

// The mean of the scores given, leaving out titles with none; 0 if none
// has one.
[[nodiscard]] double AverageScore(const std::vector<Entry>& list);

// Episodes or chapters, all told.
[[nodiscard]] int TotalProgress(const std::vector<Entry>& list);

// Volumes read, all told.
[[nodiscard]] int TotalVolumes(const std::vector<Entry>& list);

// Rewatches or rereads, all told.
[[nodiscard]] int TotalRewatched(const std::vector<Entry>& list);

// Days spent on the list, counting 24 minutes an episode and 5 a chapter.
[[nodiscard]] double DaysSpent(const std::vector<Entry>& list);

}  // namespace catalist

#endif  // CATALIST_CORE_LISTS_HPP_
