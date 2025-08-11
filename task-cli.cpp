#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ctime>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <sys/stat.h>

using namespace std;

struct Task {
    int id;
    string description;
    string status; // todo, in-progress, done
    string createdAt;
    string updatedAt;
};

const string TASKS_FILE = "tasks.json";

// Utility: get current datetime in ISO format
string currentDateTime() {
    time_t now = time(nullptr);
    tm *ltm = localtime(&now);
    stringstream ss;
    ss << 1900 + ltm->tm_year << "-"
       << setw(2) << setfill('0') << 1 + ltm->tm_mon << "-"
       << setw(2) << setfill('0') << ltm->tm_mday << "T"
       << setw(2) << setfill('0') << ltm->tm_hour << ":"
       << setw(2) << setfill('0') << ltm->tm_min << ":"
       << setw(2) << setfill('0') << ltm->tm_sec;
    return ss.str();
}

// Check if file exists
bool fileExists(const string &filename) {
    struct stat buffer;
    return (stat(filename.c_str(), &buffer) == 0);
}

// Load tasks from JSON-like file (manual parsing for simplicity)
vector<Task> loadTasks() {
    vector<Task> tasks;
    if (!fileExists(TASKS_FILE)) return tasks;

    ifstream file(TASKS_FILE);
    string line, json;
    while (getline(file, line)) json += line;

    // Very simple parsing for fixed format JSON
    size_t pos = 0;
    while ((pos = json.find("{", pos)) != string::npos) {
        Task task;
        size_t idPos = json.find("\"id\":", pos);
        task.id = stoi(json.substr(idPos + 5));
        size_t descPos = json.find("\"description\":\"", pos);
        size_t descEnd = json.find("\"", descPos + 15);
        task.description = json.substr(descPos + 15, descEnd - (descPos + 15));
        size_t statusPos = json.find("\"status\":\"", pos);
        size_t statusEnd = json.find("\"", statusPos + 10);
        task.status = json.substr(statusPos + 10, statusEnd - (statusPos + 10));
        size_t cPos = json.find("\"createdAt\":\"", pos);
        size_t cEnd = json.find("\"", cPos + 13);
        task.createdAt = json.substr(cPos + 13, cEnd - (cPos + 13));
        size_t uPos = json.find("\"updatedAt\":\"", pos);
        size_t uEnd = json.find("\"", uPos + 13);
        task.updatedAt = json.substr(uPos + 13, uEnd - (uPos + 13));
        tasks.push_back(task);
        pos = uEnd;
    }
    return tasks;
}

// Save tasks to JSON file
void saveTasks(const vector<Task> &tasks) {
    ofstream file(TASKS_FILE);
    file << "[\n";
    for (size_t i = 0; i < tasks.size(); i++) {
        file << "  {\n";
        file << "    \"id\": " << tasks[i].id << ",\n";
        file << "    \"description\": \"" << tasks[i].description << "\",\n";
        file << "    \"status\": \"" << tasks[i].status << "\",\n";
        file << "    \"createdAt\": \"" << tasks[i].createdAt << "\",\n";
        file << "    \"updatedAt\": \"" << tasks[i].updatedAt << "\"\n";
        file << "  }" << (i + 1 < tasks.size() ? "," : "") << "\n";
    }
    file << "]\n";
}

// Get next ID
int getNextId(const vector<Task> &tasks) {
    int maxId = 0;
    for (const auto &t : tasks) maxId = max(maxId, t.id);
    return maxId + 1;
}

// Commands
void addTask(const string &desc) {
    auto tasks = loadTasks();
    Task task;
    task.id = getNextId(tasks);
    task.description = desc;
    task.status = "todo";
    task.createdAt = task.updatedAt = currentDateTime();
    tasks.push_back(task);
    saveTasks(tasks);
    cout << "Task added successfully (ID: " << task.id << ")\n";
}

void updateTask(int id, const string &newDesc) {
    auto tasks = loadTasks();
    bool found = false;
    for (auto &t : tasks) {
        if (t.id == id) {
            t.description = newDesc;
            t.updatedAt = currentDateTime();
            found = true;
            break;
        }
    }
    if (found) {
        saveTasks(tasks);
        cout << "Task updated successfully\n";
    } else {
        cout << "Task ID not found\n";
    }
}

void deleteTask(int id) {
    auto tasks = loadTasks();
    auto before = tasks.size();
    tasks.erase(remove_if(tasks.begin(), tasks.end(),
                          [id](const Task &t) { return t.id == id; }),
                tasks.end());
    if (tasks.size() != before) {
        saveTasks(tasks);
        cout << "Task deleted successfully\n";
    } else {
        cout << "Task ID not found\n";
    }
}

void markTask(int id, const string &status) {
    auto tasks = loadTasks();
    bool found = false;
    for (auto &t : tasks) {
        if (t.id == id) {
            t.status = status;
            t.updatedAt = currentDateTime();
            found = true;
            break;
        }
    }
    if (found) {
        saveTasks(tasks);
        cout << "Task marked as " << status << "\n";
    } else {
        cout << "Task ID not found\n";
    }
}

void listTasks(const string &filter = "") {
    auto tasks = loadTasks();
    for (const auto &t : tasks) {
        if (filter.empty() || t.status == filter) {
            cout << "[" << t.id << "] " << t.description
                 << " (" << t.status << ")\n";
        }
    }
}

// Main CLI
int main(int argc, char *argv[]) {
    if (argc < 2) {
        cout << "Usage: task-cli <command> [args]\n";
        return 0;
    }

    string command = argv[1];

    if (command == "add" && argc >= 3) {
        addTask(argv[2]);
    } else if (command == "update" && argc >= 4) {
        updateTask(stoi(argv[2]), argv[3]);
    } else if (command == "delete" && argc >= 3) {
        deleteTask(stoi(argv[2]));
    } else if (command == "mark-in-progress" && argc >= 3) {
        markTask(stoi(argv[2]), "in-progress");
    } else if (command == "mark-done" && argc >= 3) {
        markTask(stoi(argv[2]), "done");
    } else if (command == "list") {
        if (argc == 2) listTasks();
        else if (string(argv[2]) == "todo") listTasks("todo");
        else if (string(argv[2]) == "done") listTasks("done");
        else if (string(argv[2]) == "in-progress") listTasks("in-progress");
    } else {
        cout << "Invalid command or arguments\n";
    }

    return 0;
}
