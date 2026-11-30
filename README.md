<div align="center">

# 🏏 Cricket Pro

### A 2D arcade cricket game in modern C++ and raylib

Bat, bowl and play tournaments with five shot types, three bowling styles, live weather, instant replays and on-screen help, all in a single lightweight executable.

![C++](https://img.shields.io/badge/C%2B%2B17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![raylib](https://img.shields.io/badge/raylib-000000?style=for-the-badge&logo=raylib&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-064F8C?style=for-the-badge&logo=cmake&logoColor=white)
![Windows](https://img.shields.io/badge/Windows-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)

</div>

---

## 📸 Screenshot

![Main menu](docs/screenshots/menu.png)

## ✨ Features

- **Game modes**: quick *New Match* or a multi-team *Tournament*.
- **Batting**: five shot types (Defensive, Drive, Cut, Pull, Sweep) with timing-based ball physics.
- **Bowling**: Fast, Medium and Spin styles.
- **Instant replay** of the last delivery from a recorded replay buffer.
- **Dynamic conditions**: in-game clock and weather display.
- **Settings menu** and a toggleable help overlay.

## 🎮 Controls

| Key | Action |
|---|---|
| `Space` | Bowl / play shot |
| `1`–`5` | Select shot: Defensive · Drive · Cut · Pull · Sweep |
| `F` / `M` / `S` | Bowling style: Fast · Medium · Spin |
| `R` | Replay last ball |
| `H` | Toggle help |
| `Enter` | Confirm / continue |
| `Esc` | Back to menu |

## 🛠 Build

**Requirements:** a C++17 compiler and CMake 3.16+. raylib is used from your system if installed, otherwise CMake downloads and builds it automatically.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/cricket-pro            # Windows: build\Release\cricket-pro.exe
```

Quick build with MinGW and a local raylib:

```bash
g++ -std=c++17 src/main.cpp src/helpers.cpp -I<raylib>/src -L<raylib>/src \
    -lraylib -lopengl32 -lgdi32 -lwinmm -o cricket-pro.exe
```

## 📁 Structure

```
cricket-game-raylib/
├── src/
│   ├── main.cpp      # game states, batting/bowling, menus, replay system
│   ├── helpers.cpp   # math & drawing helpers
│   └── helpers.h
└── CMakeLists.txt
```

---

<div align="center">Built by <a href="https://github.com/Smmedy06">@Smmedy06</a></div>
