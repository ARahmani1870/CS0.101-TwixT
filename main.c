#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "funcs.h"
#include "colour.h"
int main() {
    int game[24][24];
    printf("Welcome to ");
    printf(GREEN"TwixT"RESET);
    printf("!\n\nEnter 'help' to view the list of available commands.\n\n");
    char cmd[16];
    while (1) {
        printf(GREEN"TwixT"RESET);
        printf(">> ");
        scanf("%15s", cmd);
        if (!strcmp(cmd, "play")) {
            resetBoard(game);
            char p1name[256], p2name[256];
            printf("\n");
            while (1) {
                printf("Enter ");
                printf(BLUE"Player 1"RESET);
                printf(" Name: ");
                getchar();
                fgets(p1name, sizeof(p1name), stdin);
                p1name[strcspn(p1name, "\n")] = '\0';
                if (strlen(p1name) > 0) break;
                printf("Name cannot be empty. Retry.\n\n");
            }
            printf(BLUE"Player 1"RESET);
            printf("'s sides are ");
            printf(CYAN"top (row 0)"RESET);
            printf(" and ");
            printf(CYAN"bottom (row 23)"RESET);
            printf(".\n");
            printf(BLUE"Player 1"RESET);
            printf("'s moves are represented by ");
            printf(BLUE"a"RESET);
            printf(" (if unlinked) and ");
            printf(BLUE"A"RESET);
            printf(" (if linked).\n");
            here1:;
            printf("\nEnter ");
            printf(RED"Player 2"RESET);
            printf(" Name: ");
            fgets(p2name, sizeof(p2name), stdin);
            p2name[strcspn(p2name, "\n")] = '\0';
            if (strlen(p2name) == 0) {
                printf("Name cannot be empty. Retry.\n");
                goto here1;
            }
            if (!strcmp(p1name, p2name)) {
                printf("Names can't be the same. Retry.\n");
                goto here1;
            }
            printf(RED"Player 2"RESET);
            printf("'s sides are ");
            printf(MAGENTA"left (column 0)"RESET);
            printf(" and ");
            printf(MAGENTA"right (column 23)"RESET);
            printf(".\n");
            printf(RED"Player 2"RESET);
            printf("'s moves are represented by ");
            printf(RED"b"RESET);
            printf(" (if unlinked) and ");
            printf(RED"B"RESET);
            printf(" (if linked).\n\n");
            while (1) {
                printBoard(game);
                printf("\n");
                int p1x, p1y;
                here2:;
                printf("Enter ");
                printf(BLUE"[1] %s"RESET, p1name);
                printf("'s move: ");
                if (scanf("%d %d", &p1x, &p1y) != 2) {
                    printf("Invalid move. Retry.\n\n");
                    while (getchar() != '\n');
                    goto here2;
                }
                if (p1x == -1 && p1y == -1) {
                    printf(BLUE"\n[1] %s"RESET, p1name);
                    printf(" resigned.");
                    gameOver(2, 1, p2name, p1name, "RESIGN");
                    break;
                } else if ((p1x >= 0) && (p1x <=23) && (p1y >= 0) && (p1y <= 23) && !(p1x == 0 && p1y == 0) && !(p1x == 0 && p1y == 23) && !(p1x == 23 && p1y == 0) && !(p1x == 23 && p1y == 23) && !game[p1x][p1y] && (p1y != 0) && (p1y != 23)) {
                    if (addP1move(game, p1x, p1y)) {
                        printf("\n");
                        printBoard(game);
                        gameOver(1, 2, p1name, p2name, "NORMAL");
                        break;
                    }
                }
                else {
                    printf("Invalid move. Retry.\n\n");
                    goto here2;
                }
                printf("\n");
                printBoard(game);
                printf("\n");
                int p2x, p2y;
                here3:;
                printf("Enter ");
                printf(RED"[2] %s"RESET, p2name);
                printf("'s move: ");
                if (scanf("%d %d", &p2x, &p2y) != 2) {
                    printf("Invalid move. Retry.\n\n");
                    while (getchar() != '\n');
                    goto here3;
                }
                if (p2x == -1 && p2y == -1) {
                    printf(RED"\n[2] %s"RESET, p2name);
                    printf(" resigned.");
                    gameOver(1, 2, p1name, p2name, "RESIGN");
                    break;
                }
                else if ((p2x >= 0) && (p2x <=23) && (p2y >= 0) && (p2y <= 23) && !(p2x == 0 && p2y == 0) && !(p2x == 0 && p2y == 23) && !(p2x == 23 && p2y == 0) && !(p2x == 23 && p2y == 23) && !game[p2x][p2y] && (p2x != 0) && (p2x != 23)) {
                    if (addP2move(game, p2x, p2y)) {
                        printf("\n");
                        printBoard(game);
                        gameOver(2, 1, p2name, p1name, "NORMAL");
                        break;
                    }
                } else {
                    printf("Invalid move. Retry.\n\n");
                    goto here3;
                }
                printf("\n");
            }
        } else if (!strcmp(cmd, "rules")) showRules();
        else if (!strcmp(cmd, "history")) viewHistory();
        else if (!strcmp(cmd, "help")) showCMDs();
        else if (!strcmp(cmd, "quit")) {
            printf("\nThanks for playing ");
            printf(GREEN"TwixT"RESET);
            printf("!\n");
            exit(0);
        } else printf("\nInvalid input. Enter 'help' to view the list of available commands.\n\n");
    }
    return 0;
}
