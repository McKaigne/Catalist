// The CSV format of catalist.csv: its header, and one title to a row and
// back, with quoting for commas. Used by storage/catalogue.cpp.

#ifndef CATALIST_STORAGE_CSV_CODEC_HPP_
#define CATALIST_STORAGE_CSV_CODEC_HPP_

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "core/entry.hpp"

namespace catalist {

inline constexpr const char* kHeader =
    "id,type,title,english_title,status,score,progress,total_units,volumes,total_volumes,"
    "rewatched,start_date,finish_date,updated_at,changed_at,mal_id,format";


// A field as CSV writes it: in quotes, with its quotes doubled, when it
// holds a comma, a quote or a line break.
std::string EscapeField(const std::string& field);

// The records of a CSV file: one a line, except that a line break inside
// quotes stays in its record. Blank lines and \r line ends are dropped.
std::vector<std::string> SplitRecords(std::string_view text);

// The fields of a record, unquoted.
std::vector<std::string> SplitFields(std::string_view record);

// The title a row holds. Nothing for a damaged row: the wrong number of
// fields, no title, an unknown type, a status ParseStatus does not know, a
// number or date that does not read, an id of 0 or a score over 10. A
// damaged file is then reported instead of being saved over.
std::optional<Entry> DecodeEntry(const std::vector<std::string>& fields);

// A title as a row of the CSV file, its fields in kHeader's order.
std::string EncodeEntry(const Entry& row);

}  // namespace catalist

#endif  // CATALIST_STORAGE_CSV_CODEC_HPP_
