#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <sstream>

using namespace std;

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

void printForward(const vector<int>& numbers) {
    cout << "Forward order: ";

    if (numbers.empty()) {
        cout << "container is empty";
    }
    else {
        for (auto it = numbers.begin(); it != numbers.end(); ++it) {
            cout << *it << ' ';
        }
    }

    cout << '\n';
}

void printBackward(const vector<int>& numbers) {
    cout << "Backward order: ";

    if (numbers.empty()) {
        cout << "container is empty";
    }
    else {
        for (auto it = numbers.rbegin(); it != numbers.rend(); ++it) {
            cout << *it << ' ';
        }
    }

    cout << '\n';
}

int main() {
    vector<int> numbers;

    cout << "Enter integers one by one. Type stop to finish.\n";

    while (true) {
        cout << "Number or stop: ";

        string line;
        getline(cin, line);

        if (line == "stop" || line == "STOP" || line == "Stop") {
            break;
        }

        stringstream ss(line);
        int value;
        char extra;

        if (!(ss >> value) || (ss >> extra)) {
            cout << "Error: enter an integer or stop. Container was not changed.\n";
            continue;
        }

        numbers.push_back(value);
    }

    while (true) {
        cout << "\n===== NUMBER PROCESSING =====\n"
             << "1. Forward output\n"
             << "2. Backward output\n"
             << "3. Delete numbers in range [a,b]\n"
             << "4. Replace all matches\n"
             << "5. Find a value\n"
             << "0. Exit\n";

        int choice;

        if (!readInt("Your choice: ", choice)) continue;

        if (choice == 0) {
            break;
        }
        else if (choice == 1) {
            printForward(numbers);
        }
        else if (choice == 2) {
            printBackward(numbers);
        }
        else if (choice == 3) {
            int a, b;

            if (!readInt("Enter a: ", a)) continue;
            if (!readInt("Enter b: ", b)) continue;

            if (a > b) {
                cout << "Error: a cannot be greater than b. Container was not changed.\n";
                continue;
            }

            auto it = numbers.begin();

            while (it != numbers.end()) {
                if (*it >= a && *it <= b) {
                    it = numbers.erase(it);
                }
                else {
                    ++it;
                }
            }

            cout << "Deletion completed.\n";
        }
        else if (choice == 4) {
            int oldValue, newValue;

            if (!readInt("Value to replace: ", oldValue)) continue;
            if (!readInt("Replace with: ", newValue)) continue;

            int count = 0;

            for (auto it = numbers.begin(); it != numbers.end(); ++it) {
                if (*it == oldValue) {
                    *it = newValue;
                    ++count;
                }
            }

            cout << "Replacements made: " << count << '\n';
        }
        else if (choice == 5) {
            int value;

            if (!readInt("Enter value to find: ", value)) continue;

            auto it = find(numbers.begin(), numbers.end(), value);

            if (it != numbers.end()) {
                cout << "Value found.\n";
            }
            else {
                cout << "Value not found.\n";
            }
        }
        else {
            cout << "Invalid menu option.\n";
        }
    }

    cout << "Program finished.\n";

    return 0;
}

