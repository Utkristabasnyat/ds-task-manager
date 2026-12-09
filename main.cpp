
#include <iostream>
#include <string>
using namespace std;

struct Task {
    int id;
    string title;
    string category;
    int priority;
    bool completed;
};

int main() {
    Task firstTask;

    firstTask.id = 101;
    firstTask.title = "Finish Calculus homework";
    firstTask.category = "College";
    firstTask.priority = 3;
    firstTask.completed = false;

    cout << "Task ID: " << firstTask.id << endl;
    cout << "Title: " << firstTask.title << endl;
    cout << "Category: " << firstTask.category << endl;
    cout << "Priority: " << firstTask.priority << endl;
    cout << "Completed: "
         << (firstTask.completed ? "Yes" : "No") << endl;

    return 0;
}
