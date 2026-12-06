// The input helpers menu/input.hpp declares. ReadChoice asks again until
// the answer is on the menu.

#include "menu/input.hpp"

#include <format>

#include "core/text.hpp"
#include "menu/output.hpp"

namespace catalist {

namespace {

// text without spaces, tabs or \r at either end.
std::string Trimmed(const std::string& text) {
	auto first = text.find_first_not_of(" \t\r");
	if (first == std::string::npos)
		return "";
	return text.substr(first, text.find_last_not_of(" \t\r") - first + 1);
}

}  // namespace

std::optional<std::string> ReadLine(const std::string& prompt) {
	std::cout << prompt << std::flush;
	std::string answer;
	if (not std::getline(std::cin, answer)) {
		std::cout << "\n";
		return std::nullopt;
	}
	return Trimmed(answer);
}

std::optional<std::string> AskText(const std::string& prompt) {
	auto answer = ReadLine(prompt);
	return answer and not answer->empty() ? answer : std::nullopt;
}

bool AskYes(App& app, const std::string& question) {
	auto answer = ReadLine(std::format("{} ({}/{}): ", question,
	                                   output::Paint("y", output::kPurple, app.color),
	                                   output::Paint("n", output::kPurple, app.color)));
	if (not answer)
		return false;
	std::string word = utf8::Lowercase(*answer);
	return word == "y" or word == "yes";
}

std::string Prompt(const App& app, const std::string& text) {
	return std::format("{} {}: ", output::Paint(">", output::kPink, app.color), text);
}

int ReadChoice(App& app, int highest) {
	while (true) {
		auto answer = ReadLine(Prompt(app, std::format("Enter choice [0-{}]", highest)));
		if (not answer)
			return 0;
		auto number = ParseTyped(*answer);
		if (number and *number <= highest)
			return *number;
		std::cout << std::format("{} Enter a number from 0 to {}.\n",
		                         output::Paint("!", output::kOrange, app.color), highest);
	}
}

void Pause(App& app) {
	(void)ReadLine(output::Paint("\nPress Enter to continue...", output::kGray, app.color));
}

}  // namespace catalist
