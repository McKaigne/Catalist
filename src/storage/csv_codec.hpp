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

// A field as CSV writes it: in quotes, with its quotes doubled, when it
// holds a comma, a quote or a line break.
//
//	>>> EscapeField("Odd Taxi")
//	"Odd Taxi"
//	>>> EscapeField("Love, Chunibyo & Other Delusions")
//	"\"Love, Chunibyo & Other Delusions\""
//	>>> EscapeField("\"Oshi no Ko\"")
//	"\"\"\"Oshi no Ko\"\"\""
[[nodiscard]] std::string EscapeField(const std::string& field);

// The records of a CSV file: one a line, except that a line break inside
// quotes stays in its record. Blank lines and \r line ends are dropped.
//
//	>>> SplitRecords("1,a\r\n\n2,b\n")
//	{"1,a", "2,b"}
//	>>> SplitRecords("1,\"two\nlines\"\n2,b")
//	{"1,\"two\nlines\"", "2,b"}
[[nodiscard]] std::vector<std::string> SplitRecords(std::string_view text);

// The fields of a record, unquoted.
//
//	>>> SplitFields("1,anime,\"Love, Chunibyo\",")
//	{"1", "anime", "Love, Chunibyo", ""}
//	>>> SplitFields("\"say \"\"hi\"\"\"")
//	{"say \"hi\""}
[[nodiscard]] std::vector<std::string> SplitFields(std::string_view record);

// The title a row holds. Nothing for a row that is not exactly what
// EncodeEntry writes, so a damaged file is reported instead of being saved
// over.
//
//	>>> DecodeEntry(SplitFields("1,anime,Odd Taxi,,watching,8,5,13,0,0,0,2026-10-01,,"
//	...                          "2026-10-20,2026-10-20 21:30:00,46102,tv"))
//	{"Odd Taxi" watching 5/13, id 1, mal 46102, score 8, TV, started 2026-10-01, updated 2026-10-20, changed 2026-10-20 21:30:00}
//	>>> DecodeEntry(SplitFields("1,anime,Odd Taxi"))
//	std::nullopt
//	>>> DecodeEntry(SplitFields("1,anime,Odd Taxi,,watching,11,5,13,0,0,0,,,,,0,"))
//	std::nullopt
[[nodiscard]] std::optional<Entry> DecodeEntry(const std::vector<std::string>& fields);

// A title as a row of the CSV file, its fields in kHeader's order.
//
//	>>> EncodeEntry(Entry{.id = 1, .mal_id = 46102, .title = "Odd Taxi", .score = 8, .progress = 5,
//	...                   .total_units = 13, .format = MediaFormat::kTv})
//	"1,anime,Odd Taxi,,watching,8,5,13,0,0,0,,,,,46102,tv"
[[nodiscard]] std::string EncodeEntry(const Entry& row);

}  // namespace catalist::csv_codec

#endif  // CATALIST_STORAGE_CSV_CODEC_HPP_
