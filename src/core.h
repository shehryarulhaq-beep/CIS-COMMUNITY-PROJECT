// core.h
// ======================================================================
// THE CORE: all the logic of the program, in plain functions.
// It knows NOTHING about windows or Qt (only standard C++), so it can be
// tested on its own. The window (main.cpp) just calls these functions.
//
// The functions are listed here (the "menu"); the code is in core.cpp.
// The file is split into 6 numbered sections. Same order in core.cpp.
// ======================================================================
#ifndef CORE_H
#define CORE_H

#include <string>
#include <vector>

// ---------------------------------------------------------------------
// 1. DATA: a struct is a labelled box that groups related values.
// ---------------------------------------------------------------------
struct Event        { std::string id, title, date, time, venue, description; };
struct Resource     { std::string id, title, category, link, description; };
struct Team         { std::string id, name, domain, description, contact; };
struct Announcement { std::string id, title, date, content; };
struct Contact      { std::string name, role, email, details; };

// One bigger box holding every list, so we can pass ONE thing around.
struct AppData {
    std::vector<Event>        events;
    std::vector<Resource>     resources;
    std::vector<Team>         teams;
    std::vector<Announcement> announcements;
    std::vector<Contact>      contacts;
};

// ---------------------------------------------------------------------
// 2. TEXT HELPERS
// ---------------------------------------------------------------------
std::string trimText(const std::string& s);                              // "  hi \n" -> "hi"
std::string lowerText(const std::string& s);                             // "HeLLo"   -> "hello"
bool containsIgnoreCase(const std::string& text, const std::string& word);
bool isNotEmpty(const std::string& s);                                   // has a visible character?

// ---------------------------------------------------------------------
// 3. VALIDATION
// ---------------------------------------------------------------------
bool isValidDate(const std::string& date);   // "YYYY-MM-DD", and the day must exist (no 2026-02-31)
bool isValidTime(const std::string& time);   // "HH:MM", 24-hour

// ---------------------------------------------------------------------
// 4. CSV FILES (comma separated values)
// ---------------------------------------------------------------------
std::vector<std::string> splitCSV(const std::string& line);   // a,b,"c,d" -> ["a","b","c,d"]
std::string escapeCSV(const std::string& field);              // adds quotes only when needed

// Loads all five files from `dataFolder` (e.g. "data") into `data`.
// Every problem is added as text to `messages` (nothing is printed).
// Returns true only if ALL five files could be opened.
bool loadAllData(const std::string& dataFolder, AppData& data, std::vector<std::string>& messages);

// Adds one line at the end of the events file. Returns false if writing failed.
bool appendEventToFile(const std::string& path, const Event& e);

// Same as loadAllData but for ONE file (used by loadAllData and by the tests).
bool loadEvents(const std::string& path, std::vector<Event>& items, std::vector<std::string>& messages);

// ---------------------------------------------------------------------
// 5. SEARCH  (these RETURN the matches; they never print)
// ---------------------------------------------------------------------
std::vector<Event>        searchEvents(const std::vector<Event>& items, const std::string& word);
std::vector<Resource>     searchResources(const std::vector<Resource>& items, const std::string& word);
std::vector<Team>         searchTeams(const std::vector<Team>& items, const std::string& word);
std::vector<Announcement> searchAnnouncements(const std::vector<Announcement>& items, const std::string& word);
std::vector<Contact>      searchContacts(const std::vector<Contact>& items, const std::string& word);

// Resources of one category (ignoring case). The word "all" returns everything.
std::vector<Resource> filterResourcesByCategory(const std::vector<Resource>& items, const std::string& category);

// ---------------------------------------------------------------------
// 6. ADDING AN EVENT
// ---------------------------------------------------------------------
// Both return "" when everything is fine, otherwise a message explaining the problem.
std::string validateNewEvent(const Event& e, const std::vector<Event>& existing);
std::string addEvent(AppData& data, const std::string& csvPath, const Event& e);   // validate + save + add to the list

#endif
