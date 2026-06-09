#include "splashkit.h"

using std::stoi;
using std::to_string;

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const int CIRCLE_RADIUS = 40;

// Reads an integer from the user (via console) before opening the game window
int read_integer(string prompt)
{
    string input = "";
    int number;

    write(prompt);
    input = read_line();  // Read from the console (works fine here)

    while (!is_integer(input))
    {
        write_line("Please enter a whole number");
        write(prompt);
        input = read_line();  // Keep reading until it's a valid number
    }

    number = stoi(input);  // Convert to an integer
    return number;
}

// Draws the health bar based on remaining targets
void draw_target_bar(int x, int y, int width, int height, int remaining, int total)
{
    draw_rectangle(COLOR_LIGHT_GRAY, x, y, width, height);
    double proportion = (double)remaining / total;
    draw_rectangle(COLOR_RED, x, y, width * proportion, height);
}

// Draws everything on the screen
void draw_game(int remaining, int total, point_2d target_center)
{
    clear_screen(COLOR_WHITE);
    draw_text("Click " + to_string(remaining) + " targets to end the game.", COLOR_BLACK, 20, 20);
    draw_target_bar(20, 60, 300, 30, remaining, total);
    fill_circle(COLOR_RED, target_center.x, target_center.y, CIRCLE_RADIUS);
    refresh_screen(60);
}

// Returns true if the user clicked inside the target using mouse_x() and mouse_y()
bool target_hit(point_2d center)
{
    // Get mouse coordinates
    float mouse_x_pos = mouse_x();
    float mouse_y_pos = mouse_y();

    // Check if mouse position is inside the target circle
    float distance = sqrt(pow(mouse_x_pos - center.x, 2) + pow(mouse_y_pos - center.y, 2));

    return mouse_clicked(LEFT_BUTTON) && distance <= CIRCLE_RADIUS;
}

// Main gameplay logic
void play_game()
{
    int total_targets = read_integer("What is your target score: "); // Ask before window opens
    int remaining = total_targets;

    open_window("Target Click", WINDOW_WIDTH, WINDOW_HEIGHT);  // Now open the window

    rnd();  // Seed random number generator

    // Set initial target position
    point_2d target_center = point_at(
        rnd(CIRCLE_RADIUS, WINDOW_WIDTH - CIRCLE_RADIUS),
        rnd(CIRCLE_RADIUS, WINDOW_HEIGHT - CIRCLE_RADIUS)
    );

    // Game loop
    while (!window_close_requested("Target Click") && remaining > 0)
    {
        draw_game(remaining, total_targets, target_center);

        if (target_hit(target_center))
        {
            remaining--;  // Decrease remaining targets when clicked

            // Update target position if still targets left
            if (remaining > 0)
            {
                target_center = point_at(
                    rnd(CIRCLE_RADIUS, WINDOW_WIDTH - CIRCLE_RADIUS),
                    rnd(CIRCLE_RADIUS, WINDOW_HEIGHT - CIRCLE_RADIUS)
                );
            }
        }

        process_events();  // Ensure events are processed
    }

    // Game over message
    if (remaining == 0)
    {
        write_line("Well done! You hit all the targets.");
    }

    delay(1000);  // Show message for a while
    close_window("Target Click");
}

int main()
{
    write_line("Welcome to Target Click.");
    play_game();  // Start the game
    return 0;
}
