// core.cpp: the code for everything declared in core.h (same 6 sections, same order).
#include "core.h"

#include <cctype>
#include <fstream>

using namespace std;

// ======================================================================
// 2. TEXT HELPERS
// ======================================================================

string trimText(const string& s) {
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

string lowerText(const string& s) {
    string result = s;
    for (size_t i = 0; i < result.length(); i++)
        result[i] = (char)tolower((unsigned char)result[i]);
    return result;
}

bool containsIgnoreCase(const string& text, const string& word) {
    return lowerText(text).find(lowerText(word)) != string::npos;
}

bool isNotEmpty(const string& s) {
    return trimText(s) != "";
}

// ======================================================================
// 3. VALIDATION
// ======================================================================

static bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static int daysInMonth(int year, int month) {
    switch (month) {
        case 4: case 6: case 9: case 11: return 30;
        case 2: return isLeapYear(year) ? 29 : 28;
        default: return 31;
    }
}

bool isValidDate(const string& date) {
    // Shape must be exactly: 4 digits - 2 digits - 2 digits
    if (date.length() != 10 || date[4] != '-' || date[7] != '-') return false;
    for (int i = 0; i < 10; i++)
        if (i != 4 && i != 7 && !isdigit((unsigned char)date[i])) return false;

    int year  = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day   = stoi(date.substr(8, 2));

    if (month < 1 || month > 12) return false;
    return day >= 1 && day <= daysInMonth(year, month);
}

bool isValidTime(const string& time) {
    // Shape must be exactly: 2 digits : 2 digits
    if (time.length() != 5 || time[2] != ':') return false;
    for (int i = 0; i < 5; i++)
        if (i != 2 && !isdigit((unsigned char)time[i])) return false;

    int hour   = stoi(time.substr(0, 2));
    int minute = stoi(time.substr(3, 2));
    return hour >= 0 && hour < 24 && minute >= 0 && minute < 60;
}

// ======================================================================
// 4. CSV FILES
// ======================================================================

vector<string> splitCSV(const string& line) {
    vector<string> fields;
    string current;
    bool inQuotes = false;

    for (size_t i = 0; i < line.length(); i++) {
        char ch = line[i];
        if (ch == '"') {
            if (inQuotes && i + 1 < line.length() && line[i + 1] == '"') {
                current += '"';   // two quotes in a row = one real quote character
                i++;
            } else {
                inQuotes = !inQuotes;
            }
        } else if (ch == ',' && !inQuotes) {
            fields.push_back(current);   // a comma outside quotes ends the field
            current.clear();
        } else {
            current += ch;
        }
    }
    fields.push_back(current);
    return fields;
}

string escapeCSV(const string& field) {
    if (field.find_first_of(",\"\n") == string::npos) return field;

    string result = "\"";
    for (size_t i = 0; i < field.length(); i++) {
        if (field[i] == '"') result += '"';
        result += field[i];
    }
    return result + "\"";
}

// Reads a whole CSV file (skipping the header line) into rows of fields.
// Rows with the wrong number of columns are skipped, with a message.
// Returns false if the file could not be opened.
static bool readCsvFile(const string& path, size_t expectedFields, const string& label,
                        vector<vector<string> >& rows, vector<string>& messages) {
    ifstream file(path.c_str());
    if (!file) return false;

    rows.clear();
    string line;
    getline(file, line);                       // skip the header line (id,title,date,...)

    while (getline(file, line)) {
        if (!line.empty() && line[line.length() - 1] == '\r')
            line.erase(line.length() - 1);     // files made on Windows end lines with \r\n
        if (trimText(line).empty()) continue;  // ignore blank lines

        vector<string> fields = splitCSV(line);
        if (fields.size() == expectedFields)
            rows.push_back(fields);
        else
            messages.push_back("Warning: malformed " + label + " row skipped.");
    }
    return true;
}

// Each loadXxx function: read the CSV into rows, then copy each row's columns into a struct.
bool loadEvents(const string& path, vector<Event>& items, vector<string>& messages) {
    vector<vector<string> > rows;
    if (!readCsvFile(path, 6, "event", rows, messages)) return false;
    items.clear();
    for (size_t i = 0; i < rows.size(); i++) {
        const vector<string>& f = rows[i];
        Event e = { f[0], f[1], f[2], f[3], f[4], f[5] };
        items.push_back(e);
    }
    return true;
}

static bool loadResources(const string& path, vector<Resource>& items, vector<string>& messages) {
    vector<vector<string> > rows;
    if (!readCsvFile(path, 5, "resource", rows, messages)) return false;
    items.clear();
    for (size_t i = 0; i < rows.size(); i++) {
        const vector<string>& f = rows[i];
        Resource r = { f[0], f[1], f[2], f[3], f[4] };
        items.push_back(r);
    }
    return true;
}

static bool loadTeams(const string& path, vector<Team>& items, vector<string>& messages) {
    vector<vector<string> > rows;
    if (!readCsvFile(path, 5, "team", rows, messages)) return false;
    items.clear();
    for (size_t i = 0; i < rows.size(); i++) {
        const vector<string>& f = rows[i];
        Team t = { f[0], f[1], f[2], f[3], f[4] };
        items.push_back(t);
    }
    return true;
}

static bool loadAnnouncements(const string& path, vector<Announcement>& items, vector<string>& messages) {
    vector<vector<string> > rows;
    if (!readCsvFile(path, 4, "announcement", rows, messages)) return false;
    items.clear();
    for (size_t i = 0; i < rows.size(); i++) {
        const vector<string>& f = rows[i];
        Announcement a = { f[0], f[1], f[2], f[3] };
        items.push_back(a);
    }
    return true;
}

static bool loadContacts(const string& path, vector<Contact>& items, vector<string>& messages) {
    vector<vector<string> > rows;
    if (!readCsvFile(path, 4, "contact", rows, messages)) return false;
    items.clear();
    for (size_t i = 0; i < rows.size(); i++) {
        const vector<string>& f = rows[i];
        Contact c = { f[0], f[1], f[2], f[3] };
        items.push_back(c);
    }
    return true;
}

bool loadAllData(const string& dataFolder, AppData& data, vector<string>& messages) {
    bool allLoaded = true;

    string eventsPath        = dataFolder + "/events.csv";
    string resourcesPath     = dataFolder + "/resources.csv";
    string teamsPath         = dataFolder + "/teams.csv";
    string announcementsPath = dataFolder + "/announcements.csv";
    string contactsPath      = dataFolder + "/contacts.csv";

    if (!loadEvents(eventsPath, data.events, messages))
        { messages.push_back("Error: could not open " + eventsPath); allLoaded = false; }
    if (!loadResources(resourcesPath, data.resources, messages))
        { messages.push_back("Error: could not open " + resourcesPath); allLoaded = false; }
    if (!loadTeams(teamsPath, data.teams, messages))
        { messages.push_back("Error: could not open " + teamsPath); allLoaded = false; }
    if (!loadAnnouncements(announcementsPath, data.announcements, messages))
        { messages.push_back("Error: could not open " + announcementsPath); allLoaded = false; }
    if (!loadContacts(contactsPath, data.contacts, messages))
        { messages.push_back("Error: could not open " + contactsPath); allLoaded = false; }
    return allLoaded;
}

// True if the file is non-empty and its last character is not a newline.
// (Appending to such a file would glue the new row onto the previous one.)
static bool missingFinalNewline(const string& path) {
    ifstream in(path.c_str(), ios::binary);
    if (!in) return false;
    in.seekg(0, ios::end);
    if (in.tellg() <= 0) return false;
    in.seekg(-1, ios::end);
    char last = 0;
    in.get(last);
    return last != '\n';
}

bool appendEventToFile(const string& path, const Event& e) {
    bool needNewline = missingFinalNewline(path);

    ofstream file(path.c_str(), ios::app);
    if (!file) return false;

    if (needNewline) file << "\n";
    file << escapeCSV(e.id) << "," << escapeCSV(e.title) << ","
         << escapeCSV(e.date) << "," << escapeCSV(e.time) << ","
         << escapeCSV(e.venue) << "," << escapeCSV(e.description) << "\n";
    return true;
}

// ======================================================================
// 5. SEARCH: case-insensitive "contains"; each looks at the fields that make sense
// ======================================================================

vector<Event> searchEvents(const vector<Event>& items, const string& word) {
    vector<Event> found;
    for (size_t i = 0; i < items.size(); i++) {
        const Event& e = items[i];
        string text = e.id + " " + e.title + " " + e.date + " " + e.venue + " " + e.description;
        if (containsIgnoreCase(text, word)) found.push_back(e);
    }
    return found;
}

vector<Resource> searchResources(const vector<Resource>& items, const string& word) {
    vector<Resource> found;
    for (size_t i = 0; i < items.size(); i++) {
        const Resource& r = items[i];
        string text = r.id + " " + r.title + " " + r.category + " " + r.description;
        if (containsIgnoreCase(text, word)) found.push_back(r);
    }
    return found;
}

vector<Team> searchTeams(const vector<Team>& items, const string& word) {
    vector<Team> found;
    for (size_t i = 0; i < items.size(); i++) {
        const Team& t = items[i];
        string text = t.id + " " + t.name + " " + t.domain + " " + t.description;
        if (containsIgnoreCase(text, word)) found.push_back(t);
    }
    return found;
}

vector<Announcement> searchAnnouncements(const vector<Announcement>& items, const string& word) {
    vector<Announcement> found;
    for (size_t i = 0; i < items.size(); i++) {
        const Announcement& a = items[i];
        string text = a.id + " " + a.title + " " + a.date + " " + a.content;
        if (containsIgnoreCase(text, word)) found.push_back(a);
    }
    return found;
}

vector<Contact> searchContacts(const vector<Contact>& items, const string& word) {
    vector<Contact> found;
    for (size_t i = 0; i < items.size(); i++) {
        const Contact& c = items[i];
        string text = c.name + " " + c.role + " " + c.email + " " + c.details;
        if (containsIgnoreCase(text, word)) found.push_back(c);
    }
    return found;
}

vector<Resource> filterResourcesByCategory(const vector<Resource>& items, const string& category) {
    string wanted = lowerText(trimText(category));
    vector<Resource> found;
    for (size_t i = 0; i < items.size(); i++) {
        if (wanted == "all" || lowerText(items[i].category) == wanted)
            found.push_back(items[i]);
    }
    return found;
}

// ======================================================================
// 6. ADDING AN EVENT
// ======================================================================

string validateNewEvent(const Event& e, const vector<Event>& existing) {
    if (!isNotEmpty(e.id) || !isNotEmpty(e.title) || !isNotEmpty(e.venue))
        return "ID, title and venue cannot be empty.";
    if (!isValidDate(e.date))
        return "invalid date format.";
    if (!isValidTime(e.time))
        return "invalid time format.";
    for (size_t i = 0; i < existing.size(); i++) {
        if (existing[i].id == e.id)
            return "that event ID already exists.";
    }
    return "";   // no problems found
}

string addEvent(AppData& data, const string& csvPath, const Event& e) {
    string problem = validateNewEvent(e, data.events);
    if (problem != "") return problem;

    if (!appendEventToFile(csvPath, e))
        return "could not write to events.csv.";

    data.events.push_back(e);
    return "";
}
