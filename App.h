#pragma once
#include <string>
#include <vector>
#include "Event.h"
#include "Resource.h"
#include "Team.h"
#include "Announcement.h"
#include "Contact.h"

// Replaces "MainWindow" from the Qt plan: owns all data, shows menus, handles navigation.
// Later, the Qt MainWindow will call the same functions (loadAllData, search, ...)
// instead of the console menu functions.
class App {
    // ---- data (loaded from CSV files) ----
    std::vector<Event>        events;
    std::vector<Resource>     resources;
    std::vector<Team>         teams;
    std::vector<Announcement> announcements;
    std::vector<Contact>      contacts;

    std::string dataDir;

    // ---- console input helpers ----
    static std::string readLine(const std::string& prompt);
    static int         readMenuChoice(const std::string& prompt, int min, int max);

    // ---- screens (one per feature in the plan) ----
    void showDashboard();
    void showEvents();
    void showResources();
    void showTeams();
    void showAnnouncements();
    void showContactAndHelp();
    void searchAll();

    // ---- forms with validation (write data back to CSV) ----
    void addEvent();
    // TODO: addResource(), addTeam(), addAnnouncement()

    template <typename T>
    static void printAll(const std::vector<T>& items, const std::string& emptyMessage);

public:
    explicit App(const std::string& dataDir = "data/");

    bool loadAllData();   // returns false if ANY file failed to load (app still runs)
    void run();           // main loop: dashboard -> section -> back to dashboard
};
