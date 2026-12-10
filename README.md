# Calendar and Event Manager (C++)

A command-line calendar written with object-oriented C++: it shows any month, navigates between months, and stores events that can be saved to and loaded from a file.

**Course:** C++ Programming (composite experiment), Zhejiang University of Technology (ZJUT), 2023
**Individual project**

## Features

- Shows the current month in a grid on start-up
- `N` next month, `P` previous month, `C` any year and month
- Add, view and delete events, and save or load them from a text file (for example `sample_events.txt`)

## Building

```bash
cd src
g++ -std=c++17 *.cpp -o calendar && ./calendar
```

## Report

[docs/Report.pdf](docs/Report.pdf)
