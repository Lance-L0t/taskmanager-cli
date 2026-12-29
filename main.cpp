
#include <ctime>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <sstream>
#include <string>
#include <vector>

using json = nlohmann::json;
using namespace std;

struct Task {
  int id;
  string title;
  string description;
  string progress;
  string createdAt;
  string updatedAt;
};

int getHighestValue(vector<Task> taskArr) {
  if (!taskArr.empty()) {
    cout << "Assigning Id.." << endl;
    int highId = taskArr[0].id;
    for (Task task : taskArr) {
      if (task.id >= highId) {
        highId = task.id + 1;
      }
    }
    return highId;
  }

  cout << "Array is empty" << endl;
  return 1;
}

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Task, id, title, description, progress,
                                   createdAt, updatedAt);

int main(int argN, char *args[]) {
  time_t timestamp;
  time(&timestamp);

  if (argN == 1) {
    cout << "No argument passed!" << endl;
    return 1;
  }

  ifstream infile("tasks.json");

  if (!infile.is_open()) {
    ofstream newfile("tasks.json");
    newfile.close();
    cout << "Creating new file....\n";
  };
  json jin;

  if (json::accept(infile)) {
    ifstream file("tasks.json");
    jin = json::parse(file);
    if (jin.is_discarded()) {
      cerr << "Invalid JSON found!";
      return 1;
    }
    file.close();
  }

  string option = args[1];
  if (option == "add" || option == "-a") {
    string description;
    cout << "Add a description: " << endl;
    getline(cin, description);

    string title = args[2];
    vector<Task> existingTasks;

    Task newTask;

    newTask.title = title;
    newTask.description = description;
    newTask.progress = "to-do";
    newTask.createdAt = ctime(&timestamp);
    newTask.updatedAt = ctime(&timestamp);

    int newId;
    if (jin.empty()) {
      cout << "No existing tasks...\n";
      newId = 0;
    } else {
      cout << "Adding Task...\n";
      existingTasks = jin.get<vector<Task>>();

      newId = getHighestValue(existingTasks);
    }
    newTask.id = newId;

    existingTasks.push_back(newTask);

    jin = existingTasks;
    ofstream json_file("tasks.json");
    json_file << jin.dump(4);
    json_file.close();

    cout << "Successfully added task" << endl;

  } else if (option == "time") {
    cout << ctime(&timestamp);
  } else if (option == "list" || option == "-l") {

    ifstream file("tasks.json");
    vector<Task> jsonData = jin.get<vector<Task>>();

    cout << "[id]-----[Task Title]-----[Progress]-----[Created At]" << endl;
    if (argN == 3) {
      string index = args[2];
      int newIndex = stoi(index);
      if (newIndex > argN || newIndex < 0) {
        cout << "Invalid id entered...\n";
        return 1;
      }
      istringstream parts(jsonData[newIndex].createdAt);
      string a, b, c, d;
      parts >> a >> b >> c >> d;
      cout << "[" << jsonData[newIndex].id << "]  |  ["
           << jsonData[newIndex].title << "]  |  ["
           << jsonData[newIndex].progress << "]  |  [" << a << "-" << b << "-"
           << c << "-" << d << "] " << endl;
      return 0;
    }

    int i = 0;
    for (Task task : jsonData) {
      i++;
      istringstream parts(task.createdAt);
      string a, b, c, d;
      parts >> a >> b >> c >> d;
      cout << endl;
      cout << "[" << task.id << "]  |  [" << task.title << "]  |  ["
           << task.progress << "]  |  [" << a << "-" << b << "-" << c << "-"
           << d << "] " << endl;
    }
  } else if (option == "update" || option == "-u") {
    // get task id
    string index = args[2];
    int newIndex = stoi(index);

    // get task array
    vector<Task> tasks = jin.get<vector<Task>>();

    Task updatedTask;

    for (Task task : tasks) {
      if (task.id == newIndex) {
        cout << "Task found" << endl;
        cout << "[" << task.id << "]  |  [" << task.title << "]  |  ["
             << task.progress << "]  |  [" << task.createdAt << "]" << endl;
        cout << "Enter new title(Leave blank to skip): " << endl;
        string title;
        getline(cin, title);
        cout << "Enter new description (Leave blank to skip): " << endl;
        string description;
        getline(cin, description);
        cout << "Enter progress: ([1]. to-do {Default}, [2]. done, "
                "[3].in-progress "
                "[SELECT DIGIT]): "
             << endl;
        string progress;
        getline(cin, progress);

        string time = ctime(&timestamp);

        updatedTask.title = (title.empty()) ? task.title : title;
        updatedTask.description =
            (description.empty()) ? task.description : description;

        if (progress.empty()) {
          cout << "Default option selected" << endl;
          progress = "1";
        };
        switch (stoi(progress)) {
        case 1:
          updatedTask.progress = "to-do";
          break;
        case 2:
          updatedTask.progress = "done";
          break;
        case 3:
          updatedTask.progress = "in-progress";
          break;
        default:
          updatedTask.progress = "to-do";
          cout << "Choice doesn't exist" << endl;
        }

        if (!title.empty() || !description.empty() || !progress.empty()) {

          cout << "Updating changes...";
          updatedTask.updatedAt = time;
          updatedTask.createdAt = task.createdAt;
          updatedTask.id = task.id;
          tasks.at(newIndex) = updatedTask;
        }
        break;
      } // end of main if

    } // end of for loop

    jin = tasks;
    ofstream json_file("tasks.json");
    if (json_file.is_open()) {
      json_file << jin.dump(4);
      cout << "Successfully updated task!" << endl;
      return 0;
    } else {
      cout << "Error occured with file" << endl;
      return 1;
    }

    json_file.close();
  } // End of options
  else if (option == "delete" || option == "-d") {
    string arg = args[2];
    int id = stoi(arg);

    vector<Task> newTasks;
    vector<Task> tasks = jin.get<vector<Task>>();
    for (Task task : tasks) {
      if (task.id != id) {
        newTasks.push_back(task);
      }
      cout << "[" << task.id << "]  |  [" << task.title << "]  |  ["
           << task.progress << "]" << endl;
    }
    cout << "Are you sure(Y/n)" << endl;
    char choice;
    cin >> choice;
    if (choice == 'y' || choice == 'Y') {
      jin = newTasks;
      ofstream json_file("tasks.json");
      json_file << jin.dump(4);
      cout << "Task deleted successfully!";
      json_file.close();
    } else {
      cout << "Aboritng.." << endl;
    }
  }

  infile.close();
  return 0;
}