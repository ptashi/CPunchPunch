# 🥊 CPunchPunch

**CPunchPunch** is a 2D fighting game developed using **C++**, **Object-Oriented Programming (OOP)**, and **Raylib**.

Set on the University of Connecticut (UConn) campus, players will battle against characters inspired by our team members, with the ultimate goal of defeating our final boss, **Professor Song Han**.

## ⚙️ Installation & Setup

CPunchPunch is developed using **C++ and Raylib**. Follow the instructions below to set up the project on **Windows using Visual Studio Code**.

### 1. Prerequisites

Make sure you have the following installed:

- [Visual Studio Code](https://code.visualstudio.com/)
- **C/C++ Extension** by Microsoft
- **CMake Tools Extension** by Microsoft
- [Git](https://git-scm.com/downloads)
- [MSYS2](https://www.msys2.org/)

Open the **MSYS2 MINGW64** terminal and install the required development tools:

```bash
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja git
```

Verify that the tools are installed:

```bash
g++ --version
cmake --version
ninja --version
git --version
```

### 2. Clone the Repository

Open your terminal and run:

```bash
git clone https://github.com/USERNAME/CPunchPunch.git
cd CPunchPunch
```

Replace `USERNAME` with the repository owner's GitHub username.

### 3. Configure Raylib

Raylib is automatically downloaded and configured through **CMake**, so there is no need to install it manually.

From the main `CPunchPunch` directory, run:

```bash
cmake -S . -B build -G Ninja
```

This configures the project and downloads Raylib 5.5 during the initial setup.

### 4. Build & Run

Compile the game:

```bash
cmake --build build
```

Launch CPunchPunch:

```bash
./build/CPunchPunch.exe
```

**For subsequent runs**, after making changes to the code, simply run:

```bash
cmake --build build
./build/CPunchPunch.exe
```

All commands should be run from the main `CPunchPunch` directory using the **MSYS2 MINGW64 terminal**.

### 5. Troubleshooting

- **`g++` not recognized:** Make sure you are using the MSYS2 MINGW64 environment and have installed the compiler.
- **`raylib.h` not found:** Verify that CMake configured successfully. If the project builds but VS Code still shows an error, configure IntelliSense to use the CMake Tools extension.
- **Missing `CMakeCache.txt`:** Run `cmake -S . -B build -G Ninja` before building.
- **Build errors:** Verify that CMake, Ninja, and the C++ compiler are installed correctly.

**Note:** The `build/` directory is automatically generated and should be included in `.gitignore`.

For additional information, refer to the [Raylib documentation](https://www.raylib.com/).

---

## 🎮 Game Mechanics

### Visuals

- **Backgrounds:** Fighting arenas will feature recognizable locations around the UConn campus.
- **Characters:** Playable characters will be pixelated versions of our team members.
- **Character Archetypes:** We may implement four different character archetypes, each with unique fighting styles and abilities.
- **Final Boss:** Professor Songhan will serve as the final opponent.

### Movement & Combat

Choose an arena, then move within striking range. Each player starts with 100 HP.

| Player | Movement | Light punch | Heavy punch |
| --- | --- | --- | --- |
| P1 Aleks | Left / Right arrows | S | D |
| P2 Thomas | F / H | J | — |

Aleks can also jump with Up, crouch with Down, and kick with X (light) or C (heavy).

Light and heavy punches deal 4 and 8 damage and push the opponent 18 and 96 pixels respectively, limited by the arena edge. Each attack connects at most once.

The round ends at zero HP or after 99 seconds. Higher remaining HP wins, and equal HP means a draw. Click **Play Again** (Enter) for a rematch in the same arena or **Home Screen** (Backspace) to return to the title.

### Adding attacks

Give each supported animation its own sprite frames, timing and frame-relative hitboxes. An empty hitbox marks an inactive frame. Set the animation's attack field using the player's key bindings, for example

```cpp
.attack = Combat::Move(Combat::LightPunch, keys.lightPunch, Stance::Crouching)
```

The default stance is standing. Use a shared impact preset or pass a custom pair such as `{7, 30}` for 7 damage and 30 pixels of push. Leave unsupported animations empty. Use `Stance::Command` for moves triggered by a character's input sequence.

Call `Combat::Select` with the movement fallback when unlocked, then use `Combat::Transition` to start the selected animation. Advance the animation each frame. Gameplay resolves both fighters' hits and applies knockback automatically. See Thomas.h for a one-move example.

## 🏆 Game Modes

We are currently considering two possible directions for the game.

### Option 1: Championship Mode (Local Multiplayer)

- Two players compete against each other using the same keyboard.
- Players battle through a championship-style tournament.
- The final championship opponent will be Professor Songhan.

### Option 2: Story Mode (Single Player)

- Players progress through different levels set around UConn.
- Each level features NPC opponents that players must defeat to advance.
- The final level will feature a boss fight against Professor Songhan.

Both game modes are currently being considered, and the final direction will depend on our development progress and available time.

## 🛠️ Technologies

- **Language:** C++
- **Graphics Library:** Raylib 5.5
- **Programming Paradigm:** Object-Oriented Programming (OOP)
- **Build System:** CMake + Ninja
- **Development Environment:** Visual Studio Code
- **Game Type:** 2D Fighting Game

## 🚧 Development Status

CPunchPunch is currently in the **planning and early development stage**.

Our initial focus will be on implementing character movement, basic combat, and game visuals. Additional mechanics, character archetypes, and game modes will be considered as development progresses.
