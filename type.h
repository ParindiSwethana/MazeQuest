#ifndef TYPE_H
#define TYPE_H

#define FLOORS 3
#define WIDTH 10
#define LENGTH 25
#define MAX_WALLS 200
#define MAX_POLES 50
#define MAX_STAIRS 100
#define PLAYERS 3
#define DICE_COST 2
#define BAWANA_CELLS 12


//Define Cells
typedef struct{
    int floor;
    int width;
    int length;
}cell;

// Define cell properties
typedef struct {
    int consumable_value;
    int bonus_value;
    int multiplier;
} CellType;


//Define walls
typedef struct{
    int floor;
    int start_width;
    int start_length;
    int end_width;
    int end_length;
}walls;

//Define stair directions
typedef enum{
    UP,
    DOWN,
    BOTH
}stairdirection;    //UP:0, DOWN:1, BOTH:2

//Define stairs
typedef struct{
    cell start;
    cell end;
    stairdirection direction;
}stairs;

//Define poles
typedef struct{
    int start_floor;
    int end_floor;
    int width;
    int length;
}pole;

//Defines directions
typedef enum{
    NORTH,
    EAST,
    SOUTH,
    WEST,
    NONE
}Directions;        //NORTH:0, EAST:1, SOUTH:2, WEST:3, NONE:4

//Defines types of the bawana cells
typedef enum{
    food_poisoning,
    disoriented,
    triggered,
    happy,
    movement_bonus
}bawanacelltype;         //food_poisoning:0, disoriented:1, triggered:2, happy:3, movement_points:4

//Define bawana cells
typedef struct{
    cell area;
    bawanacelltype type;
    int value;
}bawana_area;

//Define player
typedef struct{
    char name;
    cell position;
    Directions direction;
    int movement_points;
    int in_start_area;
    int in_maze;
    int in_bawana;
    int miss_throws;
    int food_poisoned;
    int disoriented;
    int triggered;
    int happy;
    bawanacelltype cell_effect;
    int effect_time;
    int player_round;
}player;

//Define whole game
typedef struct{
    player player[PLAYERS];
    pole poles[MAX_POLES];
    stairs stairs[MAX_STAIRS];
    walls walls[MAX_WALLS];
    bawana_area bawana_cells[12];
    int seed;
    int movement_count;
    int round_count;
    int stairs_count;
    int poles_count;
    int walls_count;
    cell flag;
    int wall_cells;
    int maze_cells[FLOORS][WIDTH][LENGTH];
    CellType cell_value[FLOORS][WIDTH][LENGTH];
    bool stairs_reversed;
}GameState;

#endif