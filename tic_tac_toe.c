/* tic_tac_toe.c
   Simple console Tic-Tac-Toe (Two players)
   Author: Dipanshu (25BAI10008)
*/

#include <stdio.h>
#include <stdlib.h>

#define SIZE 3

void initBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int isWinner(char board[SIZE][SIZE], char player);
int isBoardFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE], char player);
void clearInputBuffer(void);

int main(void) {
    char board[SIZE][SIZE];
    char currentPlayer = 'X';
    int winner = 0; /* 0 = none, 1 = X wins, 2 = O wins */
    char playAgain;

    do {
        initBoard(board);
        currentPlayer = 'X';
        winner = 0;

        while (1) {
            printBoard(board);
            playerMove(board, currentPlayer);

            if (isWinner(board, currentPlayer)) {
                printBoard(board);
                if (currentPlayer == 'X') printf("Player X wins!\n");
                else printf("Player O wins!\n");
                break;
            }

            if (isBoardFull(board)) {
                printBoard(board);
                printf("It's a draw!\n");
                break;
            }

            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }

        printf("Play again? (y/n): ");
        if (scanf(" %c", &playAgain) != 1) {
            clearInputBuffer();
            playAgain = 'n';
        }
        clearInputBuffer();
    } while (playAgain == 'y' || playAgain == 'Y');

    printf("Thanks for playing! Goodbye.\n");
    return 0;
}

void initBoard(char board[SIZE][SIZE]) {
    char pos = '1';
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            board[i][j] = pos++;
}

void printBoard(char board[SIZE][SIZE]) {
    /* clear console: works on Linux/macOS. On Windows change to system("cls"); */
    #if defined(_WIN32) || defined(_WIN64)
        system("cls");
    #else
        system("clear");
    #endif

    printf("\nTIC - TAC - TOE\n\n");
    for (int i = 0; i < SIZE; ++i) {
        printf(" ");
        for (int j = 0; j < SIZE; ++j) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf(" ----+----+----\n");
    }
    printf("\n");
}

int isWinner(char board[SIZE][SIZE], char player) {
    int i;
    for (i = 0; i < SIZE; ++i)
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return 1;

    for (i = 0; i < SIZE; ++i)
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return 1;

    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return 1;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return 1;

    return 0;
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            if (board[i][j] != 'X' && board[i][j] != 'O') return 0;
    return 1;
}

void playerMove(char board[SIZE][SIZE], char player) {
    int pos;
    int row, col;
    int valid = 0;

    while (!valid) {
        printf("Player %c, enter position (1-9): ", player);
        if (scanf("%d", &pos) != 1) {
            printf("Invalid input. Please enter a number 1-9.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (pos < 1 || pos > 9) {
            printf("Position out of range. Choose 1-9.\n");
            continue;
        }

        pos -= 1;
        row = pos / SIZE;
        col = pos % SIZE;

        if (board[row][col] != 'X' && board[row][col] != 'O') {
            board[row][col] = player;
            valid = 1;
        } else {
            printf("Position already taken. Choose another.\n");
        }
    }
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}