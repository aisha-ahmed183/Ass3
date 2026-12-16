# Assignment 3 OOP: Board Games

## Build and run

From the repository root, configure and build the console application with CMake:

```powershell
cmake -S ass3oop -B ass3oop/build
cmake --build ass3oop/build
```

Run the `ass3oop` target from Visual Studio or the generated build directory. The Word Tic-Tac-Toe game loads `dic.txt` from the repository root.

## Menu order

1. SUS
2. Four-in-a-row
3. 5x5 Tic-Tac-Toe
4. Word Tic-Tac-Toe
5. Misère Tic-Tac-Toe
6. Diamond Tic-Tac-Toe
7. 4x4 Tic-Tac-Toe
8. Pyramid Tic-Tac-Toe
9. Numerical Tic-Tac-Toe (Group)
10. Obstacles Tic-Tac-Toe (Group)
11. Infinity Tic-Tac-Toe (Group)
12. Ultimate Tic-Tac-Toe (Group)
13. Memory Tic-Tac-Toe (Group)

Infinity Tic-Tac-Toe removes each player's oldest mark when they place a fourth. In Ultimate Tic-Tac-Toe, a move directs the opponent to the matching mini-board; if that board is closed, they may choose any open mini-board.
