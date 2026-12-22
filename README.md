# CIS Community: desktop app (C++ and Qt), STARTER PROJECT

**Start here: open `docs/TUTORIAL.html` in your web browser.** It walks you, step by step, from this
starter (finished logic, empty window) to the complete application, with a picture after every step.
`docs/images/` has the same pictures as separate files.

```
CMakeLists.txt        the file you open in Qt Creator
data/                 the 5 CSV files (events, resources, teams, announcements, contacts)
src/core.h, core.cpp  THE CORE: all the logic (finished, tested, no Qt). Don't edit while following the tutorial.
src/main.cpp          THE WINDOW: starter version. You add to it step by step.
src/tests.cpp         automatic checks for core + window (used in Step 14)
solution/main.cpp     the finished main.cpp (through Step 12). Peek only when stuck.
docs/TUTORIAL.html    the step-by-step guide
```

Put this folder in a path without spaces (e.g. `C:\dev\cis_community`), open `CMakeLists.txt` in Qt Creator,
choose the run target `cis_community`, and press Run. You should see an empty window: that is correct for the starter.
