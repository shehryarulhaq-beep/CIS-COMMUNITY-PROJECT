#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// Simple structures: these only store data. No classes or inheritance.
struct Event { string id, title, date, time, venue, description; };
struct Resource { string id, title, category, link, description; };
struct Team { string id, name, domain, description, contact; };
struct Announcement { string id, title, date, content; };
struct Contact { string name, role, email, details; };

// ---------- General helper functions ----------
string trimText(string s) {
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

string lowerText(string s) {
    for (size_t i = 0; i < s.length(); i++)
        s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

bool containsIgnoreCase(string text, string word) {
    return lowerText(text).find(lowerText(word)) != string::npos;
}

bool isNotEmpty(string s) { return trimText(s) != ""; }

string readLine(string prompt) {
    cout << prompt;
    string value;
    getline(cin, value);
    return trimText(value);
}

int readMenuChoice(string prompt, int minimum, int maximum) {
    while (true) {
        string input = readLine(prompt);
        stringstream ss(input);
        int choice;
        char extra;
        if (ss >> choice && !(ss >> extra) && choice >= minimum && choice <= maximum)
            return choice;
        cout << "Invalid choice. Enter a number from " << minimum
             << " to " << maximum << ".\n";
        if (cin.eof()) return minimum;
    }
}

bool isValidDate(string date) {
    if (date.length() != 10 || date[4] != '-' || date[7] != '-') return false;
    for (int i = 0; i < 10; i++)
        if (i != 4 && i != 7 && !isdigit((unsigned char)date[i])) return false;
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));
    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}

bool isValidTime(string time) {
    if (time.length() != 5 || time[2] != ':') return false;
    for (int i : {0, 1, 3, 4})
        if (!isdigit((unsigned char)time[i])) return false;
    int hour = stoi(time.substr(0, 2));
    int minute = stoi(time.substr(3, 2));
    return hour >= 0 && hour < 24 && minute >= 0 && minute < 60;
}

// CSV functions support commas and quotation marks inside fields.
vector<string> splitCSV(string line) {
    vector<string> fields;
    string current;
    bool inQuotes = false;
    for (size_t i = 0; i < line.length(); i++) {
        char ch = line[i];
        if (ch == '"') {
            if (inQuotes && i + 1 < line.length() && line[i + 1] == '"') {
                current += '"';
                i++;
            } else inQuotes = !inQuotes;
        } else if (ch == ',' && !inQuotes) {
            fields.push_back(current);
            current.clear();
        } else current += ch;
    }
    fields.push_back(current);
    return fields;
}

string escapeCSV(string field) {
    if (field.find_first_of(",\"\n") == string::npos) return field;
    string result = "\"";
    for (char ch : field) {
        if (ch == '"') result += '"';
        result += ch;
    }
    return result + "\"";
}

string dataPath(string fileName) { return "data/" + fileName; }

bool loadEvents(vector<Event>& items) {
    ifstream file(dataPath("events.csv"));
    if (!file) return false;
    items.clear();
    string line;
    getline(file, line);
    while (getline(file, line)) {
        if (trimText(line).empty()) continue;
        vector<string> f = splitCSV(line);
        if (f.size() == 6) items.push_back({f[0], f[1], f[2], f[3], f[4], f[5]});
        else cerr << "Warning: malformed event row skipped.\n";
    }
    return true;
}
bool loadResources(vector<Resource>& items) {
    ifstream file(dataPath("resources.csv"));
    if (!file) return false;
    items.clear(); string line; getline(file, line);
    while (getline(file, line)) {
        if (trimText(line).empty()) continue;
        vector<string> f = splitCSV(line);
        if (f.size() == 5) items.push_back({f[0], f[1], f[2], f[3], f[4]});
        else cerr << "Warning: malformed resource row skipped.\n";
    }
    return true;
}
bool loadTeams(vector<Team>& items) {
    ifstream file(dataPath("teams.csv"));
    if (!file) return false;
    items.clear(); string line; getline(file, line);
    while (getline(file, line)) {
        if (trimText(line).empty()) continue;
        vector<string> f = splitCSV(line);
        if (f.size() == 5) items.push_back({f[0], f[1], f[2], f[3], f[4]});
        else cerr << "Warning: malformed team row skipped.\n";
    }
    return true;
}
bool loadAnnouncements(vector<Announcement>& items) {
    ifstream file(dataPath("announcements.csv"));
    if (!file) return false;
    items.clear(); string line; getline(file, line);
    while (getline(file, line)) {
        if (trimText(line).empty()) continue;
        vector<string> f = splitCSV(line);
        if (f.size() == 4) items.push_back({f[0], f[1], f[2], f[3]});
        else cerr << "Warning: malformed announcement row skipped.\n";
    }
    return true;
}
bool loadContacts(vector<Contact>& items) {
    ifstream file(dataPath("contacts.csv"));
    if (!file) return false;
    items.clear(); string line; getline(file, line);
    while (getline(file, line)) {
        if (trimText(line).empty()) continue;
        vector<string> f = splitCSV(line);
        if (f.size() == 4) items.push_back({f[0], f[1], f[2], f[3]});
        else cerr << "Warning: malformed contact row skipped.\n";
    }
    return true;
}

void displayEvent(Event e) {
    cout << "[" << e.id << "] " << e.title << "\n"
         << "    " << e.date << " " << e.time << " | " << e.venue << "\n"
         << "    " << e.description << "\n";
}
void displayResource(Resource r) {
    cout << "[" << r.id << "] " << r.title << " (" << r.category << ")\n"
         << "    " << r.description << "\n    Link: " << r.link << "\n";
}
void displayTeam(Team t) {
    cout << "[" << t.id << "] " << t.name << " (" << t.domain << ")\n"
         << "    " << t.description << "\n    Contact: " << t.contact << "\n";
}
void displayAnnouncement(Announcement a) {
    cout << "[" << a.id << "] " << a.title << " (" << a.date << ")\n"
         << "    " << a.content << "\n";
}
void displayContact(Contact c) {
    cout << c.name << " - " << c.role << "\n"
         << "    Email: " << c.email << "\n    " << c.details << "\n";
}

void showEvents(vector<Event>& events) {
    cout << "--- Upcoming Events ---\n";
    if (events.empty()) { cout << "No events available.\n"; return; }
    for (Event e : events) { displayEvent(e); cout << "\n"; }
}
void showResources(vector<Resource>& resources) {
    cout << "--- Resources ---\n";
    string category = readLine("Category filter (type 'all' for everything): ");
    int count = 0;
    for (Resource r : resources) {
        if (lowerText(trimText(category)) == "all" ||
            lowerText(r.category) == lowerText(category)) {
            displayResource(r); cout << "\n"; count++;
        }
    }
    if (count == 0) cout << "No resources found for that category.\n";
}
void showTeams(vector<Team>& teams) {
    cout << "--- Domains / Teams ---\n";
    if (teams.empty()) { cout << "No teams available.\n"; return; }
    for (Team t : teams) { displayTeam(t); cout << "\n"; }
}
void showAnnouncements(vector<Announcement>& announcements) {
    cout << "--- Announcements ---\n";
    if (announcements.empty()) { cout << "No announcements available.\n"; return; }
    for (Announcement a : announcements) { displayAnnouncement(a); cout << "\n"; }
}
void showContacts(vector<Contact>& contacts) {
    cout << "--- Contact & Help ---\n";
    if (contacts.empty()) cout << "No contact information available.\n";
    for (Contact c : contacts) { displayContact(c); cout << "\n"; }
    cout << "Help: choose a section from the dashboard by typing its number.\n"
         << "      Use Search to look through all sections at once.\n";
}

void searchAll(vector<Event>& events, vector<Resource>& resources,
               vector<Team>& teams, vector<Announcement>& announcements,
               vector<Contact>& contacts) {
    string word = readLine("Search keyword: ");
    if (!isNotEmpty(word)) { cout << "Please enter a keyword.\n"; return; }
    int count = 0;
    for (Event e : events) {
        string text = e.id + " " + e.title + " " + e.date + " " + e.venue + " " + e.description;
        if (containsIgnoreCase(text, word)) { cout << "(Event) "; displayEvent(e); cout << "\n"; count++; }
    }
    for (Resource r : resources) {
        string text = r.id + " " + r.title + " " + r.category + " " + r.description;
        if (containsIgnoreCase(text, word)) { cout << "(Resource) "; displayResource(r); cout << "\n"; count++; }
    }
    for (Team t : teams) {
        string text = t.id + " " + t.name + " " + t.domain + " " + t.description;
        if (containsIgnoreCase(text, word)) { cout << "(Team) "; displayTeam(t); cout << "\n"; count++; }
    }
    for (Announcement a : announcements) {
        string text = a.id + " " + a.title + " " + a.date + " " + a.content;
        if (containsIgnoreCase(text, word)) { cout << "(Announcement) "; displayAnnouncement(a); cout << "\n"; count++; }
    }
    for (Contact c : contacts) {
        string text = c.name + " " + c.role + " " + c.email + " " + c.details;
        if (containsIgnoreCase(text, word)) { cout << "(Contact) "; displayContact(c); cout << "\n"; count++; }
    }
    if (count == 0) cout << "No results found for \"" << word << "\".\n";
    else cout << count << " result(s) found.\n";
}

bool addEvent(vector<Event>& events) {
    cout << "--- Add Event ---\n";
    Event e;
    e.id = readLine("Event ID (e.g. E010): ");
    e.title = readLine("Title: ");
    e.date = readLine("Date (YYYY-MM-DD): ");
    e.time = readLine("Time (HH:MM): ");
    e.venue = readLine("Venue: ");
    e.description = readLine("Description: ");

    if (!isNotEmpty(e.id) || !isNotEmpty(e.title) || !isNotEmpty(e.venue)) {
        cout << "Error: ID, title and venue cannot be empty.\n"; return false;
    }
    if (!isValidDate(e.date)) { cout << "Error: invalid date format.\n"; return false; }
    if (!isValidTime(e.time)) { cout << "Error: invalid time format.\n"; return false; }
    for (Event oldEvent : events) {
        if (oldEvent.id == e.id) { cout << "Error: that event ID already exists.\n"; return false; }
    }

    ofstream file(dataPath("events.csv"), ios::app);
    if (!file) { cout << "Error: could not write to events.csv.\n"; return false; }
    file << escapeCSV(e.id) << "," << escapeCSV(e.title) << ","
         << escapeCSV(e.date) << "," << escapeCSV(e.time) << ","
         << escapeCSV(e.venue) << "," << escapeCSV(e.description) << "\n";
    events.push_back(e);
    cout << "Event added.\n";
    return true;
}

void showDashboard() {
    cout << "\n==============================================\n"
         << "  CIS COMMUNITY | Resource & Help Desk System\n"
         << "==============================================\n"
         << "  Welcome to CIS Community\n\n"
         << "  1. Events\n"
         << "  2. Resources\n"
         << "  3. Domains / Teams\n"
         << "  4. Announcements\n"
         << "  5. Search\n"
         << "  6. Contact & Help\n"
         << "  7. Add an event (admin)\n"
         << "  0. Exit\n";
}

int main() {
    vector<Event> events;
    vector<Resource> resources;
    vector<Team> teams;
    vector<Announcement> announcements;
    vector<Contact> contacts;

    bool allLoaded = true;
    if (!loadEvents(events)) { cerr << "Error: could not open data/events.csv\n"; allLoaded = false; }
    if (!loadResources(resources)) { cerr << "Error: could not open data/resources.csv\n"; allLoaded = false; }
    if (!loadTeams(teams)) { cerr << "Error: could not open data/teams.csv\n"; allLoaded = false; }
    if (!loadAnnouncements(announcements)) { cerr << "Error: could not open data/announcements.csv\n"; allLoaded = false; }
    if (!loadContacts(contacts)) { cerr << "Error: could not open data/contacts.csv\n"; allLoaded = false; }
    if (!allLoaded) cout << "Some data files could not be loaded. The app will still run with available data.\n";

    while (true) {
        showDashboard();
        int choice = readMenuChoice("Choose an option: ", 0, 8);
        cout << "\n";
        switch (choice) {
            case 1: showEvents(events); break;
            case 2: showResources(resources); break;
            case 3: showTeams(teams); break;
            case 4: showAnnouncements(announcements); break;
            case 5: searchAll(events, resources, teams, announcements, contacts); break;
            case 6: showContacts(contacts); break;
            case 7: addEvent(events); break;
            case 0: cout << "Goodbye!\n"; return 0;
            default: cout << "Invalid option.\n"; break;
        }
        readLine("\nPress Enter to return to the dashboard...");
    }
}
