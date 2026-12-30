
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using json = nlohmann::json;
namespace fs = std::filesystem;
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

void updateJSON(json file, fs::path jfile) {
  ofstream json_file(jfile);
  json_file << file.dump(4);
  json_file.close();
}

void printTask(Task task) {
  istringstream parts(task.createdAt);
  string a, b, c, d;
  parts >> a >> b >> c >> d;
  cout << endl;
  cout << "[" << task.id << "]  |  [" << task.title << "]  |  ["
       << task.progress << "]  |  [" << a << "-" << b << "-" << c << "-" << d
       << "] " << endl;
}

bool listMode(string type, vector<Task> jsonData) {

  try {
    int isNumber = stoi(type);
  } catch (const std::invalid_argument err) {
    for (Task task : jsonData) {
      if (task.progress == type) {
        printTask(task);
      }
    }
    return true;
  }
  return false;
}

fs::path getHomeDir() {
#ifdef _WIN32
  const char *home = std::getenv("USERPROFILE");
#else
  const char *home = std::getenv("HOME");
#endif

  if (home != nullptr) {
    return fs::path(home);
  }
  return fs::path(); // Returns an empty path if not found
}

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Task, id, title, description, progress,
                                   createdAt, updatedAt);

int main(int argN, char *args[]) {
  time_t timestamp;
  time(&timestamp);

  fs::path dir = getHomeDir();
  fs::path fileDir = dir / ".local" / "share" / "taskcli";
  fs::path filePath = dir / ".local" / "share" / "taskcli" / "tasks.json";

  if (!fs::exists(filePath)) {
    cout << "File doesnt exist, creating..." << endl;
    fs::create_directories(fileDir);
  }
  cout << "Target path: " << filePath << endl;
  if (argN == 1) {
    cout << "No argument passed!" << endl;
    return 1;
  }

  ifstream infile(filePath);

  if (!infile.is_open()) {
    ofstream newfile(filePath);
    newfile.close();
    cout << "Creating new file....\n";
  };
  json jin;

  bool isvalid = json::accept(infile);

  if (isvalid) {

    ifstream file(filePath);
    try {
      jin = json::parse(file);
    } catch (const json::parse_error &e) {
      std::cerr << "JSON Parse Error: " << e.what() << '\n'
                << "Byte position: " << e.byte << '\n';
      // Fallback: initialize as an empty array or object so the app doesn't
      // crash
      jin = json::array();
    }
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
    updateJSON(jin, filePath);

    cout << "Successfully added task" << endl;

  } else if (option == "time") {
    cout << ctime(&timestamp);
  } else if (option == "list" || option == "-l") {

    vector<Task> jsonData = jin.get<vector<Task>>();

    cout << "[id]-----[Task Title]-----[Progress]-----[Created At]" << endl;

    if (argN == 3) {
      string index = args[2];

      bool myfunc = listMode(index, jsonData);
      // function
      if (myfunc) {
        return 0;
      } else if (myfunc == false) {
        int newIndex;
        newIndex = stoi(index);

        if (newIndex < 0) {
          cout << "Invalid id entered...\n";
          return 1;
        } else if (newIndex >= 0) {
          for (Task task : jsonData) {
            if (task.id == newIndex) {
              printTask(task);
              return 0;
            }
          }
        }
      }
    } else {
      for (Task task : jsonData) {
        printTask(task);
      }

      return 0;
    }

  } else if (option == "update" || option == "-u") {
    // get task id
    string index = args[2];
    int newIndex = stoi(index);

    // get task array
    vector<Task> tasks = jin.get<vector<Task>>();

    Task updatedTask;
    vector<Task> newTasks;

    for (Task task : tasks) {
      if (task.id == newIndex) {
        cout << "Task found" << endl;
        printTask(task);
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

        updatedTask.title = title.empty() ? task.title : title;
        updatedTask.description =
            (description.empty()) ? task.description : description;
        

        int prog = 0;
        try {
          prog = stoi(progress);
        } catch (const std::invalid_argument &e) {
          cout<<"Adding progress...";
        }

        switch (prog) {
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
          updatedTask.progress = task.progress;
          cout << "Existing choice is selected.." << endl;
        }

        if (!title.empty() || !description.empty() || !progress.empty()) {

          cout << "Updating changes..." << endl;
          updatedTask.updatedAt = time;
          updatedTask.createdAt = task.createdAt;
          updatedTask.id = task.id;
          cout << "Done!" << endl;
          newTasks.push_back(updatedTask);
          continue;
        }
      } // end of main if
      newTasks.push_back(task);

    } // end of for loop

    jin = newTasks;
    updateJSON(jin, filePath);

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
      printTask(task);
    }
    cout << "Are you sure(Y/n)" << endl;
    char choice;
    cin >> choice;
    if (choice == 'y' || choice == 'Y') {
      jin = newTasks;
      updateJSON(jin, filePath);
      cout << "Task deleted successfully!";
    } else {
      cout << "Aboritng.." << endl;
    }
  } else if (option == "mark-done" || option == "-md") {
    if (argN < 3) {
      cout << "No ID was entered!" << endl;
      return 1;
    }
    string arg = args[2];

    int id = stoi(arg);

    vector<Task> newTasks;
    vector<Task> tasks = jin.get<vector<Task>>();

    for (Task task : tasks) {
      if (task.id == id) {
        task.progress = "done";
        printTask(task);
      }
      newTasks.push_back(task);
    }
    jin = newTasks;
    updateJSON(jin, filePath);
    cout << "Done!" << endl;

  } else if (option == "mark-in-progress" || option == "-mip") {
    if (argN < 3) {
      cout << "No ID was entered!" << endl;
      return 1;
    }
    string arg = args[2];
    int id = stoi(arg);

    vector<Task> newTasks;
    vector<Task> tasks = jin.get<vector<Task>>();

    for (Task task : tasks) {
      if (task.id == id) {
        task.progress = "in-progress";
        printTask(task);
      }
      newTasks.push_back(task);
    }
    jin = newTasks;
    updateJSON(jin, filePath);
    cout << "Done!" << endl;
  } else {
    cout << "No Option exists!" << endl;
  }

  infile.close();
  return 0;
}