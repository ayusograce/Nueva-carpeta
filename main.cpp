// This program implements a simple To-Do list application in C++.
// It allows users to add, view, complete, delete tasks, and save/load them from a file.

#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

// Task class represents a single to-do item with a title and completion status.
class Task {
    public:
    string title;
    bool completed;
};

// Function declarations for the menu and task management operations.
void loadMenu();
void addTask (vector<Task>&);
void viewTasks (vector<Task>&);
void completeTask(vector<Task>&);
void deleteTask(vector<Task>&);
void saveTasks (vector<Task>&);
void loadTasks (vector<Task>&);

// Main function: Entry point of the program. Loads tasks from file, displays menu, and handles user choices in a loop.
int main() {
    vector<Task> task ={};
    loadTasks(task);
    cout << "\n\nWelcome to your To-Do list\n";
    
    int option;
    // Main menu loop: Continues until user chooses to exit (option 5).
    while (option != 5){
        loadMenu();
        cin >> option;

        // Switch statement to handle user's menu choice.
        switch (option)
        {
        case 1:
            addTask(task);
            break;
        
        case 2:
            viewTasks(task);
            break;

        case 3: 
            completeTask(task);
            break;

        case 4:
            deleteTask(task);
            break;

        case 5:
            cout << "\nCome back soon!\n";
            saveTasks(task);
            break;
        
        default:
            cout << "\nThat is not a valid option. Please choose something else.\n";
            break;
        }
    }
    return 0;
}

// loadMenu function: Displays the menu options to the user.
void loadMenu (){
    cout <<"\nPlease write the number of the option you would like to try:\n";
    cout << "1. Add new task\n";
    cout << "2. View existing tasks\n";
    cout << "3. Mark a task as completed\n";
    cout << "4. Delete task\n";
    cout << "5. Exit\n\n";
}

// addTask function: Prompts user for a new task title and adds it to the task list as incomplete.
void addTask (vector<Task>& task){
    cout << "\nPlease write the task you would like to add:\n";
    // Use cin.ignore() to clear the input buffer before using getline to read the task title, allowing for spaces in the title.
    cin.ignore();
    // Read the new task title from the user input.
    string newTitle;
    getline(cin, newTitle);
    // Create a new Task object with the provided title and set its completion status to false (incomplete), then add it to the task list.
    Task newTask;
    newTask.title = newTitle;
    newTask.completed = false;
    task.push_back(newTask);
    cout << "\n";
}

// viewTasks function: Displays all tasks with their completion status (unchecked or checked).
void viewTasks (vector<Task>& task){
    cout << "\nThese are your current tasks:\n";
    // Loop through the task list and display each task with its number and completion status (unchecked [ ] or checked [✔]).
    for (int i=0; i < task.size(); i++){
        if (task[i].completed == false){
            cout << i+1 <<". [ ] " << task[i].title << "\n";
        } else {
            cout << i+1 <<". [✔] " << task[i].title << "\n";
        }
    }
    cout << "\n";
}
// completeTask function: Allows user to mark a task as completed by entering its number.void completeTask (vector<Task>& task){
void completeTask (vector<Task>& task){  
    viewTasks(task);
    cout << "\nPlease write the number of the task you completed:\n";
    int taskComplete;
    cin >> taskComplete;
    // Check if the input number is valid (within the range of existing tasks) before marking it as completed.
    if (taskComplete <= task.size() && taskComplete > 0){
        task[taskComplete - 1]. completed = true;
    }
}

// deleteTask function: Removes a task from the list based on the user's input number.
void deleteTask(vector<Task>& task){
    cout << "\nPlease write the number of the task you want to delete:\n";
    int toDelete;
    cin >> toDelete;
    // Check if the input number is valid (within the range of existing tasks) before attempting to delete.
    if (toDelete <= task.size() && toDelete >0){
      task.erase(task.begin() + (toDelete - 1));  
    } else {
        cout << "That is not a valid task. Please try again.\n";
    }
}

// saveTasks function: Saves the current list of tasks to a file named "todo-list.txt" in a simple format (title|completed).
void saveTasks (vector<Task>& task) {
    ofstream MyFile("todo-list.txt");
    // Write each task to the file in the format: title|completed (where completed is 1 for true and 0 for false).
    for (int i=0; i < task.size(); i++){
        MyFile << task[i].title << "|" << task[i].completed << "\n";
    }
    
    MyFile.close();
}

// loadTasks function: Loads tasks from "todo-list.txt" file, parsing each line to create Task objects and adding them to the task list.
void loadTasks (vector<Task>& task){
    // Clear the current task list before loading from file to avoid duplicates.
    task.clear();
    string oneTask;
    ifstream MyReadFile("todo-list.txt");
    // Read each line from the file, split it into title and completion status, create a Task object, and add it to the task list.
    while (getline (MyReadFile, oneTask)){
        size_t position = oneTask.find("|");
        string newTitle = oneTask.substr(0, position);
        string status = oneTask.substr(position +1);
        bool newStatus =(status == "1");
        // Create a new Task object with the loaded title and completion status, and add it to the task list.
        Task newTask;
        newTask.title = newTitle;
        newTask.completed = newStatus;
        // Add the new Task to the task list.
        task.push_back(newTask);
    }
    MyReadFile.close();
}
