CLI Implementation of TwixT game [Course Project for CS0.101 Computer Programming (Monsoon 2025)]

Rules:
1. Player 1 moves first, following which the turns alternate.
2. Player 1 has two reserved rows at the vertical ends of the grid (rows 0 and 23) where only Player 1 can place pins. Player 2 has two reserved columns at the horizontal ends of the grid (columns 0 and 23), where only Player 2 can place pins.
3. The goal of the game for both players is to connect their respective reserved areas with linked pins first.
4. To choose a pin, enter coordinates in the form 'X Y' (separated by space).
5. X-axis goes vertically downwards, while Y-axis goes horizontally leftwards.
6. No player may place a pin at the coordinates where a pin has previously been placed.
7. No player may place a pin on any of the four corners of the board.
8. Two pins of a player are 'linked' if they are at a distance of sqrt(5) units (Knight's moves), and there hasn't been a prior link by any player that blocks (intersects) the line connecting these two prospective link pins.
9. The first player to have an unbroken link of pins connecting both of their sides wins.
10. Either player can enter '-1 -1' during their turn to resign.

Note:
1. 'colour.h' header file has been used for purely decorative purpose.
2. Commands to compile and run on Windows using gcc:
   >gcc main.c funcs.c -o main.exe<br>
   >./main.exe

   Commands to compile and run on Linux using gcc:
   >gcc main.c funcs.c -o main.out<br>
   >./main.out
