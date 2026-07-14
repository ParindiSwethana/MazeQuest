#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>
#include "type.h"
#include "logic.h"


GameState game;
int main() {

    int seed;
    FILE *seed_file = fopen("seed.txt", "r");
    if (seed_file) {
        fscanf(seed_file, "%d", &seed);
        fclose(seed_file);
    } else {
        seed = time(NULL);
    }
    
    // Initialize game
    initialize_game(&game, seed);
    
    printf("Game initialized with seed: %d\n", seed);
    printf("Flag position: [%d, %d, %d]\n", 
           game.flag.floor, game.flag.width, game.flag.length);
    
    bool game_over = false;
    int winner = -1;
    
    // Main game loop
    while (!game_over) {
        game.round_count++;
        printf("\n\n+=+=+=+=+=+=+=+=+=+=+=+=+=+=+ Round %d +=+=+=+=+=+=+=+=+=+=+=+=+=+=+\n", game.round_count);
        
        // Check for stair direction change (Rule 6)
        if (game.round_count % 5 == 0) {
            printf("Stair directions changed!\n");
            stair_directions(&game);
        }
        
        // Process each player's turn
        for (int i = 0; i < PLAYERS; i++) {
            printf("\n---------------- %c's Round ----------------\n", game.player[i].name);
            
            process_player_turn(&game, i);
            
            // Check if player won
            if (check_win_condition(&game, i)) {
                game_over = true;
                winner = i;
                break;
            }
        }
        
        if (game_over) {
            printf("\n*****==============!! GAME OVER !!==============*****\n");
            printf("Player %c captured the flag and wins the game!\n", game.player[winner].name);
            break;
        }
    }
    
    return 0;
}




    
    









