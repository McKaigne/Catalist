// Catalogue, both lists in memory: add, find, change and remove titles, and
// Load and Save catalist.csv. Used by main.cpp and menu/app.hpp.

#ifndef CATALIST_STORAGE_CATALOGUE_HPP_
#define CATALIST_STORAGE_CATALOGUE_HPP_

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "core/entry.hpp"

namespace catalist {

// The anime and manga lists, and the CSV file they are kept in.
class Catalogue {
public:
	// Lists kept in file, empty until Load reads it.
	explicit Catalogue(std::filesystem::path file);

	// Adds a title to its list, and gives its id: one more than the highest.
	int AddEntry(Entry added);

	// Adds an imported title, or merges it into the one it matches (see
	// FindImported and MergeImported). Gives its id.
	int ImportEntry(Entry incoming);

	// The title an imported one is: by MyAnimeList id, or else by name among
	// the titles that have no id, such as those added by hand.
	[[nodiscard]] std::optional<Entry> FindImported(const Entry& incoming) const;

	// The list of a type, in the order the titles were added.
	[[nodiscard]] const std::vector<Entry>& GetEntries(MediaType type) const;

	// The title with the id, if there is one.
	[[nodiscard]] std::optional<Entry> GetById(MediaType type, int id) const;

	// The title with the MyAnimeList id. 0 is no id, and matches nothing.
	[[nodiscard]] std::optional<Entry> FindByMalId(MediaType type, int mal_id) const;

	// The title with the name or the English name, ignoring case and
	// punctuation.
	[[nodiscard]] std::optional<Entry> FindByName(MediaType type, const std::string& name) const;

	// Puts back a changed title, found by its type and id. False if it is gone.
	bool UpdateEntry(const Entry& changed);

	// Takes a title out. False if it was not there.
	bool RemoveEntry(MediaType type, int id);

	// The CSV file.
	[[nodiscard]] const std::filesystem::path& file() const { return file_; }

	// Reads the file, in place of the lists. With no file yet the lists are
	// empty, which is not an error. False when the file cannot be read or is
	// damaged, with the reason, naming the row, in error.
	[[nodiscard]] bool Load(std::string& error);

	// Writes the CSV, stamping each title changed since the last load or save.
	// When the write fails, the lists go back to what the file holds.
	[[nodiscard]] bool Save(const std::string& stamp);

private:
	std::vector<Entry>& GetList(MediaType type);
	const std::vector<Entry>& GetList(MediaType type) const;
	[[nodiscard]] bool WriteCsv() const;

	std::filesystem::path file_;
	std::vector<Entry> anime_;
	std::vector<Entry> manga_;
	std::vector<Entry> savedAnime_;
	std::vector<Entry> savedManga_;
};

}  // namespace catalist

#endif  // CATALIST_STORAGE_CATALOGUE_HPP_
