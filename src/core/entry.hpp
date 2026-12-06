// Entry, one anime or manga title, with its type, status and format, and
// the rules for changing it: progress, status, score, dates and imports.
// The base of the program: core, menu and storage all include it.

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
[[nodiscard]] std::string StatusLabel(WatchStatus status, MediaType type);

// How a status is written in the CSV file.
[[nodiscard]] std::string StatusKey(WatchStatus status);

// The status a word names, in any case: a CSV key, a label, or how
// MyAnimeList writes it, as a word or as its number (1 Watching,
// 2 Completed, 3 On Hold, 4 Dropped, 5 or 6 Plan to Watch).
[[nodiscard]] std::optional<WatchStatus> ParseStatus(const std::string& str);

// How a format is written on screen; "-" when it is not known.
[[nodiscard]] std::string MediaFormatLabel(MediaFormat format);

// How a format is written in the CSV file; empty when it is not known.
[[nodiscard]] std::string MediaFormatKey(MediaFormat format);

// The format a CSV key names. Only the keys MediaFormatKey writes count.
[[nodiscard]] std::optional<MediaFormat> ParseMediaFormat(const std::string& key);

// "Anime" or "Manga", as a heading says it.
std::string TypeToString(MediaType type);

// "anime" or "manga", as the CSV file and sentences say it.
[[nodiscard]] std::string TypeKey(MediaType type);

// The English title when there is one, else the title.
[[nodiscard]] const std::string& DisplayName(const Entry& shown);

// YYYY-MM-DD, or empty for no date, as the CSV file holds it.
[[nodiscard]] std::string FormatDate(const std::optional<IsoDate>& date);

}  // namespace catalist

namespace catalist {

// Changing a title. Each function takes a copy and gives back the changed
// one; those given today set updated_at to it when anything changed.

// Whether the title is at its total. With no total it never is.
[[nodiscard]] bool AtTotal(const Entry& target);

// Why the title cannot take the status, or nothing when it can: a
// completed title is started again by rewatching it, and only a completed
// one can be.
[[nodiscard]] std::optional<std::string> StatusRefusal(const Entry& target, WatchStatus status);

// Progress moved by delta, never below 0 or past the total. Reaching the
// total completes the title; starting a planned or paused one sets it
// watching; going back from completed sets it watching again.
[[nodiscard]] Entry StepProgress(Entry target, int delta, const IsoDate& today);

// The status changed, with the dates and progress it brings: completing
// sets the finish date and fills the progress, and a rewatch that is
// planned, put on hold or dropped goes back to completed.
[[nodiscard]] Entry SetStatus(Entry target, WatchStatus status, const IsoDate& today);

// The score set, from 0 for none to 10.
[[nodiscard]] Entry SetScore(Entry target, int score, const IsoDate& today);

// The counts a user sets by typing a number.
enum class CountField { kProgress, kTotalUnits, kVolumes };

// The count field names.
[[nodiscard]] int CountOf(const Entry& target, CountField field);

// A count set. Progress moves as StepProgress moves it; a new total
// brings the progress down to it; volumes stop at the total volumes.
[[nodiscard]] Entry SetCount(Entry target, CountField field, int value, const IsoDate& today);

// The name shown changed, kept as the English title so the original stays.
[[nodiscard]] Entry SetTitle(Entry target, const std::string& title, const IsoDate& today);

// The start date set, or cleared with std::nullopt.
[[nodiscard]] Entry SetStartDate(Entry target, std::optional<IsoDate> day, const IsoDate& today);

// The finish date set, or cleared with std::nullopt.
[[nodiscard]] Entry SetFinishDate(Entry target, std::optional<IsoDate> day, const IsoDate& today);

// An imported copy of a title merged into yours: it brings the totals,
// the MyAnimeList id and the format, and fills in what yours has left
// empty. Your status and anything you set stay.
[[nodiscard]] Entry MergeImported(Entry existing, const Entry& incoming);

// An imported copy of a title taken over yours, for when the user chose the
// file's: its status, counts and dates win wherever it has them.
[[nodiscard]] Entry TakeImported(Entry existing, const Entry& incoming);

}  // namespace catalist

#endif  // CATALIST_CORE_ENTRY_HPP_
