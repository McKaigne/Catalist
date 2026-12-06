// The CSV format of catalist.csv: its header, and one title to a row and
// back, with quoting for commas. Used by storage/catalogue.cpp.

#ifndef CATALIST_STORAGE_CSV_CODEC_HPP_
#define CATALIST_STORAGE_CSV_CODEC_HPP_

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "core/entry.hpp"

namespace catalist::csv_codec {

inline constexpr const char* kHeader =
    "id,type,title,english_title,status,score,progress,total_units,volumes,total_volumes,"
    "rewatched,start_date,finish_date,updated_at,changed_at,mal_id,format";

// The headers older versions wrote: with an anilist_id column after mal_id,
// and the oldest without format. Such a file still loads.
inline constexpr const char* kHeaderWithAnilist =
    "id,type,title,english_title,status,score,progress,total_units,volumes,total_volumes,"
    "rewatched,start_date,finish_date,updated_at,changed_at,mal_id,anilist_id,format";
inline constexpr const char* kHeaderWithoutFormat =
    "id,type,title,english_title,status,score,progress,total_units,volumes,total_volumes,"
    "rewatched,start_date,finish_date,updated_at,changed_at,mal_id,anilist_id";

// A field as CSV writes it: in quotes, with its quotes doubled, when it
// holds a comma, a quote or a line break.
[[nodiscard]] std::string EscapeField(const std::string& field);

// The records of a CSV file: one a line, except that a line break inside
// quotes stays in its record. Blank lines and \r line ends are dropped.
[[nodiscard]] std::vector<std::string> SplitRecords(std::string_view text);

// The fields of a record, unquoted.
[[nodiscard]] std::vector<std::string> SplitFields(std::string_view record);

// The title a row holds. Nothing for a row that is not exactly what
// EncodeEntry writes, so a damaged file is reported instead of being saved
// over.
[[nodiscard]] std::optional<Entry> DecodeEntry(const std::vector<std::string>& fields);

// The fields of a row an older version wrote, in kHeader's layout: the
// anilist_id field dropped, and an empty format added when it had none.
[[nodiscard]] std::vector<std::string> UpgradeFields(std::vector<std::string> fields,
                                                     const std::string& header);

// A title as a row of the CSV file, its fields in kHeader's order.
[[nodiscard]] std::string EncodeEntry(const Entry& row);

}  // namespace catalist::csv_codec

#endif  // CATALIST_STORAGE_CSV_CODEC_HPP_
