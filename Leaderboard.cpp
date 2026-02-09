#include "Leaderboard.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

// Read the stored leaderboard status from the given file such that the "head_leaderboard_entry" member
// variable will point to the highest all-times score, and all other scores will be reachable from it
// via the "next_leaderboard_entry" member variable pointer.
void Leaderboard::read_from_file(const string &filename) {
    ifstream file(filename);
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        unsigned long score;
        time_t timestamp;
        string name;
        ss >> score >> timestamp >> name;

        LeaderboardEntry *entry = new LeaderboardEntry(score, timestamp, name);
        insert(entry);
    }
}


// Write the latest leaderboard status to the given file in the format specified in the PA instructions
void Leaderboard::write_to_file(const string &filename) {
    ofstream file(filename);
    LeaderboardEntry *current = head_leaderboard_entry;

    while (current) {
        file << current->score << " " << current->last_played << " " << current->player_name << endl;
        current = current->next;
    }
}

// Print the current leaderboard status to the standard output in the format specified in the PA instructions
void Leaderboard::print_leaderboard() {
    LeaderboardEntry *current = head_leaderboard_entry;
    int rank = 1;

    cout << "Leaderboard" << endl << "-----------" << endl;
    while (current) {
        time_t timestamp = current->last_played;
        tm *timeinfo = localtime(&timestamp);

        cout << rank << ". " << current->player_name << " " << current->score << " "
             << put_time(timeinfo, "%H:%M:%S/%d.%m.%Y") << endl;
        current = current->next;
        rank++;
    }
}

//  Insert a new LeaderboardEntry instance into the leaderboard, such that the order of the high-scores
//  is maintained, and the leaderboard size does not exceed 10 entries at any given time (only the
//  top 10 all-time high-scores should be kept in descending order by the score).
void Leaderboard::insert(LeaderboardEntry *new_entry) {
    if (!head_leaderboard_entry || new_entry->score > head_leaderboard_entry->score) {
        new_entry->next = head_leaderboard_entry;
        head_leaderboard_entry = new_entry;
    } else {
        LeaderboardEntry *current = head_leaderboard_entry;
        while (current->next && current->next->score > new_entry->score) {
            current = current->next;
        }
        new_entry->next = current->next;
        current->next = new_entry;
    }

    LeaderboardEntry *current = head_leaderboard_entry;
    int count = 1;
    while (current && current->next) {
        if (++count > MAX_LEADERBOARD_SIZE) {
            delete current->next;
            current->next = nullptr;
        }
        current = current->next;
    }
}

// Free dynamically allocated memory used for storing leaderboard entries
Leaderboard::~Leaderboard() {
    while (head_leaderboard_entry) {
        LeaderboardEntry *to_delete = head_leaderboard_entry;
        head_leaderboard_entry = head_leaderboard_entry->next;
        delete to_delete;
    }
}
