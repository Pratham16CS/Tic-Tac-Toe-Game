#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void board(char a[]);
void play(char a[], char name[], int *b);
void freespace(char a[], int *b, char name[]);
void x_0(char a[], int b, int i);
int check(char a[]);

// New AI specific functions
void computer_play(char a[], int *b, int difficulty);
char check_winner(char a[]);
int find_winning_move(char board[], char player);
int get_random_move(char a[]);
int minimax(char board[], int depth, int isMax);

int main() {
    int n, difficulty = 2;
    srand(time(NULL)); 

    printf("=== TIC-TAC-TOE ===\n");
    printf("1 - Play Multiplayer (1v1)\n");
    printf("2 - Play vs Computer\n");
    printf("3 - Game Info\n");
    printf("Select an option: ");
    
    if (scanf("%d", &n) != 1) return 1;

    char name1[10];
    char name2[10];

    if (n == 1 || n == 2) {
        printf("\nEnter Player 1 (X) name: ");
        scanf("%9s", name1);

        if (n == 1) {
            printf("Enter Player 2 (O) name: ");
            scanf("%9s", name2);
        } else {
            sprintf(name2, "Computer");
            printf("\nSelect Difficulty:\n");
            printf("1. Easy (Makes mistakes, but grabs wins)\n");
            printf("2. Medium (Blocks your wins)\n");
            printf("3. Hard (Unbeatable)\n: ");
            scanf("%d", &difficulty);
            if (difficulty < 1 || difficulty > 3) difficulty = 2; // Default to Medium
        }

        system("cls");
        printf("Game Starts.....!\n");

        char a[9] = {'1','2','3','4','5','6','7','8','9'};
        int i, b;
        
        system("cls");
        board(a);
        
        for (i = 0; i < 9; i++) {
            char *currentPlayer = (i % 2 == 0) ? name1 : name2;
            
            if (n == 2 && i % 2 != 0) {
                computer_play(a, &b, difficulty);
            } else {
                play(a, currentPlayer, &b);
                freespace(a, &b, currentPlayer);
            }
            
            x_0(a, b, i);
            
            system("cls");
            board(a);
            
            if (check(a) == 1) {
                if (i % 2 == 0) {
                    printf("WINNER: %s\tLOSER: %s\n", name1, name2);
                } else {
                    printf("WINNER: %s\tLOSER: %s\n", name2, name1);
                }
                break;
            }
        }
        if (i == 9) {
            printf("MATCH DRAW!!\n");
        }
    } else if (n == 3) {
        printf("\nTUTORIAL:\n");
        printf("# Enter 1 for 1v1, 2 for vs PC.\n");
        printf("# Player 1 is always X.\n");
        printf("\n    THANK YOU    \n");       
    } else {
        printf("Invalid option selected.\n");
    }
    return 0;
}

void board(char a[9]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = i * 3; j <= i * 3 + 2; j++) {
            printf("%c ", a[j]);
        }
        printf("\n");
    }  
}

void play(char a[9], char name[], int *b) {
    int r;
    printf("%s's turn\n", name);
    printf("Enter block: ");
    scanf("%d", &r);
    *b = r;
}

void freespace(char a[9], int *b, char name[]) {
    if (*b < 1 || *b > 9 || a[*b - 1] == 'X' || a[*b - 1] == 'O') {
        printf("Invalid move. Please choose an empty block (1-9).\n");
        play(a, name, b);
        freespace(a, b, name); 
    }
}

void x_0(char a[9], int b, int i) {
    if (i % 2 == 0) a[b - 1] = 'X';
    else a[b - 1] = 'O';
}

int check(char a[9]) {
    if (a[0] == a[1] && a[1] == a[2]) return 1;
    if (a[3] == a[4] && a[4] == a[5]) return 1;
    if (a[6] == a[7] && a[7] == a[8]) return 1;
    if (a[0] == a[3] && a[3] == a[6]) return 1;
    if (a[1] == a[4] && a[4] == a[7]) return 1;
    if (a[2] == a[5] && a[5] == a[8]) return 1;
    if (a[0] == a[4] && a[4] == a[8]) return 1;
    if (a[2] == a[4] && a[4] == a[6]) return 1;
    return 0;
}

/* =========================================
   AI AND COMPUTER LOGIC SECTION
   ========================================= */

void computer_play(char a[9], int *b, int difficulty) {
    printf("Computer is thinking...\n");
    int move = 0;

    // EASY: Try to win, otherwise random
    if (difficulty == 1) {
        move = find_winning_move(a, 'O');
        if (move == 0) move = get_random_move(a);
    }
    // MEDIUM: Try to win, then try to block, then center, then random
    else if (difficulty == 2) {
        move = find_winning_move(a, 'O'); // Check for win
        if (move == 0) move = find_winning_move(a, 'X'); // Block player
        if (move == 0 && a[4] != 'X' && a[4] != 'O') move = 5; // Take center
        if (move == 0) move = get_random_move(a); // Random
    }
    // HARD: Minimax (Evaluates all futures)
    else if (difficulty == 3) {
        int bestScore = -1000;
        for (int i = 0; i < 9; i++) {
            if (a[i] != 'X' && a[i] != 'O') {
                char temp = a[i];
                a[i] = 'O'; // Make temporary move
                int score = minimax(a, 0, 0); // Call minimax
                a[i] = temp; // Undo move
                if (score > bestScore) {
                    bestScore = score;
                    move = i + 1;
                }
            }
        }
    }
    *b = move;
}

int get_random_move(char a[9]) {
    while (1) {
        int r = (rand() % 9) + 1;
        if (a[r - 1] != 'X' && a[r - 1] != 'O') {
            return r;
        }
    }
}

int find_winning_move(char board[], char player) {
    for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O') {
            char temp = board[i];
            board[i] = player; // Test move
            if (check_winner(board) == player) {
                board[i] = temp; // Undo move
                return i + 1; // Return winning block
            }
            board[i] = temp; // Undo move
        }
    }
    return 0; // No winning move found
}

// A more detailed check function used exclusively by the AI to score the board
char check_winner(char a[9]) {
    int wins[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for(int i = 0; i < 8; i++) {
        if(a[wins[i][0]] == a[wins[i][1]] && a[wins[i][1]] == a[wins[i][2]]) {
            return a[wins[i][0]]; // Returns 'X' or 'O'
        }
    }
    for(int i = 0; i < 9; i++) {
        if(a[i] != 'X' && a[i] != 'O') return 'N'; // Game is still going
    }
    return 'D'; // Draw
}

// The Minimax Algorithm for unbeatable Hard Mode
int minimax(char board[9], int depth, int isMax) {
    char result = check_winner(board);
    if (result == 'O') return 10 - depth; // Computer wins
    if (result == 'X') return -10 + depth; // Player wins
    if (result == 'D') return 0; // Draw

    if (isMax) {
        int best = -1000;
        for (int i = 0; i < 9; i++) {
            if (board[i] != 'X' && board[i] != 'O') {
                char temp = board[i];
                board[i] = 'O';
                int score = minimax(board, depth + 1, 0);
                board[i] = temp;
                if (score > best) best = score;
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < 9; i++) {
            if (board[i] != 'X' && board[i] != 'O') {
                char temp = board[i];
                board[i] = 'X';
                int score = minimax(board, depth + 1, 1);
                board[i] = temp;
                if (score < best) best = score;
            }
        }
        return best;
    }
}
