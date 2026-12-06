// Turning titles into CSV rows and back, checking every field as it is
// read.

#include "storage/csv_codec.hpp"

#include <format>
#include <utility>

#include "core/text.hpp"

namespace catalist::csv_codec {

namespace {

constexpr size_t kFields = 17;

// Reads a date field into date. False when it holds something that is not
// a date; empty is no date.
bool ReadDate(const std::string& field, std::optional<IsoDate>& date) {
	date = IsoDate::Parse(field);
	return field.empty() or date.has_value();
}

// Reads a number field into number. False when it is not a whole number.
bool ReadNumber(const std::string& field, int& number) {
	std::optional<int> parsed = ParseNumber(field);
	if (not parsed)
		return false;
	number = *parsed;
	return true;
}

// Adds the record read so far to records, without a \r left by a Windows
// line ending, and starts the next one. An empty record is skipped.
void FinishRecord(std::vector<std::string>& records, std::string& record) {
	if (not record.empty() and record.back() == '\r')
		record.pop_back();
	if (not record.empty())
		records.push_back(record);
	record.clear();
}

}  // namespace

std::string EscapeField(const std::string& field) {
	if (field.find_first_of(",\"\n\r") == std::string::npos)
		return field;
	std::string escaped = "\"";
	for (char c : field) {
		if (c == '"')
			escaped += "\"\"";
		else
			escaped += c;
	}
	return escaped + "\"";
}

std::vector<std::string> SplitRecords(std::string_view text) {
	std::vector<std::string> records;
	std::string record;
	bool in_quotes = false;
	for (char c : text) {
		if (c == '"')
			in_quotes = not in_quotes;
		if (c == '\n' and not in_quotes)
			FinishRecord(records, record);
		else
			record += c;
	}
	FinishRecord(records, record);
	return records;
}

std::vector<std::string> SplitFields(std::string_view record) {
	std::vector<std::string> fields;
	std::string field;
	bool in_quotes = false;
	for (size_t i = 0; i < record.size(); ++i) {
		char c = record[i];
		bool escaped_quote =
		    in_quotes and c == '"' and i + 1 < record.size() and record[i + 1] == '"';
		if (escaped_quote) {
			field += '"';
			++i;
		} else if (c == '"') {
			in_quotes = not in_quotes;
		} else if (c == ',' and not in_quotes) {
			fields.push_back(std::move(field));
			field.clear();
		} else {
			field += c;
		}
	}
	fields.push_back(std::move(field));
	return fields;
}

std::optional<Entry> DecodeEntry(const std::vector<std::string>& fields) {
	if (fields.size() != kFields or (fields[1] != "anime" and fields[1] != "manga") or
	    fields[2].empty())
		return std::nullopt;
	auto status = ParseStatus(fields[4]);
	auto format = ParseMediaFormat(fields[16]);
	if (not status or not format)
		return std::nullopt;

	Entry row;
	row.type = fields[1] == "manga" ? MediaType::kManga : MediaType::kAnime;
	row.title = fields[2];
	row.english_title = fields[3];
	row.status = *status;
	row.format = *format;
	row.changed_at = fields[14];
	bool numbers = ReadNumber(fields[0], row.id) and ReadNumber(fields[5], row.score) and
	               ReadNumber(fields[6], row.progress) and
	               ReadNumber(fields[7], row.total_units) and ReadNumber(fields[8], row.volumes) and
	               ReadNumber(fields[9], row.total_volumes) and
	               ReadNumber(fields[10], row.rewatched) and ReadNumber(fields[15], row.mal_id);
	bool dates = ReadDate(fields[11], row.start_date) and ReadDate(fields[12], row.finish_date) and
	             ReadDate(fields[13], row.updated_at);
	if (not numbers or not dates or row.id == 0 or row.score > 10)
		return std::nullopt;
	return row;
}

std::vector<std::string> UpgradeFields(std::vector<std::string> fields, const std::string& header) {
	bool with_anilist = header == kHeaderWithAnilist and fields.size() == kFields + 1;
	bool without_format = header == kHeaderWithoutFormat and fields.size() == kFields;
	if (not with_anilist and not without_format)
		return fields;
	fields.erase(fields.begin() + 16);  // anilist_id
	if (without_format)
		fields.push_back("");
	return fields;
}

std::string EncodeEntry(const Entry& e) {
	return std::format("{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{},{}", e.id, TypeKey(e.type),
	                   EscapeField(e.title), EscapeField(e.english_title), StatusKey(e.status),
	                   e.score, e.progress, e.total_units, e.volumes, e.total_volumes, e.rewatched,
	                   FormatDate(e.start_date), FormatDate(e.finish_date),
	                   FormatDate(e.updated_at), e.changed_at, e.mal_id, MediaFormatKey(e.format));
}

}  // namespace catalist::csv_codec
