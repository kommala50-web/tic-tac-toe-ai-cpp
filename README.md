# 🎮 Tic Tac Toe AI (C++)

## 📌 Overview

This project is a **console-based Tic Tac Toe game** built in **C++** that goes beyond a basic implementation by integrating **Artificial Intelligence (Minimax algorithm)**, **sound effects**, and an enhanced **user interface**.

It demonstrates core programming concepts along with advanced logic and user interaction.

---

## 🚀 Features

### 🤖 AI Opponent (Minimax)

* Smart AI using the **Minimax algorithm**
* AI never loses (optimal gameplay)

### 🎨 Enhanced UI

* Colored board display using ANSI escape codes
* Dynamic updates after every move

### 👤 Player Interaction

* Custom player name input
* Clear prompts and validation

### ⏱ Score Tracking

* Tracks:

  * Player wins
  * AI wins
  * Draws
* Persistent within session

### 🔊 Sound Effects

* Click sound on moves
* Win / Lose / Draw sounds
* Uses Windows API (`PlaySound`)

---

## 🧱 Project Structure

```id="z9v3kt"
TASK4/
│
├── main.cpp
├── game.exe
├── click.wav
├── win.wav
├── lose.wav
├── draw.wav
```

---

## ⚙️ Technologies Used

* C++
* Object-Oriented Concepts
* Minimax Algorithm
* Windows API (`PlaySound`)
* ANSI Escape Codes (for colors)

---

## ▶️ How to Run

### Step 1: Compile

```id="h8s5b1"
g++ main.cpp -o game -lwinmm
```

### Step 2: Run

```id="c9j2d0"
.\game
```

---

## 🔊 Sound Setup (Important)

Make sure all `.wav` files:

* Are in the same folder as `game.exe`
* Are in **PCM 16-bit format**

If sound doesn't work:

* Convert using Audacity:

  * Format: `WAV (Microsoft) signed 16-bit PCM`

---

## 🎮 Gameplay

* Player uses **X**
* AI uses **O**
* Choose positions from **1–9**
* Game continues until:

  * Player wins
  * AI wins
  * Draw

---

## ⚠️ Limitations

* Windows-only (uses `PlaySound`)
* No persistent score saving
* Basic console UI

---

## 🔮 Future Improvements

* Difficulty levels (Easy / Medium / Hard)
* Leaderboard with file storage
* Cross-platform sound support (SFML)
* GUI version (Qt / SDL)

---

## 👨‍💻 Author

Vijay

---

## 📢 Disclaimer

This project is developed for educational and demonstration purposes.

---
