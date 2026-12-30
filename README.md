# TaskManager CLI tool in C++
This is a simple terminal task manager that enables you to track your daily tasks.

## Requirements
|Library|Usage|
| -- | -- |
|**nlohmann/json** | Handles JSON file conversion to struct.|

### Usage

```bash

# Adding a new task
./main add "Buy groceries" #done
# Output: Task added successfully (ID: 1)

# Updating and deleting tasks
./main update 1 #done
./main delete 1 #done

# Marking a task as in progress or done
./main mark-in-progress 1 #done
./main mark-done 1 #done

# Listing all tasks
./main list #done

# Listing tasks by status
./main list done #done
./main list todo #done
./main list in-progress #done
```