#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

class Task {
    public:
    string title;
    bool completed;
};

void loadMenu();
void addTask (vector<Task>&);
void viewTasks (vector<Task>&);
void completeTask(vector<Task>&);
void deleteTask(vector<Task>&);
void saveTasks (vector<Task>&);
void loadTasks (vector<Task>&);


int main() {
    vector<Task> task ={};
    loadTasks(task);
    cout << "\n\nWelcome to your To-Do list\n";
    
    int option;
    while (option != 5){
        loadMenu();
        cin >> option;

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

void loadMenu (){
    cout <<"\nPlease write the number of the option you would like to try:\n";
    cout << "1. Add new task\n";
    cout << "2. View existing tasks\n";
    cout << "3. Mark a task as completed\n";
    cout << "4. Delete task\n";
    cout << "5. Exit\n\n";
}

void addTask (vector<Task>& task){
    cout << "\nPlease write the task you would like to add:\n";
    cin.ignore();
    
    string newTitle;
    getline(cin, newTitle);

    Task newTask;
    newTask.title = newTitle;
    newTask.completed = false;
    task.push_back(newTask);
    cout << "\n";
}

void viewTasks (vector<Task>& task){
    cout << "\nThese are your current tasks:\n";
    for (int i=0; i < task.size(); i++){
        if (task[i].completed == false){
            cout << i+1 <<". [ ] " << task[i].title << "\n";
        } else {
            cout << i+1 <<". [✔] " << task[i].title << "\n";
        }
    }
    cout << "\n";
}

void completeTask (vector<Task>& task){
    viewTasks(task);
    cout << "\nPlease write the number of the task you completed:\n";
    int taskComplete;
    cin >> taskComplete;
    if (taskComplete <= task.size() && taskComplete > 0){
        task[taskComplete - 1]. completed = true;
    }
}

void deleteTask(vector<Task>& task){
    cout << "\nPlease write the number of the task you want to delete:\n";
    int toDelete;
    cin >> toDelete;
    if (toDelete <= task.size() && toDelete >0){
      task.erase(task.begin() + (toDelete - 1));  
    } else {
        cout << "That is not a valid task. Please try again.\n";
    }
}

void saveTasks (vector<Task>& task) {
    ofstream MyFile("todo-list.txt");
    for (int i=0; i < task.size(); i++){
        MyFile << task[i].title << "|" << task[i].completed << "\n";
    }
    
    MyFile.close();
}

void loadTasks (vector<Task>& task){
    task.clear();
    string oneTask;
    ifstream MyReadFile("todo-list.txt");
    while (getline (MyReadFile, oneTask)){
        size_t position = oneTask.find("|");
        string newTitle = oneTask.substr(0, position);
        string status = oneTask.substr(position +1);
        bool newStatus =(status == "1");

        Task newTask;
        newTask.title = newTitle;
        newTask.completed = newStatus;

        task.push_back(newTask);
    }

    MyReadFile.close();
}
