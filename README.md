# 4-In-A-Row-In-C
📌 Project Overview

This project is a 4 in a Row (Connect Four) game implemented in pure C using the Windows Win32 API.
The game provides a graphical interface where two players take turns dropping pieces into a 7×6 grid until one player connects four pieces horizontally, vertically, or diagonally.

Player 1: Red (X)

Player 2: Blue (O)

Platform: Windows Desktop

Language: C

Graphics: Win32 GDI

🧩 Features

Interactive GUI using Win32 API

Clickable buttons to drop pieces into columns

Automatic gravity (pieces fall to the lowest available row)

Win detection:

Horizontal

Vertical

Diagonal (\ and /)

Visual board rendering with colored pieces

Automatic game reset after a win

🛠️ Technologies Used

C Programming Language

Windows.h / Win32 API

GDI (Graphics Device Interface) for drawing the board and pieces

📐 Game Rules

The game board consists of 6 rows × 7 columns.

Players alternate turns dropping pieces into columns.

A piece always falls to the lowest empty space in the selected column.

The first player to connect four pieces in a row (horizontally, vertically, or diagonally) wins.

After a win, the board resets automatically.

🧪 How to Compile & Run
Requirements

Windows OS

GCC (MinGW) or Microsoft Visual Studio

Win32 development support

Compile Using MinGW (Example)
gcc main.c -o connect4 -lgdi32 -luser32

Compile Using Visual Studio

Create a Win32 Desktop Application

Set language to C

Paste the code into the main .c file

Build and run

🎯 Controls

Click the “V” buttons at the top of each column to drop a piece

Red (X) always starts first

The game announces the winner via a message box

🧠 Code Structure Overview

Game Logic

initialize_board() – Resets the game board

drop() – Handles piece dropping logic

check_win() – Detects winning conditions

Win32 UI

WndProc() – Handles window messages

WM_PAINT – Draws the board and pieces

WM_COMMAND – Handles button clicks

Entry Point

WinMain() – Initializes and runs the application

🚀 Future Improvements

Draw detection (tie game)

Score tracking

Restart button

Sound effects

AI opponent (single-player mode)

Animations for falling pieces

👨‍💻 Author

B P Muhammed Mazin And Madhumitha S
Computer Science / Programming Project
Pure C – Win32 API

📄 License

This project is for educational purposes.
You are free to modify and expand it
