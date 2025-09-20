#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#define MAX_INPUT 32
int move_from_string(const char *s) {
    if (s == NULL) return -1;
    char buf[MAX_INPUT];
    int i;
    for (i = 0; s[i] && i < MAX_INPUT-1; ++i) buf[i] = tolower((unsigned char)s[i]);
    buf[i] = '\0';

    if (strcmp(buf, "r") == 0 || strcmp(buf, "rock") == 0) return 0;
    if (strcmp(buf, "p") == 0 || strcmp(buf, "paper") == 0) return 1;
    if (strcmp(buf, "s") == 0 || strcmp(buf, "scissors") == 0 || strcmp(buf, "scissor") == 0) return 2;
    return -1;
}
const char *move_name(int m) {
    switch (m) {
        case 0: return "Rock";
        case 1: return "Paper";
        case 2: return "Scissors";
        default: return "Unknown";
    }
}
int decide_winner(int player, int comp) {
    if (player == comp) return 0;
    if ((player == 0 && comp == 2) ||
        (player == 1 && comp == 0) ||
        (player == 2 && comp == 1)) return 1;
    return 2;
}
int main(void) {
    char input[MAX_INPUT];
    int player_move, comp_move;
    int player_score = 0, comp_score = 0, ties = 0;
    srand((unsigned int)time(NULL));
    printf("Welcome to Rock-Paper-Scissors!\n");
    printf("Type 'rock' (or r), 'paper' (or p), 'scissors' (or s). Type 'quit' to exit.\n\n");
    while (1) {
        printf("Your move: ");
        if (!fgets(input, sizeof(input), stdin)) {
            printf("\nInput error. Exiting.\n");
            break;
        }
        input[strcspn(input, "\n")] = '\0';
        char tmp[MAX_INPUT];
        for (int i=0; input[i] && i < MAX_INPUT-1; ++i) tmp[i] = tolower((unsigned char)input[i]);
        tmp[strlen(input)] = '\0';
        if (strcmp(tmp, "quit") == 0 || strcmp(tmp, "exit") == 0) {
            printf("Thanks for playing!\n");
            break;
        }
        player_move = move_from_string(input);
        if (player_move == -1) {
            printf("Invalid move. Please enter rock/paper/scissors (or r/p/s).\n");
            continue;
        }
        comp_move = rand() % 3;
        printf("You chose: %s\n", move_name(player_move));
        printf("Computer chose: %s\n", move_name(comp_move));
        int result = decide_winner(player_move, comp_move);
        if (result == 0) {
            printf("Result: It's a tie!\n");
            ties++;
        } else if (result == 1) {
            printf("Result: You win this round!\n");
            player_score++;
        } else {
            printf("Result: Computer wins this round.\n");
            comp_score++;
        }
        printf("Score -> You: %d  Computer: %d  Ties: %d\n\n", player_score, comp_score, ties);
    }
    printf("\nFinal Score -> You: %d  Computer: %d  Ties: %d\n", player_score, comp_score, ties);
    printf("Goodbye!\n");
}

