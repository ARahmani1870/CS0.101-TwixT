#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <math.h>
#include "funcs.h"
#include "colour.h"
typedef struct {
    int x1, y1, x2, y2, player;
} Link;
int visited[24][24];
Link linksArr[2400];
int linkCount = 0;
void clearArray(int m, int n, int array[m][n]) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) array[i][j] = 0;
    }
    return;
}
void printBoard(int arr[24][24]) {
    printf("     ");
    for (int k = 0; k < 24; k++) {
        printf("%d ", k);
        if (k < 10) printf(" ");
    }
    printf("\n\n");
    for (int i = 0; i < 24; i++) {
        printf("%d  ", i);
        if (i != 23) printf(" ");
        if (i != 0 && i < 10) printf(" ");
        for (int j = 0; j < 24; j++) {
            if (arr[i][j] == 3) printf("    ");
            else if (arr[i][j] == 1) printf(BLUE"a  "RESET);
            else if (arr[i][j] == -1) printf(BLUE"A  "RESET);
            else if (i == 0 || i == 23) printf(CYAN"0  "RESET);
            else if (arr[i][j] == 2) printf(RED"b  "RESET);
            else if (arr[i][j] == -2) printf(RED"B  "RESET);
            else if (j == 0 || j == 23) printf(MAGENTA"0  "RESET);
            else printf("0  ");
        }
        if (i > 0 && i < 10) printf(" ");
        if (i != 23) printf(" ");
        printf("%d", i);
        printf("\n");
    }
    printf("\n     ");
    for (int k = 0; k < 24; k++) {
        printf("%d ", k);
        if (k < 10) printf(" ");
    }
    printf("\n");
    return;
}
int cramer(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4) {
    double det = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);
    if (fabs(det) < 1e-5) return 0;
    double par1 = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / det, par2 = -((x1 - x2) * (y1 - y3) - (y1 - y2) * (x1 - x3)) / det;
    if (par1 > 0 && par1 < 1 && par2 > 0 && par2 < 1) return 1;
    else return 0;
}
int linkCheck(int x1, int y1, int x2, int y2, int player) {
    for (int i = 0; i < linkCount; i++) {
        if (linksArr[i].player == player) {
            if ((linksArr[i].x1 == x1 && linksArr[i].y1 == y1 && linksArr[i].x2 == x2 && linksArr[i].y2 == y2) ||
                (linksArr[i].x1 == x2 && linksArr[i].y1 == y2 && linksArr[i].x2 == x1 && linksArr[i].y2 == y1)) {
                return 1;
            }
        }
    }
    return 0;
}
int checkWin1(int arr[24][24], int x, int y, int player) {
    if (x == 23) return 1;
    int possibilities[8][2] = {{x - 2, y - 1}, {x - 2, y + 1}, {x + 2, y - 1}, {x + 2, y + 1}, {x - 1, y - 2}, {x - 1, y + 2}, {x + 1, y - 2}, {x + 1, y + 2}};
    for (int i = 0; i < 8; i++) {
        int xx = possibilities[i][0], yy = possibilities[i][1];
        if (xx >= 0 && xx < 24 && yy >= 0 && yy < 24 && !visited[xx][yy]) {
            if (arr[xx][yy] == player || arr[xx][yy] == -player) {
                int delX = abs(xx - x), delY = abs(yy - y);
                if ((delX == 2 && delY == 1) || (delX == 1 && delY == 2)) {
                    if (linkCheck(x, y, xx, yy, player)) {
                        visited[xx][yy] = 1;
                        if (checkWin1(arr, xx, yy, player)) return 1;
                        visited[xx][yy] = 0;
                    }
                }
            }
        }
    }
    return 0;
}
int checkWin2(int arr[24][24], int x, int y, int player) {
    if (y == 23) return 1;
    int possibilities[8][2] = {{x - 2, y - 1}, {x - 2, y + 1}, {x + 2, y - 1}, {x + 2, y + 1}, {x - 1, y - 2}, {x - 1, y + 2}, {x + 1, y - 2}, {x + 1, y + 2}};
    for (int i = 0; i < 8; i++) {
        int xx = possibilities[i][0], yy = possibilities[i][1];
        if (xx >= 0 && xx < 24 && yy >= 0 && yy < 24 && !visited[xx][yy]) {
            if (arr[xx][yy] == player || arr[xx][yy] == -player) {
                int delX = abs(xx - x), delY = abs(yy - y);
                if ((delX == 2 && delY == 1) || (delX == 1 && delY == 2)) {
                    if (linkCheck(x, y, xx, yy, player)) {
                        visited[xx][yy] = 1;
                        if (checkWin2(arr, xx, yy, player)) return 1;
                        visited[xx][yy] = 0;
                    }
                }
            }
        }
    }
    return 0;
}
void checkCreateLinks(int arr[24][24], int x, int y, int player) {
    int toCheck[8][2] = {{x - 2, y - 1}, {x - 2, y + 1}, {x + 2, y - 1}, {x + 2, y + 1}, {x - 1, y - 2}, {x - 1, y + 2}, {x + 1, y - 2}, {x + 1, y + 2}};
    for (int i = 0; i < 8; i++) {
        int xx = toCheck[i][0], yy = toCheck[i][1];
        if (xx >= 0 && xx < 24 && yy >= 0 && yy < 24) {
            if (arr[xx][yy] == player || arr[xx][yy] == -player) {
                int delX = abs(xx - x), delY = abs(yy - y);
                if ((delX == 2 && delY == 1) || (delX == 1 && delY == 2)) {
                    int canLink = 1;
                    for (int j = 0; j < linkCount; j++) {
                        if (linksArr[j].player != player) {
                            if (cramer(x, y, xx, yy, linksArr[j].x1, linksArr[j].y1, linksArr[j].x2, linksArr[j].y2)) {
                                canLink = 0;
                                break;
                            }
                        }
                    }
                    if (canLink) {
                        linksArr[linkCount].x1 = x;
                        linksArr[linkCount].x2 = xx;
                        linksArr[linkCount].y1 = y;
                        linksArr[linkCount].y2 = yy;
                        linksArr[linkCount].player = player;
                        linkCount++;
                        arr[x][y] = -player;
                        arr[xx][yy] = -player;
                    }
                }
            }
        }
    }
    return;
}
void showRules() {
    printf("\n1. Player 1 moves first, following which the turns alternate.\n");
    printf("2. Player 1 has two reserved rows at the vertical ends of the grid (rows 0 and 23) where only Player 1 can place pins. Player 2 has two reserved columns at the horizontal ends of the grid (columns 0 and 23), where only Player 2 can place pins.\n");
    printf("3. The goal of the game for both players is to connect their respective reserved areas with linked pins first.\n");
    printf("4. To choose a pin, enter coordinates in the form 'X Y' (separated by space).\n");
    printf("5. X-axis goes vertically downwards, while Y-axis goes horizontally leftwards.\n");
    printf("6. No player may place a pin at the coordinates where a pin has previously been placed.\n");
    printf("7. No player may place a pin on any of the four corners of the board.\n");
    printf("8. Two pins of a player are 'linked' if they are at a distance of sqrt(5) units (Knight's moves), and there hasn't been a prior link by any player that blocks (intersects) the line connecting these two prospective link pins.\n");
    printf("9. The first player to have an unbroken link of pins connecting both of their sides wins.\n");
    printf("10. Either player can enter '-1 -1' during their turn to resign.\n\n");
    return;
}
int addP1move(int arr[24][24], int p1i, int p1j) {
    arr[p1i][p1j] = 1;
    checkCreateLinks(arr, p1i, p1j, 1);
    clearArray(24, 24, visited);
    int won = 0;
    if (arr[p1i][p1j] == -1) {
        for (int i = 0; i < 24; i++) {
            if (arr[0][i] == -1 || arr[0][i] == 1) {
                visited[0][i] = 1;
                won = checkWin1(arr, 0, i, 1);
                if (won) return won;
                clearArray(24, 24, visited);
            }
        }
    }
    return 0;
}
int addP2move(int arr[24][24], int p2i, int p2j) {
    arr[p2i][p2j] = 2;
    checkCreateLinks(arr, p2i, p2j, 2);
    clearArray(24, 24, visited);
    int won = 0;
    if (arr[p2i][p2j] == -2) {
        for (int i = 0; i < 24; i++) {
            if (arr[i][0] == -2 || arr[i][0] == 2) {
                visited[i][0] = 1;
                won = checkWin2(arr, i, 0, 2);
                if (won) return won;
                clearArray(24, 24, visited);
            }
        }
    }
    return 0;
}
void gameOver(int winner, int loser, char* winnerName, char* loserName, char* mode) {
    printf("\n");
    if (winner == 1) printf(BLUE"[1] %s"RESET, winnerName);
    else printf(RED"[2] %s"RESET, winnerName);
    printf(" WINS!\n\n");
    time_t currTime = time(NULL);
    char timmen[50];
    strcpy(timmen, ctime(&currTime));
    FILE* fptr = fopen("history.txt", "a");
    fprintf(fptr, "Player [%d] %s defeated Player [%d] %s - [%s] on %s", winner, winnerName, loser, loserName, mode, timmen);
    fclose(fptr);
    return;
}
void viewHistory() {
    FILE* fptr = fopen("history.txt", "r");
    if (!fptr) {
        printf("\nNo history found.\n\n");
        return;
    }
    printf("\nGame History: \n\n");
    int count1 = 0, count2 = 0;
    char line[1024];
    while (fgets(line, sizeof line, fptr)) {
        printf("%s", line);
        int len = strlen(line);
        for (int i = 0; i < len; i++) {
            if (isdigit(line[i])) {
                int val = atoi(&line[i]);
                if (val == 1) count1++;
                else if (val == 2) count2++;
                break; 
            }
        }
    }
    fclose(fptr);
    printf("\nSTATISTICS\n");
    printf("Total games: %d", count1 + count2);
    printf(BLUE"\nPlayer [1]"RESET);
    printf(" wins: %d", count1);
    printf(RED"\nPlayer [2]"RESET);
    printf(" wins: %d\n\n", count2);
    if (count1 > count2) {
        printf(BLUE"Player [1]"RESET);
        printf(" LEADS.\n\n");
    } else if (count1 < count2) {
        printf(RED"Player [2]"RESET);
        printf(" LEADS.\n\n");
    } else {
        printf("It's a TIE.\n\n");
    }
    return;
}
void showCMDs() {
    printf("\nCommands:\n\n");
    printf("help - shows the list of available commands.\n");
    printf("play - starts a new game of ");
    printf(GREEN"TwixT.\n"RESET);
    printf("history - shows history of previously played ");
    printf(GREEN"TwixT"RESET);
    printf(" games and their statistics.\n");
    printf("rules - shows the rules of ");
    printf(GREEN"TwixT"RESET);
    printf(".\n");
    printf("quit - exits ");
    printf(GREEN"TwixT"RESET);
    printf(".\n\n");
    return;
}
void resetBoard(int arr[24][24]) {
    clearArray(24, 24, arr);
    clearArray(24, 24, visited);
    linkCount = 0;
    arr[0][0] = (arr[0][23] = (arr[23][0] = (arr[23][23] = 3)));
    return;
}
