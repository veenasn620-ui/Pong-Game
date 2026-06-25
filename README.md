#  Pong Game in C++ (SDL2)

A classic **2D Pong game** built completely from scratch using **C++** and **SDL2**. This project demonstrates the fundamentals of game programming, including game loops, object-oriented design, collision detection, AI movement, score tracking, and file handling.

---

##  Features

- 800 × 600 game window
- Smooth real-time keyboard controls
- Player vs AI gameplay
- Collision detection
- Dynamic ball movement
- Ball speed increases after paddle collisions
- Score tracking
- High score saved to a file
- Pause and resume
- Restart game
- Clean Object-Oriented Programming (OOP) structure
- Stable 60 FPS game loop
- Proper error handling

---

##  Controls

| Key | Action |
|------|--------|
| **W** | Move paddle up |
| **S** | Move paddle down |
| **P** | Pause / Resume |
| **R** | Restart game |
| **ESC** | Quit |

---

##  Technologies Used

- C++
- SDL2
- Object-Oriented Programming
- g++

---

##  Project Structure

```
Pong-Game/
│
├── pong.cpp
├── README.md
├── .gitignore
└── highscore.txt (generated automatically)
```

---

##  Game Architecture

### Game Class
Responsible for:

- Window creation
- SDL initialization
- Main game loop
- Input handling
- Updating game state
- Rendering
- Cleanup

### Paddle Class

Handles:

- Paddle movement
- Boundary checking
- Rendering

### Ball Class

Handles:

- Ball movement
- Wall collisions
- Paddle collisions
- Reset after scoring
- Speed increase

---

##  Gameplay

The player controls the left paddle while the computer controls the right paddle.

The objective is to score points by sending the ball past the opponent's paddle.

Each paddle collision slightly increases the ball speed, making the game progressively more challenging.

The game ends when either the player or the AI reaches **10 points**.

Press **R** to start a new game.

---

## uild Instructions

### Install SDL2 (Ubuntu)

```bash
sudo apt update
sudo apt install libsdl2-dev
```

### Compile

```bash
g++ pong.cpp -o game $(sdl2-config --cflags --libs)
```

### Run

```bash
./game
```

---

## High Score

The highest player score is automatically stored in:

```
highscore.txt
```

The file is created automatically after playing.

---

## Future Improvements

- Main menu
- Sound effects
- Background music
- Multiple difficulty levels
- Better AI
- Power-ups
- Multiplayer mode
- Particle effects
- Animated UI
- Full-screen support

---

## Concepts Demonstrated

- Game Loop
- Object-Oriented Programming
- Collision Detection
- Keyboard Input
- Rendering
- Frame Rate Control
- Basic AI
- File Handling
- Error Handling
- Real-Time Graphics Programming

---

## 👩‍💻 Author

**Veena Sadasivan Nair**

Master's Student in Data and Computer Science


