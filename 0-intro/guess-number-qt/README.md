# Guess the Number — Qt / Modern C++

A polished desktop guessing game inspired by the simple interaction loop of ABCya!'s Guess the Number.

## Features

- Adjustable range from 1 to 10,000
- Random secret number using `std::mt19937`
- Input validation and Enter-to-submit
- Feedback: too high / too low / correct
- Attempt counter and progress indicator
- New game and reveal actions
- Dark, responsive Qt Widgets interface

## Build

Requires Qt 6 Widgets and CMake 3.21+.

```bash
cmake -S . -B build
cmake --build build --config Release
```

Run the generated `GuessNumberQt` executable.

## Windows deployment

After building with Qt's MinGW kit, run:

```powershell
windeployqt path\to\GuessNumberQt.exe
```

Then distribute the executable together with the generated Qt DLLs and plugins.
