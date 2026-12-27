# CIS Community: Resource & Help Desk System

A desktop application written in **C++ with Qt 6 (Qt Widgets)**. It gives the CIS community one place to
see events, find learning resources, meet the teams, read announcements, search everything at once,
and find contact and help information. Administrators can add new events from inside the app.

**Team:** SHEHRYAR UL HAQ , AFFAN FAISAL QURESHI, ABUZAR FAROOQI

## Features

| Tab | What it does |
|---|---|
| **Events** | Table of upcoming events. **Add an event (admin)** opens a form; the date, time and ID are checked, and the event is saved to `data/events.csv`. |
| **Resources** | Learning resources with a **category filter**. Double-click a row to open its link in the browser. |
| **Domains / Teams** | The community's teams and their contacts. |
| **Announcements** | Latest announcements. |
| **Search** | One keyword searches events, resources, teams, announcements and contacts at once, and shows the matches in a single table. |
| **Contact & Help** | Contact people and a short help guide. |
| **About** | Credits. |

## build and run

**Requirements:** Qt 6 with Qt Creator (installed with the Qt Online Installer from qt.io), including CMake and a
compiler kit. The project was developed and tested with Qt 6.12.1, MinGW 64-bit, on Windows.

1. Put the project in a folder whose path has no spaces or special characters, for example `C:\dev\cis_community`.
2. Start Qt Creator, choose **File → Open File or Project…**, and select `CMakeLists.txt`.
3. On the *Configure Project* page, tick your Desktop kit and click **Configure Project**.
4. Choose the run target **cis_community** (kit selector, bottom-left) and press **Run** (Ctrl+R).

The program finds the `data` folder by itself: it looks next to the program, in the folders above it, and in
the project folder.

### Running the packaged app (Windows, no Qt needed)

The release zip contains `cis_community.exe`, the Qt DLL files, and a `data` folder. Unzip it into a normal folder
(not *Program Files*, because the app writes new events into `data`) and double-click `cis_community.exe`.

To make such a package yourself: build in **Release**, copy `cis_community.exe` into a new folder, run
`windeployqt cis_community.exe` from the *Qt MinGW* command prompt in that folder, then copy the `data` folder next to it.

## Automated tests

`src/tests.cpp` contains 66 checks. The first part tests the logic (text helpers, date and time validation, CSV reading and
writing, saving events, search). The second part builds the real window, clicks buttons and types text by itself, and checks
what appears (tables, filter, search, the Add Event form with a wrong date, Cancel, and a duplicate ID).

In Qt Creator, choose the run target **tests**. Under *Projects → Run → Environment* add the variable
`QT_QPA_PLATFORM` = `offscreen` (so no windows are shown), then run. The output ends with:

```
66 / 66 checks passed
```

The tests work on a temporary copy of `data/`, so they never change your files. They expect the data folder to hold the
original sample data (3 events), so remove any events you added while trying the app before running them.

## Project structure

```
CMakeLists.txt     project file (Qt Creator opens this)
README.md          this file
data/              the data, as CSV files (see below)
src/
  core.h           the data structures and the list of logic functions
  core.cpp         the logic: text helpers, validation, CSV, loading/saving, search, adding events
  main.cpp         the window (Qt): one function per tab, built from plain functions, no classes
  tests.cpp        the automated checks
```

### Design

The program has two layers:

- **Core** (`core.h`, `core.cpp`): all the logic. It uses only standard C++, never prints and never opens a window.
  Functions take values and *return* results (a list, true/false, or a message where an empty text means "no problem").
- **Window** (`main.cpp`): shows the data and reacts to clicks. A click calls a core function, and the window displays
  the answer. The window contains no business rules.

Because of this split, the logic can be tested without a screen, and the interface can change without touching the logic.

Rules for contributors: no Qt types in `core.*`; new logic goes into `core.cpp` with a test in `tests.cpp`; the window
only collects input, calls the core and shows the result; run the tests before every commit.

## Data files

All files are in `data/`, with a header line and one record per line. Fields that contain commas are written in double quotes.

| File | Columns |
|---|---|
| `events.csv` | `id,title,date,time,venue,description` |
| `resources.csv` | `id,title,category,link,description` |
| `teams.csv` | `id,name,domain,description,contact` |
| `announcements.csv` | `id,title,date,content` |
| `contacts.csv` | `name,role,email,details` |

Rules applied when adding an event: ID, title and venue are required; the date must be a real date in `YYYY-MM-DD` format
(for example, 2026-02-31 is rejected); the time must be `HH:MM` in 24-hour format; the ID must not already exist.
A row with the wrong number of columns is skipped when loading, and a warning appears in the status bar.

## Possible next steps

- Delete and edit events.
- Forms to add resources, teams and announcements (copy the Add Event pattern: a core function with a test, then the form).
- Sort tables by clicking a column header, and colour-code past and upcoming events.
- A style sheet for a custom colour theme.
