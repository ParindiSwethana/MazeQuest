#ifndef LOGIC_H
#define LOGIC_H

#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<stdbool.h>
#include<math.h>
#include "type.h"


int random_num(int min, int max);
void initialize_game(GameState *game, int seed);
void setup_maze(GameState *game);
void init_cell_value(GameState *game);
int is_valid_cell(GameState *game, int floor, int width, int length);
int is_in_start_area(GameState *game,int index);
int is_blocked(GameState *game, int floor, int width, int length);
void init_bawana_area(GameState *game);
void transport_to_bawana(GameState *game, player *player);
void apply_bawana_effect(GameState *game, player *player, bawana_area *cell);
void food_poisioning(GameState *game, player *player);
void disorient(GameState *game, player *player,int dice_value);
void food_poisioning(GameState *game, player *player);
void process_player_turn(GameState *game, int index) ;
void starting_area_logic(GameState *game,int index,int movement_dice);
void apply_movement_cost(GameState *game, int index, int cells_moved, int total_cost);
void roll_movement_dice(GameState *game, int index, int movement_dice, Directions direction, bool direction_dice);
void move_player(GameState *game, int index, int dice_value, Directions new_direction, bool direction_dice) ;
int is_wall(GameState *game, int floor, int width, int length,Directions direction,int dice_value,int index);
bool check_win_condition(GameState *game, int index);
void check_player_captured(GameState *game, int player_index);
void stair_directions(GameState *game);
void handle_stairs(GameState *game, int player_index);
void handle_poles(GameState *game, int player_index);
void handle_special_cells(GameState *game, int player_index);
bool is_in_bawana(int floor,int width, int length);
void read_input_files(GameState *game);


int random_num(int min, int max){
    return rand() % (max-min+1) + min ;
}


//Inizialize the game
void initialize_game(GameState *game, int seed){
    srand(seed);
    game->player[0]=(player){'A',0,6,12,NORTH,100,1,0,0,0,0,0,0,0,movement_bonus,0,-1};
    game->player[1]=(player){'B',0,9,8,WEST,100,1,0,0,0,0,0,0,0,movement_bonus,0,-1};
    game->player[2]=(player){'C',0,9,16,EAST,100,1,0,0,0,0,0,0,0,movement_bonus,0,-1};

    game->poles_count=0;
    game->walls_count=0;
    game->stairs_count=0;
    game->movement_count=0;
    game->round_count=0;

    setup_maze(game);
    init_cell_value(game);
    read_input_files(game);
    init_bawana_area(game);
}


//0:Gaming block   1:Not a gaming block
void setup_maze(GameState *game){
    for (int f = 0; f < FLOORS; f++){
        for (int w = 0; w < WIDTH; w++){
            for (int l = 0; l < LENGTH; l++){
                if(f==0 && w>=6 && l>=8 && l<=16){
                    game->maze_cells[f][w][l]=0;
                }
                else if(f==1 && w>=0 && w<=5 && l>=8 && l<=16){
                    game->maze_cells[f][w][l]=0;
                }
                else if(f==2 && (l<=7 || l>=17)){
                    game->maze_cells[f][w][l]=0;
                }
                else{
                    game->maze_cells[f][w][l]=1;
                }
            }
        }
    }  
}


//Apply cell values
void init_cell_value(GameState *game){
    int num=500-game->wall_cells-BAWANA_CELLS-(game->stairs_count*2)-(game->poles_count*2)-9;          //9 for flag position + bawana walls;
    for (int f = 0; f < FLOORS; f++){
        for (int w = 0; w < WIDTH; w++){
            for (int l = 0; l < LENGTH; l++){
                if(game->maze_cells[f][w][l]==1){
                    int rand_val = rand() % num;
                    if(rand_val < (num*25/100)){
                        game->cell_value[f][w][l].consumable_value =0;     //25% consumable value 0
                        game->cell_value[f][w][l].bonus_value = 0;   
                        game->cell_value[f][w][l].multiplier = 0;
                    }
                    else if(rand_val < (num*60/100)){
                        game->cell_value[f][w][l].consumable_value = random_num(1,4);   //35% consumable value 1-4
                        game->cell_value[f][w][l].bonus_value = 0;   
                        game->cell_value[f][w][l].multiplier = 0;
                    }
                    else if(rand_val < (num*85/100)){
                        game->cell_value[f][w][l].consumable_value =0;
                        game->cell_value[f][w][l].bonus_value = random_num(1,2);   //25% bonus value 1-2
                        game->cell_value[f][w][l].multiplier = 0;
                    }
                    else if(rand_val < (num*95/100)){
                        game->cell_value[f][w][l].consumable_value =0;
                        game->cell_value[f][w][l].bonus_value = random_num(3,5);  //10% bonus value 3-5
                        game->cell_value[f][w][l].multiplier = 0;
                    }
                    else {
                        game->cell_value[f][w][l].consumable_value =0;
                        game->cell_value[f][w][l].bonus_value = 0;               // 5% multiplier 2-3
                        game->cell_value[f][w][l].multiplier = random_num(2,3);
                    }
                }
                else{
                    game->cell_value[f][w][l].consumable_value =0;    
                    game->cell_value[f][w][l].bonus_value = 0;   
                    game->cell_value[f][w][l].multiplier = 0;
                }

                for (int i = 0; i < game->poles_count; i++) {
                    pole pole = game->poles[i];
                    if((f==pole.start_floor&&w==pole.width&&l==pole.length)||(f==pole.end_floor&&w==pole.width&&l==pole.length)){
                        game->cell_value[f][w][l].consumable_value =0;    
                        game->cell_value[f][w][l].bonus_value = 0;   
                        game->cell_value[f][w][l].multiplier = 0;
                    }
                }
                for (int i = 0; i < game->stairs_count; i++) {
                    stairs s = game->stairs[i];
                    if((f==s.start.floor&&w==s.start.width&&l==s.start.length)||(f==s.end.floor&&w==s.end.width&&l==s.end.length)){
                        game->cell_value[f][w][l].consumable_value =0;    
                        game->cell_value[f][w][l].bonus_value = 0;   
                        game->cell_value[f][w][l].multiplier = 0;
                    }
                }

                if(f==game->flag.floor && w==game->flag.width && l==game->flag.length){
                    game->cell_value[f][w][l].consumable_value =0;    
                    game->cell_value[f][w][l].bonus_value = 0;   
                    game->cell_value[f][w][l].multiplier = 0;
                }

                if(f==0 && w>=6 && l>=20){                                    //Bawana area with walls
                    game->cell_value[f][w][l].consumable_value =0;    
                    game->cell_value[f][w][l].bonus_value = 0;   
                    game->cell_value[f][w][l].multiplier = 0;
                }
                
            }
        }
    }
}


int is_valid_cell(GameState *game, int floor, int width, int length) {
    if (floor < 0 || floor >= FLOORS || width < 0 || width >= WIDTH || length < 0 || length >= LENGTH) {
        return 0;
    }
    else if(game->maze_cells[floor][width][length]==0){
        return 0;
    }
    else if(game->maze_cells[floor][width][length]==1){
        return 1;
    }
}

int is_blocked(GameState *game, int floor, int width, int length) {
    if (is_valid_cell(game, floor, width, length)) {
        return 1; 
    }
    return 0; 
}

// Check in the starting area
int is_in_start_area(GameState *game,int index){
    player *player = &game->player[index];
    if(player->position.floor==0 && player->position.width>=6 && player->position.length>=8 && player->position.length<=16){
        return 1;
    }
    else{
        return 0;
    }
}


//Initialize Bawana area
void init_bawana_area(GameState *game){
    int index = 0;
    for (int i = 0; i < 2; i++) {
        game->bawana_cells[index].area.floor =0;
        game->bawana_cells[index].area.width = random_num(7,9);
        game->bawana_cells[index].area.length =random_num(21,24);
        game->bawana_cells[index].type = food_poisoning;
        index++;
    }

    for (int i = 0; i < 2; i++) {
        game->bawana_cells[index].area.floor =0;
        game->bawana_cells[index].area.width = random_num(7,9);
        game->bawana_cells[index].area.length =random_num(21,24);
        game->bawana_cells[index].type = disoriented;
        index++;
    }

    for (int i = 0; i < 2; i++) {
        game->bawana_cells[index].area.floor =0;
        game->bawana_cells[index].area.width = random_num(7,9);
        game->bawana_cells[index].area.length =random_num(21,24);
        game->bawana_cells[index].type = triggered;
        index++;
    }

    for (int i = 0; i < 2; i++) {
        game->bawana_cells[index].area.floor =0;
        game->bawana_cells[index].area.width = random_num(7,9);
        game->bawana_cells[index].area.length =random_num(21,24);
        game->bawana_cells[index].type =happy;
        index++;
    }

    for (int i = 0; i < 4; i++) {
        game->bawana_cells[index].area.floor =0;
        game->bawana_cells[index].area.width = random_num(7,9);
        game->bawana_cells[index].area.length =random_num(21,24);
        game->bawana_cells[index].type = movement_bonus;
        index++;
    }
}


//Transport to bawana
void transport_to_bawana(GameState *game, player *player) {
    int index = random_num(0, 11);
    bawana_area cell = game->bawana_cells[index];
    
    player->position.floor = cell.area.floor;
    player->position.width = cell.area.width;
    player->position.length = cell.area.length;
    player->direction = NORTH;
    
    printf("%c is placed on a ", player->name);
    switch (cell.type) {
        case food_poisoning:
            printf("food poisoning cell and effects take place.\n");
            break;
        case disoriented:
            printf("disoriented cell and effects take place.\n");
            break;
        case triggered:
            printf("triggered cell and effects take place.\n");
            break;
        case happy:
            printf("happy cell and effects take place.\n");
            break;
        case movement_bonus:
            printf("movement points cell and effects take place.\n");
            break;
    }
    apply_bawana_effect(game, player, &cell);
}


//Apply the effects of bawana
void apply_bawana_effect(GameState *game, player *player, bawana_area *cell) {
    FILE *log=fopen("Sequence.log","a");
    switch (cell->type) {
        case food_poisoning:
            player->miss_throws = 3;
            player->food_poisoned = 1;
            player->movement_points = 0;
            printf("%c eats from Bawana and have a bad case of food poisoning. Will need three rounds to recover. \n", 
                   player->name);
                   break;
        case disoriented:
            player->movement_points += 50;
            player->disoriented = 1;
            player->effect_time = 4;
            player->position.floor=0;
            player->position.width=9;
            player->position.length=19;
            player->direction=NORTH;
            printf("%c ate from bawana and is disoriented and player is placed at the entrance of bawana with 50 movement points.\n", player->name);
            if(log){
                fprintf(log,"%c got 50 points and movement points = %d\n",player->name,player->movement_points);
            }
            break;
        case triggered:
            player->movement_points += 50;
            player->triggered = 1;
            player->position.floor=0;
            player->position.width=9;
            player->position.length=19;
            player->direction=NORTH;
            printf("%c ate from bawana and is triggered and placed at the entrance of the bawana with 50 movement points.\n", 
                   player->name);
            if(log){
                fprintf(log,"%c got 50 points and movement points = %d\n",player->name,player->movement_points);
            }
            break;
        case happy:
            player->movement_points += 200;
            player->happy = 1;
            player->position.floor=0;
            player->position.width=9;
            player->position.length=19;
            player->direction=NORTH;
            printf("%c ate from bawana and is happy and placed at the entrance of bawana with 200 movement points.\n", 
                   player->name);
            if(log){
                fprintf(log,"%c got 50 points and movement points = %d\n",player->name,player->movement_points);
            }
            break;
        case movement_bonus:
            cell->value=random_num(10,100);
            player->movement_points += cell->value;
            player->position.floor=0;
            player->position.width=9;
            player->position.length=19;
            player->direction=NORTH;
            printf("%c eats from Bawana and earns %d movement points and is placed at [%d, %d, %d].\n", 
                   player->name, cell->value, player->position.floor, player->position.width, player->position.length);
            if(log){
                fprintf(log,"%c got %d points and movement points = %d\n",player->name,cell->value,player->movement_points);
            }
            break;
    }
}

//Apply food poisoining effect
void food_poisioning(GameState *game, player *player){
    if(player->miss_throws>0){
        printf("%c is still food poisoned and misses the turn. \n",player->name);
        player->miss_throws--;
        return;
    }
    else{
        player->food_poisoned=0;
        printf("%c is now fit to proceed from the food poisoning episode and now ",player->name);
        transport_to_bawana(game,player);
        return;
    }
}

//Apply disoriented effect
void disorient(GameState *game, player *player,int dice_value){
    int dir=random_num(1,4);
    if(player->effect_time>0){
        switch (dir){
        case 1:player->direction=NORTH;break;
        case 2:player->direction=EAST;break;
        case 3:player->direction=SOUTH;break;
        case 4:player->direction=WEST;break;
        }
        printf("%c is disoriented and trying to move %s and ",player->name,
        player->direction == NORTH ? "North" : 
        player->direction == EAST ? "East" :
        player->direction == SOUTH ? "South" : "West");
        player->effect_time--;
    }
    else if(player->effect_time==0){
        printf("%c has recovered from disorientation.\n",player->name);
        player->disoriented=0;
    }
}

void apply_movement_cost(GameState *game, int index, int cells_moved, int total_cost) {
    player *player = &game->player[index];
    
    // Ensure don't go below zero
    if (total_cost > player->movement_points) {
        player->movement_points = 0;
    } else {
        player->movement_points -= total_cost;
    }
    
    printf("%c moved %d cells that cost %d movement points and is left with %d and is moving in the %s.\n",
           player->name, cells_moved, total_cost, player->movement_points,
           player->direction == NORTH ? "North" : 
           player->direction == EAST ? "East" :
           player->direction == SOUTH ? "South" : "West");
    
    // Check if movement points are depleted after applying cost
    if (player->movement_points <= 0) {
        printf("%c  movement points are depleted and requires replenishment. Transporting to Bawana.\n",player->name);
        transport_to_bawana(game, player);
    }
}


void process_player_turn(GameState *game, int index) {
    player *player = &game->player[index];
    if(player->player_round>=0){
        player->player_round++;
    }
    
    int movement_dice = random_num(1,6);
    Directions direction = NONE;
    bool direction_dice = (player->player_round % 4 == 0);
    
    if (direction_dice) {
        int dir_val = random_num(1,6);
        switch (dir_val) {
            case 1: direction = NONE; 
            break;
            case 2: direction = NORTH; 
            break;
            case 3: direction = EAST; 
            break;
            case 4: direction = SOUTH; 
            break;
            case 5: direction = WEST; 
            break;
            case 6: direction = NONE; 
            break;
        }
    }
    roll_movement_dice(game, index, movement_dice, direction, direction_dice);
}


//Start area logic
void starting_area_logic(GameState *game,int index,int movement_dice){
    player *player = &game->player[index];
    FILE *log=fopen("Sequence.log","a");
    printf("%c is at the starting area and rolls %d on the movement dice ", player->name, movement_dice);
        
    if (movement_dice == 6) {
        player->in_start_area = 0;
        player->in_maze = 1;
            
        // Move to first maze cell based on player
        if (player->name == 'A') {
            player->position.floor = 0;
            player->position.width = 5;
            player->position.length = 12;
        } else if (player->name == 'B') {
            player->position.floor = 0;
            player->position.width = 9;
            player->position.length = 7;
        } else if (player->name == 'C') {
            player->position.floor = 0;
            player->position.width = 9;
            player->position.length = 17;
        }
        player->player_round=0;
        printf("and is placed on [%d, %d, %d] of the maze.\n", player->position.floor, player->position.width, player->position.length);
        if(log){
            fprintf(log,"%c entered maze and movement points = %d\n",player->name,player->movement_points);
        }
    }
     else {
            printf("cannot enter the maze.\n");
            player->movement_points -= DICE_COST;
            if(log){
                fprintf(log,"%c is in starting area and  movement points = %d\n",player->name,player->movement_points);
            }
    }
}


//Movement dice rolling
void roll_movement_dice(GameState *game, int index, int dice_value, Directions direction, bool direction_dice) {
    player *player = &game->player[index];
    
    if(player->food_poisoned){
        food_poisioning(game,player);
        return;
    }
    
    if (player->in_start_area==1) {
        starting_area_logic(game,index,dice_value);
        check_player_captured(game, index);
        handle_stairs(game, index);
        handle_poles(game, index);
        return;
    }


    // Player is in maze
    if (direction_dice && direction != NONE) {
        player->direction = direction;
        printf("%c rolls %d on the movement dice and %s on the direction dice, changes direction to %s\n",player->name, dice_value, 
               direction == NORTH ? "North" : 
               direction == EAST ? "East" :
               direction == SOUTH ? "South" : "West",
               direction == NORTH ? "North" : 
               direction == EAST ? "East" :
               direction == SOUTH ? "South" : "West");
    } else {
        printf("%c rolls %d on the movement dice and moves %s\n",player->name, dice_value,
               player->direction == NORTH ? "North" : 
               player->direction == EAST ? "East" :
               player->direction == SOUTH ? "South" : "West");
    }
   
    // Move player
    move_player(game, index, dice_value, direction, direction_dice);
}

void move_player(GameState *game, int index, int dice_value, Directions new_direction, bool direction_dice) {
    player *player= &game->player[index];
    FILE *log=fopen("Sequence.log","a");
    
    // Check if player should be transported to Bawana 
    if (player->movement_points <= 0 && player->in_start_area==0) {;
        printf("%c movement points are depleted and requires replenishment. Transporting to Bawana.\n",player->name);
        transport_to_bawana(game, player);
        return;
    }
    
    int cells_to_move = dice_value;
    
    if (player->triggered) {
        cells_to_move *= 2; 
        printf("%c is triggered and moves twice as fast!\n", player->name);
    }
    player->triggered=0;

    if(player->disoriented){
        disorient(game,player,dice_value);
    }

    int total_cost = 0;
    int cells_moved = 0;
    int consumable_points=0;
    int player_width=player->position.width;
    int player_length=player->position.length;
    int expected_width=0;
    int expected_length=0;
    int expected_floor=player->position.floor;

    for (int i = 0; i < cells_to_move; i++) {
        
        
        int new_width = player->position.width;
        int new_length =player->position.length;
        int new_floor = player->position.floor;
        


        switch (player->direction) {
            case NORTH: expected_width=player_width-dice_value; break;
            case SOUTH: expected_width=player_width+dice_value; break;
            case EAST: expected_length=player_length+dice_value; break;
            case WEST: expected_length=player_length-dice_value; break;
        }

        // Check if last destination position is valid and not blocked by wall
        if (!is_valid_cell(game, expected_floor, expected_width, expected_length)|| 
            is_wall(game, expected_floor, player_width, player_length, player->direction,dice_value,index)||
        (expected_floor==0 && expected_width>6 && expected_length==20)||
        (expected_floor==0 && expected_width==6 && expected_length>20)) {
            FILE *logfile=fopen("error.log","a");
            if(expected_floor>2||expected_floor<0||expected_width<0||expected_width>9||expected_length<0||expected_length>24){
                if(logfile){
                    fprintf(logfile, "Error: %c tried move to invalid cell [%d, %d, %d].Movement blocked\n",player->name,
                        expected_floor,expected_width,expected_length);
                }
            }
            else {
                if(logfile){
                    fprintf(logfile, "Error: %c tried move to blocked/wall cell/out of bound/ pass a wall. Movement blocked\n",player->name);
                }
            }
            printf("%c rolls  %d on the movement dice and cannot move in the %s. Player remains at [%d, %d, %d]\n",
                player->name,
                dice_value,
                player->direction == NORTH ? "North" : 
                player->direction == EAST ? "East" :
                player->direction == SOUTH ? "South" : "West",
                player->position.floor,player->position.width,player->position.length);
            
            break;
        }
    
            
    
        // Calculate new position based on direction
        switch (player->direction) {
            case NORTH: new_width--; break;
            case SOUTH: new_width++; break;
            case EAST: new_length++; break;
            case WEST: new_length--; break;
            case NONE: break;
        }

        if (!is_valid_cell(game, new_floor,new_width, new_length)||
        (new_floor==0 && new_width>=6 && new_length==20)||
        (new_floor==0 && new_width==6 && new_length>=20)){
            FILE *logfile=fopen("error.log","a");
            if(new_floor>2||new_floor<0||new_width<0||new_width>9||new_length<0||new_length>24){
                if(logfile){
                    fprintf(logfile, "Error: %c tried move to invalid cell [%d, %d, %d].Movement blocked\n",player->name,
                        new_floor,new_width,new_length);
                }
            }
            else {
                if(logfile){
                    fprintf(logfile, "Error: %c tried move to blocked/wall cell/out of bound/ pass a wall. Movement blocked\n",player->name);
                }
            }
            printf("%c rolls  %d on the movement dice and cannot move in the %s. Player remains at [%d, %d, %d]\n",
                player->name,
                dice_value,
                player->direction == NORTH ? "North" : 
                player->direction == EAST ? "East" :
                player->direction == SOUTH ? "South" : "West",
                player->position.floor,player->position.width,player->position.length);
            break;
        }
        
        
        // Update position
        player->position.width = new_width;
        player->position.length = new_length;
        player->position.floor = new_floor;
        
        cells_moved++;
        // Apply cell cost 
        if (!player->in_start_area) {
            CellType *cell = &game->cell_value[player->position.floor][player->position.width][player->position.length];


            if(cell->consumable_value==0 && cell->bonus_value==0 && cell->multiplier==0){
                player->movement_points+=0;
                if(log){
                    fprintf(log,"%c moves to a cell that has 0 consumable value and movement point= %d\n",player->name,player->movement_points);
                }
            }
            else if(cell->consumable_value>0 && cell->bonus_value==0 && cell->multiplier==0){
                player->movement_points-=cell->consumable_value;
                consumable_points+=cell->consumable_value;
                if(log){
                    fprintf(log,"%c moves to a cell that has %d consumable value and movement point= %d\n",player->name,cell->consumable_value,player->movement_points);
                }
            }
            else if(cell->consumable_value==0 && cell->bonus_value>0 && cell->multiplier==0){
                player->movement_points+=cell->bonus_value;
                 if(log){
                    fprintf(log,"%c moves to a cell that has %d bonus value and movement point= %d\n",player->name,cell->bonus_value,player->movement_points);
                }
            }
            else if(cell->consumable_value==0 && cell->bonus_value==0 && cell->multiplier>0){
                player->movement_points*=cell->multiplier;
                 if(log){
                    fprintf(log,"%c moves to a  *%d multiplier cell and movement point= %d\n",player->name,cell->multiplier,player->movement_points);
                }
            }
        }

        if(log){
            fprintf(log,"%c's movement points = %d\n",player->name,player->movement_points);
        }

        if(player->movement_points>250){
            player->movement_points=250;
            if(log){
                    fprintf(log,"%c's movement points are above 250 and now movement points = %d\n",player->name,player->movement_points);
            }
        }
        
        handle_stairs(game, index);
        handle_poles(game, index);
        
        // Check if player reached flag during movement
        if (check_win_condition(game, index)) {
            printf("%c reached the flag!\n", player->name);
            break;
        }
    }
    
    total_cost=DICE_COST+consumable_points;
   

    printf("%c moves %d cells and is now at [%d, %d, %d].\n",
           player->name, cells_moved, player->position.floor, player->position.width, player->position.length);
    
    // Apply final movement cost
    if (player->in_start_area==0) {
        apply_movement_cost(game, index, cells_moved, total_cost);
         if(log){
            fprintf(log,"%c cost %d points and movement point= %d\n",player->name,total_cost,player->movement_points);
        }
    }
    
    handle_special_cells(game, index);
    
    
    check_player_captured(game, index);
}


// Check there is a wall
int is_wall(GameState *game, int floor, int width, int length,Directions direction,int dice_value,int index) {
    player *player= &game->player[index];
    
    for (int j = 0; j < game->walls_count; j++) {
        walls w = game->walls[j];
        if(player->direction==NORTH && 
            player->position.floor==w.floor &&
            player->position.width-w.start_width<=dice_value && 
            player->position.length>=w.start_length && 
            player->position.length<=w.end_length){
            return 1;
        }
        else if(player->direction==WEST && 
            player->position.floor==w.floor &&
            player->position.length-w.start_length<=dice_value && 
            player->position.width>=w.start_width && 
            player->position.width<=w.end_width){
            return 1;
        }
        else if(player->direction==SOUTH && 
            player->position.floor==w.floor &&
            w.start_width-player->position.width<=dice_value && 
            player->position.length>=w.start_length && 
            player->position.length<=w.end_length){
            return 1;
        }
        else if(player->direction==EAST && 
            player->position.floor==w.floor &&
            w.start_length-player->position.length<=dice_value && 
            player->position.width>=w.start_width && 
            player->position.width<=w.end_width){
            return 1;
        }
        else{
            return 0;
        }   
    }
}  

bool check_win_condition(GameState *game, int index) {
    player *player = &game->player[index];
    
    return (player->position.floor == game->flag.floor && 
            player->position.width == game->flag.width && 
            player->position.length == game->flag.length);
}


// Check for player captured
void check_player_captured(GameState *game, int player_index) {
    player *current = &game->player[player_index];
    
    for (int i = 0; i < PLAYERS; i++) {
        if (i != player_index) {
            player *other = &game->player[i];
            
            if (current->position.floor == other->position.floor && 
                current->position.width == other->position.width && 
                current->position.length == other->position.length) {
                
                printf("%c lands on cell occupied by %c. %c is captured and moved to starting area.\n",
                       current->name, other->name, other->name);
                
                // Reset other player to starting area
                other->in_start_area = 1;
                other->in_maze = 0;
                
                // Reset to initial position based on player
                if (other->name == 'A') {
                    other->position.width = 6;
                    other->position.length = 12;
                    other->direction=NORTH;
                } else if (other->name == 'B') {
                    other->position.width = 9;
                    other->position.length = 8;
                    other->direction=EAST;
                } else if (other->name == 'C') {
                    other->position.width = 9;
                    other->position.length = 16;
                    other->direction=WEST;
                }
                
                other->position.floor = 0;
                other->player_round=-1;
            }
        }
    }
}


void stair_directions(GameState *game){
    for(int i = 0; i < game->stairs_count; i++ ){
        stairs stair = game->stairs[i];
        int rand=random_num(0,2);
        if(rand==0){
            stair.direction=UP;
        }
        else if(rand==1){
            stair.direction=DOWN;
        }
        else if(rand==2){
            stair.direction=BOTH;
        }
    }
}



// Handle stairs during movement
void handle_stairs(GameState *game, int index) {
    player *player = &game->player[index];
    // Check for stairs
    for (int i = 0; i < game->stairs_count; i++) {
        stairs stair = game->stairs[i];
        
        if (player->position.floor == stair.start.floor && 
            player->position.width == stair.start.width && 
            player->position.length == stair.start.length && 
            (stair.direction==UP || stair.direction==BOTH)) {
            
            printf("%c lands on [%d, %d, %d] which is a stair cell.\n", 
                   player->name, player->position.floor, player->position.width, player->position.length);
            printf("Stair direction is = %s\n",stair.direction==UP ? "Up" : "Bidirectional");

            player->position.floor = stair.end.floor;
            player->position.width = stair.end.width; 
            player->position.length = stair.end.length;
            printf("%c takes the stairs and now placed at [%d, %d, %d] in floor %d.\n",
                   player->name, player->position.floor, player->position.width, player->position.length, player->position.floor);
            handle_special_cells(game, index);
        }
        else if (player->position.floor == stair.start.floor && 
            player->position.width == stair.start.width && 
            player->position.length == stair.start.length && 
            stair.direction==DOWN) {
            
            printf("%c lands on [%d, %d, %d] which is a stair cell.\n", 
                    player->name, player->position.floor, player->position.width, player->position.length);
            printf("Stair direction is = Down. Plater can't take stairs\n");
        }
        else if (player->position.floor == stair.end.floor && 
            player->position.width == stair.end.width && 
            player->position.length == stair.end.length && 
            stair.direction==UP) {
            
            printf("%c lands on [%d, %d, %d] which is a stair cell.\n", 
                   player->name, player->position.floor, player->position.width, player->position.length);
            printf("Stair direction is = Up. Plater can't take stairs\n");
        }
        else if (player->position.floor == stair.end.floor && 
            player->position.width == stair.end.width && 
            player->position.length == stair.end.length && 
            (stair.direction==DOWN || stair.direction==BOTH)) {
            
            printf("%c lands on [%d, %d, %d] which is a stair cell.\n", 
                   player->name, player->position.floor, player->position.width, player->position.length);
            printf("Stair direction is = %s\n",stair.direction==DOWN ? "Down" : "Bidirectional");
            player->position.floor = stair.start.floor;
            player->position.width = stair.start.width; 
            player->position.length = stair.start.length;
            printf("%c takes the stairs and now placed at [%d, %d, %d] in floor %d.\n",
                   player->name, player->position.floor, player->position.width, player->position.length, player->position.floor);
            handle_special_cells(game, index);
        }
    }
}
    
// Handle poles during movement
void handle_poles(GameState *game, int index){
    player *player = &game->player[index];
    for (int i = 0; i < game->poles_count; i++) {
        pole pole = game->poles[i];
        
        if (player->position.floor > pole.start_floor && player->position.floor <= pole.end_floor &&
            player->position.width == pole.width && player->position.length == pole.length) {
            
            printf("%c lands on [%d, %d, %d] which is a pole cell. ", 
                   player->name, player->position.floor, player->position.width, player->position.length);
            
            player->position.floor = pole.start_floor;
            printf("%c slides down and now placed at [%d, %d, %d] in floor %d.\n",
                  player->name, player->position.floor, player->position.width, player->position.length,player->position.floor);
            handle_special_cells(game, index);  
        }   
    }
}

// Handle special cells and effects
void handle_special_cells(GameState *game, int index) {
    player *player = &game->player[index];
    // Check if in Bawana
    if (is_in_bawana(player->position.floor,player->position.width, player->position.length)) {
       
        for(int i =0; i<12; i++){
            bawana_area *cell=&game->bawana_cells[i];
            if (cell->area.width==player->position.width && cell->area.length==player->position.length){
                printf("%c is placed on a ", player->name);
                switch (cell->type) {
                    case food_poisoning:
                        printf("food poisoning cell and effects take place.\n");
                        break;
                    case disoriented:
                        printf("disoriented cell and effects take place.\n");
                        break;
                    case triggered:
                        printf("triggered cell and effects take place.\n");
                        break;
                    case happy:
                        printf("happy cell and effects take place.\n");
                        break;
                    case movement_bonus:
                        printf("movement points cell and effects take place.\n");
                        break;
                }

                apply_bawana_effect(game, player, cell);
            }
        }    
    }
    
    // Check if movement points depleted
    if (player->movement_points <= 0) {
        printf("%c movement points are depleted and requires replenishment. Transporting to Bawana.\n",
               player->name);
        transport_to_bawana(game, player);
        
    }
}

//Check if in bawana
bool is_in_bawana(int floor,int width, int length) {
    return (floor==0&& width >= 7 && width <= 9 && length >= 21 && length <= 24);
}



void read_input_files(GameState *game) {
    FILE *file;
    FILE *logfile=fopen("error.log", "a");
    char line[100];
    
    // read the stairs location from stairs.txt
    file = fopen("stairs.txt", "r");
    if (file) {
        while (fgets(line, sizeof(line), file)) {
            if (line[0] == '[') {
                stairs stair;
                sscanf(line, "[%d, %d, %d, %d, %d, %d]", 
                       &stair.start.floor, &stair.start.width, &stair.start.length,
                       &stair.end.floor, &stair.end.width, &stair.end.length);
                if(stair.start.floor==stair.end.floor){
                    if(logfile){
                        fprintf(logfile, "Error: Stairs at [%d, %d, %d] and [%d, %d, %d] are starting and ending in same floor and will be ignored\n",
                        stair.start.floor, stair.start.width, stair.start.length,
                       stair.end.floor, stair.end.width, stair.end.length);
                    }
                }
                else if((stair.start.floor>0)&&                                                               //Assume stairs can in starting area
                game->maze_cells[stair.start.floor][stair.start.width][stair.start.length]==0 ||
                game->maze_cells[stair.end.floor][stair.end.width][stair.end.length]==0||
                stair.end.floor>2 || stair.start.floor>2 || stair.start.width>9 || stair.start.width<0|| stair.end.width>9||
                stair.end.width<0 || stair.start.length>24 || stair.start.length<0|| stair.end.length>24 || stair.end.length<0){
                    if(logfile){
                        fprintf(logfile, "Error: Stairs at [%d, %d, %d] and [%d, %d, %d] are in blocked cells and will be ignored\n",
                        stair.start.floor, stair.start.width, stair.start.length,
                       stair.end.floor, stair.end.width, stair.end.length);
                    }
                }
                else if(stair.start.floor>stair.end.floor){
                    if(logfile){
                        fprintf(logfile, "Error: Stairs at [%d, %d, %d] and [%d, %d, %d] will be ignored because stairs should define in lower floor to upper floor\n",
                        stair.start.floor, stair.start.width, stair.start.length,
                       stair.end.floor, stair.end.width, stair.end.length);
                    }
                }
                else{
                    stair.direction=BOTH;
                    game->stairs[game->stairs_count++] = stair;
                }
            }
        }
        fclose(file);
    }
        
    // read the poles location from poles.txt
    file = fopen("poles.txt", "r");
    if (file) {
        while (fgets(line, sizeof(line), file)) {
            if (line[0] == '[') {
                pole pole;
                sscanf(line, "[%d, %d, %d, %d]", 
                       &pole.start_floor, &pole.end_floor, &pole.width, &pole.length);
                
                if(pole.start_floor==pole.end_floor){
                    if(logfile){
                        fprintf(logfile, "Error: Poles at [%d, %d, %d] and [%d, %d, %d] are staring and ending in same floor and will be ignored\n",
                        pole.start_floor,pole.width,pole.length,pole.end_floor,pole.width,pole.length);
                    }
                }
                else if(pole.start_floor>0&&
                game->maze_cells[pole.start_floor][pole.width][pole.length]==0 ||
                game->maze_cells[pole.start_floor][pole.width][pole.length]==0||
                pole.start_floor>2 || pole.end_floor>2|| pole.width>9 || pole.width<0|| pole.length>24||pole.length<0){
                    if(logfile){
                        fprintf(logfile, "Error: Poles at [%d, %d, %d] and [%d, %d, %d] are in blocked cells and will be ignored\n",
                        pole.start_floor,pole.width,pole.length,pole.end_floor,pole.width,pole.length);
                    }
                }
                else if(pole.start_floor>pole.end_floor){
                    if(logfile){
                        fprintf(logfile, "Error: Poles at [%d, %d, %d] and [%d, %d, %d] are will be ignored because poles should define in lower floor to upper floor\n",
                        pole.start_floor,pole.width,pole.length,pole.end_floor,pole.width,pole.length);
                    }
                }
                else{
                    game->poles[game->poles_count++] = pole;
                }
            }
        }
        fclose(file);
    }
    
    // read the walls location from walls.txt
    file = fopen("walls.txt", "r");
    if (file) {
        while (fgets(line, sizeof(line), file)) {
            if (line[0] == '[') {
                walls wall;
                sscanf(line, "[%d, %d, %d, %d, %d]", 
                       &wall.floor, &wall.start_width, &wall.start_length,
                       &wall.end_width, &wall.end_length);

                if(game->maze_cells[wall.floor][wall.start_width][wall.start_length]==0 &&
                game->maze_cells[wall.floor][wall.end_width][wall.end_length]==0|| wall.floor<0 || wall.floor>2||
                 wall.start_width>9|| wall.start_width<0|| wall.start_length>24|| wall.start_length<0|| wall.end_width>9 ||
                wall.end_width<0||wall.end_length>24||wall.end_length<0){
                    if(logfile){
                        fprintf(logfile, "Error: Walls at [%d, %d, %d, %d, %d] are in blocked cells and will be ignored\n",
                        wall.floor,wall.start_width,wall.start_length,wall.end_width,wall.end_length);
                    }
                }
                else if((wall.start_width!=wall.end_width) && (wall.start_length!=wall.end_length)){
                    if(logfile){
                        fprintf(logfile, "Error: Walls at [%d, %d, %d, %d, %d] are diagonal and will be ignored\n",
                        wall.floor,wall.start_width,wall.start_length,wall.end_width,wall.end_length);
                    }
                }
                else{
                    game->walls[game->walls_count++] = wall;
                }
                
                // Mark blocked cells
                int min_w = (wall.start_width < wall.end_width) ? wall.start_width : wall.end_width;
                int max_w = (wall.start_width > wall.end_width) ? wall.start_width : wall.end_width;
                int min_l = (wall.start_length < wall.end_length) ? wall.start_length : wall.end_length;
                int max_l = (wall.start_length > wall.end_length) ? wall.start_length : wall.end_length;
                
                for (int i = min_w; i <= max_w; i++) {
                    for (int j = min_l; j <= max_l; j++) {
                        game->maze_cells[wall.floor][i][j] = 0;
                        game->wall_cells++;
                    }
                }
            }
        }
        fclose(file);
    }
    
    // Read flag.txt
    file = fopen("flag.txt", "r");
    if (file) {
        if (fgets(line, sizeof(line), file)) {
            if (line[0] == '[') {
                sscanf(line, "[%d, %d, %d]", 
                       &game->flag.floor, &game->flag.width, &game->flag.length);
            }
        }
        fclose(file);
    } else {
        // Default flag position
        game->flag.floor = 0;
        game->flag.width = 0;
        game->flag.length = 0;
    }
    
    // Read seed.txt
    file = fopen("seed.txt", "r");
    if (file) {
        fscanf(file, "%d", &game->seed);
        fclose(file);
    } else {
        game->seed = time(NULL);
    }
}//this whole function checks the stairs poles walls and flag position from the text files and store them in the maze


#endif
