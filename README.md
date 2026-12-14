# Sea Travels

A C++ console application for managing sea travels departing from the Port of Varna.

The program keeps a record of sea travels — each one stores an identification number, route,
ship name, captain name, ticket prices and passenger counts for first and second class,
departure and arrival days, and a status. A menu-driven interface lets the user add travels,
list them all, search by price range or destination, sort records by destination, and persist
the data to a binary file. An additional submenu provides extra operations: listing completed
travels to a given destination, listing travels of a captain within a chosen period, updating
existing travel records (with business rules around status and departure dates), and
automatically updating travel statuses based on the current day.

## Features

- Add new sea travels with full details (route, ship, captain, prices, passengers, dates, status)
- Display all recorded travels in a formatted table
- Search travels by price interval or by destination
- Sort the travel records by destination
- Save and load the travel data from a binary file (`travels.dat`)
- List completed travels to a specific destination, ordered by departure day
- List travels of a given captain within a selected period
- Update travel records, with validation rules:
  - pending travels can only be edited at least 3 days before departure
  - ship and captain cannot be double-booked in an overlapping period
- Automatically move travels between *pending*, *in progress*, and *cancelled* statuses
  depending on the current day

## Requirements

- **Windows** — the program switches the console code page to 1251 so Bulgarian text
  displays correctly.
- A C++ compiler supporting C++11 or newer. The project was developed and tested with
  **Microsoft Visual C++ (MSVC)** from Visual Studio. The source uses a few MSVC-specific
  facilities (`strcpy_s`, `chcp`), so an MSVC environment is recommended.
- No external libraries or package managers are needed — only the C++ standard library.

## Build and Run

### Using the Developer Command Prompt for Visual Studio

```bat
cl /EHsc Source.cpp
sea-travels.exe
```

### Using any other compiler

Compile `Source.cpp` as a single C++ translation unit and run the resulting executable
from the folder that contains `travels.dat`:

```bat
g++ Source.cpp -o sea-travels.exe   (may require small adjustments for strcpy_s)
sea-travels.exe
```

## Usage

On start, the program loads `travels.dat` (if present) and shows the main menu:

```
1. Add sea travels
2. Display all sea travels on screen
3. Search and display travels
4. Sort the main array by destination (without displaying)
5. Save the array of sea travels to a file (binary)
6. Load the array of sea travels from a file (binary)
7. Additional functions
8. Exit the program
```

Data is saved to `travels.dat` automatically when the program exits. An empty
`travels.dat` is included in the repository so the program can be started immediately;
the first run with option `1` will populate it.

## Project Structure

```
├── Source.cpp     — the entire application (single translation unit)
├── travels.dat    — binary data file holding the travel records
├── README.md      — this file
└── .gitignore     — excludes compiled binaries, build output, and IDE caches
```