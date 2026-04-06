# 24 Game

A WinUI 3 desktop app for the classic 24-point card game.

## How to Play

The goal is to use the four card values with `+`, `-`, `×`, `÷` to make **24**.

- 🎴 **Deal** — deal 4 new cards (guaranteed solvable)
- 💡 **Solution** — reveal one possible solution (shown in the top-right corner)

## Screenshot

![24 Game](Assets/screenshot.png)

## Build

### Prerequisites

- Visual Studio 2022 (v18) or later
- Windows App SDK 1.8
- C++/WinRT

### Steps

```
cd D:\Projects\24Game
msbuild 24Game.slnx /p:Configuration=Debug /p:Platform=x64
```

### Run

```powershell
Add-AppxPackage -Register "target\x64\Debug\24Game\AppxManifest.xml"
explorer.exe "shell:AppsFolder\59a3298e-f400-4c42-9776-53a8ef10723f_hfypsjjwg3dbe!App"
```

Or use VS Code tasks: `Ctrl+Shift+B` to build, or run the **Run** task.

## Project Structure

```
24Game/
├── src/
│   ├── App.xaml / .cpp / .h          # Application entry
│   ├── MainWindow.xaml / .cpp / .h   # Main window UI
│   ├── MainWindow.idl                # WinRT interface
│   ├── GameEngine.h / .cpp           # 24-point solver (backtracking)
│   └── pch.h / .cpp                  # Precompiled header
├── Assets/
│   ├── Cards/                        # 52 SVG playing cards (cardsJS, MIT)
│   └── *.png                         # App icons and logos
├── .vscode/
│   ├── tasks.json                    # Build / Register / Run / Debug tasks
│   └── launch.json                   # Debugger configuration
├── 24Game.slnx                       # Solution file
├── 24Game.vcxproj                    # Project file
├── Package.appxmanifest              # MSIX package manifest
└── packages.config                   # NuGet dependencies
```

## Algorithm

The solver uses **backtracking** to enumerate all possible combinations:

1. Pick any 2 cards from the remaining set
2. Try all 6 operations: `a+b`, `a-b`, `b-a`, `a×b`, `a÷b`, `b÷a`
3. Replace the 2 cards with the result, recurse
4. If 1 card remains and equals 24, a solution is found

When showing the solution, the algorithm also tracks the expression string.

## Credits

- Playing card SVGs from [cardsJS](https://github.com/richardschneider/cardsJS) by Richard Schneider (MIT License)
- Original card designs by [Chris Aguilar](http://code.google.com/p/vectorized-playing-cards/) (Public Domain)
