
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>
#include <stack>
#include <sstream>
#include <limits>
using namespace std;

struct Task {
    int id;
    string title;
    string category;
    int priority;
    bool completed;
};

struct PriorityEntry {
    int priority;
    int id;
};

struct ComparePriority {
    bool operator()(const PriorityEntry& a,
                    const PriorityEntry& b) const {
        if (a.priority != b.priority) {
            return a.priority < b.priority;
        }
        return a.id > b.id;
    }
};

void displayTasks(const vector<Task>& tasks) {
    cout << "\n===== Task Management System =====" << endl;
    cout << "Total tasks: " << tasks.size() << endl;

    for (const Task& task : tasks) {
        cout << "\nTask ID: " << task.id << endl;
        cout << "Title: " << task.title << endl;
        cout << "Category: " << task.category << endl;
        cout << "Priority: " << task.priority << endl;
        cout << "Completed: "
             << (task.completed ? "Yes" : "No") << endl;
    }
}

void searchTask(const vector<Task>& tasks,
                const unordered_map<int, size_t>& taskIndex) {
    int id;
    string input;
    string extra;

    cout << "\nEnter task ID to search: ";
    if (!getline(cin, input)) {
        return;
    }

    stringstream ss(input);

    if (!(ss >> id) || (ss >> extra)) {
        cout << "Invalid task ID. Please enter a number." << endl;
        return;
    }

    auto result = taskIndex.find(id);

    if (result == taskIndex.end()) {
        cout << "\nNo task found with ID " << id << "." << endl;
        return;
    }

    const Task& task = tasks[result->second];

    cout << "\n===== TASK FOUND =====" << endl;
    cout << "Task ID: " << task.id << endl;
    cout << "Title: " << task.title << endl;
    cout << "Category: " << task.category << endl;
    cout << "Priority: " << task.priority << endl;
    cout << "Completed: "
         << (task.completed ? "Yes" : "No") << endl;
}

void viewHighestPriority(
    const vector<Task>& tasks,
    const unordered_map<int, size_t>& taskIndex,
    const priority_queue<PriorityEntry,
                         vector<PriorityEntry>,
                         ComparePriority>& priorityTasks) {

    if (priorityTasks.empty()) {
        cout << "\nNo unfinished tasks available." << endl;
        return;
    }

    int highestId = priorityTasks.top().id;
    auto result = taskIndex.find(highestId);

    if (result == taskIndex.end()) {
        cout << "\nTask could not be found." << endl;
        return;
    }

    const Task& task = tasks[result->second];

    cout << "\n===== HIGHEST-PRIORITY UNFINISHED TASK =====" << endl;
    cout << "Task ID: " << task.id << endl;
    cout << "Title: " << task.title << endl;
    cout << "Category: " << task.category << endl;
    cout << "Priority: " << task.priority << endl;
    cout << "Completed: "
         << (task.completed ? "Yes" : "No") << endl;
}

bool completeTask(vector<Task>& tasks,
                  const unordered_map<int, size_t>& taskIndex,
                  stack<int>& completionHistory) {
    int id;
    string input;
    string extra;

    cout << "\nEnter task ID to complete: ";
    if (!getline(cin, input)) {
        return false;
    }

    stringstream ss(input);

    if (!(ss >> id) || (ss >> extra)) {
        cout << "Invalid task ID." << endl;
        return false;
    }

    auto result = taskIndex.find(id);

    if (result == taskIndex.end()) {
        cout << "Task not found." << endl;
        return false;
    }

    Task& task = tasks[result->second];

    if (task.completed) {
        cout << "Task is already completed." << endl;
        return false;
    }

    task.completed = true;
    completionHistory.push(id);
    cout << "Task " << id << " marked as completed." << endl;
    return true;
}

bool undoLastCompletion(vector<Task>& tasks,
                        const unordered_map<int, size_t>& taskIndex,
                        stack<int>& completionHistory) {
    if (completionHistory.empty()) {
        cout << "\nNo completion to undo." << endl;
        return false;
    }

    int id = completionHistory.top();
    completionHistory.pop();

    auto result = taskIndex.find(id);

    if (result != taskIndex.end()) {
        tasks[result->second].completed = false;
        cout << "\nTask " << id << " completion undone." << endl;
        return true;
    }

    return false;
}

void addTask(vector<Task>& tasks,
             unordered_map<int, size_t>& taskIndex,
             priority_queue<PriorityEntry,
                            vector<PriorityEntry>,
                            ComparePriority>& priorityTasks) {
    string title;
    string category;
    int priority;

    cout << "\nEnter task title: ";
    getline(cin, title);

    if (title.find_first_not_of(" \t\r\n") == string::npos) {
        cout << "Task title cannot be empty." << endl;
        return;
    }

    cout << "Enter task category: ";
    getline(cin, category);

    if (category.find_first_not_of(" \t\r\n") == string::npos) {
        cout << "Task category cannot be empty." << endl;
        return;
    }

    // Read the whole priority input to reject extra characters.
    string input;
    string extra;

    cout << "Enter priority (1=Low, 2=Medium, 3=High): ";
    if (!getline(cin, input)) {
        return;
    }

    stringstream ss(input);

    if (!(ss >> priority) || (ss >> extra)) {
        cout << "Invalid priority." << endl;
        return;
    }

    if (priority < 1 || priority > 3) {
        cout << "Priority must be between 1 and 3." << endl;
        return;
    }

    int newId = tasks.back().id + 1;

    tasks.push_back({newId, title, category, priority, false});
    taskIndex[newId] = tasks.size() - 1;
    priorityTasks.push({priority, newId});

    cout << "\nTask " << newId << " added successfully." << endl;
}

// Rebuild the queue with unfinished tasks only.
void updatePriorityQueue(
    const vector<Task>& tasks,
    priority_queue<PriorityEntry,
                   vector<PriorityEntry>,
                   ComparePriority>& priorityTasks) {

    while (!priorityTasks.empty()) {
        priorityTasks.pop();
    }

    for (const Task& task : tasks) {
        if (!task.completed) {
            priorityTasks.push({task.priority, task.id});
        }
    }
}

void displayMenu() {
    cout << "\n========== TASK MANAGEMENT SYSTEM ==========" << endl;
    cout << "1. Display all tasks" << endl;
    cout << "2. Search task by ID" << endl;
    cout << "3. View highest-priority task" << endl;
    cout << "4. Mark a task as completed" << endl;
    cout << "5. Undo last completion" << endl;
    cout << "6. Add a new task" << endl;
    cout << "7. Exit" << endl;
    cout << "============================================" << endl;
}

int main() {
    vector<Task> tasks = {
        {101, "Complete Calculus II Assignment Before Deadline", "Academic", 3, false},
        {102, "Practice C++ Functions and Object-Oriented Programming", "Academic", 3, false},
        {103, "Prepare Psychology Final Examination Study Notes", "Academic", 3, false},
        {104, "Review Historical Documents for Course Assessment", "Academic", 2, false},
        {105, "Test and Debug Data Structures Programming Project", "Academic", 3, false},
        {106, "Review University Transfer Requirements and Deadlines", "Academic", 3, false},
        {107, "Organize Course Materials and Assignment Submissions", "Academic", 2, false},
        {108, "Complete Weekly Programming Practice Exercises", "Academic", 2, false},
        {109, "Review College Emails for Academic Announcements", "Academic", 2, false},
        {110, "Prepare Study Schedule for Upcoming Examinations", "Academic", 2, false},

        {111, "Review Assigned Work Shifts and Duty Schedule", "Professional", 2, false},
        {112, "Complete and Review Workplace Incident Reports", "Professional", 3, false},
        {113, "Update Resume With Technical Skills and Projects", "Professional", 2, false},
        {114, "Research Software Engineering Internship Requirements", "Professional", 2, false},

        {115, "Check Sister's Prescribed Medication Schedule", "Family", 3, false},
        {116, "Arrange Transportation for Family Medical Appointments", "Family", 3, false},

        {117, "Review Monthly Bills and Upcoming Payment Deadlines", "Personal", 3, false},
        {118, "Complete Scheduled Exercise and Fitness Activities", "Personal", 2, false},
        {119, "Purchase Groceries and Essential Household Supplies", "Household", 2, false},
        {120, "Plan Weekly Responsibilities and Personal Appointments", "Personal", 2, false}
    };

    // Map each task ID to its position in the vector.
    unordered_map<int, size_t> taskIndex;

    for (size_t i = 0; i < tasks.size(); i++) {
        taskIndex[tasks[i].id] = i;
    }

    cout << "Hash table initialized with "
         << taskIndex.size() << " task IDs." << endl;

    // Store unfinished tasks by priority.
    priority_queue<PriorityEntry,
                   vector<PriorityEntry>,
                   ComparePriority> priorityTasks;

    for (const Task& task : tasks) {
        if (!task.completed) {
            priorityTasks.push({task.priority, task.id});
        }
    }

    cout << "Priority queue initialized with "
         << priorityTasks.size() << " unfinished tasks." << endl;

    // Store task IDs in order of completion.
    stack<int> completionHistory;

    int choice;

    while (true) {
        displayMenu();

        // Read the entire menu input to reject values like 3abc.
        string input;
        string extra;

        cout << "Enter your choice: ";
        if (!getline(cin, input)) {
            cout << "\nInput ended. Exiting program." << endl;
            break;
        }

        stringstream ss(input);

        if (!(ss >> choice) || (ss >> extra)) {
            cout << "\nInvalid input. Please enter a number from 1 to 7." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                displayTasks(tasks);
                break;

            case 2:
                searchTask(tasks, taskIndex);
                break;

            case 3:
                viewHighestPriority(tasks, taskIndex, priorityTasks);
                break;

            case 4:
                 if (completeTask(tasks, taskIndex, completionHistory)) {
                 updatePriorityQueue(tasks, priorityTasks);
                }
                break;

            case 5:
                if (undoLastCompletion(tasks, taskIndex, completionHistory)) {
                updatePriorityQueue(tasks, priorityTasks);
                }
                break;

            case 6:
                addTask(tasks, taskIndex, priorityTasks);
                break;

            case 7:
                cout << "\nThank you for using Task Management System!" << endl;
                return 0;

            default:
                cout << "\nInvalid choice. Please select 1 to 7." << endl;
        }
    }

    return 0;
}
