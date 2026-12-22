// tests.cpp: automatic self-checks. Run the "tests" program before every commit.
// If a line says FAIL, you broke something (or the test needs updating for your new design).
//
// Part 1 checks the core (core.cpp). Part 2 creates the real window, "clicks" and "types"
// by itself (nothing is shown on screen) and checks what appears.
//
// Run:  QT_QPA_PLATFORM=offscreen ./tests            (Windows: first  set QT_QPA_PLATFORM=offscreen )
// Optional: give a folder as argument and the test saves screenshots of the tabs there.
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

#define CIS_TESTING        // tells main.cpp: "don't define main(), the test has its own"
#include "main.cpp"

#include <QTemporaryDir>
#include <QTimer>

using namespace std;

static int failures = 0;
static int total = 0;

static void check(bool condition, const string& name) {
    total++;
    if (condition) { cout << "  ok    " << name << "\n"; }
    else           { cout << "  FAIL  " << name << "\n"; failures++; }
}

// ======================================================================
// PART 1: the core
// ======================================================================
static void testCore() {
    cout << "text helpers\n";
    check(trimText("  hi \n") == "hi", "trimText removes spaces and newlines");
    check(trimText("   ") == "", "trimText of only spaces is empty");
    check(lowerText("HeLLo") == "hello", "lowerText");
    check(containsIgnoreCase("Intro to GIT", "git"), "containsIgnoreCase finds a match");
    check(!containsIgnoreCase("Intro to Git", "python"), "containsIgnoreCase rejects a non-match");
    check(isNotEmpty(" a ") && !isNotEmpty("  "), "isNotEmpty");

    cout << "validation\n";
    check(isValidDate("2026-12-05"), "normal date is valid");
    check(!isValidDate("2026-13-01"), "month 13 is invalid");
    check(!isValidDate("2026-02-31"), "31 February is invalid");
    check(isValidDate("2028-02-29"), "29 Feb in a leap year is valid");
    check(!isValidDate("2027-02-29"), "29 Feb in a normal year is invalid");
    check(!isValidDate("2026/12/05"), "wrong separator is invalid");
    check(!isValidDate("26-12-05"), "short year is invalid");
    check(!isValidDate("abcd-ef-gh"), "letters are invalid");
    check(isValidTime("00:00") && isValidTime("23:59"), "time edges are valid");
    check(!isValidTime("24:00"), "hour 24 is invalid");
    check(!isValidTime("12:60"), "minute 60 is invalid");
    check(!isValidTime("9:30"), "single-digit hour is invalid");

    cout << "csv\n";
    vector<string> f = splitCSV("E002,Hackathon,\"24-hour, teams of 3-4\",x");
    check(f.size() == 4 && f[2] == "24-hour, teams of 3-4", "splitCSV keeps commas inside quotes");
    vector<string> q = splitCSV("a,\"say \"\"hi\"\"\",b");
    check(q.size() == 3 && q[1] == "say \"hi\"", "splitCSV understands doubled quotes");
    check(escapeCSV("plain") == "plain", "escapeCSV leaves plain text alone");
    check(escapeCSV("a,b") == "\"a,b\"", "escapeCSV quotes a comma");
    check(splitCSV(escapeCSV("say \"hi\", ok"))[0] == "say \"hi\", ok", "escape then split gives the original");

    cout << "loading, saving, adding events (uses a temporary file)\n";
    const string tmp = "test_events_tmp.csv";
    {
        FILE* fp = fopen(tmp.c_str(), "w");
        // Deliberately NO newline at the very end, and one broken row in the middle.
        fputs("id,title,date,time,venue,description\n"
              "E001,First,2026-12-05,14:00,Lab,\"Has, comma\"\n"
              "BROKEN ROW\n"
              "E002,Second,2026-12-06,09:00,Hall,Ok", fp);
        fclose(fp);
    }
    AppData data;
    vector<string> messages;
    check(loadEvents(tmp, data.events, messages), "loadEvents opens the file");
    check(data.events.size() == 2, "loadEvents skips the broken row");
    check(messages.size() == 1, "loadEvents reports one warning");
    check(data.events[0].description == "Has, comma", "loadEvents reads quoted commas");
    check(!loadEvents("no_such_file.csv", data.events, messages), "loadEvents returns false for a missing file");

    Event good = { "E003", "Third", "2026-12-07", "10:30", "Room 5", "With \"quotes\", and comma" };
    check(addEvent(data, tmp, good) == "", "addEvent accepts a valid event");
    check(data.events.size() == 3, "addEvent updates the in-memory list");

    AppData reloaded;
    vector<string> m2;
    loadEvents(tmp, reloaded.events, m2);
    check(reloaded.events.size() == 3 && m2.size() == 1, "saved event survives a reload (missing-newline bug avoided)");
    check(reloaded.events[2].description == "With \"quotes\", and comma", "special characters survive save + reload");

    check(addEvent(data, tmp, good) == "that event ID already exists.", "duplicate ID is rejected");
    Event noTitle = { "E010", "  ", "2026-12-07", "10:30", "Room", "" };
    check(validateNewEvent(noTitle, data.events) != "", "empty title is rejected");
    Event badDate = { "E011", "T", "2026-02-31", "10:30", "Room", "" };
    check(validateNewEvent(badDate, data.events) == "invalid date format.", "bad date is rejected");
    Event badTime = { "E012", "T", "2026-02-20", "25:30", "Room", "" };
    check(validateNewEvent(badTime, data.events) == "invalid time format.", "bad time is rejected");
    check(data.events.size() == 3, "rejected events are not added");
    remove(tmp.c_str());

    cout << "search\n";
    vector<Resource> res;
    Resource r1 = { "R1", "C++ Reference", "Programming", "http://a", "Standard library" };
    Resource r2 = { "R2", "Pro Git", "Version Control", "http://b", "Free book" };
    res.push_back(r1);
    res.push_back(r2);
    check(filterResourcesByCategory(res, "all").size() == 2, "category 'all' returns everything");
    check(filterResourcesByCategory(res, " PROGRAMMING ").size() == 1, "category filter ignores case and spaces");
    check(filterResourcesByCategory(res, "nothing").empty(), "unknown category returns nothing");
    check(searchResources(res, "git").size() == 1, "search finds by title, ignoring case");
    check(searchResources(res, "http").empty(), "search does not look inside links");
}

// ======================================================================
// PART 2: the window
// ======================================================================

// Finds a widget by the objectName we gave it when building the window.
template <typename T>
static T* find(QObject* parent, const char* name) {
    T* w = parent->findChild<T*>(name);
    if (!w) cout << "  (could not find widget '" << name << "')\n";
    return w;
}

static void fillForm(QWidget* dialog, const char* id, const char* title, const char* date,
                     const char* time, const char* venue, const char* description) {
    dialog->findChild<QLineEdit*>("idEdit")->setText(id);
    dialog->findChild<QLineEdit*>("titleEdit")->setText(title);
    dialog->findChild<QLineEdit*>("dateEdit")->setText(date);
    dialog->findChild<QLineEdit*>("timeEdit")->setText(time);
    dialog->findChild<QLineEdit*>("venueEdit")->setText(venue);
    dialog->findChild<QLineEdit*>("descriptionEdit")->setText(description);
}

static void testWindow(QApplication& app, const QString& screenshotDir) {
    // Work on a COPY of the data so the real CSV files are never changed by the test.
    QTemporaryDir tmp;
    QString dataDir = tmp.path() + "/data";
    QDir().mkpath(dataDir);
    const char* files[] = { "events.csv", "resources.csv", "teams.csv", "announcements.csv", "contacts.csv" };
    for (int i = 0; i < 5; i++)
        QFile::copy(QString(SOURCE_DATA_DIR) + "/" + files[i], dataDir + "/" + files[i]);

    QMainWindow* window = buildWindow(dataDir.toStdString());
    window->show();

    auto shot = [&](int tabIndex, const QString& name) {
        if (screenshotDir.isEmpty()) return;
        find<QTabWidget>(window, "tabs")->setCurrentIndex(tabIndex);
        app.processEvents();
        window->grab().save(screenshotDir + "/" + name + ".png");
    };

    cout << "window start-up\n";
    QTableWidget* events = find<QTableWidget>(window, "eventsTable");
    QTableWidget* resources = find<QTableWidget>(window, "resourcesTable");
    QTabWidget* tabs = find<QTabWidget>(window, "tabs");
    check(tabs && tabs->count() == 6, "window has 6 tabs");
    check(events && events->rowCount() == 3, "events table shows the 3 events from the CSV");
    check(events && events->item(0, 1)->text() == "Intro to Git Workshop", "first event title is correct");
    check(find<QTableWidget>(window, "teamsTable")->rowCount() == 3, "teams table shows 3 teams");
    check(find<QTableWidget>(window, "announcementsTable")->rowCount() == 2, "announcements table shows 2 rows");
    check(find<QTextBrowser>(window, "helpBrowser")->toPlainText().contains("helpdesk@cis.example"),
          "help page shows the contact e-mail");
    shot(0, "1_events");

    cout << "resources + category filter\n";
    QComboBox* combo = find<QComboBox>(window, "categoryCombo");
    check(combo->count() == 4, "category list = All + 3 categories");
    check(resources->rowCount() == 3, "all resources shown at first");
    combo->setCurrentText("Programming");
    check(resources->rowCount() == 1 && resources->item(0, 1)->text() == "C++ Reference",
          "choosing 'Programming' shows only that resource");
    combo->setCurrentText("All");
    check(resources->rowCount() == 3, "choosing 'All' shows everything again");
    shot(1, "2_resources");

    cout << "search\n";
    QLineEdit* searchEdit = find<QLineEdit>(window, "searchEdit");
    QPushButton* searchButton = find<QPushButton>(window, "searchButton");
    QLabel* searchStatus = find<QLabel>(window, "searchStatus");
    QTableWidget* results = find<QTableWidget>(window, "searchResults");

    searchEdit->setText("git");
    searchButton->click();
    check(results->rowCount() == 2, "'git' finds 1 event + 1 resource");
    check(results->item(0, 0)->text() == "Event" && results->item(1, 0)->text() == "Resource",
          "results are labelled by type");
    check(searchStatus->text() == "2 result(s) found.", "status line counts the results");
    shot(4, "5_search");

    searchEdit->setText("zzzz");
    searchButton->click();
    check(results->rowCount() == 0 && searchStatus->text().startsWith("No results found"),
          "unknown word -> 'No results found'");
    searchEdit->setText("   ");
    searchButton->click();
    check(searchStatus->text() == "Please enter a keyword.", "empty keyword is refused");
    searchEdit->setText("CIS");
    searchButton->click();
    check(results->rowCount() >= 3, "'CIS' also finds teams/contacts (case-insensitive)");

    cout << "add event dialog\n";
    QPushButton* addButton = find<QPushButton>(window, "addEventButton");

    // Scenario 1: a bad date -> warning -> fix it -> OK. A timer plays the user inside the pop-ups.
    int step1 = 0;
    bool sawWarning = false;
    QTimer poll1;
    QObject::connect(&poll1, &QTimer::timeout, [&]() {
        QWidget* modal = QApplication::activeModalWidget();
        if (!modal) return;
        if (step1 == 0 && modal->objectName() == "addEventDialog") {
            fillForm(modal, "E010", "Qt Workshop", "2026-02-31", "18:45", "Room 5", "Fun, with \"quotes\"");
            qobject_cast<QDialog*>(modal)->accept();
            step1 = 1;
        } else if (step1 == 1 && qobject_cast<QMessageBox*>(modal)) {
            sawWarning = true;
            qobject_cast<QMessageBox*>(modal)->accept();                 // close the warning
            step1 = 2;
        } else if (step1 == 2 && modal->objectName() == "addEventDialog") {
            check(modal->findChild<QLineEdit*>("titleEdit")->text() == "Qt Workshop",
                  "dialog re-opens with the typed text kept");
            modal->findChild<QLineEdit*>("dateEdit")->setText("2026-12-30");   // fix the date
            qobject_cast<QDialog*>(modal)->accept();
            step1 = 3;
        }
    });
    poll1.start(50);
    addButton->click();                      // blocks here until the dialog flow is finished
    poll1.stop();

    check(sawWarning, "invalid date -> a warning pop-up appeared");
    check(events->rowCount() == 4, "after fixing it, the event is in the table");
    check(events->item(3, 0)->text() == "E010", "new event is the last row");

    QFile csv(dataDir + "/events.csv");
    csv.open(QIODevice::ReadOnly);
    QString csvText = QString::fromUtf8(csv.readAll());
    csv.close();
    check(csvText.contains("E010,Qt Workshop,2026-12-30,18:45,Room 5,\"Fun, with \"\"quotes\"\"\""),
          "new event was written to events.csv with correct quoting");

    // Scenario 2: open the dialog and cancel -> nothing changes.
    QTimer poll2;
    QObject::connect(&poll2, &QTimer::timeout, [&]() {
        QWidget* modal = QApplication::activeModalWidget();
        if (modal && modal->objectName() == "addEventDialog") qobject_cast<QDialog*>(modal)->reject();
    });
    poll2.start(50);
    addButton->click();
    poll2.stop();
    check(events->rowCount() == 4, "Cancel adds nothing");

    // Scenario 3: a duplicate ID is refused by the core rules.
    int step3 = 0;
    bool sawDuplicate = false;
    QTimer poll3;
    QObject::connect(&poll3, &QTimer::timeout, [&]() {
        QWidget* modal = QApplication::activeModalWidget();
        if (!modal) return;
        if (step3 == 0 && modal->objectName() == "addEventDialog") {
            fillForm(modal, "E010", "Again", "2026-12-31", "10:00", "Hall", "");   // E010 already exists
            qobject_cast<QDialog*>(modal)->accept();
            step3 = 1;
        } else if (step3 == 1 && qobject_cast<QMessageBox*>(modal)) {
            sawDuplicate = qobject_cast<QMessageBox*>(modal)->text().contains("already exists");
            qobject_cast<QMessageBox*>(modal)->accept();
            step3 = 2;
        } else if (step3 == 2 && modal->objectName() == "addEventDialog") {
            qobject_cast<QDialog*>(modal)->reject();
        }
    });
    poll3.start(50);
    addButton->click();
    poll3.stop();
    check(sawDuplicate, "duplicate ID -> warning mentions 'already exists'");
    check(events->rowCount() == 4, "duplicate was not added");
    shot(0, "1_events_after_add");
    shot(5, "6_help");
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QString screenshotDir = (argc > 1) ? QString::fromLocal8Bit(argv[1]) : QString();

    testCore();
    testWindow(app, screenshotDir);

    cout << "\n" << (total - failures) << " / " << total << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
