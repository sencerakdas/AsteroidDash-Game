#include "GameController.h"
#include <fstream>
#include <thread>
#include <ctime>

// Simply instantiates the game
GameController::GameController(
        const string &space_grid_file_name,
        const string &celestial_objects_file_name,
        const string &leaderboard_file_name,
        const string &player_file_name,
        const string &player_name

) {
    game = new AsteroidDash(space_grid_file_name, celestial_objects_file_name, leaderboard_file_name, player_file_name,
                            player_name);
    // TODO: Your code here, if you want to perform extra initializations
}

// Reads commands from the given input file, executes each command in a game tick
void GameController::play(const string &commands_file) {
    ifstream file(commands_file);
    string command;
    game->print_space_grid();


    while (getline(file, command)) {
        if (command == "MOVE_UP") {
            game->player->move_up();
        } else if (command == "MOVE_DOWN") {
            game->player->move_down(game->space_grid.size());
        } else if (command == "MOVE_LEFT") {
            game->player->move_left();
        } else if (command == "MOVE_RIGHT") {
            game->player->move_right(game->space_grid[0].size());
        } else if (command == "SHOOT") {
            game->shoot();
        } else if (command == "NOP") {
        } else if (command == "PRINT_GRID") {
            game->print_space_grid();
        } else {
            cout << "Unknown command: " << command << endl;
        }

        game->update_space_grid();
        game->print_space_grid();

        this_thread::sleep_for(chrono::milliseconds(500));

        if (game->game_over) {
            cout << "Game over!" << endl;
            break;
        }
    }
    time_t timestamp;
    time(&timestamp);
    game->leaderboard.insert(new LeaderboardEntry(game->current_score, timestamp , game->player->player_name));
    game->leaderboard.write_to_file(game->leaderboard_file_name);
}

// Destructor to delete dynamically allocated member variables here
GameController::~GameController() {
    delete game;
}
