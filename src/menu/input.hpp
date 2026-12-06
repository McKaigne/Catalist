// Reading what the user types, with validation: a line, a yes or no, a
// menu choice from 0 to the highest, a number. Used by the screens (add,
// list, menu, title, transfer.cpp) and menu/common.cpp.

#ifndef CATALIST_MENU_INPUT_HPP_
#define CATALIST_MENU_INPUT_HPP_

#include <optional>
#include <string>

#include "core/text.hpp"
#include "menu/app.hpp"

namespace catalist {

// A question as every screen asks it: a pink > in front and ": " after,
// as in "> Title (Enter to go back): ".
[[nodiscard]] std::string Prompt(const App& app, const std::string& text);

// Shows the prompt and reads a line, without the spaces around it. Nothing
// when the input has ended.
[[nodiscard]] std::optional<std::string> ReadLine(App& app, const std::string& prompt);

// Like ReadLine, but nothing on an empty answer too, which is how a prompt
// is left.
[[nodiscard]] std::optional<std::string> AskText(App& app, const std::string& prompt);

// Asks a yes or no question. Only y or yes, in any case, is yes.
[[nodiscard]] bool AskYes(App& app, const std::string& question);

// Asks until the answer is a number from 0 to `highest`. The end of the input
// counts as 0, so every menu can be left.
[[nodiscard]] int ReadChoice(App& app, int highest);

// Waits for Enter.
void Pause(App& app);

// A typed number. Typed numbers stop at six digits, so counts and their
// sums stay well inside an int and every count saved can be read back.
[[nodiscard]] inline std::optional<int> ParseTyped(const std::string& text) {
	return ParseNumber(text, 6);
}

}  // namespace catalist

#endif  // CATALIST_MENU_INPUT_HPP_
