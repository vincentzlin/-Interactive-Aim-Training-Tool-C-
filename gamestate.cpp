#include "splashkit.h"
using std::to_string; 

// Enum to define the different states the game can be in
enum GameState
{
    PLAYING,
    SHOWING_DETAILS,
    SHOWING_MENU
};

// Struct to store all relevant game data
struct game_data
{
    GameState state;          // Current state of the game
    point_2d player_position; // Player's current position on the screen
    bool quit;                // Flag to indicate if the game should quit
};

// Function to start a new game and initialise the game data
game_data new_game()
{
    game_data game;
    game.state = PLAYING;                        // Start in PLAYING state
    game.player_position = random_screen_point(); // Place player at random position
    game.quit = false;                           // Game should not quit at start
    return game;
}

// Draw function for when the game is in the PLAYING state
void draw_playing(game_data &game)
{
    clear_screen(COLOR_WHITE); // Clear screen to white
    fill_circle(COLOR_RED, game.player_position.x, game.player_position.y, 20); // Draw player as red circle
}

// Draw function for SHOWING_DETAILS state
void draw_showing_details(game_data &game)
{
    clear_screen(COLOR_BLUE); // Clear screen to blue
    // Display the player's X and Y coordinates
    draw_text("Player X: " + to_string(game.player_position.x), COLOR_WHITE, 10, 10);
    draw_text("Player Y: " + to_string(game.player_position.y), COLOR_WHITE, 10, 40);
}

// Draw function for SHOWING_MENU state
void draw_showing_menu(game_data &game)
{
    clear_screen(COLOR_GREEN); // Clear screen to green
    // Show text on the menu screen
    draw_text("Menu Screen", COLOR_BLACK, 10, 10);
    draw_text("Press Q to quit", COLOR_BLACK, 10, 20);
}

// Main draw function that decides what to draw based on the current state
void draw_game(game_data &game)
{
    if (game.state == PLAYING)
    {
        draw_playing(game);
    }
    else if (game.state == SHOWING_DETAILS)
    {
        draw_showing_details(game);
    }
    else if (game.state == SHOWING_MENU)
    {
        draw_showing_menu(game);
    }
}

int main()
{
    open_window("Game States", 800, 600); // Open a window for the game

    game_data game;
    game = new_game(); // Set up initial game data

    // Main game loop
    while (!quit_requested() && !game.quit)
    {
        process_events(); 

        
        if (key_typed(SPACE_KEY))
        {
            if (game.state == PLAYING)
            {
                // In PLAYING state move player to a random position
                game.player_position = random_screen_point();
            }
            else
            {
                // In any other state return to PLAYING state
                game.state = PLAYING;
            }
        }

        // If 1 is pressed while playing switch to SHOWING_DETAILS state
        if (key_typed(NUM_1_KEY))
        {
            if (game.state == PLAYING)
            {
                game.state = SHOWING_DETAILS;
            }
        }

        // If 2 is pressed while playing switch to SHOWING_MENU state
        if (key_typed(NUM_2_KEY))
        {
            if (game.state == PLAYING)
            {
                game.state = SHOWING_MENU;
            }
        }

        // If Q is pressed set the quit flag to true
        if (key_typed(Q_KEY))
        {
            game.quit = true;
        }

        draw_game(game);       // Call the appropriate draw function
        refresh_screen(60);    
    }

    return 0; 
}