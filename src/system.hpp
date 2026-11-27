#ifndef CATALIST_SYSTEM_HPP_
#define CATALIST_SYSTEM_HPP_

#include <filesystem>
#include <optional>
#include <string>

#include "core/date.hpp"

namespace catalist {

[[nodiscard]] std::optional<std::string> ReadFile(const std::filesystem::path& file);
[[nodiscard]] bool WriteFile(const std::filesystem::path& file, const std::string& text);
[[nodiscard]] std::string ExpandHome(const std::string& path);

[[nodiscard]] std::tm LocalTime();

[[nodiscard]] bool IsInteractive();
[[nodiscard]] int TerminalColumns();

}  // namespace catalist

#endif  // CATALIST_SYSTEM_HPP_
