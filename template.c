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
// END OF [DO NOT MODIFY]

/* Indexes in the state[] array specified in the project document. */
#define STATE_FIELDS 15     // no. of fields
#define PLAYER_ROW 0		// player location
#define PLAYER_COL 1		// player location
#define PLAYER_ALIVE 2 		// player status (for game end checks)
#define EXPLOSION_RANGE 3 	// current bomb explosion range
#define BOMB_ACTIVE 4 		// current bomb state
#define BOMB_ROW 5			// current bomb row index
#define BOMB_COL 6			// current bomb column index
#define BOMB_TIMER 7		// current bomb timer value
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



/* DO NOT DECLARE EXTRA GLOBAL VARIABLES */

int main(void) {
    // Suggested starter variables
    int board[MAX_ROWS][MAX_COLS];
    int size[2];
    int state[STATE_FIELDS];
    const char symbol[10][3] = {"@@","BB","@B","##","EX","()","  ","()","[]"};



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
    displayBoard(board, size, state);
    displayLegend(state);
    while(1){
        scanf("%c",&command);
        printf("\n");
        if(command == 'Q'){
            break;
        }else if(command == 'W'){
            if(!movePlayer(board, size, state, -1, 0)){
                printf("Error: a wall, soft brick, or bomb blocks the movement.\n");
            }
            else{
                state[ACTION_COUNT]++;
            }
        }else if(command == 'A'){
            if(!movePlayer(board, size, state, 0, -1)){
                printf("Error: a wall, soft brick, or bomb blocks the movement.\n");
            }else{
                state[ACTION_COUNT]++;
            }
        }else if(command == 'S'){
            if(!movePlayer(board, size, state, 1, 0)){
                printf("Error: a wall, soft brick, or bomb blocks the movement.\n");
            }else{
                state[ACTION_COUNT]++;
            }
        }else if(command == 'D'){
            if(!movePlayer(board, size, state, 0, 1)){
                printf("Error: a wall, soft brick, or bomb blocks the movement.\n");
            }else{
                state[ACTION_COUNT]++;
            }
        }else if(command == 'B'){
            if(!dropBomb(board, state)){
                printf("Error: an unexploded bomb already exists.\n");
            }else{
                state[ACTION_COUNT]++;
            }
        }else if(command != 'P'){
            printf("Error: enter W, A, S, D, B, P, or Q.\n");
        }
        displayBoard(board, size, state);
        displayLegend(state);

    }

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
    state[PLAYER_ALIVE] = 0;
    state[EXPLOSION_RANGE] = INITIAL_RANGE;
    state[ACTION_COUNT] = 0;
    state[MOVE_COUNT] = 0;
    state[BOMB_ACTIVE] = 0;
    state[BOMB_TIMER] = BOMB_FUSE;
    state[BOMB_COUNT] = 0;
    state[BRICKS_REMAINS] = 0;
    state[BRICKS_DESTROYED] = 0;
    state[BOOSTS_COLLECTED]= 0;
    state[BOOSTS_DROPPED] = 0;
    for(int i=0; i<9; i++){
        for(int j=0; j<15; j++){
            board[i][j] = start[i][j];
            if(board[i][j] == BRICK_EMPTY || board[i][j] == BRICK_BOOST){
                state[BRICKS_REMAINS]++;
            }
        }
    }
    // Initialize the game board, size, and state
}

void displayBoard(int board[MAX_ROWS][MAX_COLS], int size[], int state[]) {
    char correspond[][3] = {"@@","BB","@B","##","EX","()","  ","()","[]"};
    for(int i=0; i<size[0]; i++){
        for(int j=0; j<size[1]; j++){
            printf("%s",correspond[board[i][j]-1]);
           //printf("%d",board[i][j]);
        }
        printf("\n");
    }
}

void displayLegend(int state[]) {
    printf("Action=%d Moves=%d Bombs=%d Range=%d Soft bricks=%d\nDestroyed=%d Boosts dropped=%d Boosts collected=%d\n",
        state[ACTION_COUNT],
        state[MOVE_COUNT],
        state[BOMB_COUNT],
        state[EXPLOSION_RANGE],
        state[BRICKS_DESTROYED],
        state[BRICKS_REMAINS],
        state[BOOSTS_DROPPED],
        state[BOOSTS_COLLECTED]
    );
    if(state[BOMB_ACTIVE] == 1){
        printf("Bomb %d: timer=%d at (%d,%d)\n",state[BOMB_COUNT],state[BOMB_TIMER],state[BOMB_ROW],state[BOMB_COL]);
    }
    printf("Legend: [] wall, () soft brick, @@ player, @B player on bomb, BB bomb, EX boost, ##explosion\nCommand [W/A/S/D = move, B = bomb, P = pause, Q = quit]: ");
}



int movePlayer(int board[][MAX_COLS], int size[], int state[], int rowChange, int colChange) {
    // Process a "move" command from user.
    // return value indicates success or fail
    if(board[state[PLAYER_ROW]+rowChange][state[PLAYER_COL]+colChange] != 7){
        return 0;
    }else{
        if(state[BOMB_ACTIVE] && (state[BOMB_ROW] == state[PLAYER_ROW] && state[BOMB_COL] == state[PLAYER_COL])){
            board[state[PLAYER_ROW]][state[PLAYER_COL]] = BOMB;
        }else{
            board[state[PLAYER_ROW]][state[PLAYER_COL]] = CORRIDOR;
        }
        state[PLAYER_COL] += colChange;
        state[PLAYER_ROW] += rowChange;
        board[state[PLAYER_ROW]][state[PLAYER_COL]] = PLAYER;
    }

    return 1;



}

int dropBomb(int board[][MAX_COLS], int state[]) {
    // Process a dropBomb command from user.
    // return value indicates success or fail
    if(state[BOMB_ACTIVE]){
        return 0;
    }else{
        state[BOMB_COUNT]++;
        state[BOMB_ROW] = state[PLAYER_ROW];
        state[BOMB_COL] = state[PLAYER_COL];
        board[PLAYER_ROW][PLAYER_COL] = PLAYER_ON_BOMB;
        state[BOMB_ACTIVE] = 1;
    }

}



void advanceTime(int board[][MAX_COLS], int size[], int state[]) {
    // Advance game time; explode bomb if needed
    if(state[BOMB_ACTIVE] && state[BOMB_TIMER]){
        state[BOMB_TIMER]--;
    }else if(state[BOMB_ACTIVE] && !state[BOMB_TIMER]){
        state[BOMB_ACTIVE] = 0;
        state[BOMB_TIMER] = BOMB_FUSE;
        explodeBomb(board, size, state);
    }

}

void explodeBomb(int board[][MAX_COLS], int size[], int state[]) {
    // Explode the bomb; read the data from state[]/board[][]
        
}



void endGameMessage(int state[], int win) {
    // Display End Game Message and Statistics
}
