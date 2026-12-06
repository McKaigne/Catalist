// What talks to the operating system: reading and writing files, the home
// folder, the local time and the terminal. Used by main.cpp,
// storage/catalogue.cpp and menu/transfer.cpp.

#ifndef CATALIST_SYSTEM_HPP_
#define CATALIST_SYSTEM_HPP_

#include <filesystem>
#include <optional>
#include <string>

#include "core/date.hpp"

namespace catalist {

// What the file holds. Nothing when it cannot be read, or is a folder.
[[nodiscard]] std::optional<std::string> ReadFile(const std::filesystem::path& file);

// Writes text to the file. It is written beside it and renamed over it, so
// a crash cannot leave half a file. False when it cannot be written.
[[nodiscard]] bool WriteFile(const std::filesystem::path& file, const std::string& text);

// path with a leading ~ made the home folder, as a shell would.
[[nodiscard]] std::string ExpandHome(const std::string& path);

// Now, in the local time zone.
[[nodiscard]] std::tm LocalTime();

// Whether a person is at a terminal: both the input and the output are
// one. False when either is a file or a pipe, as when the tests run it.
[[nodiscard]] bool IsInteractive();

// How wide the terminal is, or 0 when the output is not a terminal.
[[nodiscard]] int TerminalColumns();

}  // namespace catalist

#endif  // CATALIST_SYSTEM_HPP_
