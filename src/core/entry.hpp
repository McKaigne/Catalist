#ifndef CATALIST_CORE_ENTRY_HPP_
#define CATALIST_CORE_ENTRY_HPP_

#include <optional>
#include <string>

#include "core/date.hpp"

namespace catalist {

enum class MediaType { kAnime, kManga };

enum class WatchStatus { kWatching, kCompleted, kOnHold, kDropped, kPlanToWatch, kRewatching };

// How an anime was released. MyAnimeList XML gives it; it gives none for manga.
enum class MediaFormat {
	kUnknown,
	kTv,
	kTvShort,
	kTvSpecial,
	kMovie,
	kSpecial,
	kOva,
	kOna,
	kMusic
};

struct Entry {
	int id = 0;
	int mal_id = 0;
	std::string title;
	std::string english_title;
	MediaType type = MediaType::kAnime;
	WatchStatus status = WatchStatus::kWatching;
	int score = 0;
	int progress = 0;
	int total_units = 0;
	int volumes = 0;
	int total_volumes = 0;
	int rewatched = 0;
	MediaFormat format = MediaFormat::kUnknown;
	std::optional<IsoDate> start_date;
	std::optional<IsoDate> finish_date;
	std::optional<IsoDate> updated_at;
	std::string changed_at;

	bool operator==(const Entry&) const = default;
};

// How a status is written on screen, in the words of anime or of manga.
//
//	>>> StatusLabel(WatchStatus::kWatching, MediaType::kAnime)
//	"Watching"
//	>>> StatusLabel(WatchStatus::kWatching, MediaType::kManga)
//	"Reading"
//	>>> StatusLabel(WatchStatus::kOnHold, MediaType::kManga)
//	"On Hold"
[[nodiscard]] std::string StatusLabel(WatchStatus status, MediaType type);

// How a status is written in the CSV file.
//
//	>>> StatusKey(WatchStatus::kOnHold)
//	"on-hold"
//	>>> StatusKey(WatchStatus::kPlanToWatch)
//	"planned"
[[nodiscard]] std::string StatusKey(WatchStatus status);

// The status a word names, in any case: a CSV key, a label, or how
// MyAnimeList writes it.
//
//	>>> ParseStatus("Plan to Read")
//	WatchStatus::kPlanToWatch
//	>>> ParseStatus("REPEATING")
//	WatchStatus::kRewatching
//	>>> ParseStatus("on hold")
//	WatchStatus::kOnHold
//	>>> ParseStatus("ptw")
//	std::nullopt
[[nodiscard]] std::optional<WatchStatus> ParseStatus(const std::string& str);

// How a format is written on screen; "-" when it is not known.
//
//	>>> MediaFormatLabel(MediaFormat::kOva)
//	"OVA"
//	>>> MediaFormatLabel(MediaFormat::kUnknown)
//	"-"
[[nodiscard]] std::string MediaFormatLabel(MediaFormat format);

// How a format is written in the CSV file; empty when it is not known.
//
//	>>> MediaFormatKey(MediaFormat::kTvShort)
//	"tv-short"
//	>>> MediaFormatKey(MediaFormat::kUnknown)
//	""
[[nodiscard]] std::string MediaFormatKey(MediaFormat format);

// The format a CSV key names. Only the keys MediaFormatKey writes count.
//
//	>>> ParseMediaFormat("movie")
//	MediaFormat::kMovie
//	>>> ParseMediaFormat("")
//	MediaFormat::kUnknown
//	>>> ParseMediaFormat("Movie")
//	std::nullopt
[[nodiscard]] std::optional<MediaFormat> ParseMediaFormat(const std::string& key);

// "Anime" or "Manga", as a heading says it.
//
//	>>> TypeToString(MediaType::kManga)
//	"Manga"
std::string TypeToString(MediaType type);

// "anime" or "manga", as the CSV file and sentences say it.
//
//	>>> TypeKey(MediaType::kManga)
//	"manga"
[[nodiscard]] std::string TypeKey(MediaType type);

// The English title when there is one, else the title.
//
//	>>> DisplayName(Entry{.title = "Shingeki no Kyojin", .english_title = "Attack on Titan"})
//	"Attack on Titan"
//	>>> DisplayName(Entry{.title = "Dandadan"})
//	"Dandadan"
[[nodiscard]] const std::string& DisplayName(const Entry& shown);

// YYYY-MM-DD, or empty for no date, as the CSV file holds it.
//
//	>>> FormatDate(IsoDate::Parse("2026-10-20"))
//	"2026-10-20"
//	>>> FormatDate(std::nullopt)
//	""
[[nodiscard]] std::string FormatDate(const std::optional<IsoDate>& date);

}  // namespace catalist

namespace catalist {

// Changing a title. Each function takes a copy and gives back the changed
// one; those given today set updated_at to it when anything changed. The
// examples start from these:
//
//	>>> IsoDate today = *IsoDate::Parse("2026-10-20");
//	>>> Entry taxi{.title = "Odd Taxi", .status = WatchStatus::kWatching, .progress = 12,
//	...            .total_units = 13, .start_date = IsoDate::Parse("2026-10-01")};
//	>>> Entry frieren{.title = "Sousou no Frieren", .english_title = "Frieren: Beyond Journey's End",
//	...               .status = WatchStatus::kCompleted, .score = 10, .progress = 28,
//	...               .total_units = 28, .finish_date = IsoDate::Parse("2024-03-22")};
//	>>> Entry dandadan{.title = "Dandadan", .status = WatchStatus::kPlanToWatch, .total_units = 12};

// Whether the title is at its total. With no total it never is.
//
//	>>> AtTotal(taxi)
//	false
//	>>> AtTotal(frieren)
//	true
//	>>> AtTotal(Entry{.progress = 1100})
//	false
[[nodiscard]] bool AtTotal(const Entry& target);

// Why the title cannot take the status, or nothing when it can: a
// completed title is started again by rewatching it, and only a completed
// one can be.
//
//	>>> StatusRefusal(frieren, WatchStatus::kWatching)
//	"Frieren: Beyond Journey's End is completed; choose Rewatching to start it again"
//	>>> StatusRefusal(taxi, WatchStatus::kRewatching)
//	"Odd Taxi is not completed; choose Watching to carry on"
//	>>> StatusRefusal(taxi, WatchStatus::kDropped)
//	std::nullopt
[[nodiscard]] std::optional<std::string> StatusRefusal(const Entry& target, WatchStatus status);

// Progress moved by delta, never below 0 or past the total. Reaching the
// total completes the title; starting a planned or paused one sets it
// watching; going back from completed sets it watching again.
//
//	>>> StepProgress(taxi, 1, today)
//	{"Odd Taxi" completed 13/13, started 2026-10-01, finished 2026-10-20, updated 2026-10-20}
//	>>> StepProgress(taxi, -1, today)
//	{"Odd Taxi" watching 11/13, started 2026-10-01, updated 2026-10-20}
//	>>> StepProgress(dandadan, 1, today)
//	{"Dandadan" watching 1/12, started 2026-10-20, updated 2026-10-20}
//	>>> StepProgress(frieren, 1, today) == frieren
//	true
[[nodiscard]] Entry StepProgress(Entry target, int delta, const IsoDate& today);

// The status changed, with the dates and progress it brings: completing
// sets the finish date and fills the progress, and a rewatch that is
// planned, put on hold or dropped goes back to completed.
//
//	>>> SetStatus(taxi, WatchStatus::kCompleted, today)
//	{"Odd Taxi" completed 13/13, started 2026-10-01, finished 2026-10-20, updated 2026-10-20}
//	>>> SetStatus(dandadan, WatchStatus::kWatching, today)
//	{"Dandadan" watching 0/12, started 2026-10-20, updated 2026-10-20}
//	>>> Entry again = SetStatus(frieren, WatchStatus::kRewatching, today);
//	>>> again
//	{"Frieren: Beyond Journey's End" rewatching 0/28, score 10, started 2026-10-20, finished 2024-03-22, updated 2026-10-20}
//	>>> SetStatus(again, WatchStatus::kDropped, today)
//	{"Frieren: Beyond Journey's End" completed 28/28, score 10, started 2026-10-20, finished 2024-03-22, updated 2026-10-20}
[[nodiscard]] Entry SetStatus(Entry target, WatchStatus status, const IsoDate& today);

// The score set, from 0 for none to 10.
//
//	>>> SetScore(taxi, 8, today)
//	{"Odd Taxi" watching 12/13, score 8, started 2026-10-01, updated 2026-10-20}
//	>>> SetScore(taxi, 15, today).score
//	10
[[nodiscard]] Entry SetScore(Entry target, int score, const IsoDate& today);

// The counts a user sets by typing a number.
enum class CountField { kProgress, kTotalUnits, kVolumes };

// The count field names.
//
//	>>> CountOf(taxi, CountField::kTotalUnits)
//	13
[[nodiscard]] int CountOf(const Entry& target, CountField field);

// A count set. Progress moves as StepProgress moves it; a new total
// brings the progress down to it; volumes stop at the total volumes.
//
//	>>> SetCount(taxi, CountField::kProgress, 13, today)
//	{"Odd Taxi" completed 13/13, started 2026-10-01, finished 2026-10-20, updated 2026-10-20}
//	>>> SetCount(taxi, CountField::kTotalUnits, 10, today)
//	{"Odd Taxi" watching 10/10, started 2026-10-01, updated 2026-10-20}
//	>>> Entry berserk{.title = "Berserk", .type = MediaType::kManga, .volumes = 41, .total_volumes = 42};
//	>>> SetCount(berserk, CountField::kVolumes, 50, today).volumes
//	42
[[nodiscard]] Entry SetCount(Entry target, CountField field, int value, const IsoDate& today);

// The name shown changed, kept as the English title so the original stays.
//
//	>>> SetTitle(dandadan, "DAN DA DAN", today)
//	{"DAN DA DAN" planned 0/12, updated 2026-10-20}
//	>>> SetTitle(dandadan, "Dandadan", today) == dandadan
//	true
[[nodiscard]] Entry SetTitle(Entry target, const std::string& title, const IsoDate& today);

// The start date set, or cleared with std::nullopt.
//
//	>>> SetStartDate(taxi, IsoDate::Parse("2026-09-28"), today)
//	{"Odd Taxi" watching 12/13, started 2026-09-28, updated 2026-10-20}
//	>>> SetStartDate(taxi, std::nullopt, today)
//	{"Odd Taxi" watching 12/13, updated 2026-10-20}
[[nodiscard]] Entry SetStartDate(Entry target, std::optional<IsoDate> day, const IsoDate& today);

// The finish date set, or cleared with std::nullopt.
//
//	>>> SetFinishDate(frieren, IsoDate::Parse("2024-03-23"), today)
//	{"Frieren: Beyond Journey's End" completed 28/28, score 10, finished 2024-03-23, updated 2026-10-20}
[[nodiscard]] Entry SetFinishDate(Entry target, std::optional<IsoDate> day, const IsoDate& today);

// An imported copy of a title merged into yours: it brings the totals,
// the MyAnimeList id and the format, and fills in what yours has left
// empty. Your status and anything you set stay.
//
//	>>> Entry file{.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kCompleted,
//	...           .score = 9, .progress = 13, .total_units = 13, .format = MediaFormat::kTv};
//	>>> MergeImported(taxi, file)
//	{"Odd Taxi" watching 12/13, mal 46102, score 9, TV, started 2026-10-01}
[[nodiscard]] Entry MergeImported(Entry existing, const Entry& incoming);

// An imported copy of a title taken over yours, for when the user chose the
// file's: its status, counts and dates win wherever it has them.
//
//	>>> Entry file{.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kCompleted,
//	...           .score = 9, .progress = 13, .total_units = 13, .format = MediaFormat::kTv};
//	>>> TakeImported(taxi, file)
//	{"Odd Taxi" completed 13/13, mal 46102, score 9, TV, started 2026-10-01}
[[nodiscard]] Entry TakeImported(Entry existing, const Entry& incoming);

}  // namespace catalist

#endif  // CATALIST_CORE_ENTRY_HPP_
