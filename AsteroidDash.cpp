#include "AsteroidDash.h"
#include <fstream>
#include <sstream>


// Constructor to initialize AsteroidDash with the given parameters
AsteroidDash::AsteroidDash(const string &space_grid_file_name,
                           const string &celestial_objects_file_name,
                           const string &leaderboard_file_name,
                           const string &player_file_name,
                           const string &player_name)

        : leaderboard_file_name(leaderboard_file_name), leaderboard(Leaderboard()) {

    read_player(player_file_name, player_name);  // Initialize player using the player.dat file
    read_space_grid(space_grid_file_name);  // Initialize the grid after the player is loaded
    read_celestial_objects(celestial_objects_file_name);  // Load celestial objects
    leaderboard.read_from_file(leaderboard_file_name);
}

// Function to read the space grid from a file
void AsteroidDash::read_space_grid(const string &input_file) {
    ifstream file(input_file);
    string line;

    while (getline(file, line)) {
        vector<int> row;
        stringstream ss(line);
        int cell;
        while (ss >> cell) {
            row.push_back(cell);
        }
        space_grid.push_back(row);
    }
}

// Function to read the player from a file
void AsteroidDash::read_player(const string &player_file_name, const string &player_name) {
    ifstream file(player_file_name);
    int row, col;
    file >> row >> col;

    vector<vector<bool>> shape;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<bool> row_shape;
        for (char ch : line) {
            if (ch == '0') row_shape.push_back(false);
            else if (ch == '1') row_shape.push_back(true);
        }
        shape.push_back(row_shape);
    }
    player = new Player(shape, row, col, player_name);
}

// Function to read celestial objects from a file
void AsteroidDash::read_celestial_objects(const string &input_file) {
    ifstream file(input_file);
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;

        vector<vector<bool>> shape;
        while (line[0] == '[' || line[0] == '{') {
            vector<bool> row;
            for (char ch : line) {
                if (ch == '0') row.push_back(false);
                else if (ch == '1') row.push_back(true);
            }
            shape.push_back(row);
            getline(file, line);
        }

        int start_row = 0, time = 0;
        ObjectType type = ASTEROID;

        if (line.find("s:") != string::npos) start_row = stoi(line.substr(2));
        getline(file, line);
        if (line.find("t:") != string::npos) time = stoi(line.substr(2));

        if (line.find("e:life") != string::npos) type = LIFE_UP;
        else if (line.find("e:ammo") != string::npos) type = AMMO;

        CelestialObject *new_object = new CelestialObject(shape, type, start_row, time);

        if (!celestial_objects_list_head) {
            celestial_objects_list_head = new_object;
        } else {
            CelestialObject *current = celestial_objects_list_head;
            while (current->next_celestial_object) current = current->next_celestial_object;
            current->next_celestial_object = new_object;
        }
    }
}


// Print the entire space grid
void AsteroidDash::print_space_grid() const {
    cout << "Game Time: " << game_time << endl;
    cout << "Lives: " << player->lives << " Ammo: " << player->current_ammo << " Score: " << current_score << endl;
    cout << "Space Grid:" << endl;

    for (int r = 0; r < space_grid.size(); ++r) {
        for (int c = 0; c < space_grid[r].size(); ++c) {
            bool is_player = false;

            if (r >= player->position_row && r < player->position_row + player->spacecraft_shape.size() &&
                c >= player->position_col && c < player->position_col + player->spacecraft_shape[0].size()) {

                if (player->spacecraft_shape[r - player->position_row][c - player->position_col]) {
                    cout << occupiedCellChar;
                    is_player = true;
                }
                }

            if (!is_player) {
                cout << (space_grid[r][c] ? occupiedCellChar : unoccupiedCellChar);
            }
        }
        cout << endl;
    }
    cout << "----------------------------" << endl;
}


// Function to update the space grid with player, celestial objects, and any other changes
// It is called in every game tick before moving on to the next tick.
void AsteroidDash::update_space_grid() {
     for (vector<int> &row: space_grid) {
        fill(row.begin(), row.end(), 0);
    }

    for (int i = 0; i < player->spacecraft_shape.size(); i++) {
        for (int j = 0; j < player->spacecraft_shape[i].size(); j++) {
            if (player->spacecraft_shape[i][j]) {
                int grid_row = player->position_row + i;
                int grid_col = player->position_col + j;

                if (grid_row >= 0 && grid_row < space_grid.size() &&
                    grid_col >= 0 && grid_col < space_grid[0].size()) {
                    space_grid[grid_row][grid_col] = 1;
                }
            }
        }
    }

    //i couldn't add other stuffs

    game_time++;
    current_score++;
}

// Corresponds to the SHOOT command.
// It should shoot if the player has enough ammo.
// It should decrease the player's ammo
void AsteroidDash::shoot() {
    if (player->current_ammo > 0) {
        player->current_ammo--;

        int projectile_row = player->position_row + player->spacecraft_shape.size() / 2;
        int projectile_col = player->position_col + player->spacecraft_shape[0].size();

        if (projectile_row >= 0 && projectile_row < space_grid.size() && projectile_col >= 0 && projectile_col < space_grid[0].size()) {
            space_grid[projectile_row][projectile_col] = 3;
        }
    }
}

// Destructor. Remove dynamically allocated member variables here.
AsteroidDash::~AsteroidDash() {
    while (celestial_objects_list_head) {
        CelestialObject *to_delete = celestial_objects_list_head;
        celestial_objects_list_head = celestial_objects_list_head->next_celestial_object;
        delete to_delete;
    }

    delete player;
}