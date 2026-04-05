#include <stdio.h>
#define BOARD_SIZE 8
char board[BOARD_SIZE][BOARD_SIZE];
void initialize_board() {
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            board[i][j] = '.';
}
void print_board() {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++)
            printf("%c ", board[i][j]);
        printf("%d\n", 8 - i);
    }
    printf("  a b c d e f g h\n");
}
int place_pawn(char col, int row) {
    int col_index = col - 'a';
    int row_index = 8 - row;

    if (col_index < 0 || col_index >= 8 || row < 1 || row > 8) {
        printf("Invalid position!\n");
        return 0;
    }

    if (board[row_index][col_index] != '.') {
        printf("Spot already occupied!\n");
        return 0;
    }

    board[row_index][col_index] = 'P';
    return 1;
}

int main() {
    initialize_board();

    char input[16];
    char col;
    int row;

    while (1) {
        print_board();

        printf("\nEnter position (a1) or 'q': ");
        fgets(input, sizeof(input), stdin);

        // remove newline if exists
        if (input[0] != '\0') {
            char *p = input;
            while (*p) {
                if (*p == '\n') { *p = '\0'; break; }
                p++;
            }
        }

        if (input[0] == 'q' || input[0] == 'Q') {
            printf("Goodbye!\n");
            break;
        }

        if (sscanf(input, "%c%d", &col, &row) != 2) {
            printf("Invalid input. Use format like a1.\n");
            continue;
        }

        if (place_pawn(col, row))
            printf("Pawn placed at %c%d\n", col, row);
    }

    return 0;
}