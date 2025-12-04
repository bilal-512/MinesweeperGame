# Minesweeper Game

A classic Minesweeper game implementation built with C++ and Raylib, featuring a graphical user interface and efficient data structure design using queues and stacks.

## Features

- Classic Minesweeper gameplay
- Graphical interface powered by Raylib
- Efficient grid management using queues
- Flag marking for suspected mines
- Automatic cell revealing with BFS/DFS logic
- Cross-platform compatibility (Windows, macOS, Linux)

## Prerequisites

Before you begin, ensure you have the following installed on your system:

### Windows

- **MinGW-w64** (GCC compiler) - Download from [MinGW-w64](https://www.mingw-w64.org/)
- **Raylib** - Download from [Raylib Official Site](https://www.raylib.com/)
- **Git** (optional, for cloning the repository)

### macOS

```bash
brew install raylib gcc
```

### Linux

```bash
sudo apt-get install build-essential libraylib-dev
```

## Installation

### 1. Clone the Repository (or download the source code)

```bash
git clone https://github.com/bilal-512/MinesweeperGame
cd MinesweeperGame
```

### 2. Install Raylib

#### Windows
- Download Raylib from the official website
- Extract it to a known location (e.g., `C:\raylib`)
- Add the library path to your compiler settings

#### macOS/Linux
Raylib can be installed via package managers as shown in Prerequisites.

### 3. Build the Project

#### Using the provided build task (VS Code)

1. Open the project in VS Code
2. Press `Ctrl+Shift+B` to run the build task
3. The executable will be generated in the project directory

#### Manual compilation (Command Line)

```bash
g++ -o main main.cpp -lraylib -lm
```

Or with more detailed options:

```bash
g++ -fdiagnostics-color=always -g main.cpp -o main.exe -lraylib
```

## Running the Game

### From Command Line

```bash
./main.exe
```

or on macOS/Linux:

```bash
./main
```

### From VS Code

1. Build the project (Ctrl+Shift+B)
2. Run the executable from the terminal or use the debug configuration

## How to Play

- **Click on cells** - Reveal a cell
- **Right-click on cells** - Flag a cell as a suspected mine
- **Left-click again on flagged cells** - Unflag the cell
- **Goal** - Reveal all non-mine cells without clicking on any mines
- **Win** - When all safe cells are revealed
- **Lose** - When you click on a mine

## Project Structure

```
MinesweeperGame/
├── main.cpp          # Primary game implementation
├── main.exe          # Compiled executable
├── .git/             # Git repository
├── .vscode/          # VS Code configuration
└── README.md         # This file
```

## Code Overview

### Key Classes

- **Cell** - Structure representing individual grid cells with properties:
  - `isMine` - Whether the cell contains a mine
  - `revealed` - Whether the cell has been revealed
  - `isFlagged` - Whether the cell is flagged as a suspected mine
  - `nMines` - Number of adjacent mines

- **Grid** - Manages the game grid using queue-based data structure:
  - `initializeGrid()` - Initialize the game board
  - `getCell()` - Retrieve cell information
  - `getRows()` / `getCols()` - Get grid dimensions

## Contributing

We welcome contributions! Here's how you can help:

### Ways to Contribute

1. **Bug Reports** - Found a bug? Open an issue with detailed description
2. **Feature Requests** - Have an idea? Share it in the issues section
3. **Code Improvements** - Performance optimizations and refactoring
4. **Documentation** - Help improve README and code comments

### Steps to Contribute

1. **Fork the repository** (if using GitHub)
2. **Create a feature branch**
   ```bash
   git checkout -b feature/your-feature-name
   ```
3. **Make your changes**
   - Keep code clean and well-commented
   - Follow the existing code style
   - Test your changes thoroughly

4. **Commit your changes**
   ```bash
   git commit -m "Add your meaningful commit message"
   ```

5. **Push to your branch**
   ```bash
   git push origin feature/your-feature-name
   ```

6. **Create a Pull Request**
   - Describe your changes clearly
   - Reference any related issues
   - Wait for review and feedback

### Code Style Guidelines

- Use meaningful variable and function names
- Add comments for complex logic
- Follow C++ best practices
- Keep functions focused and modular
- Use proper indentation (4 spaces or tabs consistently)

### Areas for Contribution

- [ ] Add difficulty levels (easy, medium, hard)
- [ ] Implement timer functionality
- [ ] Add score tracking and leaderboard
- [ ] Improve UI/UX with better graphics
- [ ] Add sound effects
- [ ] Implement multiplayer features
- [ ] Create unit tests
- [ ] Optimize data structures
- [ ] Add configuration file support

## Troubleshooting

### Compilation Errors

**Error: `raylib.h: No such file or directory`**
- Ensure Raylib is properly installed
- Check include paths in your compiler settings
- On Windows, verify the Raylib installation directory

**Error: `undefined reference to raylib functions`**
- Link the Raylib library with `-lraylib` flag
- Ensure Raylib library files are in the system path

### Runtime Issues

**Window doesn't open**
- Check that your graphics drivers are up to date
- Verify Raylib is correctly installed
- Try running from the same directory as the executable

## License

This project is open source and available for educational purposes. Please check the LICENSE file if present for specific terms.

## Support

For issues, questions, or suggestions:
- Open an issue on the repository
- Check existing issues for similar problems
- Provide detailed information including OS, compiler version, and error messages

## Future Enhancements

- [ ] Multiplayer mode
- [ ] Difficulty settings
- [ ] High score tracking
- [ ] Custom board sizes
- [ ] Themes and customization
- [ ] Mobile version
- [ ] Online leaderboards

---

Happy Minesweeping! 🎮
