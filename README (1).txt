Four game implementation using the supplied BoardGame_Framework.h

Games:
1. SUS: 3x3 board. S and U players receive a point for each S-U-S line completed by their move. The higher score wins when the board is full.
2. Four-in-a-row: 6x7 board. A move selects a column and the mark falls to the lowest empty cell. Four consecutive marks horizontally, vertically, or diagonally win.
3. Obstacles Tic-Tac-Toe: 6x6 board. After every complete round, meaning one move by each player, two random empty cells become permanent obstacles marked with #. Four consecutive marks horizontally, vertically, or diagonally win. If no empty cells remain and nobody has won, the game is a draw.
4. Memory Tic-Tac-Toe: 3x3 board. Every mark is hidden (shown as ?) as soon as it is placed, so players must remember where everyone played. Three of your own marks in a row (horizontal, vertical, diagonal) wins. If the board fills with no winner it is a draw. All real marks are revealed when the game ends. The Smart AI plays fair: it can forget each mark with a 15% chance.

Files:
- Games.h
- Games.cpp
- ConsoleMain.cpp
- WindowsGUI.cpp

Build:
- Keep the original BoardGame_Framework.h unchanged in the same project folder.
- Use C++17.
- Console build: compile Games.cpp and ConsoleMain.cpp.
- Windows GUI build: compile Games.cpp and WindowsGUI.cpp as a Windows application and link the standard Windows libraries.

Each console game lets each player choose Human, Random Computer, or Smart AI. The Windows GUI includes Human vs Smart AI and two-human modes for all three games.
