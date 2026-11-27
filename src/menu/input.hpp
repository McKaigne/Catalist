#ifndef CATALIST_MENU_INPUT_HPP_
#define CATALIST_MENU_INPUT_HPP_

#include <optional>
#include <string>

#include "core/text.hpp"
#include "menu/app.hpp"

namespace catalist {

// Nothing when the input has ended.
[[nodiscard]] std::optional<std::string> ReadLine(App& app, const std::string& prompt);
// Nothing on an empty answer too, which is how a prompt is left.
[[nodiscard]] std::optional<std::string> AskText(App& app, const std::string& prompt);
[[nodiscard]] bool AskYes(App& app, const std::string& question);
// Asks until the answer is a number from 0 to `highest`. The end of the input
// counts as 0, so every menu can be left.
[[nodiscard]] int ReadChoice(App& app, int highest);
void Pause(App& app);
// Typed numbers stop at six digits, so counts and their sums stay well inside
// an int and every count saved can be read back.
[[nodiscard]] inline std::optional<int> ParseTyped(const std::string& text) {
	return ParseNumber(text, 6);
}

}  // namespace catalist

#endif  // CATALIST_MENU_INPUT_HPP_
