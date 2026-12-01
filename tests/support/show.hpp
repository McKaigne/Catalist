#ifndef CATALIST_TESTS_SUPPORT_SHOW_HPP_
#define CATALIST_TESTS_SUPPORT_SHOW_HPP_

// What the >>> examples in the headers need: Show writes a value the way the
// examples print it, and Terminal is an App whose typing is given and whose
// screen is kept. tests/examples checks every example with EXAMPLE.

#include <doctest/doctest.h>

#include <filesystem>
#include <format>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#include "core/date.hpp"
#include "core/entry.hpp"
#include "core/result.hpp"
#include "menu/app.hpp"
#include "storage/catalogue.hpp"
#include "support/test_support.hpp"

namespace catalist::test {

inline std::string Show(const std::string& text) {
	std::string shown = "\"";
	for (char c : text) {
		switch (c) {
			case '"':
				shown += "\\\"";
				break;
			case '\\':
				shown += "\\\\";
				break;
			case '\n':
				shown += "\\n";
				break;
			case '\t':
				shown += "\\t";
				break;
			case '\x1b':
				shown += "\\x1b";
				break;
			default:
				shown += c;
		}
	}
	return shown + "\"";
}
inline std::string Show(const char* text) {
	return text ? Show(std::string(text)) : "nullptr";
}
inline std::string Show(bool value) {
	return value ? "true" : "false";
}
inline std::string Show(int value) {
	return std::to_string(value);
}
inline std::string Show(size_t value) {
	return std::to_string(value);
}
inline std::string Show(char value) {
	return std::format("'{}'", value);
}
inline std::string Show(double value) {
	return std::format("{}", value);
}
inline std::string Show(const IsoDate& date) {
	return date.ToString();
}
inline std::string Show(WatchStatus status) {
	switch (status) {
		case WatchStatus::kWatching:
			return "WatchStatus::kWatching";
		case WatchStatus::kCompleted:
			return "WatchStatus::kCompleted";
		case WatchStatus::kOnHold:
			return "WatchStatus::kOnHold";
		case WatchStatus::kDropped:
			return "WatchStatus::kDropped";
		case WatchStatus::kPlanToWatch:
			return "WatchStatus::kPlanToWatch";
		case WatchStatus::kRewatching:
			return "WatchStatus::kRewatching";
	}
	return "?";
}
inline std::string Show(MediaFormat format) {
	switch (format) {
		case MediaFormat::kUnknown:
			return "MediaFormat::kUnknown";
		case MediaFormat::kTv:
			return "MediaFormat::kTv";
		case MediaFormat::kTvShort:
			return "MediaFormat::kTvShort";
		case MediaFormat::kTvSpecial:
			return "MediaFormat::kTvSpecial";
		case MediaFormat::kMovie:
			return "MediaFormat::kMovie";
		case MediaFormat::kSpecial:
			return "MediaFormat::kSpecial";
		case MediaFormat::kOva:
			return "MediaFormat::kOva";
		case MediaFormat::kOna:
			return "MediaFormat::kOna";
		case MediaFormat::kMusic:
			return "MediaFormat::kMusic";
	}
	return "?";
}

// A title in brief: what it is called and what has been set on it.
inline std::string Show(const Entry& e) {
	std::string shown = std::format("{{{} {} {}", Show(DisplayName(e)), StatusKey(e.status),
	                                e.total_units > 0 ? std::format("{}/{}", e.progress, e.total_units)
	                                                  : std::format("{}/?", e.progress));
	if (e.id > 0)
		shown += std::format(", id {}", e.id);
	if (e.mal_id > 0)
		shown += std::format(", mal {}", e.mal_id);
	if (e.score > 0)
		shown += std::format(", score {}", e.score);
	if (e.volumes > 0 or e.total_volumes > 0)
		shown += std::format(", volumes {}/{}", e.volumes, e.total_volumes);
	if (e.rewatched > 0)
		shown += std::format(", again {}", e.rewatched);
	if (e.format != MediaFormat::kUnknown)
		shown += ", " + MediaFormatLabel(e.format);
	if (e.start_date)
		shown += ", started " + e.start_date->ToString();
	if (e.finish_date)
		shown += ", finished " + e.finish_date->ToString();
	if (e.updated_at)
		shown += ", updated " + e.updated_at->ToString();
	if (not e.changed_at.empty())
		shown += ", changed " + e.changed_at;
	return shown + "}";
}

template <typename T>
std::string Show(const std::optional<T>& value) {
	return value ? Show(*value) : "std::nullopt";
}

template <typename T>
std::string Show(const std::vector<T>& values) {
	std::string shown = "{";
	for (size_t i = 0; i < values.size(); ++i)
		shown += (i > 0 ? ", " : "") + Show(values[i]);
	return shown + "}";
}

template <typename T>
std::string Show(const Result<T>& result) {
	return result ? Show(*result) : "error " + Show(result.error());
}

// An App on a list in the working folder, given what the user types.
struct Terminal {
	explicit Terminal(const std::string& typed = "") : in(typed) { (void)db.Load(); }

	// What was printed since the last call.
	std::string Printed() {
		std::string text = out.str();
		out.str("");
		return text;
	}

	Catalogue db{"catalist.csv"};
	std::istringstream in;
	std::ostringstream out;
	App app{db, in, out, TestClock};
};

// Runs each example in a fresh folder, so a list it saves is its own.
struct InTempDir : TempDirFixture {
	InTempDir() : previous(std::filesystem::current_path()) {
		std::filesystem::current_path(TempDir());
	}
	~InTempDir() { std::filesystem::current_path(previous); }

	std::filesystem::path previous;
};

}  // namespace catalist::test

// EXAMPLE checks that an example prints what its comment says it does.
#define EXAMPLE(value, shown) CHECK(::catalist::test::Show(value) == (shown))
#define EXAMPLE_PRINTS(text, printed) CHECK(std::string(text) == (printed))
// PROBE prints it instead, for writing the comment.
#define PROBE(id, value) std::cerr << "\x1e" << (id) << "\x1f" << ::catalist::test::Show(value)
#define PROBE_PRINTS(id, text) std::cerr << "\x1e" << (id) << "\x1f" << std::string(text)

#endif  // CATALIST_TESTS_SUPPORT_SHOW_HPP_
