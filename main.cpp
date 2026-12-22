// main.cpp: the WINDOW of the application (Qt Widgets).   *** STARTER VERSION ***
// ======================================================================
// There is NO class in this file. The window is built by ordinary functions:
//
//     main()  ->  buildWindow()  ->  makeEventsTab(), makeResourcesTab(), ...
//
// In the tutorial (docs/TUTORIAL.html) you will paste code into the four
// ">>> [A] [B] [C] [D] <<<" lines below, step by step, until the app is complete.
// The #include lines are already complete: you never need to touch them.
// ======================================================================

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

// >>> [A] TABLE HELPERS AND FILL FUNCTIONS: paste new code ABOVE this line <<<

// >>> [B] ACTIONS (what happens on a click): paste new code ABOVE this line <<<

// >>> [C] SCREENS (one function per tab): paste new code ABOVE this line <<<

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

    // >>> [E] STEP 2 CODE GOES ABOVE THIS LINE <<<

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

    QMainWindow* window = buildWindow(findDataFolder());
    window->setAttribute(Qt::WA_DeleteOnClose);    // free the window when it is closed
    window->show();                                // windows stay hidden until you show() them

    return app.exec();                             // the "event loop": waits for clicks and typing until the window closes
}
#endif
