#ifndef CATALIST_MENU_INPUT_HPP_
#define CATALIST_MENU_INPUT_HPP_

#include <optional>
#include <string>

#include "core/text.hpp"
#include "menu/app.hpp"

namespace catalist {

// Shows the prompt and reads a line, without the spaces around it. Nothing
// when the input has ended.
//
//	>>> catalist::test::Terminal t("  Odd Taxi  \n");
//	>>> ReadLine(t.app, "Title: ")
//	"Odd Taxi"
//	>>> ReadLine(t.app, "Title: ")
//	std::nullopt
//	>>> t.Printed()
//	"Title: Title: \n"
[[nodiscard]] std::optional<std::string> ReadLine(App& app, const std::string& prompt);

// Like ReadLine, but nothing on an empty answer too, which is how a prompt
// is left.
//
//	>>> catalist::test::Terminal t("\nDandadan\n");
//	>>> AskText(t.app, "Title: ")
//	std::nullopt
//	>>> AskText(t.app, "Title: ")
//	"Dandadan"
[[nodiscard]] std::optional<std::string> AskText(App& app, const std::string& prompt);

// Asks a yes or no question. Only y or yes, in any case, is yes.
//
//	>>> catalist::test::Terminal t("Y\nnope\n");
//	>>> AskYes(t.app, "Remove Odd Taxi?")
//	true
//	>>> AskYes(t.app, "Remove Odd Taxi?")
//	false
//	>>> AskYes(t.app, "Remove Odd Taxi?")
//	false
//	>>> t.Printed()
//	"Remove Odd Taxi? (y/n): Remove Odd Taxi? (y/n): Remove Odd Taxi? (y/n): \n"
[[nodiscard]] bool AskYes(App& app, const std::string& question);

// Asks until the answer is a number from 0 to `highest`. The end of the input
// counts as 0, so every menu can be left.
//
//	>>> catalist::test::Terminal t("9\nabc\n2\n");
//	>>> ReadChoice(t.app, 3)
//	2
//	>>> std::cout << t.Printed();
//	> Enter choice [0-3]: ! Enter a number from 0 to 3.
//	> Enter choice [0-3]: ! Enter a number from 0 to 3.
//	> Enter choice [0-3]:
//	>>> ReadChoice(t.app, 3)
//	0
[[nodiscard]] int ReadChoice(App& app, int highest);

// Waits for Enter.
//
//	>>> catalist::test::Terminal t("\n");
//	>>> Pause(t.app);
//	>>> t.Printed()
//	"\nPress Enter to continue..."
void Pause(App& app);

// A typed number. Typed numbers stop at six digits, so counts and their
// sums stay well inside an int and every count saved can be read back.
//
//	>>> ParseTyped("120")
//	120
//	>>> ParseTyped("1234567")
//	std::nullopt
//	>>> ParseTyped("12 ")
//	std::nullopt
[[nodiscard]] inline std::optional<int> ParseTyped(const std::string& text) {
	return ParseNumber(text, 6);
}

}  // namespace catalist

#endif  // CATALIST_MENU_INPUT_HPP_
