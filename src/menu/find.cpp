// The search match menu/find.hpp declares.

#include "menu/find.hpp"

#include "core/text.hpp"

namespace catalist {

namespace {

// Whether name, folded, holds every one of words.
bool HoldsAll(const std::string& name, const std::vector<std::string>& words) {
	std::string folded = utf8::Folded(name);
	for (const auto& word : words)
		if (not folded.contains(word))
			return false;
	return true;
}

}  // namespace

bool TitleHolds(const Entry& shown, const std::string& text) {
	std::vector<std::string> words = utf8::Words(text);
	return HoldsAll(shown.title, words) or
	       (not shown.english_title.empty() and HoldsAll(shown.english_title, words));
}

}  // namespace catalist
