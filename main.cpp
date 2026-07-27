#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

struct Task
{
    string title;
    bool completed;
};

void displayMenu()
{
    cout << "\n===== TO-DO LIST =====" << endl;
    cout << "1. Add Task" << endl;
    cout << "2. View Tasks" << endl;
    cout << "3. Mark Task as Completed" << endl;
    cout << "4. Remove Task" << endl;
    cout << "5. Exit" << endl;
    cout << "Choose an option: ";
}

void addTask(vector<Task> &tasks)
{
    cout << "Enter task: ";
    string title;
    getline(cin, title);

    if (title.empty())
    {
        cout << "Task cannot be empty." << endl;
        return;
    }

    Task newTask{title, false};
    tasks.push_back(newTask);
    cout << "Task added successfully!" << endl;
}

void viewTasks(const vector<Task> &tasks)
{
    if (tasks.empty())
    {
        cout << "No tasks available." << endl;
        return;
    }

    cout << "\nYour Tasks:" << endl;
    for (size_t i = 0; i < tasks.size(); ++i)
    {
        cout << i + 1 << ". " << tasks[i].title
             << " [" << (tasks[i].completed ? "Completed" : "Pending") << "]" << endl;
    }
}

void markTaskCompleted(vector<Task> &tasks)
{
    if (tasks.empty())
    {
        cout << "No tasks to mark." << endl;
        return;
    }

    viewTasks(tasks);
    cout << "Enter task number to mark as completed: ";

    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (choice < 1 || choice > static_cast<int>(tasks.size()))
    {
        cout << "Invalid task number." << endl;
        return;
    }

    tasks[choice - 1].completed = true;
    cout << "Task marked as completed." << endl;
}

void removeTask(vector<Task> &tasks)
{
    if (tasks.empty())
    {
        cout << "No tasks to remove." << endl;
        return;
    }

    viewTasks(tasks);
    cout << "Enter task number to remove: ";

    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (choice < 1 || choice > static_cast<int>(tasks.size()))
    {
        cout << "Invalid task number." << endl;
        return;
    }

    tasks.erase(tasks.begin() + (choice - 1));
    cout << "Task removed successfully." << endl;
}

int main()
{
    vector<Task> tasks;
    int choice;

    while (true)
    {
        displayMenu();
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
        case 1:
            addTask(tasks);
            break;
        case 2:
            viewTasks(tasks);
            break;
        case 3:
            markTaskCompleted(tasks);
            break;
        case 4:
            removeTask(tasks);
            break;
        case 5:
            cout << "Goodbye!" << endl;
            return 0;
        default:
            cout << "Invalid option. Please try again." << endl;
        }
    }

    return 0;
}
