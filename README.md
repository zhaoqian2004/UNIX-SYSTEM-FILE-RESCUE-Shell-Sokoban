# UNIX SYSTEM: FILE RESCUE

A Sokoban puzzle game combined with UNIX command-line missions.

## 1. Project Introduction

UNIX SYSTEM: FILE RESCUE is a puzzle game developed with C++17 and Raylib.

The project is based on the Sokoban puzzle game Load-n-Lock. It extends the original puzzle gameplay by introducing a virtual UNIX terminal and system recovery missions.

Players act as system administrators. They must solve Sokoban puzzles and complete UNIX command-line tasks to repair the virtual system and progress through the game.

## 2. Reference Project

This project was developed based on the following open-source project:

- Project: Load-n-Lock
- GitHub: https://github.com/h8man/Load-n-Lock

The original project provided the basic Sokoban puzzle gameplay structure.

This project adds UNIX command-line missions, a virtual file system, and puzzle-terminal interaction.

## 3. Main Features

### Sokoban Puzzle Gameplay

- Move the player using keyboard controls.
- Push boxes onto target positions.
- Complete the puzzle to unlock the recovery mission.

## 🎮 Controls & Gameplay

| Key | Action |
| :--- | :--- |
| `W A S D` / `Arrow Keys` | Move player & push crates (Sokoban mode) |
| `T` | Open UNIX Terminal (available after connecting all crates) |
| `Enter` / `Backspace` | Execute or edit commands inside Terminal |
| `Esc` | Close Terminal (when open) / Quit game (when closed) |
| `N` / `P` | Next / Previous level |
| `R` | Reset current level |
| `G` | Toggle sprite graphics / fallback vector graphics |

### Virtual UNIX Terminal

The game provides a virtual terminal where players can enter UNIX commands.

Supported commands include:

| Command | Description |
|---|---|
| `pwd` | Display the current directory |
| `ls` | List files and directories |
| `cd` | Change the current directory |
| `mkdir` | Create a directory |
| `touch` | Create a file |
| `cat` | Display file contents |
| `write` | Write content to a file |
| `chmod` | Change file permissions |
| `cp` | Copy a file |
| `mv` | Move or rename a file |

### Virtual File System

The game implements a virtual file system that manages files, directories, file contents, and permissions.

All file operations take place inside the game.

### Stage-Based Recovery Missions

Each stage contains different UNIX command-line missions.

| Stage | Recovery Mission |
|---|---|
| 1 | Find and read `system.log` |
| 2 | Inspect and change `config.txt` permissions to 644 |
| 3 | Create a `backup` directory and `recovery.txt` |
| 4 | Copy `data.txt` and rename the backup file |
| 5 | Create a `system` directory and write a recovery report |

### Puzzle and Terminal Integration

Players must complete the designated Sokoban puzzle before proceeding with the UNIX recovery mission.

The game displays:

- `DEVICE CONNECTED!` when the puzzle objective is completed.
- `SYSTEM REPAIRED!` when the terminal recovery mission is completed.

## 4. Score & Rating System

The game includes a score and rating system that evaluates the player's overall progress.

### In-Game Score Display

The HUD displays the following information:

- Moves: Number of player movements in the current stage.
- Level Score: Score earned in the current stage.
- Total Score: Cumulative score across the game.

### Stage Completion Score

When a stage is completed, the game displays the stage score and total score.

### Final Rating

After completing the final stage, the game displays the final score and rating.

| Total Score | Rating |
|---|---|
| 8,000 or more | S |
| 5,000 or more | A |
| Below 5,000 | B |

The rating is determined by the player's cumulative score across all stages.

## 6. Screenshots

### Main Menu
The main menu displayed when the game starts.
<img width="1239" height="919" alt="image" src="https://github.com/user-attachments/assets/7a1c495d-d8f6-453c-8683-2396a029506f" />

### UNIX Terminal Mission
After completing the puzzle requirement, the terminal mission becomes available. Use virtual UNIX commands to perform system recovery tasks.
<img width="1184" height="925" alt="image" src="https://github.com/user-attachments/assets/688e0599-ade9-4cb7-9ee5-37674fb8fce3" />

### Level Completed
The level completion screen appears after both the puzzle and terminal mission have been completed.
<img width="1181" height="760" alt="image" src="https://github.com/user-attachments/assets/3d6c64cf-a353-47eb-8745-0513faa7e423" />

## 7. Gameplay Demo

Watch the gameplay demo using the link below.

- **Demo Video:** (https://youtu.be/P0D65bD6U6A)

The video demonstrates the following features:

- Sokoban puzzle gameplay
- Opening the UNIX terminal and entering commands
- Unlocking the terminal mission after completing the puzzle requirement
- Completing the system recovery task and progressing to the next stage

## 8. Development Environment

- Language: C++17
- IDE: Visual Studio 2022
- Graphics Library: Raylib
- Platform: Windows

## 9. Project Structure

```text
Unixsystem/
├── assets/
│   └── levels/
├── src/
│   ├── assets/
│   ├── audio/
│   ├── core/
│   ├── game/
│   ├── input/
│   └── renderer/
├── UnixFileSystem.cpp
├── UnixMission.cpp
├── UnixTerminal.cpp
└── Load & Lock.cpp
```

## 10. How to Run

1. Download or clone this repository.
2. Open the Visual Studio solution or project file.
3. Build the project using the appropriate configuration.
4. Run the generated executable.

The project uses Raylib for graphical rendering.

## 11. Controls

The game uses keyboard controls for player movement, puzzle interaction, and terminal input.

Please refer to the in-game instructions for the exact key bindings.

## 12. What I Added

Compared with the reference project, this project introduces:

- A virtual UNIX terminal.
- A virtual file system.
- Stage-based UNIX recovery missions.
- File and directory management commands.
- File permission management.
- Puzzle completion requirements for terminal missions.
- Recovery progress messages.

## 13. References

- Load-n-Lock: https://github.com/h8man/Load-n-Lock

## 14. License

This project is based on the Load-n-Lock reference project.

Please refer to the original project's license and applicable third-party library licenses when using or distributing this project.
