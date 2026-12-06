// The list operations and the file loading and saving storage/catalogue.hpp
// declares. A damaged file is reported by row and never saved over.

#include "storage/catalogue.hpp"

#include <format>
#include <utility>

#include "core/text.hpp"
#include "storage/csv_codec.hpp"
#include "system.hpp"

namespace catalist {

namespace {

// The title with the id, or nullptr.
const Entry* FindById(const std::vector<Entry>& list, int id) {
	for (const auto& each : list)
		if (each.id == id)
			return &each;
	return nullptr;
}

// Whether the title or English title folds to folded.
bool NamedAs(const Entry& existing, const std::string& folded) {
	return utf8::Folded(existing.title) == folded or
	       (not existing.english_title.empty() and utf8::Folded(existing.english_title) == folded);
}

// One more than the highest id, or 1.
int NextId(const std::vector<Entry>& list) {
	int highest = 0;
	for (const auto& each : list)
		if (each.id > highest)
			highest = each.id;
	return highest + 1;
}

// Stamps the titles that are new or differ from the saved ones.
void StampChanged(std::vector<Entry>& list, const std::vector<Entry>& saved,
                  const std::string& stamp) {
	for (auto& each : list) {
		const Entry* was = FindById(saved, each.id);
		if (not was or not(*was == each))
			each.changed_at = stamp;
	}
}

}  // namespace

Catalogue::Catalogue(std::filesystem::path file) : file_(std::move(file)) {}

// The list of a type.
std::vector<Entry>& Catalogue::GetList(MediaType type) {
	return type == MediaType::kAnime ? anime_ : manga_;
}

const std::vector<Entry>& Catalogue::GetList(MediaType type) const {
	return type == MediaType::kAnime ? anime_ : manga_;
}

int Catalogue::AddEntry(Entry added) {
	auto& list = GetList(added.type);
	added.id = NextId(list);
	list.push_back(std::move(added));
	return list.back().id;
}

int Catalogue::ImportEntry(Entry incoming) {
	auto existing = FindImported(incoming);
	if (not existing)
		return AddEntry(std::move(incoming));
	UpdateEntry(MergeImported(*existing, incoming));
	return existing->id;
}

// By the MyAnimeList id, or else by name among the titles that have no id,
// such as those added by hand.
std::optional<Entry> Catalogue::FindImported(const Entry& incoming) const {
	if (auto found = FindByMalId(incoming.type, incoming.mal_id))
		return found;
	std::string name = utf8::Folded(incoming.title);
	for (const auto& existing : GetList(incoming.type))
		if (existing.mal_id == 0 and NamedAs(existing, name))
			return existing;
	return std::nullopt;
}

std::optional<Entry> Catalogue::FindByName(MediaType type, const std::string& name) const {
	std::string folded = utf8::Folded(name);
	for (const auto& existing : GetList(type))
		if (NamedAs(existing, folded))
			return existing;
	return std::nullopt;
}

const std::vector<Entry>& Catalogue::GetEntries(MediaType type) const {
	return GetList(type);
}

std::optional<Entry> Catalogue::GetById(MediaType type, int id) const {
	const Entry* found = FindById(GetList(type), id);
	return found ? std::optional<Entry>(*found) : std::nullopt;
}

std::optional<Entry> Catalogue::FindByMalId(MediaType type, int mal_id) const {
	if (mal_id > 0)
		for (const auto& existing : GetList(type))
			if (existing.mal_id == mal_id)
				return existing;
	return std::nullopt;
}

bool Catalogue::UpdateEntry(const Entry& changed) {
	for (auto& each : GetList(changed.type)) {
		if (each.id == changed.id) {
			each = changed;
			return true;
		}
	}
	return false;
}

bool Catalogue::RemoveEntry(MediaType type, int id) {
	auto& list = GetList(type);
	for (size_t i = 0; i < list.size(); ++i) {
		if (list[i].id == id) {
			list.erase(list.begin() + static_cast<long>(i));
			return true;
		}
	}
	return false;
}

bool Catalogue::Load(std::string& error) {
	anime_.clear();
	manga_.clear();
	savedAnime_.clear();
	savedManga_.clear();
	std::error_code ignored;
	if (not std::filesystem::exists(file_, ignored))
		return true;
	auto text = ReadFile(file_);
	if (not text) {
		error = std::format("cannot read {}", file_.string());
		return false;
	}

	auto records = csv_codec::SplitRecords(*text);
	if (records.empty() or
	    (records[0] != csv_codec::kHeader and records[0] != csv_codec::kHeaderWithAnilist and
	     records[0] != csv_codec::kHeaderWithoutFormat)) {
		error = std::format("{} is not a Catalist list, or was saved by an older version",
		                    file_.string());
		return false;
	}
	for (size_t i = 1; i < records.size(); ++i) {
		auto fields = csv_codec::UpgradeFields(csv_codec::SplitFields(records[i]), records[0]);
		auto row = csv_codec::DecodeEntry(fields);
		if (not row or FindById(GetList(row->type), row->id)) {
			error = std::format("{}: row {} is damaged; fix it or restore the file", file_.string(),
			                    i);
			return false;
		}
		GetList(row->type).push_back(*row);
	}
	savedAnime_ = anime_;
	savedManga_ = manga_;
	return true;
}

// Writes both lists to the file.
bool Catalogue::WriteCsv() const {
	std::string text = std::string(csv_codec::kHeader) + "\n";
	for (const auto* list : {&anime_, &manga_})
		for (const auto& row : *list)
			text += csv_codec::EncodeEntry(row) + "\n";
	return WriteFile(file_, text);
}

bool Catalogue::Save(const std::string& stamp) {
	if (anime_ == savedAnime_ and manga_ == savedManga_)
		return true;
	StampChanged(anime_, savedAnime_, stamp);
	StampChanged(manga_, savedManga_, stamp);
	if (not WriteCsv()) {
		anime_ = savedAnime_;
		manga_ = savedManga_;
		return false;
	}
	savedAnime_ = anime_;
	savedManga_ = manga_;
	return true;
}

}  // namespace catalist
