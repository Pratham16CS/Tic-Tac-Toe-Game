#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void board(char a[]);
void play(char a[], char name[], int *b);
void freespace(char a[], int *b, char name[]);
void x_0(char a[], int b, int i);
int check(char a[]);
// Updated AI function signatures to accept the computer's marker ('X' or 'O')
void computer_play(char a[], int *b, int difficulty, char comp_marker);
char check_winner(char a[]);
int find_winning_move(char board[], char player);
int get_random_move(char a[]);
int minimax(char board[], int depth, int isMax, char comp, char human);

int main() {
    int n, difficulty = 2, total_matches = 1;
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
        printf("\nEnter Player 1 name: ");
        scanf("%9s", name1);

        if (n == 1) {
            printf("Enter Player 2 name: ");
            scanf("%9s", name2);
        } else {
            sprintf(name2, "Computer");
            printf("\nSelect Difficulty:\n");
            printf("1. Easy (Makes mistakes, but grabs wins)\n");
            printf("2. Medium (Blocks your wins)\n");
            printf("3. Hard (Unbeatable)\n: ");
            scanf("%d", &difficulty);
            if (difficulty < 1 || difficulty > 3) difficulty = 2;
        }

        printf("\nHow many matches in this series? (e.g., 3 for a Best-of-3): ");
        scanf("%d", &total_matches);
        if (total_matches < 1) total_matches = 1;

        int p1_wins = 0, p2_wins = 0, draws = 0;
        int dummy;

        for (int match = 1; match <= total_matches; match++) {
            system("cls");
            
            // --- NEW: Determine who goes first based on the match number ---
            // If match is odd (1, 3, 5), Player 1 is X and goes first.
            // If match is even (2, 4), Player 2 is X and goes first.
            int p1_goes_first = (match % 2 != 0);
            char *player_x = p1_goes_first ? name1 : name2;
            char *player_o = p1_goes_first ? name2 : name1;

            printf("=== MATCH %d OF %d ===\n", match, total_matches);
            printf("%s goes first (X)!\n\n", player_x);
            
            char a[9] = {'1','2','3','4','5','6','7','8','9'};
            int i, b;
            
            board(a);
            
            for (i = 0; i < 9; i++) {
                char *currentPlayer = (i % 2 == 0) ? player_x : player_o;
                int is_computer = (n == 2 && currentPlayer == name2);
                
                if (is_computer) {
                    char comp_marker = (i % 2 == 0) ? 'X' : 'O';
                    computer_play(a, &b, difficulty, comp_marker);
                } else {
                    play(a, currentPlayer, &b);
                    freespace(a, &b, currentPlayer);
                }
                
                x_0(a, b, i);
                
                system("cls");
                printf("=== MATCH %d OF %d ===\n", match, total_matches);
                board(a);
                
                if (check(a) == 1) {
                    if (i % 2 == 0) { // Whoever played 'X' (even turns) won
                        printf("\n>>> MATCH WINNER: %s! <<<\n", player_x);
                        if (player_x == name1) p1_wins++; else p2_wins++;
                    } else { // Whoever played 'O' (odd turns) won
                        printf("\n>>> MATCH WINNER: %s! <<<\n", player_o);
                        if (player_o == name1) p1_wins++; else p2_wins++;
                    }
                    break;
                }
            }
            if (i == 9) {
                printf("\n>>> MATCH DRAW!! <<<\n");
                draws++;
            }

            printf("\n--- CURRENT SERIES SCORE ---\n");
            printf("%s: %d  |  %s: %d  |  Draws: %d\n", name1, p1_wins, name2, p2_wins, draws);
            
            if (match < total_matches) {
                printf("\nEnter 1 to continue to the next match: ");
                scanf("%d", &dummy); 
            }
        }

        system("cls");
        printf("===============================\n");
        printf("       SERIES CONCLUDED        \n");
        printf("===============================\n");
        printf("FINAL SCORE:\n");
        printf("%s: %d\n", name1, p1_wins);
        printf("%s: %d\n", name2, p2_wins);
        printf("Draws: %d\n\n", draws);

        if (p1_wins > p2_wins) {
            printf("🏆 %s WINS THE SERIES! 🏆\n", name1);
        } else if (p2_wins > p1_wins) {
            printf("🏆 %s WINS THE SERIES! 🏆\n", name2);
        } else {
            printf("🤝 THE SERIES ENDS IN A TIE! 🤝\n");
        }
        printf("===============================\n");

    } else if (n == 3) {
        printf("\nTUTORIAL:\n");
        printf("# Enter 1 for 1v1, 2 for vs PC.\n");
        printf("# Players alternate going first each match in a series.\n");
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

// --- UPDATED AI LOGIC (Can play as X or O) ---
void computer_play(char a[9], int *b, int difficulty, char comp) {
    char human = (comp == 'X') ? 'O' : 'X';
    printf("Computer is thinking...\n");
    int move = 0;
    
    if (difficulty == 1) {
        move = find_winning_move(a, comp);
        if (move == 0) move = get_random_move(a);
    }
    else if (difficulty == 2) {
        move = find_winning_move(a, comp); 
        if (move == 0) move = find_winning_move(a, human); 
        if (move == 0 && a[4] != 'X' && a[4] != 'O') move = 5; 
        if (move == 0) move = get_random_move(a); 
    }
    else if (difficulty == 3) {
        int bestScore = -1000;
        for (int i = 0; i < 9; i++) {
            if (a[i] != 'X' && a[i] != 'O') {
                char temp = a[i];
                a[i] = comp; 
                int score = minimax(a, 0, 0, comp, human); 
                a[i] = temp; 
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
        if (a[r - 1] != 'X' && a[r - 1] != 'O') return r;
    }
}

int find_winning_move(char board[], char player) {
    for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O') {
            char temp = board[i];
            board[i] = player;
            if (check_winner(board) == player) {
                board[i] = temp; 
                return i + 1; 
            }
            board[i] = temp; 
        }
    }
    return 0; 
}

char check_winner(char a[9]) {
    int wins[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for(int i = 0; i < 8; i++) {
        if(a[wins[i][0]] == a[wins[i][1]] && a[wins[i][1]] == a[wins[i][2]]) return a[wins[i][0]];
    }
    for(int i = 0; i < 9; i++) {
        if(a[i] != 'X' && a[i] != 'O') return 'N'; // Game is still going
    }
    return 'D'; // Draw
}

int minimax(char board[9], int depth, int isMax, char comp, char human) {
    char result = check_winner(board);
    if (result == comp) return 10 - depth; 
    if (result == human) return -10 + depth; 
    if (result == 'D') return 0; 

    if (isMax) {
        int best = -1000;
        for (int i = 0; i < 9; i++) {
            if (board[i] != 'X' && board[i] != 'O') {
                char temp = board[i];
                board[i] = comp;
                int score = minimax(board, depth + 1, 0, comp, human);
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
                board[i] = human;
                int score = minimax(board, depth + 1, 1, comp, human);
                board[i] = temp;
                if (score < best) best = score;
            }
        }
        return best;
    }
}
