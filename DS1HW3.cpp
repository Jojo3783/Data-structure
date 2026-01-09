//DS1HW3_12_11327235喬立侖_11327240林佳融
#include <iostream>
#include <string>
#include <fstream>
#include <climits>
struct Node {
  int dx, dy;
  char type;
  Node* next;
  char prev_d;
  Node* parent;
  int step;
  Node(int x, int y, char t, char d, Node* p = nullptr,int s = 0) : dx(x), dy(y), type(t), next(nullptr), prev_d(d), parent(p),step(s) {}
};
class Stack {
 private:
  struct StackNode {
    Node* data;
    StackNode* next;
  };
  StackNode* top;

 public:
  Stack() : top(nullptr) {}

  bool IsEmpty() {
    return top == nullptr;
  }
  void Push(Node* node) {
    StackNode* new_node = new StackNode;
    new_node->data = node;
    new_node->next = top;
    top = new_node;
  }
  Node* Pop() {
    if (IsEmpty()) return nullptr;
    StackNode* temp = top;
    Node* data = top->data;
    top = top->next;
    delete temp;
    return data;
  }
  Node* getTop() {
    if (IsEmpty()) return nullptr;
    return top->data;
  }
  ~Stack() {
    while (!IsEmpty()) {
      Pop();
    }
  }
}; // end of Stack class
class Maze {
 private:
  char** maze_array; // raw_data      
  int width;              
  int length;             
  bool is_loaded;         
  std::string maze_content;
  void mark_path(char** arr) { // convert G to V back to G (task2)
   for(int i = 0; i < length; i++) {
      for(int j = 0; j < width; j++) {
        if(arr[i][j] == 'V' && maze_array[i][j] == 'G') {
          arr[i][j] = 'G';
        }
      }
   }
  } // end of mark_path
  void mark_path_R(Node* goal_node, char** arr) { // convert task 1 path to Road
    Node* current = goal_node;
    while (current != nullptr) {
      if (current->dx >= 0 && current->dy >= 0 && 
          current->dx < length && current->dy < width && 
          arr[current->dx][current->dy] != 'G') {
        arr[current->dx][current->dy] = 'R';
      }
      current = current->parent;
    }
  } // end of mark_path_R
  void CreateChildNodes(Node* current, Stack& stack, char prev_direction) {
    int x = current->dx;
    int y = current->dy;
    //It need to reverse the order of the child nodes, becasue the stack is LIFO
    if (prev_direction == 'R') { // if prevdirection is right, follow the order of U, L, D, R
      Node* node1 = new Node(x - 1, y, 'E', 'U');
      node1->parent = current;
      stack.Push(node1);

      Node* node2 = new Node(x, y - 1, 'E', 'L');
      node2->parent = current;
      stack.Push(node2);

      Node* node3 = new Node(x + 1, y, 'E', 'D');
      node3->parent = current;
      stack.Push(node3);

      Node* node4 = new Node(x, y + 1, 'E', 'R');
      node4->parent = current;
      stack.Push(node4);
    } else if (prev_direction == 'D') { // if prevdirection is down, follow the order of L, U, R, D
      Node* node1 = new Node(x - 1, y, 'E', 'U');
      node1->parent = current;
      stack.Push(node1);

      Node* node2 = new Node(x, y - 1, 'E', 'L');
      node2->parent = current;
      stack.Push(node2);

      Node* node3 = new Node(x, y + 1, 'E', 'R');
      node3->parent = current;
      stack.Push(node3);

      Node* node4 = new Node(x + 1, y, 'E', 'D');
      node4->parent = current;
      stack.Push(node4);
    } else if (prev_direction == 'L') { // if prevdirection is left, follow the order of D, L, U, R
      Node* node1 = new Node(x - 1, y, 'E', 'U');
      node1->parent = current;
      stack.Push(node1);

      Node* node2 = new Node(x + 1, y, 'E', 'D');
      node2->parent = current;
      stack.Push(node2);

      Node* node3 = new Node(x, y + 1, 'E', 'R');
      node3->parent = current;
      stack.Push(node3);

      Node* node4 = new Node(x, y - 1, 'E', 'L');
      node4->parent = current;
      stack.Push(node4);
      } else { // if prevdirection is up, follow the order of R, D, L, U
      Node* node1 = new Node(x, y - 1, 'E', 'L');
      node1->parent = current;
      stack.Push(node1);

      Node* node2 = new Node(x + 1, y, 'E', 'D');
      node2->parent = current;
      stack.Push(node2);

      Node* node3 = new Node(x, y + 1, 'E', 'R');
      node3->parent = current;
      stack.Push(node3);

      Node* node4 = new Node(x - 1, y, 'E', 'U');
      node4->parent = current;
      stack.Push(node4);
    }
  } // end of CreateChildNodes
  char** CopyMazeArray() {
    char** copy = new char*[length];
    for (int i = 0; i < length; ++i) {
      copy[i] = new char[width];
      for (int j = 0; j < width; ++j) {
        copy[i][j] = maze_array[i][j];
      }
    }
    return copy;
  } // end of CopyMazeArray
  void DeleteMazeArray(char** arr) {
    if (arr != nullptr) {
      for (int i = 0; i < length; ++i) {
        delete[] arr[i];
      }
      delete[] arr;
    }
  } // end of DeleteMazeArray
  void FindGoalCount(int num_goals) { // For task2
    char** arr = CopyMazeArray();
    Stack stack;
    Node* initial = new Node(0, 0, arr[0][0], 'R');
    stack.Push(initial);
    bool found = false;
    int count = 0;
    Node* goal_node = nullptr;

    while (!stack.IsEmpty()) {
      Node* current = stack.Pop();
      int x = current->dx;
      int y = current->dy;
      char prev_direction = current->prev_d;
      if (x < 0 || y < 0 || x >= length || y >= width) {
        continue;
      }
      if (arr[x][y] == 'O' || arr[x][y] == 'V') {
        continue;
      }
      if (arr[x][y] == 'G') {
        goal_node = current;
        found = true;
        count++;
        arr[x][y] = 'V';
        CreateChildNodes(current, stack, prev_direction);
        if(count == num_goals) {
          break;
        }
      }
      else {
        arr[x][y] = 'V';
        CreateChildNodes(current, stack, prev_direction);
      }
    }
    mark_path(arr);
    if (count == num_goals) {
      for (int i = 0; i < length; ++i) {
        for (int j = 0; j < width; ++j) {
          std::cout << arr[i][j];
        }
        std::cout << "\n";
      }
      std::cout << "\n";
      char **arr1 = CopyMazeArray();
      mark_path_R(goal_node, arr1);
      // 輸出標記後的狀態
      for (int i = 0; i < length; ++i) {
        for (int j = 0; j < width; ++j) {
          std::cout << arr1[i][j];
        }
        std::cout << "\n";

      }
      DeleteMazeArray(arr1);
      std::cout << "\n\n";
    } else if (count != num_goals){
      // 沒找到目標
      for (int i = 0; i < length; ++i) {
        for (int j = 0; j < width; ++j) {
          std::cout << arr[i][j];
        }
        std::cout << "\n";
      }
      std::cout << "\n\n";
    }
    // NodeList 的解構子會自動清理所有節點
    DeleteMazeArray(arr);

  } // end of FindGoalCount
  int FindGoal() { // For task3
    char** arr = CopyMazeArray();
    Stack stack;
    Node* initial = new Node(0, 0, arr[0][0], 'R');
    stack.Push(initial);
    int count = 0;

    while (!stack.IsEmpty()) {
      Node* current = stack.Pop();
      int x = current->dx;
      int y = current->dy;
      char prev_direction = current->prev_d;
      if (x < 0 || y < 0 || x >= length || y >= width) {
        continue;
      }
      if (arr[x][y] == 'O' || arr[x][y] == 'V') {
        continue;
      }
      if (arr[x][y] == 'G') {
        arr[x][y] = 'V';
        count++;
        CreateChildNodes(current, stack, prev_direction);
      }
      else {
        arr[x][y] = 'V';
        CreateChildNodes(current, stack, prev_direction);
      }
    }
    mark_path(arr);
    for (int i = 0; i < length; ++i) {
      for (int j = 0; j < width; ++j) {
        std::cout << arr[i][j];
      }
      std::cout << "\n";
    }
    std::cout << "\n";
    DeleteMazeArray(arr);
    return count;
  } // end of FindGoal
  void ProcessFindOneGoal() {
    char** arr = CopyMazeArray();
    Stack stack;

    Node* initial = new Node(0, 0, arr[0][0], 'R'); // create start node
    stack.Push(initial); // store start node
    bool found = false; // found G or not
    Node* goal_node = nullptr; // store G node

    while (!stack.IsEmpty()) {
      Node* current = stack.Pop();
      int x = current->dx;
      int y = current->dy;
      char prev_direction = current->prev_d;
      if (x < 0 || y < 0 || x >= length || y >= width) {
        continue;
      }
      if (arr[x][y] == 'O' || arr[x][y] == 'V') {
        continue;
      }
      if (arr[x][y] == 'G') { // find G
        goal_node = current; // store G node
        found = true; // found!!!
        CreateChildNodes(current, stack, prev_direction);
        break;
      }
      else {
          arr[x][y] = 'V';
          CreateChildNodes(current, stack, prev_direction);
      }
    }
    if (found && goal_node != nullptr) {
      for (int i = 0; i < length; ++i) {
        for (int j = 0; j < width; ++j) {
          std::cout << arr[i][j];
        }
        std::cout << "\n";
      }
      std::cout << "\n";
      char **arr1 = CopyMazeArray();
      mark_path_R(goal_node, arr1);
      // 輸出標記後的狀態
      for (int i = 0; i < length; ++i) {
        for (int j = 0; j < width; ++j) {
          std::cout << arr1[i][j];
        }
        std::cout << "\n";
      }
      std::cout << "\n\n";
    } else {
      // 沒找到目標
      for (int i = 0; i < length; ++i) {
        for (int j = 0; j < width; ++j) {
          std::cout << arr[i][j];
        }
        std::cout << "\n";
      }
      std::cout << "\n\n";
    }
    DeleteMazeArray(arr);
  } // end of ProcessFindOneGoal
  bool InRange(int x, int y, int H, int W) {
    return x >= 0 && x < H && y >= 0 && y < W;
  }
  int FindShortestPath() { // For task4
    bool** visited = new bool*[length];
    int** dist = new int*[length];
    for (int i = 0; i < length; i++) {
      dist[i] = new int[width];
      visited[i] = new bool[width];
      for (int j = 0; j < width; j++) {
        dist[i][j] = INT_MAX;
        visited[i][j] = false;
      }
    }

    Stack stack;
    Node* start = new Node(0, 0, maze_array[0][0], 'R', nullptr, 1);
    stack.Push(start);
    int best_length = INT_MAX;
    Node* shortest_goal_node = nullptr;

    // Four directions
    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, 1, -1};
    char dire[4] = {'U','D','R','L'};
    while (!stack.IsEmpty()) {
      Node* current = stack.Pop();
      int x = current->dx;
      int y = current->dy;
      char prev = current->prev_d;
  // 越界或障礙
      if (!InRange(x, y, length, width) || maze_array[x][y] == 'O') {
        continue;
      }
  // 剪枝：如果步數 >= 已知最好，跳過
      if (current->step >= best_length) continue;
  // 如果這條路到達 (x,y) 比之前差（或等），就跳過
      if (current->step >= dist[x][y]) continue;
      dist[x][y] = current->step;
  // 在此處才標記為已走過 （代表 pop 出來真正被探訪）
      visited[x][y] = true;
  // 到達目標
      if (maze_array[x][y] == 'G') {
        if (current->step < best_length) {
          best_length = current->step;
          shortest_goal_node = current;
        }
        continue;
      }
      int first = -1;
      if (prev == 'R') {
        first = 2;
      } else if(prev == 'D') {
        first = 1;
      } else if(prev == 'L') {
        first = 3;
      } else {
        first = 0;
      }
      for (int i = 0; i < 4; i++) { // 先走E，再走G
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (InRange(nx, ny, length, width)) {
          char cell = maze_array[nx][ny];
          if (cell == 'E' && first != i) {
            Node* next = new Node(nx, ny, cell, dire[i], current, current->step + 1);
            stack.Push(next);
          }
        }
      }
      for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (InRange(nx, ny, length, width)) {
          char cell = maze_array[nx][ny];
          // 只有下一格是可走的格子（E 或 G）才 push
          if (cell == 'G') {
            Node* next = new Node(nx, ny, cell, dire[i], current, current->step + 1);
            stack.Push(next);
          }
        }
      }
    if (first == 0) { // U
      int nx = x - 1;
      int ny = y;
        if (InRange(nx, ny, length, width)) {
          char cell = maze_array[nx][ny];
        // 只有下一格是可走的格子（E 或 G）才 push
          if (cell == 'E') {
            Node* next = new Node(nx, ny, cell, 'U', current, current->step + 1);
            stack.Push(next);
          }
        }
      } else if (first == 1) { // D
      int nx = x + 1;
      int ny = y;
        if (InRange(nx, ny, length, width)) {
          char cell = maze_array[nx][ny];
        // 只有下一格是可走的格子（E 或 G）才 push
          if (cell == 'E') {
            Node* next = new Node(nx, ny, cell, 'D', current, current->step + 1);
            stack.Push(next);
          }
        }
      } else if (first == 2) { // R
      int nx = x ;
      int ny = y + 1;
        if (InRange(nx, ny, length, width)) {
          char cell = maze_array[nx][ny];
        // 只有下一格是可走的格子（E 或 G）才 push
          if (cell == 'E') {
            Node* next = new Node(nx, ny, cell, 'R', current, current->step + 1);
            stack.Push(next);
          }
        }
      } else if (first == 3) { // L
      int nx = x;
      int ny = y - 1;
        if (InRange(nx, ny, length, width)) {
          char cell = maze_array[nx][ny];
        // 只有下一格是可走的格子（E 或 G）才 push
          if (cell == 'E') {
            Node* next = new Node(nx, ny, cell, 'L', current, current->step + 1);
            stack.Push(next);
          }
        }
      }
    } // end while
    
  // 輸出所有走過的點（V）— 注意先印 G，避免被 V 覆蓋
  for (int i = 0; i < length; ++i) {
    for (int j = 0; j < width; ++j) {
      if (maze_array[i][j] == 'O') {
        std::cout << 'O';
      } else if (maze_array[i][j] == 'G') {
        std::cout << 'G';                // 保持 G
      } else if (visited[i][j]) {
        std::cout << 'V';
      } else {
        std::cout << 'E';
      }
    }
    std::cout << "\n";
  }
  std::cout << "\n";

// 輸出最短路徑（R）
  if (best_length != INT_MAX) {
    char** arr1 = CopyMazeArray();
    mark_path_R(shortest_goal_node, arr1);
    for (int i = 0; i < length; ++i) {
      for (int j = 0; j < width; ++j)
        std::cout << arr1[i][j];
      std::cout << "\n";
    }
    std::cout << "\n";
    DeleteMazeArray(arr1);

    // 清理 dist/visited
    for (int i = 0; i < length; ++i) {
      delete[] dist[i];
      delete[] visited[i];
    }
    delete[] dist;
    delete[] visited;
    return best_length;
    } else {
    // 清理 dist/visited
    for (int i = 0; i < length; ++i) {
      delete[] dist[i];
      delete[] visited[i];
    }
    delete[] dist;
    delete[] visited;
    return -1;
    }
  } // end of FindShortestPath
  void Task1() {
    std::cout << "\nInput a file number: "; // 第一次印提示
    while (true) {
      std::string filename;
      std::getline(std::cin, filename);
      if (filename.empty()) { 
        continue;            // 等待下一次輸入
      }
      std::ifstream inputFile("input" + filename + ".txt");
      if (inputFile.is_open()) {
        DeleteMazeArray(maze_array);
        maze_content.clear();
        std::string line;
        inputFile >> width >> length;
        std::getline(inputFile, line);
        maze_array = new char*[length];
        for (int i = 0; i < length; ++i) {
          maze_array[i] = new char[width];
          std::getline(inputFile, line);
          maze_content += line + "\n";
          for (int j = 0; j < width; j++) {
            maze_array[i][j] = line[j];
          }
        }
        is_loaded = true;
        inputFile.close();
        ProcessFindOneGoal();
        break;  // 成功執行，結束 Task1
      } else {
        std::cout << "\ninput" << filename << ".txt does not exist!\n\n";
        break;  // 檔案不存在，直接結束 Task1
      }
    }
  } // end of Task1
  void Task2() {
    bool first = true;  // 用來第一次印提示
    while (true) {
        if (first) {
            std::cout << "\nNumber of G (goals): ";
            first = false;
        }

        std::string input;
        std::getline(std::cin, input);

        if (input.empty()) { 
            // 空輸入只換行
            continue;            // 繼續等待下一次輸入
        }

        bool valid_int = true;
        for (char c : input) {
            if (!isdigit(c)) {
                valid_int = false;
                break;
            }
        }

        int num_goals = 0;
        if (!valid_int) {
            std::cout << "\nNumber of G (goals): "; // 再印提示
            continue;
        }

        num_goals = std::stoi(input);
        if (num_goals < 1 || num_goals > 100) {
            std::cout << "\n### The number must be in [1,100] ###\n\n";
            std::cout << "Number of G (goals): "; // 再印提示
            continue;
        }

        FindGoalCount(num_goals);
        break; // 成功執行後離開 Task2
    }
} // end of Task2
  void Task3() {
    int goals = FindGoal();
    std::cout << "The maze has " << goals << " goal(s) in total.\n\n";
  } // end of Task3
  void Task4() {
    std::string filename;
    std::cout << "\nInput a file number: ";
    std::getline(std::cin, filename);
    std::ifstream inputFile("input" + filename + ".txt");
    if (inputFile.is_open()) {
      DeleteMazeArray(maze_array);
      maze_content.clear();
      std::string line;
      inputFile >> width >> length;
      std::getline(inputFile, line);
      maze_array = new char*[length];
      for (int i = 0; i < length; ++i) {
        maze_array[i] = new char[width];
        std::getline(inputFile, line);
        maze_content += line + "\n";
        for (int j = 0; j < width; j++) {
          maze_array[i][j] = line[j];
        }
      }
        inputFile.close();
        int shortestPath = FindShortestPath();
        if (shortestPath != -1) {
          std::cout << "Shortest path length = " << shortestPath << "\n\n";
        } else {
          std::cout << "\n### There is no path to find a goal! ### \n\n";
        }
      } else { // if file doesn't exist
       std::cout << "\ninput" << filename << ".txt does not exist!\n\n";
      }
  } // end of Task4

 public:
  Maze() : maze_array(nullptr), width(0), length(0), is_loaded(false) {}
  bool ExecuteTask(double task) {
    if (task == 0) {
      return false;
    } else if (task == 1) {
      Task1();
    } else if (task == 4) {
      Task4();
    } else if (task == 2 || task == 3) {
      if (!is_loaded) {
        std::cout << "\n### Execute command 1 to load a maze! ###\n\n";
      } else {
        if (task == 2) {
          Task2();
        } else if (task == 3) {
          Task3();
        }
      }
    }
    return true;
  } // end of ExecuteTask

  ~Maze() {
    DeleteMazeArray(maze_array);
  }
}; // end of Maze class
void Introduction() {
  std::cout <<
    "*** (^_^) Data Structure (^o^) ***\n"
    "*** Find the Goal(s) in a Maze ***\n"
    "* 0. Quit                        *\n"
    "* 1. Find one goal               *\n"
    "* 2. Find goal(s) as requested   *\n"
    "* 3. How many goals?             *\n"
    "* 4. Shortest path to one goal   *\n"
    "**********************************\n"
    "Input a command(0, 1, 2, 3, 4): ";
} // end of Introduction
double Get_Rational_task_number() {
  std::string task_s;
  double task;
  bool first = true;

  while (1) {
    if (first) {
      Introduction();
      first = false; // Only print once
    }

    try {
      std::getline(std::cin, task_s);
      if (task_s.empty()) {
        continue; // Skip empty input and waiting for an actual input
      }
      task = std::stod(task_s);
      if (task == 0 || task == 1 || task == 2 || task == 3 || task == 4) {
        return task;
      } else {
        std::cout << "\nCommand does not exist!\n\n";
        first = true;
      }
    } catch (const std::invalid_argument&) {
      std::cout << "\nCommand does not exist!\n\n";
      first = true;
    } catch (const std::out_of_range&) {
      std::cout << "\nCommand does not exist!\n\n";
      first = true;
    }
  }
} // end of Get_Rational_task_number
int main() {
  Maze maze;
  double task;
  do {
    task = Get_Rational_task_number();
  } while (maze.ExecuteTask(task));
  return 0;
} 