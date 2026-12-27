// main.cpp: the WINDOW of the application (Qt Widgets). Finished version.


#include <string>
#include <vector>

#include <QApplication>
#include <QComboBox>
#include <QCoreApplication>
#include <QDesktopServices>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QFile>
#include <QFont>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QStringList>
#include <QTabWidget>
#include <QTableWidget>
#include <QTextBrowser>
#include <QUrl>
#include <QVBoxLayout>

#include "core.h"   // our logic: load, save, search, validate (no Qt inside)

// ----------------------------------------------------------------------
// Program-wide data (two global variables, shared by all the functions below)
// ----------------------------------------------------------------------
static AppData     g_data;          // the lists loaded from the CSV files
static std::string g_dataFolder;    // where the CSV files are

// Converts our std::string into Qt's own text type (QString).
// The other direction is  someQString.toStdString().
static QString qs(const std::string& s) { return QString::fromStdString(s); }

// ======================================================================
// TABLE HELPERS: every table in the program is made with these three
// ======================================================================

static QTableWidget* makeTable(const QString& objectName, const QStringList& headers) {
    QTableWidget* table = new QTableWidget();
    table->setObjectName(objectName);     // a name tag, so the automatic test can find it
    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);    // read-only
    table->setSelectionBehavior(QAbstractItemView::SelectRows);   // a click selects the whole row
    table->setAlternatingRowColors(true);
    table->verticalHeader()->setVisible(false);                   // hide the row numbers
    table->horizontalHeader()->setStretchLastSection(true);
    table->setWordWrap(true);
    return table;
}

static void addRow(QTableWidget* table, const QStringList& cells) {
    int row = table->rowCount();
    table->insertRow(row);
    for (int col = 0; col < cells.size(); col++)
        table->setItem(row, col, new QTableWidgetItem(cells[col]));
}

// Makes columns just wide enough, but never absurdly wide.
static void fitColumns(QTableWidget* table) {
    table->resizeColumnsToContents();
    for (int col = 0; col < table->columnCount() - 1; col++)
        if (table->columnWidth(col) > 260) table->setColumnWidth(col, 260);
    table->resizeRowsToContents();
}

static void fillEventsTable(QTableWidget* table) {
    table->setRowCount(0);                                   // remove old rows first
    for (size_t i = 0; i < g_data.events.size(); i++) {      // one pass per event
        const Event& e = g_data.events[i];
        addRow(table, QStringList()
                          << qs(e.id) << qs(e.title) << qs(e.date) << qs(e.time) << qs(e.venue) << qs(e.description));
    }
    fitColumns(table);
}

static void fillResourcesTable(QTableWidget* table, QComboBox* combo) {
    // First time only: fill the drop-down with "All" plus every category (no repeats).
    if (combo->count() == 0) {
        combo->blockSignals(true);   // don't react to changes while we are still filling the list
        combo->addItem("All");
        for (size_t i = 0; i < g_data.resources.size(); i++) {
            QString category = qs(g_data.resources[i].category);
            if (combo->findText(category, Qt::MatchFixedString) < 0)   // MatchFixedString ignores case
                combo->addItem(category);
        }
        combo->blockSignals(false);
    }

    // Ask the CORE which resources match the chosen category, then show them.
    std::vector<Resource> shown = filterResourcesByCategory(g_data.resources, combo->currentText().toStdString());

    table->setRowCount(0);
    for (size_t i = 0; i < shown.size(); i++) {
        const Resource& r = shown[i];
        addRow(table, QStringList() << qs(r.id) << qs(r.title) << qs(r.category) << qs(r.link) << qs(r.description));
    }
    fitColumns(table);
}

static void fillTeamsTable(QTableWidget* table) {
    table->setRowCount(0);
    for (size_t i = 0; i < g_data.teams.size(); i++) {
        const Team& t = g_data.teams[i];
        addRow(table, QStringList() << qs(t.id) << qs(t.name) << qs(t.domain) << qs(t.description) << qs(t.contact));
    }
    fitColumns(table);
}

static void fillAnnouncementsTable(QTableWidget* table) {
    table->setRowCount(0);
    for (size_t i = 0; i < g_data.announcements.size(); i++) {
        const Announcement& a = g_data.announcements[i];
        addRow(table, QStringList() << qs(a.id) << qs(a.title) << qs(a.date) << qs(a.content));
    }
    fitColumns(table);
}

// >>> [A] TABLE HELPERS AND FILL FUNCTIONS: <<<

// Events tab: show the "Add Event" form (a pop-up window) and handle the answer.
// Events tab: show the "Add Event" form (a pop-up window) and handle the answer.
static void askAndAddEvent(QWidget* parent, QTableWidget* eventsTable, QTabWidget* tabs, QStatusBar* statusBar) {
    // A QDialog is a small pop-up window. This one lives only until the function ends.
    QDialog dialog(parent);
    dialog.setObjectName("addEventDialog");
    dialog.setWindowTitle("Add Event");
    dialog.setMinimumWidth(420);

    // The text boxes (giving &dialog as parent = the dialog owns them).
    QLineEdit* idEdit          = new QLineEdit(&dialog);
    QLineEdit* titleEdit       = new QLineEdit(&dialog);
    QLineEdit* dateEdit        = new QLineEdit(&dialog);
    QLineEdit* timeEdit        = new QLineEdit(&dialog);
    QLineEdit* venueEdit       = new QLineEdit(&dialog);
    QLineEdit* descriptionEdit = new QLineEdit(&dialog);
    idEdit->setObjectName("idEdit");
    titleEdit->setObjectName("titleEdit");
    dateEdit->setObjectName("dateEdit");
    timeEdit->setObjectName("timeEdit");
    venueEdit->setObjectName("venueEdit");
    descriptionEdit->setObjectName("descriptionEdit");
    idEdit->setPlaceholderText("e.g. E010");        // grey hint text
    dateEdit->setPlaceholderText("YYYY-MM-DD");
    timeEdit->setPlaceholderText("HH:MM");

    // A form layout arranges "label: box" pairs in rows.
    QFormLayout* form = new QFormLayout();
    form->addRow("Event ID:",    idEdit);
    form->addRow("Title:",       titleEdit);
    form->addRow("Date:",        dateEdit);
    form->addRow("Time:",        timeEdit);
    form->addRow("Venue:",       venueEdit);
    form->addRow("Description:", descriptionEdit);

    // Ready-made OK / Cancel buttons. Signal -> function: OK closes with "accepted", Cancel with "rejected".
    QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    layout->addLayout(form);
    layout->addWidget(buttons);

    // exec() shows the dialog and WAITS until OK or Cancel is pressed.
    // If the core refuses the event we explain why and show the dialog again
    // (with everything the user typed still in it).
    while (dialog.exec() == QDialog::Accepted) {
        Event e;
        e.id          = idEdit->text().trimmed().toStdString();
        e.title       = titleEdit->text().trimmed().toStdString();
        e.date        = dateEdit->text().trimmed().toStdString();
        e.time        = timeEdit->text().trimmed().toStdString();
        e.venue       = venueEdit->text().trimmed().toStdString();
        e.description = descriptionEdit->text().trimmed().toStdString();

        // The core checks the rules AND saves to the CSV file. "" means success.
        std::string problem = addEvent(g_data, g_dataFolder + "/events.csv", e);

        if (problem.empty()) {
            fillEventsTable(eventsTable);
            tabs->setCurrentIndex(0);                       // go to the Events tab
            statusBar->showMessage("Event added.", 5000);   // shown for 5000 ms = 5 seconds
            return;
        }
        QMessageBox::warning(parent, "Could not add the event", qs("Error: " + problem));
    }
}

// Resources tab: double-clicking a row opens its link in the web browser.
static void openResourceLink(QTableWidget* table, int row) {
    QTableWidgetItem* linkCell = table->item(row, 3);   // column 3 is "Link"
    if (linkCell) QDesktopServices::openUrl(QUrl(linkCell->text()));
}

// Search tab: ask the core for matches in every section, show them in one table.
static void runSearch(QLineEdit* edit, QLabel* statusLabel, QTableWidget* results) {
    std::string word = edit->text().trimmed().toStdString();

    results->setRowCount(0);
    if (!isNotEmpty(word)) {
        statusLabel->setText("Please enter a keyword.");
        return;
    }

    std::vector<Event>        events        = searchEvents(g_data.events, word);
    std::vector<Resource>     resources     = searchResources(g_data.resources, word);
    std::vector<Team>         teams         = searchTeams(g_data.teams, word);
    std::vector<Announcement> announcements = searchAnnouncements(g_data.announcements, word);
    std::vector<Contact>      contacts      = searchContacts(g_data.contacts, word);

    // One table: Type | Title | Details
    for (size_t i = 0; i < events.size(); i++) {
        const Event& e = events[i];
        addRow(results, QStringList() << "Event" << qs(e.title)
                                      << qs(e.date + " " + e.time + " | " + e.venue + " | " + e.description));
    }
    for (size_t i = 0; i < resources.size(); i++) {
        const Resource& r = resources[i];
        addRow(results, QStringList() << "Resource" << qs(r.title)
                                      << qs(r.category + " | " + r.description + " | " + r.link));
    }
    for (size_t i = 0; i < teams.size(); i++) {
        const Team& t = teams[i];
        addRow(results, QStringList() << "Team" << qs(t.name)
                                      << qs(t.domain + " | " + t.description + " | " + t.contact));
    }
    for (size_t i = 0; i < announcements.size(); i++) {
        const Announcement& a = announcements[i];
        addRow(results, QStringList() << "Announcement" << qs(a.title) << qs(a.date + " | " + a.content));
    }
    for (size_t i = 0; i < contacts.size(); i++) {
        const Contact& c = contacts[i];
        addRow(results, QStringList() << "Contact" << qs(c.name) << qs(c.role + " | " + c.email + " | " + c.details));
    }
    fitColumns(results);

    int count = results->rowCount();
    if (count == 0) statusLabel->setText("No results found for \"" + qs(word) + "\".");
    else            statusLabel->setText(QString::number(count) + " result(s) found.");
}

// >>> [B] ACTIONS (what happens on a click):  <<<

static QWidget* makeEventsTab(QMainWindow* window, QTabWidget* tabs) {
    QWidget* page = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(page);            // stacks things top to bottom

    QHBoxLayout* topRow = new QHBoxLayout();                // lines things up left to right
    topRow->addWidget(new QLabel("Upcoming events"));
    topRow->addStretch();                                   // empty space: pushes the button to the right
    QPushButton* addButton = new QPushButton("Add an event (admin)...");
    addButton->setObjectName("addEventButton");
    topRow->addWidget(addButton);
    layout->addLayout(topRow);

    QTableWidget* table = makeTable("eventsTable",
                                    QStringList() << "ID" << "Title" << "Date" << "Time" << "Venue" << "Description");
    layout->addWidget(table);
    fillEventsTable(table);

    // SIGNAL -> FUNCTION: when the button is clicked, open the Add Event form.
    QObject::connect(addButton, &QPushButton::clicked, [=]{
        askAndAddEvent(window, table, tabs, window->statusBar());
    });
    return page;
}

static QWidget* makeResourcesTab() {
    QWidget* page = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(page);

    QHBoxLayout* topRow = new QHBoxLayout();
    topRow->addWidget(new QLabel("Category:"));
    QComboBox* combo = new QComboBox();                     // a drop-down list
    combo->setObjectName("categoryCombo");
    topRow->addWidget(combo);
    topRow->addStretch();
    layout->addLayout(topRow);

    QTableWidget* table = makeTable("resourcesTable",
                                    QStringList() << "ID" << "Title" << "Category" << "Link" << "Description");
    layout->addWidget(table);
    layout->addWidget(new QLabel("Tip: double-click a row to open its link in your browser."));
    fillResourcesTable(table, combo);
    // Another category chosen -> refill the table.
    QObject::connect(combo, &QComboBox::currentTextChanged, [=]{ fillResourcesTable(table, combo); });
    // Double-click a row -> open its link.
    QObject::connect(table, &QTableWidget::cellDoubleClicked, [=](int row, int /*column*/){ openResourceLink(table, row); });
    return page;
}

static QWidget* makeTeamsTab() {
    QTableWidget* table = makeTable("teamsTable",
                                    QStringList() << "ID" << "Name" << "Domain" << "Description" << "Contact");
    fillTeamsTable(table);
    return table;          // a table can be a tab all by itself
}

static QWidget* makeAnnouncementsTab() {
    QTableWidget* table = makeTable("announcementsTable",
                                    QStringList() << "ID" << "Title" << "Date" << "Content");
    fillAnnouncementsTable(table);
    return table;
}

static QWidget* makeSearchTab() {
    QWidget* page = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(page);

    QHBoxLayout* topRow = new QHBoxLayout();
    QLineEdit* edit = new QLineEdit();                      // a one-line text box
    edit->setObjectName("searchEdit");
    edit->setPlaceholderText("Search events, resources, teams, announcements and contacts...");
    QPushButton* searchButton = new QPushButton("Search");
    searchButton->setObjectName("searchButton");
    topRow->addWidget(edit);
    topRow->addWidget(searchButton);
    layout->addLayout(topRow);

    QLabel* statusLabel = new QLabel("Type a keyword and press Search.");
    statusLabel->setObjectName("searchStatus");
    layout->addWidget(statusLabel);

    QTableWidget* results = makeTable("searchResults", QStringList() << "Type" << "Title / Name" << "Details");
    layout->addWidget(results);
    // Both the button AND pressing Enter in the text box start the search.
    QObject::connect(searchButton, &QPushButton::clicked,     [=]{ runSearch(edit, statusLabel, results); });
    QObject::connect(edit,         &QLineEdit::returnPressed, [=]{ runSearch(edit, statusLabel, results); });
    return page;
}

static QWidget* makeHelpTab() {
    QTextBrowser* browser = new QTextBrowser();             // shows formatted text (HTML)
    browser->setObjectName("helpBrowser");

    // toHtmlEscaped() makes sure characters like < and & in the data cannot break the page.
    QString html = "<h2>Contact &amp; Help</h2>";
    if (g_data.contacts.empty())
        html += "<p>No contact information available.</p>";
    for (size_t i = 0; i < g_data.contacts.size(); i++) {
        const Contact& c = g_data.contacts[i];
        html += "<p><b>" + qs(c.name).toHtmlEscaped() + "</b> - " + qs(c.role).toHtmlEscaped() + "<br>"
                + "Email: " + qs(c.email).toHtmlEscaped() + "<br>"
                + qs(c.details).toHtmlEscaped() + "</p>";
    }
    html += "<h3>Help</h3><ul>"
            "<li>Choose a section by clicking its tab at the top.</li>"
            "<li>Use the <b>Search</b> tab to look through all sections at once.</li>"
            "<li>On the <b>Resources</b> tab, double-click a row to open its link.</li>"
            "<li>On the <b>Events</b> tab, use <b>Add an event</b> to create a new event.</li></ul>";
    browser->setHtml(html);
    return browser;
}

static QWidget* makeAboutTab() {
    QLabel* about = new QLabel("CIS Community app\n\nMade by: \n SHEHRYAR UL HAQ \n AFFAN FAISAL QURESHI \n ABUZAR FAROOQI");
    about->setAlignment(Qt::AlignCenter);                   // centre the text in the tab
    return about;
}

// >>> [C] SCREENS (one function per tab): <<<

// ======================================================================
// THE WINDOW
// ======================================================================

// Loads the data, builds the whole window and returns it (not shown yet).
QMainWindow* buildWindow(const std::string& dataFolder) {
    // 1. LOAD DATA with the core function.
    g_dataFolder = dataFolder;
    g_data = AppData();                       // start with empty lists
    std::vector<std::string> messages;
    bool allLoaded = loadAllData(g_dataFolder, g_data, messages);

    // 2. The (empty) window.
    QMainWindow* window = new QMainWindow();
    window->setWindowTitle("CIS Community | Resource & Help Desk System");
    window->resize(1000, 620);

    // 3. THE TABS: an empty tab holder for now. We add the tabs one by one in the next steps.
    QTabWidget* tabs = new QTabWidget();
    tabs->setObjectName("tabs");

    tabs->addTab(makeEventsTab(window, tabs), "Events");
    tabs->addTab(makeResourcesTab(),          "Resources");
    tabs->addTab(makeTeamsTab(),              "Domains / Teams");
    tabs->addTab(makeAnnouncementsTab(),      "Announcements");
    tabs->addTab(makeSearchTab(),             "Search");
    tabs->addTab(makeHelpTab(),               "Contact && Help");   // "&&" shows one "&"
    tabs->addTab(makeAboutTab(),              "About");
    // >>> [D] ADD TABS: paste new tabs->addTab(...) lines ABOVE this line <<<

    // 4. A BIG TITLE above the tabs.
    QLabel* title = new QLabel("CIS COMMUNITY  |  Resource & Help Desk System");
    QFont titleFont = title->font();
    titleFont.setPointSize(titleFont.pointSize() + 6);
    titleFont.setBold(true);
    title->setFont(titleFont);

    // 5. A layout stacks widgets top to bottom: title, welcome text, tabs.
    QWidget* central = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(central);
    layout->addWidget(title);
    layout->addWidget(new QLabel("Welcome to CIS Community"));
    layout->addWidget(tabs);
    window->setCentralWidget(central);

    // 6. Tell the user about loading problems in the status bar at the bottom.
    if (!allLoaded)
        window->statusBar()->showMessage("Some data files could not be loaded. The app still runs with the available data.  ("
                                         + qs(g_dataFolder) + ")");
    else if (!messages.empty())
        window->statusBar()->showMessage(qs(messages[0]) + (messages.size() > 1 ? "  (+ more)" : ""));
    else
        window->statusBar()->showMessage("Data loaded from " + qs(g_dataFolder));
    // >>> [E]  <<<

    return window;
}

// The program can be started from many places (Qt Creator starts it inside a "build" folder),
// so look for the "data" folder in: the current folder, the program's folder, up to 5 folders
// above that, and finally the project folder that CMake told us about (DEFAULT_DATA_DIR).
static std::string findDataFolder() {
    QStringList candidates;
    candidates << QDir::currentPath();

    QDir dir(QCoreApplication::applicationDirPath());
    for (int i = 0; i < 5; i++) {
        candidates << dir.absolutePath();
        if (!dir.cdUp()) break;
    }
#ifdef DEFAULT_DATA_DIR
    candidates << QDir::cleanPath(QString(DEFAULT_DATA_DIR) + "/..");   // the project folder
#endif
    for (int i = 0; i < candidates.size(); i++)
        if (QFile::exists(candidates[i] + "/data/events.csv"))
            return (candidates[i] + "/data").toStdString();

    return "data";   // not found: the window will say so in its status bar
}

// (The #ifndef lets tests.cpp reuse this file without a second main().)
#ifndef CIS_TESTING
int main(int argc, char* argv[]) {
    QApplication app(argc, argv);                  // starts Qt: must exist before any window
    app.setStyle("Fusion");                        // a clean, modern look on every computer

    QMainWindow* window = buildWindow(findDataFolder());
    window->setAttribute(Qt::WA_DeleteOnClose);    // free the window when it is closed
    window->show();                                // windows stay hidden until you show() them

    return app.exec();                             // the "event loop": waits for clicks and typing until the window closes
}
#endif