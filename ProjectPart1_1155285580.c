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
 * Student Name  : Cheung Yin San Wesley
 * Student ID    : 1155285580
 * Class/Section : A
 * Date          : 19/11/2026
 */


// [DO NOT MODIFY]
// DO NOT ADD new header files

#include <stdio.h>

#define MAX_ROWS 20
#define MAX_COLS 40
#define INITIAL_RANGE 1

// In Part 2, BOMB_FUSE must be changed.
#define BOMB_FUSE 4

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


/* DO NOT DECLARE EXTRA GLOBAL VARIABLES */

int main(void) {
    // Suggested starter variables
    int board[MAX_ROWS][MAX_COLS];
    int size[2];
    int state[STATE_FIELDS];


    char command;
    // Initialize the game board
    initialise(board, size, state);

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
        clear_trace(board,size);
        displayLegend(state);
        printf("Command [W/A/S/D = move, B = bomb, P = pause, Q = quit]: ");
        if (scanf(" %c", &command) != 1) {
            break;
        }
        if(command >= 'a' && command <= 'z'){
            command += 'A' - 'a';
        }
        if(command == 'Q'){
            break;
        }else if(command == 'W'){
            int result = movePlayer(board, size, state, -1, 0);
            if(!result){
                printf("Error: movement or kick is blocked.\n");
            }
            else if(result){
                state[ACTION_COUNT]++;
                advanceTime(board, size, state);
                explodeBomb(board, size, state);
            }
        }else if(command == 'A'){
            int result = movePlayer(board, size, state, 0, -1);
            if(!result){
                printf("Error: movement or kick is blocked.\n");
            }else if(result){
                state[ACTION_COUNT]++;
                advanceTime(board, size, state);
                explodeBomb(board, size, state);
            }
        }else if(command == 'S'){
            int result = movePlayer(board, size, state, 1, 0);
            if(!result){
                printf("Error: movement or kick is blocked.\n");
            }else if(result){
                state[ACTION_COUNT]++;
                advanceTime(board, size, state);
                explodeBomb(board, size, state);
            }
        }else if(command == 'D'){
            int result = movePlayer(board, size, state, 0, 1);
            if(!result){
                printf("Error: movement or kick is blocked.\n");
            }else if(result){
                state[ACTION_COUNT]++;
                advanceTime(board, size, state);
                explodeBomb(board, size, state);
            }
        }else if(command == 'B'){
            if(!dropBomb(board, state)){
                printf("Error: no available bombs.\n");
            }else if(dropBomb(board, state) == 2){
                printf("Error: a bomb is already at this location.\n");
            }else{
                state[ACTION_COUNT]++;
                advanceTime(board, size, state);
                explodeBomb(board, size, state);
            }
        }else if(command == 'P'){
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

void initialise(int board[MAX_ROWS][MAX_COLS], int size[], int state[]) {
    // The hardcoded game board
    int start[9][15] = {
        {9,9,9,9,9,9,9,9,9,9,9,9,9,9,9},
        {9,1,7,7,8,7,7,7,7,6,7,7,7,7,9},
        {9,7,9,7,9,7,9,7,9,7,9,7,9,7,9},
        {9,7,7,7,8,7,7,7,7,7,8,7,7,7,9},
        {9,7,9,7,9,7,9,7,9,7,9,7,9,7,9},
        {9,6,7,7,7,7,8,7,7,7,7,8,7,7,9},
        {9,7,9,7,9,7,9,7,9,7,9,7,9,7,9},
        {9,7,7,7,7,8,7,7,7,7,7,7,7,7,9},
        {9,9,9,9,9,9,9,9,9,9,9,9,9,9,9}
    };
    int row = 9;
    int col = 15;
    size[0] = row;
    size[1] = col;
    state[PLAYER_COL] = 1;
    state[PLAYER_ROW] = 1;
    state[PLAYER_ALIVE] = GAME_RUNNING;
    state[EXPLOSION_RANGE] = INITIAL_RANGE;
    state[ACTION_COUNT] = 0;
    state[MOVE_COUNT] = 0;
    state[BOMB_ACTIVE] = 0;
    state[BOMB_TIMER] = BOMB_FUSE;
    state[BOMB_COUNT] = 0;
    state[BOMB_1_ACTIVE] = 0;
    state[BOMB_1_TIMER] = BOMB_FUSE;
    state[BRICKS_REMAINS] = 0;
    state[BRICKS_DESTROYED] = 0;
    state[BOOSTS_COLLECTED]= 0;
    state[BOOSTS_DROPPED] = 0;
    for(int i=0; i<row; i++){
        for(int j=0; j<col; j++){
            board[i][j] = start[i][j];
            if(board[i][j] == BRICK_EMPTY || board[i][j] == BRICK_BOOST){
                state[BRICKS_REMAINS]++;
            }
        }
    }
    // Initialize the game board, size, and state
}

void displayBoard(int board[MAX_ROWS][MAX_COLS], int size[], int state[]) {
    char correspond[][3] = {"@@","BB","@B","##","EX","()","  ","()","[]","++"};
    for(int i=0; i<size[0]; i++){
        for(int j=0; j<size[1]; j++){
            if(board[i][j] > 0){
                printf("%s",correspond[board[i][j]-1]);
            }else{
                printf("%s",correspond[3]);
            }
           //printf("%d",board[i][j]);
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
    if (state[BOMB_ACTIVE] == 1) {
        printf("Bomb 1: timer=%d at (%d,%d) ",
            state[BOMB_TIMER],
            state[BOMB_ROW],
            state[BOMB_COL]
        );
        if(state[BOMB_1_ACTIVE] == 1){
            printf("Bomb 2: timer=%d at (%d,%d) ",
                state[BOMB_1_TIMER],
                state[BOMB_1_ROW],
                state[BOMB_1_COL]
            );
        }else {
            printf("\n");
        }
    }else if (state[BOMB_1_ACTIVE] == 1) {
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
    printf("Legend: [] wall, () soft brick, @@ player, @B player on bomb, BB bomb, EX boost, ## explosion\n");
}

int kickbomb(int board[][MAX_COLS], int size[], int state[], int rowChange, int colChange, int bomb){
    int bomb_row = bomb + 1;
    int bomb_col = bomb + 2;
    int bomb_timer = bomb + 3;
    if(board[state[bomb_row]+rowChange][state[bomb_col]+colChange] != CORRIDOR && state[bomb_timer] != 1){
        return 0;
    }else{
        state[bomb_col] += colChange;
        state[bomb_row] += rowChange;
        board[state[bomb_row]][state[bomb_col]] = BOMB;
    }

    return 1;
}

void clear_trace(int board[][MAX_COLS], int size[]){
    for(int i=0; i<size[0]; i++){
        for(int j=0; j<size[1]; j++){
            if(board[i][j] == BOMB_TRACE){
                board[i][j] = CORRIDOR;
            }
        }
    }
}


int movePlayer(int board[][MAX_COLS], int size[], int state[], int rowChange, int colChange) {
    // Process a "move" command from user.
    // return value indicates success or fail
    if(board[state[PLAYER_ROW]+rowChange][state[PLAYER_COL]+colChange] == WALL || board[state[PLAYER_ROW]+rowChange][state[PLAYER_COL]+colChange] == BRICK_EMPTY || board[state[PLAYER_ROW]+rowChange][state[PLAYER_COL]+colChange] == BRICK_BOOST){
        return 0;
    }else{
        if((state[BOMB_ACTIVE] && (state[BOMB_ROW] == state[PLAYER_ROW] && state[BOMB_COL] == state[PLAYER_COL])) || state[BOMB_1_ACTIVE] && (state[BOMB_1_ROW] == state[PLAYER_ROW] && state[BOMB_1_COL] == state[PLAYER_COL])){
            board[state[PLAYER_ROW]][state[PLAYER_COL]] = BOMB;
        }else{
            board[state[PLAYER_ROW]][state[PLAYER_COL]] = CORRIDOR;
        }
        state[PLAYER_COL] += colChange;
        state[PLAYER_ROW] += rowChange;
        if(board[state[PLAYER_ROW]][state[PLAYER_COL]] == BOOST || board[state[PLAYER_ROW]][state[PLAYER_COL]] == EXPLODE_BOOST){
            state[BOOSTS_COLLECTED]++;
            state[EXPLOSION_RANGE]++;
        }
        else if((state[BOMB_ROW] == state[PLAYER_ROW] && state[BOMB_COL] == state[PLAYER_COL]) || (state[BOMB_1_ROW] == state[PLAYER_ROW] && state[BOMB_1_COL] == state[PLAYER_COL])){
            //board[state[PLAYER_ROW]][state[PLAYER_COL]] = PLAYER_ON_BOMB;
            int bomb;
            if(state[BOMB_ROW] == state[PLAYER_ROW] && state[BOMB_COL] == state[PLAYER_COL]){
                bomb = BOMB_ACTIVE;
            }else{
                bomb = BOMB_1_ACTIVE;
            }
            state[PLAYER_COL] -= colChange;
            state[PLAYER_ROW] -= rowChange;
            if(kickbomb(board, size, state, rowChange, colChange, bomb)){
                board[state[PLAYER_ROW]+rowChange][state[PLAYER_COL]+colChange] = BOMB_TRACE;
                board[state[PLAYER_ROW]][state[PLAYER_COL]] = PLAYER;
                state[MOVE_COUNT]++;
                return 2;
            }else{
                board[state[PLAYER_ROW]][state[PLAYER_COL]] = PLAYER;
                state[MOVE_COUNT]++;
                return 0;
            }
        }
        board[state[PLAYER_ROW]][state[PLAYER_COL]] = PLAYER;
        state[MOVE_COUNT]++;
    }

    return 1;

}

int dropBomb(int board[][MAX_COLS], int state[]) {
    // Process a dropBomb command from user.
    // return value indicates success or fail
    if(state[BOMB_ACTIVE]){
        if(!state[BOMB_1_ACTIVE] && board[state[PLAYER_ROW]][state[PLAYER_COL]] != PLAYER_ON_BOMB){
            state[BOMB_COUNT]++;
            state[BOMB_1_ROW] = state[PLAYER_ROW];
            state[BOMB_1_COL] = state[PLAYER_COL];
            board[state[PLAYER_ROW]][state[PLAYER_COL]] = PLAYER_ON_BOMB;
            state[BOMB_1_ACTIVE] = 1;
            return 1;
        }else if(board[state[PLAYER_ROW]][state[PLAYER_COL]] == PLAYER_ON_BOMB){
            return 2; // 2 stands for overlapping bomb
        }
        return 0;
    }else{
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
    int bomb_row, bomb_col, bomb_timer;
    if(bomb == 1){
        bomb = BOMB_ACTIVE;
    }else if(bomb == 2){
        bomb = BOMB_1_ACTIVE;
    }
    bomb_row = bomb + 1;
    bomb_col = bomb + 2;
    bomb_timer = bomb + 3;
    if(board[state[PLAYER_ROW]][state[PLAYER_COL]] == board[state[bomb_row]][state[bomb_col]]){
        state[PLAYER_ALIVE] = GAME_LOST;
    }
    board[state[bomb_row]][state[bomb_col]] = EXPLODE;
    for(int i=0; i < state[EXPLOSION_RANGE] && board[state[bomb_row]][state[bomb_col] + 1 + i] != WALL; i++){
        if(board[state[bomb_row]][state[bomb_col] + 1 + i] == PLAYER){
            state[PLAYER_ALIVE] = GAME_LOST;
        }
        if(board[state[bomb_row]][state[bomb_col] + 1 + i] == BRICK_BOOST || board[state[bomb_row]][state[bomb_col] + 1 + i] == BRICK_EMPTY){
            state[BRICKS_DESTROYED]++;
            state[BRICKS_REMAINS]--;
            if(board[state[bomb_row]][state[bomb_col] + 1 + i] == BRICK_BOOST){
                state[BOOSTS_DROPPED]++;
                board[state[bomb_row]][state[bomb_col] + 1 + i] = EXPLODE_BOOST;
                break;
            }
            board[state[bomb_row]][state[bomb_col] + 1 + i] = EXPLODE;
            break;
        }
        board[state[bomb_row]][state[bomb_col] + 1 + i] = EXPLODE;
    }
    for(int i=0; i < state[EXPLOSION_RANGE] && board[state[bomb_row] + 1 + i][state[bomb_col]] != WALL; i++){
        if(board[state[bomb_row] + 1 + i][state[bomb_col]] == PLAYER){
            state[PLAYER_ALIVE] = GAME_LOST;
        }
        if(board[state[bomb_row] + 1 + i][state[bomb_col]] == BRICK_BOOST || board[state[bomb_row] + 1 + i][state[bomb_col]] == BRICK_EMPTY){
            state[BRICKS_DESTROYED]++;
            state[BRICKS_REMAINS]--;
            if(board[state[bomb_row] + 1 + i][state[bomb_col]] == BRICK_BOOST){
                state[BOOSTS_DROPPED]++;
                board[state[bomb_row] + 1 + i][state[bomb_col]] = EXPLODE_BOOST;
                break;
            }
            board[state[bomb_row] + 1 + i][state[bomb_col]] = EXPLODE;
            break;
        }
        board[state[bomb_row] + 1 + i][state[bomb_col]] = EXPLODE;
    }
    for(int i=0; i < state[EXPLOSION_RANGE] && board[state[bomb_row] - 1 - i][state[bomb_col]] != WALL; i++){
        if(board[state[bomb_row] - 1 - i][state[bomb_col]] == PLAYER){
            state[PLAYER_ALIVE] = GAME_LOST;
        }
        if(board[state[bomb_row] - 1 - i][state[bomb_col]] == BRICK_BOOST || board[state[bomb_row] - 1 - i][state[bomb_col]] == BRICK_EMPTY){
            state[BRICKS_DESTROYED]++;
            state[BRICKS_REMAINS]--;
            if(board[state[bomb_row] - 1 - i][state[bomb_col]] == BRICK_BOOST){
                state[BOOSTS_DROPPED]++;
                board[state[bomb_row] - 1 - i][state[bomb_col]] = EXPLODE_BOOST;
                break;
            }
            board[state[bomb_row] - 1 - i][state[bomb_col]] = EXPLODE;
            break;
        }
        board[state[bomb_row] - 1 - i][state[bomb_col]] = EXPLODE;
    }
    for(int i=0; i < state[EXPLOSION_RANGE] && board[state[bomb_row]][state[bomb_col] - 1 - i] != WALL; i++){
        if(board[state[bomb_row]][state[bomb_col] - 1 - i] == PLAYER){
            state[PLAYER_ALIVE] = GAME_LOST;
        }
        if(board[state[bomb_row]][state[bomb_col] - 1 - i] == BRICK_BOOST || board[state[bomb_row]][state[bomb_col] - 1 - i] == BRICK_EMPTY){
            state[BRICKS_DESTROYED]++;
            state[BRICKS_REMAINS]--;
            if(board[state[bomb_row]][state[bomb_col] - 1 - i] == BRICK_BOOST){
                state[BOOSTS_DROPPED]++;
                board[state[bomb_row]][state[bomb_col] - 1 - i] = EXPLODE_BOOST;
                break;
            }
            board[state[bomb_row]][state[bomb_col] - 1 - i] = EXPLODE;
            break;
        }
        board[state[bomb_row]][state[bomb_col] - 1 - i] = EXPLODE;
    }


    state[bomb] = 0;
    if(bomb == BOMB_1_ACTIVE){
        if(board[state[BOMB_ROW]][state[BOMB_COL]] == EXPLODE && state[BOMB_ACTIVE] == 1){
            bombexplosion(board, size, state, 1);
        }
    }else{
        if(board[state[BOMB_1_ROW]][state[BOMB_1_COL]] == EXPLODE && state[BOMB_1_ACTIVE] == 1){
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
