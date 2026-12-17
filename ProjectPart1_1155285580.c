/**
 * ENGG1110 Problem Solving by Programming
 *
 * Course Project
 *
 * I declare that the project here submitted is original
 * except for source material explicitly acknowledged,
 * and that the same or closely related material has not been
 * previously submitted for another course.
 * I also acknowledge that I am aware of University policy and
 * regulations on honesty in academic work, and of the disciplinary
 * guidelines and procedures applicable to breaches of such
 * policy and regulations, as contained in the website.
 *
 * University Guideline on Academic Honesty:
 *   https://www.cuhk.edu.hk/policy/academichonesty/
 *
 * Student Name  : 
 * Student ID    : 
 * Class/Section : 
 * Date          : 
 */


// [DO NOT MODIFY]
// DO NOT ADD new header files

#include <stdio.h>

#define MAX_ROWS 20
#define MAX_COLS 40
#define INITIAL_RANGE 1

// In Part 2, BOMB_FUSE must be changed.
#define BOMB_FUSE 6

/* Square states specified in the project document. */
#define CORRIDOR 7
#define WALL 9
#define BRICK_EMPTY 8
#define BRICK_BOOST 6
#define BOOST 5
#define PLAYER 1
#define PLAYER_ON_BOMB 3
#define BOMB 2
#define EXPLODE 4
#define EXPLODE_BOOST -1
#define BOMB_TRACE 10
// END OF [DO NOT MODIFY]

/* Indexes in the state[] array specified in the project document. */
#define STATE_FIELDS 19     // no. of fields
#define PLAYER_ROW 0		// player location
#define PLAYER_COL 1		// player location
#define PLAYER_ALIVE 2 		// player status (for game end checks)
#define EXPLOSION_RANGE 3 	// current bomb explosion range
#define BOMB_ACTIVE 4 		// current bomb state
#define BOMB_1_ACTIVE 15
#define BOMB_ROW 5			// current bomb row index
#define BOMB_1_ROW 16
#define BOMB_COL 6			// current bomb column index
#define BOMB_1_COL 17
#define BOMB_TIMER 7		// current bomb timer value
#define BOMB_1_TIMER 18
#define ACTION_COUNT 8		// number of user valid actions (WASD + PB)
#define MOVE_COUNT 9		// number of user valid movement (WASD)
#define BOMB_COUNT 10		// total bombs dropped
#define BRICKS_REMAINS 11	// game statistics
#define BRICKS_DESTROYED 12	// game statistics
#define BOOSTS_DROPPED 13	// game statistics
#define BOOSTS_COLLECTED 14	// game statistics

// The GAME STATUS constants
#define GAME_RUNNING 0
#define GAME_WON 1
#define GAME_LOST 2

// [DO NOT MODIFY]
void initialise(int board[][MAX_COLS], int size[], int state[]);
void displayBoard(int board[][MAX_COLS], int size[], int state[]);
void displayLegend(int state[]);
int movePlayer(int board[][MAX_COLS], int size[], int state[], int rowChange, int colChange);
int dropBomb(int board[][MAX_COLS], int state[]);
void advanceTime(int board[][MAX_COLS], int size[], int state[]);
void explodeBomb(int board[][MAX_COLS], int size[], int state[]);
void endGameMessage(int state[], int win); // e.g., win can take GAME_WON or GAME_LOST or otherwise
// END OF [DO NOT MODIFY]

/* Define your helper functions prototype below. You can implement it somewhere else in this file.*/
void clear_trace(int board[][MAX_COLS], int size[]);
int effectiveTile(int cell);
void slideKickedBomb(int board[][MAX_COLS], int size[], int state[], int rowChange, int colChange, int bomb);
void bombexplosion(int board[][MAX_COLS], int size[], int state[], int bomb);
void read(int board[][MAX_COLS], int size[], int state[], char yn);
void save(int board[][MAX_COLS], int size[], int state[]);

/* DO NOT DECLARE EXTRA GLOBAL VARIABLES */

int main(void) {
    // Suggested starter variables
    int board[MAX_ROWS][MAX_COLS];
    int size[2];
    int state[STATE_FIELDS];


    char command;
    // Initialize the game board
    FILE *checking = fopen("save.txt","r");
    if(checking == NULL){
        initialise(board, size, state);
    }else{
        printf("A save.txt exists. Reload? [Y/N]: ");
        scanf(" %c", &command);
        if(command == 'Y' || command == 'y'){
            fclose(checking);
            read(board, size, state, 'Y');
        }else{
            fclose(checking);
            initialise(board, size, state);
        }
    }
    // Pseudocode
    /* While the game is still running
            Display Board, Legend, and ask for input
            Read the user input and process it
            Check End Game condition

       Display Board and Legend
       Display End Game Message and Statistics
    */

    while(state[PLAYER_ALIVE] == GAME_RUNNING){
        displayBoard(board, size, state);
        displayLegend(state);
        printf("Command [W/A/S/D = move, B = bomb, P = pause, Q = save and quit]: ");
        if (scanf(" %c", &command) != 1) {
            break;
        }
        if(command >= 'a' && command <= 'z'){
            command += 'A' - 'a';
        }
        if(command == 'Q'){
            save(board, size, state);
            printf("Game saved in save.txt.\n");
            break;
        }else if(command == 'W'){
            int result = movePlayer(board, size, state, -1, 0);
            if(!result){
                printf("Error: movement or kick is blocked.\n");
            }else{
                state[ACTION_COUNT]++;
                advanceTime(board, size, state);
                explodeBomb(board, size, state);
                if(result == 2 || result == 3){
                    slideKickedBomb(board, size, state, -1, 0, result - 1);
                }
            }
        }else if(command == 'A'){
            int result = movePlayer(board, size, state, 0, -1);
            if(!result){
                printf("Error: movement or kick is blocked.\n");
            }else{
                state[ACTION_COUNT]++;
                advanceTime(board, size, state);
                explodeBomb(board, size, state);
                if(result == 2 || result == 3){
                    slideKickedBomb(board, size, state, 0, -1, result - 1);
                }
            }
        }else if(command == 'S'){
            int result = movePlayer(board, size, state, 1, 0);
            if(!result){
                printf("Error: movement or kick is blocked.\n");
            }else{
                state[ACTION_COUNT]++;
                advanceTime(board, size, state);
                explodeBomb(board, size, state);
                if(result == 2 || result == 3){
                    slideKickedBomb(board, size, state, 1, 0, result - 1);
                }
            }
        }else if(command == 'D'){
            int result = movePlayer(board, size, state, 0, 1);
            if(!result){
                printf("Error: movement or kick is blocked.\n");
            }else{
                state[ACTION_COUNT]++;
                advanceTime(board, size, state);
                explodeBomb(board, size, state);
                if(result == 2 || result == 3){
                    slideKickedBomb(board, size, state, 0, 1, result - 1);
                }
            }
        }else if(command == 'B'){
            int result = dropBomb(board, state);
            if(!result){
                printf("Error: no available bombs.\n");
            }else if(result == 2){
                printf("Error: a bomb is already at this location.\n");
            }else{
                clear_trace(board, size);
                state[ACTION_COUNT]++;
                advanceTime(board, size, state);
                explodeBomb(board, size, state);
            }
        }else if(command == 'P'){
            clear_trace(board, size);
            state[ACTION_COUNT]++;
            advanceTime(board, size, state);
            explodeBomb(board, size, state);
        }else{
            printf("Error: enter W, A, S, D, B, P, or Q.\n");
        }
        if(!state[BRICKS_REMAINS] && state[PLAYER_ALIVE] == GAME_RUNNING){
            state[PLAYER_ALIVE] = GAME_WON;
        }
    }
    displayBoard(board, size, state);
    displayLegend(state);
    endGameMessage(state, state[PLAYER_ALIVE]);
    return 0;
}

void initialise(int board[][MAX_COLS], int size[], int state[]) {
    state[PLAYER_ROW] = 0;
    state[PLAYER_COL] = 0;
    read(board, size, state, 'N');
    int row = size[0];
    int col = size[1];
    state[PLAYER_ALIVE] = GAME_RUNNING;
    state[EXPLOSION_RANGE] = INITIAL_RANGE;
    state[ACTION_COUNT] = 0;
    state[MOVE_COUNT] = 0;
    state[BOMB_ACTIVE] = 0;
    state[BOMB_ROW] = 0;
    state[BOMB_COL] = 0;
    state[BOMB_TIMER] = BOMB_FUSE;
    state[BOMB_COUNT] = 0;
    state[BOMB_1_ACTIVE] = 0;
    state[BOMB_1_ROW] = 0;
    state[BOMB_1_COL] = 0;
    state[BOMB_1_TIMER] = BOMB_FUSE;
    state[BRICKS_REMAINS] = 0;
    state[BRICKS_DESTROYED] = 0;
    state[BOOSTS_COLLECTED] = 0;
    state[BOOSTS_DROPPED] = 0;
    for(int i=0; i<row; i++){
        for(int j=0; j<col; j++){
            if(board[i][j] == BRICK_EMPTY || board[i][j] == BRICK_BOOST){
                state[BRICKS_REMAINS]++;
            }
        }
    }
    // Initialize the game board, size, and state
}

void displayBoard(int board[][MAX_COLS], int size[], int state[]) {
    (void)state;
    char correspond[][3] = {"@@","BB","@B","##","EX","()","  ","()","[]","++"};
    for(int i=0; i<size[0]; i++){
        for(int j=0; j<size[1]; j++){
            if(board[i][j] > 0){
                printf("%s",correspond[board[i][j]-1]);
            }else{
                printf("%s",correspond[3]);
            }
        }
        printf("\n");
    }
}

void displayLegend(int state[]) {
    printf("Actions=%d Moves=%d Bombs=%d Range=%d Soft bricks=%d\n",
        state[ACTION_COUNT],
        state[MOVE_COUNT],
        state[BOMB_COUNT],
        state[EXPLOSION_RANGE],
        state[BRICKS_REMAINS]
    );
    if (state[BOMB_ACTIVE] == 1 && state[BOMB_1_ACTIVE] == 1) {
        printf("Bomb 1: timer=%d at (%d,%d) Bomb 2: timer=%d at (%d,%d)\n",
            state[BOMB_TIMER],
            state[BOMB_ROW],
            state[BOMB_COL],
            state[BOMB_1_TIMER],
            state[BOMB_1_ROW],
            state[BOMB_1_COL]
        );
    } else if (state[BOMB_ACTIVE] == 1) {
        printf("Bomb 1: timer=%d at (%d,%d)\n",
            state[BOMB_TIMER],
            state[BOMB_ROW],
            state[BOMB_COL]
        );
    } else if (state[BOMB_1_ACTIVE] == 1) {
        printf("Bomb 2: timer=%d at (%d,%d)\n",
            state[BOMB_1_TIMER],
            state[BOMB_1_ROW],
            state[BOMB_1_COL]
        );
    }
    printf("Destroyed=%d Boosts dropped=%d Boosts collected=%d\n",
        state[BRICKS_DESTROYED],
        state[BOOSTS_DROPPED],
        state[BOOSTS_COLLECTED]
    );
    printf("Legend: [] wall, () soft brick, @@ player, @B player on bomb, BB bomb, EX boost, ++ kick path, ## explosion\n");
}

int effectiveTile(int cell){
    if(cell == EXPLODE || cell == BOMB_TRACE){
        return CORRIDOR;
    }
    if(cell == EXPLODE_BOOST){
        return BOOST;
    }
    return cell;
}

void slideKickedBomb(int board[][MAX_COLS], int size[], int state[], int rowChange, int colChange, int bomb){
    int activeIdx = (bomb == 1) ? BOMB_ACTIVE : BOMB_1_ACTIVE;
    int rowIdx = activeIdx + 1;
    int colIdx = activeIdx + 2;

    if(state[activeIdx] != 1){
        return;
    }

    while(1){
        int nr = state[rowIdx] + rowChange;
        int nc = state[colIdx] + colChange;
        if(nr < 0 || nr >= size[0] || nc < 0 || nc >= size[1]){
            break;
        }
        int nextCell = board[nr][nc];
        if(nextCell == EXPLODE || nextCell == EXPLODE_BOOST){
            board[state[rowIdx]][state[colIdx]] = BOMB_TRACE;
            state[rowIdx] = nr;
            state[colIdx] = nc;
            bombexplosion(board, size, state, bomb);
            break;
        }
        if(nextCell != CORRIDOR && nextCell != BOMB_TRACE){
            break;
        }
        board[state[rowIdx]][state[colIdx]] = BOMB_TRACE;
        state[rowIdx] = nr;
        state[colIdx] = nc;
        board[nr][nc] = BOMB;
    }
}

void clear_trace(int board[][MAX_COLS], int size[]){
    for(int i=0; i<size[0]; i++){
        for(int j=0; j<size[1]; j++){
            if(board[i][j] == BOMB_TRACE || board[i][j] == EXPLODE){
                board[i][j] = CORRIDOR;
            }else if(board[i][j] == EXPLODE_BOOST){
                board[i][j] = BOOST;
            }
        }
    }
}


int movePlayer(int board[][MAX_COLS], int size[], int state[], int rowChange, int colChange) {
    // Process a "move" command from user.
    // return value indicates success or fail
    int pr = state[PLAYER_ROW];
    int pc = state[PLAYER_COL];
    int nr = pr + rowChange;
    int nc = pc + colChange;

    if(nr < 0 || nr >= size[0] || nc < 0 || nc >= size[1]){
        return 0;
    }

    if((state[BOMB_ACTIVE] == 1 && state[BOMB_ROW] == nr && state[BOMB_COL] == nc) ||
       (state[BOMB_1_ACTIVE] == 1 && state[BOMB_1_ROW] == nr && state[BOMB_1_COL] == nc)){
        int bomb = (state[BOMB_ACTIVE] == 1 && state[BOMB_ROW] == nr && state[BOMB_COL] == nc) ? 1 : 2;
        int nnr = nr + rowChange;
        int nnc = nc + colChange;
        if(nnr < 0 || nnr >= size[0] || nnc < 0 || nnc >= size[1]){
            return 0;
        }
        if((state[BOMB_ACTIVE] == 1 && state[BOMB_ROW] == nnr && state[BOMB_COL] == nnc) ||
           (state[BOMB_1_ACTIVE] == 1 && state[BOMB_1_ROW] == nnr && state[BOMB_1_COL] == nnc)){
            return 0;
        }
        if(effectiveTile(board[nnr][nnc]) != CORRIDOR){
            return 0;
        }
        clear_trace(board, size);
        state[MOVE_COUNT]++;
        return 1 + bomb;
    }

    int target = effectiveTile(board[nr][nc]);
    if(target == WALL || target == BRICK_EMPTY || target == BRICK_BOOST){
        return 0;
    }

    clear_trace(board, size);
    if((state[BOMB_ACTIVE] == 1 && state[BOMB_ROW] == pr && state[BOMB_COL] == pc) ||
       (state[BOMB_1_ACTIVE] == 1 && state[BOMB_1_ROW] == pr && state[BOMB_1_COL] == pc)){
        board[pr][pc] = BOMB;
    }else{
        board[pr][pc] = CORRIDOR;
    }

    state[PLAYER_ROW] = nr;
    state[PLAYER_COL] = nc;
    if(board[nr][nc] == BOOST){
        state[BOOSTS_COLLECTED]++;
        state[EXPLOSION_RANGE]++;
    }
    board[nr][nc] = PLAYER;
    state[MOVE_COUNT]++;
    return 1;
}

int dropBomb(int board[][MAX_COLS], int state[]) {
    // Process a dropBomb command from user.
    // return value indicates success or fail
    if(board[state[PLAYER_ROW]][state[PLAYER_COL]] == PLAYER_ON_BOMB){
            return 2; // 2 stands for overlapping bomb
    }
    if(state[BOMB_ACTIVE]){
        if(!state[BOMB_1_ACTIVE] && board[state[PLAYER_ROW]][state[PLAYER_COL]] != PLAYER_ON_BOMB){
            state[BOMB_1_TIMER] = BOMB_FUSE;
            state[BOMB_COUNT]++;
            state[BOMB_1_ROW] = state[PLAYER_ROW];
            state[BOMB_1_COL] = state[PLAYER_COL];
            board[state[PLAYER_ROW]][state[PLAYER_COL]] = PLAYER_ON_BOMB;
            state[BOMB_1_ACTIVE] = 1;
            return 1;
        }
        return 0;
    }else{
        state[BOMB_TIMER] = BOMB_FUSE;
        state[BOMB_COUNT]++;
        state[BOMB_ROW] = state[PLAYER_ROW];
        state[BOMB_COL] = state[PLAYER_COL];
        board[state[PLAYER_ROW]][state[PLAYER_COL]] = PLAYER_ON_BOMB;
        state[BOMB_ACTIVE] = 1;
        return 1;
    }

}



void advanceTime(int board[][MAX_COLS], int size[], int state[]) {
    for (int i = 0; i < size[0]; i++) {
        for (int j = 0; j < size[1]; j++) {
            if (board[i][j] == EXPLODE) {
                board[i][j] = CORRIDOR;
            } else if (board[i][j] == EXPLODE_BOOST) {
                board[i][j] = BOOST;
            }
        }
    }
    if (state[BOMB_ACTIVE] == 1) {
        state[BOMB_TIMER]--;
        if (state[BOMB_TIMER] == 0) {
            state[BOMB_ACTIVE] = 2;
            state[BOMB_TIMER] = BOMB_FUSE;
        }
    }
    if (state[BOMB_1_ACTIVE] == 1) {
        state[BOMB_1_TIMER]--;
        if (state[BOMB_1_TIMER] == 0) {
            state[BOMB_1_ACTIVE] = 2;
            state[BOMB_1_TIMER] = BOMB_FUSE;
        }
    }
}


void bombexplosion(int board[][MAX_COLS], int size[], int state[], int bomb){
    int activeIdx = (bomb == 1) ? BOMB_ACTIVE : BOMB_1_ACTIVE;
    int bomb_row = activeIdx + 1;
    int bomb_col = activeIdx + 2;
    int bomb_timer = activeIdx + 3;
    int br = state[bomb_row];
    int bc = state[bomb_col];
    int dr[4] = {0, 1, -1, 0};
    int dc[4] = {1, 0, 0, -1};

    state[activeIdx] = 0;
    state[bomb_timer] = BOMB_FUSE;

    if(state[PLAYER_ROW] == br && state[PLAYER_COL] == bc){
        state[PLAYER_ALIVE] = GAME_LOST;
    }
    if(board[br][bc] != EXPLODE_BOOST){
        board[br][bc] = EXPLODE;
    }

    for(int d = 0; d < 4; d++){
        for(int step = 1; step <= state[EXPLOSION_RANGE]; step++){
            int r = br + dr[d] * step;
            int c = bc + dc[d] * step;
            if(r < 0 || r >= size[0] || c < 0 || c >= size[1] || board[r][c] == WALL){
                break;
            }
            if(state[PLAYER_ROW] == r && state[PLAYER_COL] == c){
                state[PLAYER_ALIVE] = GAME_LOST;
            }
            if(board[r][c] == BRICK_BOOST || board[r][c] == BRICK_EMPTY){
                state[BRICKS_DESTROYED]++;
                state[BRICKS_REMAINS]--;
                if(board[r][c] == BRICK_BOOST){
                    state[BOOSTS_DROPPED]++;
                    board[r][c] = EXPLODE_BOOST;
                }else{
                    board[r][c] = EXPLODE;
                }
                break;
            }
            if(board[r][c] != EXPLODE_BOOST){
                board[r][c] = EXPLODE;
            }
        }
    }

    if(activeIdx == BOMB_1_ACTIVE){
        if((state[BOMB_ACTIVE] == 1 || state[BOMB_ACTIVE] == 2) &&
           (board[state[BOMB_ROW]][state[BOMB_COL]] == EXPLODE || board[state[BOMB_ROW]][state[BOMB_COL]] == EXPLODE_BOOST)){
            bombexplosion(board, size, state, 1);
        }
    }else{
        if((state[BOMB_1_ACTIVE] == 1 || state[BOMB_1_ACTIVE] == 2) &&
           (board[state[BOMB_1_ROW]][state[BOMB_1_COL]] == EXPLODE || board[state[BOMB_1_ROW]][state[BOMB_1_COL]] == EXPLODE_BOOST)){
            bombexplosion(board, size, state, 2);
        }
    }
}



void explodeBomb(int board[][MAX_COLS], int size[], int state[]) {
    // Explode the bomb; read the data from state[]/board[][]
    if(state[BOMB_ACTIVE] == 2){
        bombexplosion(board, size, state, 1);
    }
    if(state[BOMB_1_ACTIVE] == 2){
        bombexplosion(board, size, state, 2);
    }

}

void save(int board[][MAX_COLS], int size[], int state[]){
    FILE *fptr = fopen("save.txt","w");
    if(fptr == NULL){
        return;
    }
    fprintf(fptr,"%d %d\n",size[0], size[1]);
    for(int i=0; i<STATE_FIELDS; i++){
        fprintf(fptr, "%d\n",state[i]);
    }
    for(int i=0; i<size[0]; i++){
        fprintf(fptr," %d",board[i][0]);
        for(int j=1; j<size[1]; j++){
            fprintf(fptr," %d",board[i][j]);
        }
        fprintf(fptr,"\n");
    }

    fclose(fptr);
}

void read(int board[][MAX_COLS], int size[], int state[], char yn){
    FILE *fptr;
    if(yn == 'Y'){
        fptr = fopen("save.txt", "r");
    }else{
        fptr = fopen("board.txt","r");
    }
    if(fptr == NULL){
        return;
    }

    fscanf(fptr,"%d",&size[0]);
    fscanf(fptr,"%d",&size[1]);
    if(yn == 'Y'){
        for(int i=0; i<STATE_FIELDS; i++){
            fscanf(fptr,"%d",&state[i]);
        }
    }
    for(int i=0; i<size[0]; i++){
        for(int j=0; j<size[1]; j++){
            fscanf(fptr,"%d",&board[i][j]);
            if(yn != 'Y' && (board[i][j] == PLAYER || board[i][j] == PLAYER_ON_BOMB)){
                state[PLAYER_ROW] = i;
                state[PLAYER_COL] = j;
            }
        }
    }

    fclose(fptr);
}



void endGameMessage(int state[], int win) {
    // Display End Game Message and Statistics
    if (win == GAME_WON) {
        printf("[YOU WIN]: all soft bricks were destroyed.\n");
    } else if (win == GAME_LOST) {
        printf("[GAME OVER]: the player was caught in an explosion.\n");
    } else {
        printf("[GAME OVER]: the player quits.\n");
    }

    printf("+-----------------------+-----+\n");
    printf("| %-21s | %3d |\n", "Successful moves", state[MOVE_COUNT]);
    printf("+-----------------------+-----+\n");
    printf("| %-21s | %3d |\n", "Bombs dropped", state[BOMB_COUNT]);
    printf("+-----------------------+-----+\n");
    printf("| %-21s | %3d |\n", "Soft bricks destroyed", state[BRICKS_DESTROYED]);
    printf("+-----------------------+-----+\n");
    if (win != GAME_WON) {
        printf("| %-21s | %3d |\n", "Soft bricks remaining", state[BRICKS_REMAINS]);
        printf("+-----------------------+-----+\n");
    }

}
