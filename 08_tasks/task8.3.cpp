#include <iostream>
#include <list>
#include <string>
#include <sstream>
#include <iterator>

using namespace std;

struct Track {
    int id;
    string title;
    string artist;
};

bool readInt(const string& prompt, int& value) {
    cout << prompt;
    string line;
    getline(cin, line);

    stringstream ss(line);
    char extra;

    if (!(ss >> value) || (ss >> extra)) {
        cout << "Error: enter an integer.\n";
        return false;
    }

    return true;
}

bool idExists(const list<Track>& tracks, int id) {
    for (const Track& track : tracks) {
        if (track.id == id) return true;
    }

    return false;
}

list<Track>::iterator findTrack(list<Track>& tracks, int id) {
    for (auto it = tracks.begin(); it != tracks.end(); ++it) {
        if (it->id == id) return it;
    }

    return tracks.end();
}

void printPlaylist(const list<Track>& tracks, list<Track>::iterator current) {
    cout << "\nPlaylist:\n";

    if (tracks.empty()) {
        cout << "Playlist is empty.\n";
        return;
    }

    for (auto it = tracks.begin(); it != tracks.end(); ++it) {
        if (it == current) {
            cout << "-> ";
        }
        else {
            cout << "   ";
        }

        cout << "ID: " << it->id
             << " | Title: " << it->title
             << " | Artist: " << it->artist << '\n';
    }
}

int main() {
    list<Track> playlist;
    auto current = playlist.end();

    while (true) {
        cout << "\n===== PLAYLIST =====\n"
             << "1. Add track\n"
             << "2. Delete track by ID\n"
             << "3. Select current track\n"
             << "4. Next track\n"
             << "5. Previous track\n"
             << "6. Move track to the beginning\n"
             << "7. Show playlist\n"
             << "0. Exit\n";

        int choice;

        if (!readInt("Your choice: ", choice)) continue;

        if (choice == 0) {
            break;
        }
        else if (choice == 1) {
            int id;

            if (!readInt("Enter positive ID: ", id)) continue;

            if (id <= 0) {
                cout << "Error: ID must be positive. Playlist was not changed.\n";
                continue;
            }

            if (idExists(playlist, id)) {
                cout << "Error: this ID already exists. Playlist was not changed.\n";
                continue;
            }

            cout << "Track title: ";
            string title;
            getline(cin, title);

            cout << "Artist: ";
            string artist;
            getline(cin, artist);

            if (title.empty() || artist.empty()) {
                cout << "Error: title and artist cannot be empty. Playlist was not changed.\n";
                continue;
            }

            playlist.push_back({id, title, artist});

            if (playlist.size() == 1) {
                current = playlist.begin();
            }

            cout << "Track added.\n";
        }
        else if (choice == 2) {
            int id;

            if (!readInt("Enter track ID to delete: ", id)) continue;

            auto it = findTrack(playlist, id);

            if (it == playlist.end()) {
                cout << "Track not found. Playlist was not changed.\n";
                continue;
            }

            if (it == current) {
                auto next = std::next(it);

                if (next == playlist.end() && !playlist.empty()) {
                    next = playlist.begin();
                }

                playlist.erase(it);

                if (playlist.empty()) {
                    current = playlist.end();
                }
                else {
                    current = next;
                }
            }
            else {
                playlist.erase(it);
            }

            cout << "Track deleted.\n";
        }
        else if (choice == 3) {
            int id;

            if (!readInt("Enter track ID: ", id)) continue;

            auto it = findTrack(playlist, id);

            if (it == playlist.end()) {
                cout << "Track not found. Current track was not changed.\n";
                continue;
            }

            current = it;

            cout << "Current track: " << current->title
                 << " - " << current->artist << '\n';
        }
        else if (choice == 4) {
            if (playlist.empty()) {
                cout << "Playlist is empty.\n";
                continue;
            }

            if (current == playlist.end() || std::next(current) == playlist.end()) {
                current = playlist.begin();
            }
            else {
                ++current;
            }

            cout << "Current track: " << current->title
                 << " - " << current->artist << '\n';
        }
        else if (choice == 5) {
            if (playlist.empty()) {
                cout << "Playlist is empty.\n";
                continue;
            }

            if (current == playlist.end() || current == playlist.begin()) {
                current = playlist.end();
                --current;
            }
            else {
                --current;
            }

            cout << "Current track: " << current->title
                 << " - " << current->artist << '\n';
        }
        else if (choice == 6) {
            int id;

            if (!readInt("Enter track ID: ", id)) continue;

            auto it = findTrack(playlist, id);

            if (it == playlist.end()) {
                cout << "Track not found. Playlist was not changed.\n";
                continue;
            }

            playlist.splice(playlist.begin(), playlist, it);

            cout << "Track moved to the beginning.\n";
        }
        else if (choice == 7) {
            printPlaylist(playlist, current);

            if (!playlist.empty() && current != playlist.end()) {
                cout << "The current track is marked with an arrow.\n";
            }
        }
        else {
            cout << "Invalid menu option.\n";
        }
    }

    cout << "Program finished.\n";

    return 0;
}

