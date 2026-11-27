#include "App.h"
#include "FileManager.h"
#include "SearchManager.h"
#include "Utils.h"
#include <iostream>
#include <limits>

using namespace std;

App::App(const string& dir) : dataDir(dir) {}

// ======================= DATA LOADING =======================

bool App::loadAllData() {
    bool ok = true;
    auto check = [&](bool loaded, const string& file) {
        if (!loaded) { cerr << "Error: could not open " << dataDir << file << "\n"; ok = false; }
    };
    check(FileManager::load(dataDir + "events.csv", events),               "events.csv");
    check(FileManager::load(dataDir + "resources.csv", resources),         "resources.csv");
    check(FileManager::load(dataDir + "teams.csv", teams),                 "teams.csv");
    check(FileManager::load(dataDir + "announcements.csv", announcements), "announcements.csv");
    check(FileManager::load(dataDir + "contacts.csv", contacts),           "contacts.csv");
    return ok;
}

// ======================= INPUT HELPERS =======================

string App::readLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return Utils::trim(s);
}

int App::readMenuChoice(const string& prompt, int min, int max) {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t used = 0;
            int n = stoi(s, &used);
            if (used == s.size() && n >= min && n <= max) return n;
        } catch (...) {}
        cout << "Invalid choice. Enter a number from " << min << " to " << max << ".\n";
        if (!cin) { cin.clear(); }
        if (cin.eof()) return min;   // avoid infinite loop when input ends
    }
}

template <typename T>
void App::printAll(const vector<T>& items, const string& emptyMessage) {
    if (items.empty()) { cout << emptyMessage << "\n"; return; }
    for (const T& item : items) { item.display(); cout << "\n"; }
}

// ======================= MAIN LOOP =======================

void App::run() {
    while (true) {
        showDashboard();
        int choice = readMenuChoice("Choose an option: ", 0, 8);
        cout << "\n";
        switch (choice) {
            case 1: showEvents();        break;
            case 2: showResources();     break;
            case 3: showTeams();         break;
            case 4: showAnnouncements(); break;
            case 5: searchAll();         break;
            case 6: showContactAndHelp();break;
            case 7: addEvent();          break;
            case 0: cout << "Goodbye!\n"; return;
            default: break;
        }
        readLine("\nPress Enter to return to the dashboard...");
    }
}

// ======================= SCREENS =======================

void App::showDashboard() {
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

void App::showEvents() {
    cout << "--- Upcoming Events ---\n";
    printAll(events, "No events available.");
}

void App::showResources() {
    cout << "--- Resources ---\n";
    string cat = readLine("Category filter (type 'all' for everything): ");
    auto filtered = SearchManager::filterResourcesByCategory(resources, cat);
    if (filtered.empty()) { cout << "No resources found for that category.\n"; return; }
    for (const Resource* r : filtered) { r->display(); cout << "\n"; }
}

void App::showTeams() {
    cout << "--- Domains / Teams ---\n";
    printAll(teams, "No teams available.");
}

void App::showAnnouncements() {
    cout << "--- Announcements ---\n";
    printAll(announcements, "No announcements available.");
}

void App::showContactAndHelp() {
    cout << "--- Contact & Help ---\n";
    printAll(contacts, "No contact information available.");
    cout << "Help: choose a section from the dashboard by typing its number.\n"
         << "      Use Search to look through all sections at once.\n";
}

void App::searchAll() {
    string keyword = readLine("Search keyword: ");
    if (!Utils::isNotEmpty(keyword)) { cout << "Please enter a keyword.\n"; return; }

    vector<const Record*> results;
    auto add = [&](vector<const Record*> r) { results.insert(results.end(), r.begin(), r.end()); };
    add(SearchManager::searchIn(events, keyword));
    add(SearchManager::searchIn(resources, keyword));
    add(SearchManager::searchIn(teams, keyword));
    add(SearchManager::searchIn(announcements, keyword));
    add(SearchManager::searchIn(contacts, keyword));

    if (results.empty()) { cout << "No results found for \"" << keyword << "\".\n"; return; }
    cout << results.size() << " result(s):\n\n";
    for (const Record* r : results) {
        cout << "(" << r->typeName() << ") ";
        r->display();
        cout << "\n";
    }
}

// ======================= FORMS (validation + file writing) =======================

void App::addEvent() {
    cout << "--- Add Event ---\n";
    string id    = readLine("Event ID (e.g. E010): ");
    string title = readLine("Title: ");
    string date  = readLine("Date (YYYY-MM-DD): ");
    string time  = readLine("Time (HH:MM): ");
    string venue = readLine("Venue: ");
    string desc  = readLine("Description: ");

    // ---- validation ----
    if (!Utils::isNotEmpty(id) || !Utils::isNotEmpty(title) || !Utils::isNotEmpty(venue)) {
        cout << "Error: ID, title and venue cannot be empty.\n"; return;
    }
    if (!Utils::isValidDate(date)) { cout << "Error: invalid date format.\n"; return; }
    if (!Utils::isValidTime(time)) { cout << "Error: invalid time format.\n"; return; }
    for (const Event& e : events)
        if (e.getId() == id) { cout << "Error: that event ID already exists.\n"; return; }

    Event e(id, title, date, time, venue, desc);
    if (FileManager::append(dataDir + "events.csv", e)) {
        events.push_back(e);
        cout << "Event added.\n";
    } else {
        cout << "Error: could not write to events.csv.\n";
    }
}
