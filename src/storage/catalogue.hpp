#ifndef CATALIST_STORAGE_CATALOGUE_HPP_
#define CATALIST_STORAGE_CATALOGUE_HPP_

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "core/entry.hpp"
#include "core/result.hpp"

namespace catalist {

// The anime and manga lists, and the CSV file they are kept in. Each
// example starts from this, with no file yet:
//
//	>>> Catalogue db("catalist.csv");
//	>>> db.AddEntry({.mal_id = 46102, .title = "Odd Taxi", .status = WatchStatus::kWatching});
//	>>> db.AddEntry({.title = "Dandadan", .status = WatchStatus::kPlanToWatch});

class Catalogue {
public:
	// Lists kept in file, empty until Load reads it.
	explicit Catalogue(std::filesystem::path file);

	// Adds a title to its list, and gives its id: one more than the highest.
	//
	//	>>> db.AddEntry({.title = "Kaiju No. 8"})
	//	3
	//	>>> db.AddEntry({.title = "Berserk", .type = MediaType::kManga})
	//	1
	int AddEntry(Entry added);

	// Adds an imported title, or merges it into the one it matches (see
	// FindImported and MergeImported). Gives its id.
	//
	//	>>> db.ImportEntry({.mal_id = 46102, .title = "Odd Taxi", .total_units = 13})
	//	1
	//	>>> db.GetById(MediaType::kAnime, 1)
	//	{"Odd Taxi" watching 0/13, id 1, mal 46102}
	//	>>> db.ImportEntry({.mal_id = 57334, .title = "Dandadan"})
	//	2
	//	>>> db.ImportEntry({.mal_id = 52991, .title = "Sousou no Frieren"})
	//	3
	int ImportEntry(Entry incoming);

	// The title an imported one is: by MyAnimeList id, or else by name among
	// the titles that have no id, such as those added by hand.
	//
	//	>>> db.FindImported({.mal_id = 46102, .title = "Odd Taxi (TV)"})
	//	{"Odd Taxi" watching 0/?, id 1, mal 46102}
	//	>>> db.FindImported({.mal_id = 57334, .title = "DANDADAN"})
	//	{"Dandadan" planned 0/?, id 2}
	//	>>> db.FindImported({.mal_id = 1, .title = "Cowboy Bebop"})
	//	std::nullopt
	[[nodiscard]] std::optional<Entry> FindImported(const Entry& incoming) const;

	// The list of a type, in the order the titles were added.
	//
	//	>>> db.GetEntries(MediaType::kAnime)
	//	{{"Odd Taxi" watching 0/?, id 1, mal 46102}, {"Dandadan" planned 0/?, id 2}}
	//	>>> db.GetEntries(MediaType::kManga)
	//	{}
	[[nodiscard]] const std::vector<Entry>& GetEntries(MediaType type) const;

	// The title with the id, if there is one.
	//
	//	>>> db.GetById(MediaType::kAnime, 2)
	//	{"Dandadan" planned 0/?, id 2}
	//	>>> db.GetById(MediaType::kAnime, 9)
	//	std::nullopt
	[[nodiscard]] std::optional<Entry> GetById(MediaType type, int id) const;

	// The title with the MyAnimeList id. 0 is no id, and matches nothing.
	//
	//	>>> db.FindByMalId(MediaType::kAnime, 46102)
	//	{"Odd Taxi" watching 0/?, id 1, mal 46102}
	//	>>> db.FindByMalId(MediaType::kAnime, 0)
	//	std::nullopt
	[[nodiscard]] std::optional<Entry> FindByMalId(MediaType type, int mal_id) const;

	// The title with the name or the English name, ignoring case and
	// punctuation.
	//
	//	>>> db.FindByName(MediaType::kAnime, "odd-taxi")
	//	{"Odd Taxi" watching 0/?, id 1, mal 46102}
	//	>>> db.FindByName(MediaType::kManga, "Odd Taxi")
	//	std::nullopt
	[[nodiscard]] std::optional<Entry> FindByName(MediaType type, const std::string& name) const;

	// Puts back a changed title, found by its type and id. False if it is gone.
	//
	//	>>> Entry taxi = *db.GetById(MediaType::kAnime, 1);
	//	>>> taxi.score = 9;
	//	>>> db.UpdateEntry(taxi)
	//	true
	//	>>> db.GetById(MediaType::kAnime, 1)
	//	{"Odd Taxi" watching 0/?, id 1, mal 46102, score 9}
	//	>>> db.UpdateEntry({.id = 9, .title = "Gone"})
	//	false
	bool UpdateEntry(const Entry& changed);

	// Takes a title out. False if it was not there.
	//
	//	>>> db.RemoveEntry(MediaType::kAnime, 1)
	//	true
	//	>>> db.RemoveEntry(MediaType::kAnime, 1)
	//	false
	//	>>> db.GetEntries(MediaType::kAnime)
	//	{{"Dandadan" planned 0/?, id 2}}
	bool RemoveEntry(MediaType type, int id);

	// The CSV file.
	//
	//	>>> db.file().string()
	//	"catalist.csv"
	[[nodiscard]] const std::filesystem::path& file() const { return file_; }

	// Reads the file, in place of the lists. False when there is no file yet.
	// Fails on a damaged file, naming the row.
	//
	//	>>> db.Load()
	//	false
	//	>>> db.GetEntries(MediaType::kAnime)
	//	{}
	//	>>> (void)WriteFile("catalist.csv", std::string(csv_codec::kHeader) + "\n1,anime,Odd Taxi\n");
	//	>>> db.Load()
	//	error "catalist.csv: row 1 is damaged; fix it or restore the file"
	[[nodiscard]] Result<bool> Load();

	// Writes the CSV, stamping each title changed since the last load or save.
	// When the write fails, the lists go back to what the file holds.
	//
	//	>>> db.Save("2026-10-20 21:30:00")
	//	true
	//	>>> std::cout << *ReadFile("catalist.csv");
	//	id,type,title,english_title,status,score,progress,total_units,volumes,total_volumes,rewatched,start_date,finish_date,updated_at,changed_at,mal_id,format
	//	1,anime,Odd Taxi,,watching,0,0,0,0,0,0,,,,2026-10-20 21:30:00,46102,
	//	2,anime,Dandadan,,planned,0,0,0,0,0,0,,,,2026-10-20 21:30:00,0,
	//	>>> db.Load()
	//	true
	//	>>> db.GetById(MediaType::kAnime, 2)
	//	{"Dandadan" planned 0/?, id 2, changed 2026-10-20 21:30:00}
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
