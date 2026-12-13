#include <iostream>
#include <list>
#include <string>
#include <sstream>

using namespace std;

struct Task {
    int id;
    string name;
    int priority;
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

bool idExists(const list<Task>& active, const list<Task>& done, int id) {
    for (const Task& task : active) {
        if (task.id == id) return true;
    }

    for (const Task& task : done) {
        if (task.id == id) return true;
    }

    return false;
}

list<Task>::iterator findTask(list<Task>& tasks, int id) {
    for (auto it = tasks.begin(); it != tasks.end(); ++it) {
        if (it->id == id) return it;
    }

    return tasks.end();
}

void printTasks(const list<Task>& tasks, const string& title) {
    cout << "\n" << title << ":\n";

    if (tasks.empty()) {
        cout << "List is empty.\n";
        return;
    }

    for (const Task& task : tasks) {
        cout << "ID: " << task.id
             << " | Name: " << task.name
             << " | Priority: " << task.priority << '\n';
    }
}

int main() {
    list<Task> active;
    list<Task> completed;

    while (true) {
        cout << "\n===== TASK PLANNER =====\n"
             << "1. Add task\n"
             << "2. Find task by ID\n"
             << "3. Delete task\n"
             << "4. Change priority\n"
             << "5. Complete task\n"
             << "6. Show both lists\n"
             << "7. Sort active tasks by priority\n"
             << "0. Exit\n";

        int choice;

        if (!readInt("Your choice: ", choice)) continue;

        if (choice == 0) {
            break;
        }
        else if (choice == 1) {
            int id, priority;

            if (!readInt("Enter positive ID: ", id)) continue;

            if (id <= 0) {
                cout << "Error: ID must be positive.\n";
                continue;
            }

            if (idExists(active, completed, id)) {
                cout << "Error: this ID already exists.\n";
                continue;
            }

            cout << "Enter task name: ";
            string name;
            getline(cin, name);

            if (name.empty()) {
                cout << "Error: name cannot be empty.\n";
                continue;
            }

            if (!readInt("Enter priority (1-3): ", priority)) continue;

            if (priority < 1 || priority > 3) {
                cout << "Error: priority must be from 1 to 3.\n";
                continue;
            }

            active.push_back({id, name, priority});

            cout << "Task added.\n";
        }
        else if (choice == 2) {
            int id;

            if (!readInt("Enter ID: ", id)) continue;

            auto it = findTask(active, id);

            if (it != active.end()) {
                cout << "Active task: " << it->name
                     << ", priority " << it->priority << '\n';
            }
            else {
                auto doneIt = findTask(completed, id);

                if (doneIt != completed.end()) {
                    cout << "Completed task: " << doneIt->name
                         << ", priority " << doneIt->priority << '\n';
                }
                else {
                    cout << "Task not found.\n";
                }
            }
        }
        else if (choice == 3) {
            int id;

            if (!readInt("Enter active task ID to delete: ", id)) continue;

            auto it = findTask(active, id);

            if (it == active.end()) {
                cout << "Active task not found. Lists were not changed.\n";
                continue;
            }

            active.erase(it);

            cout << "Task deleted.\n";
        }
        else if (choice == 4) {
            int id, priority;

            if (!readInt("Enter active task ID: ", id)) continue;

            auto it = findTask(active, id);

            if (it == active.end()) {
                cout << "Active task not found. Lists were not changed.\n";
                continue;
            }

            if (!readInt("Enter new priority (1-3): ", priority)) continue;

            if (priority < 1 || priority > 3) {
                cout << "Error: priority must be from 1 to 3. Lists were not changed.\n";
                continue;
            }

            it->priority = priority;

            cout << "Priority changed.\n";
        }
        else if (choice == 5) {
            int id;

            if (!readInt("Enter task ID to complete: ", id)) continue;

            auto it = findTask(active, id);

            if (it == active.end()) {
                cout << "Active task not found. Lists were not changed.\n";
                continue;
            }

            
            completed.splice(completed.end(), active, it);

            cout << "Task moved to completed list.\n";
        }
        else if (choice == 6) {
            printTasks(active, "Active tasks");
            printTasks(completed, "Completed tasks");
        }
        else if (choice == 7) {
          
            active.sort([](const Task& a, const Task& b) {
                return a.priority < b.priority;
            });

            cout << "Active tasks sorted. Equal priorities keep their order.\n";
        }
        else {
            cout << "Invalid menu option.\n";
        }
    }

    cout << "Program finished.\n";

    return 0;
}

