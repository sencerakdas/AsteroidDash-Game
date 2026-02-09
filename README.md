# Asteroid Dash: C++ Space Survival Game 🚀🌌

Asteroid Dash is a retro-style, terminal-based space survival game developed in **C++**. Players navigate a spacecraft through a hazardous asteroid field, managing limited resources like ammo and lives while striving for the highest score on the leaderboard.

## 🚀 Overview
The game simulates a 2D space environment where celestial objects (asteroids, life-ups, and ammo) appear over time. The core engine is built on **Object-Oriented Programming (OOP)** principles and utilizes efficient data structures to manage game entities and score history.

## ✨ Key Features
- **Dynamic Entity Management:** Uses **Linked Lists** to handle a stream of celestial objects with varying properties and appearance times.
- **Resource Management:** Players must balance movement, shooting (limited ammo), and survival (limited lives).
- **Persistent Leaderboard:** Stores the top 10 all-time high scores in a local file, maintaining a ranked list using custom sorting logic.
- **Customizable Player & Grid:** Spacecraft shapes and initial grid layouts are loaded from external configuration files.
- **Rotation Logic:** Celestial objects support complex shapes and can be extended with rotation mechanics for added difficulty.

## 🛠️ Technical Deep Dive
- **Memory Management:** Implements custom destructors and clean-up functions to ensure zero memory leaks, handling dynamically allocated objects and linked list nodes.
- **File I/O:** Robust parsing of custom game data formats for player stats, celestial objects, and game grids.
- **Game Loop:** A command-driven execution model where commands like `MOVE_UP`, `MOVE_LEFT`, and `SHOOT` are processed in discrete game ticks.
- **Modular Architecture:**
    - `AsteroidDash`: The main game engine managing the space grid and collisions.
    - `Player`: Encapsulates spacecraft state and movement boundaries.
    - `Leaderboard`: Manages a sorted linked list of `LeaderboardEntry` nodes.
    - `CelestialObject`: Represents asteroids and power-ups as nodes in a linked list.

## 📂 Project Structure
- `src/`: Core logic implementation (`.cpp` files).
- `include/`: Header files defining the class architectures (`.h` files).
- `data/`: (Recommended) Sample files for grids, players, and celestial objects.

## 💻 How to Run
The game expects several command-line arguments to initialize the environment:

1. Compile the project:
   ```bash
   g++ -Iinclude src/*.cpp -o AsteroidDash
