// The file, clock and terminal calls system.hpp declares. A file is written
// to a .tmp copy first and renamed, so a crash never leaves half a file.

#include "system.hpp"

#include <sys/ioctl.h>
#include <unistd.h>

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iterator>

namespace catalist {

std::optional<std::string> ReadFile(const std::filesystem::path& file) {
	// A directory opens as a stream on Linux but throws when read.
	std::error_code ec;
	if (std::filesystem::is_directory(file, ec))
		return std::nullopt;
	std::ifstream stream(file, std::ios::binary);
	if (not stream.is_open())
		return std::nullopt;
	return std::string((std::istreambuf_iterator<char>(stream)), std::istreambuf_iterator<char>());
}

bool WriteFile(const std::filesystem::path& file, const std::string& text) {
	// Written beside it and renamed, so a crash cannot leave half a file.
	auto partial = file;
	partial += ".tmp";
	std::ofstream stream(partial, std::ios::binary | std::ios::trunc);
	stream << text;
	stream.close();
	std::error_code ec;
	if (stream.good())
		std::filesystem::rename(partial, file, ec);
	if (stream.good() and not ec)
		return true;
	std::filesystem::remove(partial, ec);
	return false;
}

std::string ExpandHome(const std::string& path) {
	const char* home = std::getenv("HOME");
	bool tilde = path == "~" or path.starts_with("~/");
	return tilde and home ? home + path.substr(1) : path;
}

std::tm LocalTime() {
	std::time_t seconds = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
	std::tm local{};
	localtime_r(&seconds, &local);
	return local;
}

bool IsInteractive() {
	return isatty(STDIN_FILENO) and isatty(STDOUT_FILENO);
}

int TerminalColumns() {
	winsize window{};
	if (not isatty(STDOUT_FILENO) or ioctl(STDOUT_FILENO, TIOCGWINSZ, &window) != 0)
		return 0;
	return window.ws_col;
}

}  // namespace catalist
