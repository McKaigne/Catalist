#ifndef CATALIST_SYSTEM_HPP_
#define CATALIST_SYSTEM_HPP_

#include <filesystem>
#include <optional>
#include <string>

#include "core/date.hpp"

namespace catalist {

// What the file holds. Nothing when it cannot be read, or is a folder.
//
//	>>> (void)WriteFile("notes.txt", "Odd Taxi\n");
//	>>> ReadFile("notes.txt")
//	"Odd Taxi\n"
//	>>> ReadFile("missing.txt")
//	std::nullopt
//	>>> ReadFile(".")
//	std::nullopt
[[nodiscard]] std::optional<std::string> ReadFile(const std::filesystem::path& file);

// Writes text to the file. It is written beside it and renamed over it, so
// a crash cannot leave half a file. False when it cannot be written.
//
//	>>> WriteFile("notes.txt", "Odd Taxi\n")
//	true
//	>>> WriteFile("no/such/folder/notes.txt", "")
//	false
[[nodiscard]] bool WriteFile(const std::filesystem::path& file, const std::string& text);

// path with a leading ~ made the home folder, as a shell would.
//
//	>>> ExpandHome("~/Downloads") == std::getenv("HOME") + std::string("/Downloads")
//	true
//	>>> ExpandHome("animelist.xml")
//	"animelist.xml"
//	>>> ExpandHome("~ana/list.xml")
//	"~ana/list.xml"
[[nodiscard]] std::string ExpandHome(const std::string& path);

// Now, in the local time zone.
//
//	>>> LocalTime().tm_year + 1900 >= 2026
//	true
[[nodiscard]] std::tm LocalTime();

// Whether a person is at a terminal: both the input and the output are
// one. False when either is a file or a pipe, as when the tests run it.
[[nodiscard]] bool IsInteractive();

// How wide the terminal is, or 0 when the output is not a terminal.
[[nodiscard]] int TerminalColumns();

}  // namespace catalist

#endif  // CATALIST_SYSTEM_HPP_
