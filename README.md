# Painformers: Rise of the Trolls

## Game Description

**Painformers: Rise of the Trolls** is a 2D platformer puzzle game built with the **iGraphics** library in C++.  
The player faces tricky traps that trigger in unexpected ways and must carefully time movements to reach the checkpoint.  
The game records the player’s completion time, and the **Hall of Fame** showcases the lowest times achieved across all levels.

## Features
- 🎮 6 unique levels, each with different traps and puzzles.
- 🪤 Multiple trap types (spikes, bouncers, wells, inverted controls).
- 🕒 Completion time tracking for each level.
- 🏆 Hall of Fame to display fastest runs.
- 🎨 Custom menus (Home, Level select, Credits, Instructions, Hall of Fame).
- 👾 Character with movement, jumping, and collision detection.
- 💾 Persistent data storage for player records.

## Project Details
- **IDE:** Visual Studio 2013 (or newer)
- **Language:** C++
- **Platform:** Windows PC
- **Genre:** 2D Puzzle Platformer

## Technical Architecture

The project is structured into modular header files for scalability and clean code management:

- `utility.hpp`: Global variables and utility functions.
- `menu.hpp`: Menu navigation, rendering, and controls.
- `character.hpp`: Character class with movement and animation.
- `traps.hpp`: Trap classes (Spike, Bouncer, etc.).
- `level1.hpp` to `level6.hpp`: Separate logic for each game level (initialization, drawing, traps).
- `iMain.cpp`: The main game loop (iDraw), handles level transitions, timing, and updates.

We implemented OOP concepts like:
- **Classes & Objects**
- **Constructor Overloading**
- **Method Overloading**
- **Static Instances**

This allowed cleaner code and easier debugging while keeping the project scalable.

## How to Run the Project

Make sure you have the following installed:
- **Visual Studio 2013 (or newer)**
- **iGraphics Library** (included in this repository)

Steps:
1. Clone the repository to your system.
2. Open Visual Studio → `File → Open → Project/Solution`.
3. Locate and open the `.sln` file.
4. Build the solution → `Build → Build Solution`.
5. Run the project with → `Debug → Start Without Debugging`.

## How to Play

### **Controls**
| Action        | Key |
|---------------|-----|
| Move Left     | `A` |
| Move Right    | `D` |
| Jump          | `Space` |
| Back to Menu  | Mouse Click on Back Button |

### **Game Rules**
- Reach the checkpoint while avoiding traps.
- Each trap is designed to confuse the player with timing and mechanics.
- Completion time is recorded; the **lowest time** for each level is saved in `data.txt`.
- Check the **Hall of Fame** to see the best records.

## Project Contributors
1. Rohan Rahim 
2. Nazmus Shakib 
3. Shafayat Bin Islam Rian 

## Screenshots

### **Menu**
<img width="1278" height="717" alt="Screenshot 2025-09-23 200911" src="https://github.com/user-attachments/assets/f019c7a0-c689-490b-a47d-e75fe5540d50" />

<img width="1275" height="717" alt="Screenshot 2025-09-23 200924" src="https://github.com/user-attachments/assets/6e489a7f-cc68-4242-b249-223168ac956d" />

<img width="1276" height="715" alt="Screenshot 2025-09-23 201006" src="https://github.com/user-attachments/assets/7ba2b551-32bd-49d0-93be-050322ce2950" />



### **Gameplay**
<img width="1276" height="718" alt="Screenshot 2025-09-23 204807" src="https://github.com/user-attachments/assets/89c2f58a-cc9a-40ca-bb42-c1ec6e0a1d27" />
<img width="1276" height="720" alt="Screenshot 2025-09-23 204831" src="https://github.com/user-attachments/assets/c1b439e9-d46a-4080-b3ca-994dd55c2a7c" />




## YouTube Link
[🎥 Painformers Gameplay Recording](https://www.youtube.com/watch?v=lKF9HqC0znQ)

## Project Report
[📄 Project Report: Painformers](https://drive.google.com/file/d/1aB65d5V-Q3gyog7rFHgRlCd-QVZE_Ri7/view?usp=drive_link)

---
