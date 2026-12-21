# CIS Community Project — Beginner C++ Version

This version uses **procedural C++ only**.

## Concepts used
- Variables and strings
- `if`, `else`, `switch`
- Loops
- Functions
- `struct` for grouping related data
- `vector` for storing lists
- Basic file handling (`ifstream`, `ofstream`)
- CSV reading and writing

## OOP removed
There are no user-defined classes, objects, inheritance, polymorphism, virtual functions, constructors, or destructors.

## Features
1. View events
2. View resources and filter by category
3. View domains / teams
4. View announcements
5. Search across all sections (case-insensitive partial search)
6. View contact and help information
7. Add an event with input validation and save it to `data/events.csv`

## Folder structure
- `main.cpp` — all program logic and functions
- `data/` — CSV data files

## Compile and run (Windows with g++)
Open a terminal in this folder and run:

```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o cis_community.exe
.\cis_community.exe
```

Keep the `data` folder beside the executable/current project folder. Run the program from the project root so it can find `data/*.csv`.
