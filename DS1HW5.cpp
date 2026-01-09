// DS1HW5_12_11327235喬立侖_11327240林佳融
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <iomanip>
#include <queue>
#include <limits>
struct Pokemon {
  int id; 
  std::string name;
  std::string type1;
  std::string type2; // may be empty("\t")
  int total;
  int hp;
  int attack;
  int defense;
  int special_attack;
  int special_defense;
  int speed;
  int generation;
  std::string legendary; // "TRUE" || "FALSE"
};

struct TreeNode {
  int id; 
  int hp;
  TreeNode* left;
  TreeNode* right;
  TreeNode* next; // same hp condition

  TreeNode(int newId = 0, int newHp = 0) 
      : id(newId), hp(newHp), left(nullptr), right(nullptr), next(nullptr) {}
};
class binarySearchTree {
 private:
  int deletemaxormin; // task3 
  bool task1; // is task1 done or tree is empty
  TreeNode* root;
  std::vector <Pokemon> pokemonVector;
  bool isempty() {
    return root == nullptr;
  }
  void insert(TreeNode *insert_node) { // insert a node in tree(task1)
    if (root == nullptr) { // root is nullptr so insert_node is root
      root = insert_node;
      return;
    }
    TreeNode* current = root;
    while (true) {
      if (insert_node -> hp < current -> hp) { // insert_node < current so go left
        if (current -> left == nullptr) { // if current->left is nullptr then it's insert_node's position
          current->left = insert_node;
          return;
        }
          current = current->left; // if current->left isn't a nullptr, go left
      }
      else if (insert_node->hp > current->hp) { // insert_node > current so go right
        if (current->right == nullptr) { // if current->right is nullptr then it's insert_node's position
          current->right = insert_node;
          return;
        }
        current = current->right; // if current->left isn't a nullptr, go right
      }
      else { // insert_node == current so use next to store same HP node
        TreeNode *tmp = current;
        while(tmp -> next != nullptr) {
          tmp = tmp -> next;
        }
          tmp -> next = insert_node;
          return;
      }
    }
  }
  void vectorSort(std::vector<TreeNode*>& Vector) {
    int n = Vector.size();
    if (n <= 1) return;

    for (int i = 1; i < n; i++) {
        TreeNode* key = Vector[i];
        int j = i - 1;

        /* 向下移動大於 key 的元素。
           條件：
           1. Vector[j]->hp < key->hp (HP 大的在前)
           2. 或者 HP 相等，但 Vector[j]->id > key->id (ID 小的在前)
        */
        while (j >= 0 && (Vector[j]->hp < key->hp || 
              (Vector[j]->hp == key->hp && Vector[j]->id > key->id))) {
            Vector[j + 1] = Vector[j];
            j = j - 1;
        }
        Vector[j + 1] = key;
    }
  }
  void rangeSearch(TreeNode *current, std::vector<TreeNode*>& search, int min, int max, int& count) {
    if (current == nullptr) {
        return;
    }
    count++;
    if (current->hp >= min && current->hp <= max) {
        // 加入主節點
        search.push_back(current);

        // 處理 next 串列 (相同 HP 的寶可夢)
        TreeNode* temp = current->next;
        while (temp != nullptr) {
            search.push_back(temp);
            temp = temp->next;
        }
    }

    // 2. Pruning - 往左走
    // 只有當前 HP > min時，左邊才可能有答案
    if (current->hp > min) {
        rangeSearch(current->left, search, min, max, count);
    }

    // 3. Pruning - 往右走
    // 只有當前 HP < max時，右邊才可能有答案
    if (current->hp < max) {
        rangeSearch(current->right, search, min, max, count);
    }
  }
  TreeNode* getSuccessor(TreeNode* curr) {
    curr = curr->right;
    while (curr != nullptr && curr->left != nullptr) {
      curr = curr->left;
    }
    return curr;
  }
  TreeNode* findNode(TreeNode* root, int hp) {
    while (root != nullptr) {
        if (root->hp == hp) return root;
        if (hp < root->hp) root = root->left;
        else root = root->right;
    }
    return nullptr;
  }
  // 修正後的 delNode
TreeNode* delNode(TreeNode* root, int hp) {
    if (root == nullptr) return root;

    // 這裡建議直接用 root->hp，因為傳進來的 hp 參數是用來導航的
    if (hp < root->hp) {
        root->left = delNode(root->left, hp);
    } 
    else if (hp > root->hp) {
        root->right = delNode(root->right, hp);
    } 
    else {
        // 1. 命中目標，先刪除這個節點掛著的 linked list (除了自己以外的 duplicates)
        // 規格說 "刪除整個節點"，意指該 HP 的所有資料都要消失
        TreeNode* currentNext = root->next;
        while (currentNext != nullptr) {
            TreeNode* temp = currentNext;
            currentNext = currentNext->next;
            delete temp;
        }
        root->next = nullptr;

        // 2. 處理 BST 結構刪除
        if (root->left == nullptr) {
            TreeNode* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            TreeNode* temp = root->left;
            delete root;
            return temp;
        }

        // 3. 兩個子節點的情況
        TreeNode* succ = getSuccessor(root);
        
        // 複製 ID 與 HP
        root->id = succ->id;
        root->hp = succ->hp;

        // 【修正】接管 Successor 的 next 串列，避免它在遞迴中被刪除
        root->next = succ->next;
        succ->next = nullptr; // 重要：斷開原本的連結

        // 刪除後繼者節點
        root->right = delNode(root->right, succ->hp);
    }
    return root;
  }
  void destroyTree(TreeNode* node) {
    if (node != nullptr) {
      destroyTree(node->left);
      destroyTree(node->right);
      TreeNode* current = node->next;
      while (current != nullptr) {
        TreeNode* temp = current;
        current = current->next;
        delete temp;
      }
      delete node;
  }
  }
  int getmaxhp() {
    TreeNode* current = root;
    while(current -> right != nullptr) {
      current = current -> right;
    }
    return current -> hp;
  }
  int getminhp() {
    TreeNode* current = root;
    while(current -> left != nullptr) {
      current = current -> left;
    }
    return current -> hp;
  }
  bool isNumber(std::string& s) { // is this string a number
    try {
      std::size_t pos;
      std::stod(s, &pos);
      return pos == s.length(); 
      } catch (const std::exception& e) {
          return false;
      }
  }
  void openfileandstoredata() { 
    std::string filename;
    bool open = 0;
    while(!open) { // exit means file is open
      std::cout << "Input a file number [0: quit]: ";
      std::cin >> filename;
      if (filename == "0") {
        return;
      }
      if(filename.empty()) {
        continue;
      }
      std::string fullpath = "input" + filename + ".txt";
      std::ifstream inputfile(fullpath);
      if (!inputfile.is_open()) {
        std::cout << "\n### " + fullpath + " does not exist! ###\n\n";
        continue;
      }
      open = true;
      std::string header;
      std::getline(inputfile, header);
      Pokemon tmp;
      int index = 1;
      bool first = true;
      while (inputfile >> tmp.id) {
        if (first) {
          std::cout << "\t#\tName               \tType 1    \tHP\n";
          first = false;
        }
        inputfile.ignore(); // ignore \t
        std::getline(inputfile, tmp.name, '\t');
        std::getline(inputfile, tmp.type1, '\t');
        std::getline(inputfile, tmp.type2, '\t');
        int total_need_read = 1; 
        if(isNumber(tmp.type2)) {
          tmp.total = stoi(tmp.type2);
          tmp.type2 = "";
          total_need_read = 0;
        }
        if(total_need_read) {
          inputfile >> tmp.total;
        }
        inputfile >> tmp.hp >> tmp.attack >> tmp.defense >> tmp.special_attack >> tmp.special_defense >> tmp.speed >> tmp.generation >> tmp.legendary;

        pokemonVector.push_back(tmp);
        std::cout << "[" << std::right << std::setw(3)  << index << "]\t" << tmp.id << "\t" << std::left << std::setw(20) << tmp.name << "\t" << std::setw(10) << tmp.type1 << "\t" << std::setw(6) << tmp.hp << "\n";
        index++;
      }

      if(index == 1) {
        std::cout << "\n### Get nothing from the file " << fullpath << " ! ###\n";
      }
      inputfile.close();
      break;
    }
  }
  int treeHeight(TreeNode* root) {
    if (root == nullptr) { // if tree is empty then height is 0
      return 0;
    }
    int leftHeight = treeHeight(root->left);
    int rightHeight = treeHeight(root->right);
    return 1 + std::max(leftHeight, rightHeight);
  }
  std::pair<int, int> getminandmax() {
    int max = getmaxhp();
    int num1 = -1;
    int num2 = -1;
      // Read the first number
      while(num1 < 0 || num1 > 2*max) {
        std::cout << "Input a non-negative integer: ";
        std::cin >> num1;
         // 檢查輸入失敗
        if(std::cin.fail()) {
          std::cin.clear();
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
          num1 = -1;
          std::cout << "\n";
          std::cout << "### It is NOT a non-negative integer. ###\n";
          std::cout << "Try again: \n";
          continue;
        }
        if(num1 < 0) {
          std::cout << "\n";
          std::cout << "### It is NOT a non-negative integer. ###\n";
          std::cout << "Try again: \n";
        } else if(num1 > 2*max) {
          std::cout << "\n";
          std::cout << "### It is NOT in [0," << 2*max << "]. ###\n";
          std::cout << "Try again: \n";
        }
      }

      std::cout << "\n";

      // Read the second number
      while(num2 < 0 || num2 > 2*max) {
        std::cout << "Input a non-negative integer: ";
        std::cin >> num2;
        // 檢查輸入失敗
        if(std::cin.fail()) {
          std::cin.clear();
          std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
          num2 = -1;
          std::cout << "\n";
          std::cout << "### It is NOT a non-negative integer. ###\n";
          std::cout << "Try again: \n";
          continue;
        }

        if(num2 < 0) {
          std::cout << "\n";
          std::cout << "### It is NOT a non-negative integer. ###\n";
          std::cout << "Try again: \n";
        } else if(num2 > 2*max) {
          std::cout << "\n";
          std::cout << "### It is NOT in [0," << 2*max << "]. ###\n";
          std::cout << "Try again: \n";
        }
      }
      if(num1 < num2) {
        int tmp = num1;
        num1 = num2;
        num2 = tmp;
      }
    return std::make_pair(num1, num2);
  }
  void Task1() {
    openfileandstoredata();
    if(pokemonVector.empty()) {
      std::cout << "\n";
      return; // End Task 1 without outputting tree height
    }
    for (int i = 0; i < pokemonVector.size(); i++) {
      TreeNode *tmp = new TreeNode(i, pokemonVector[i].hp);
      insert(tmp);
      if(i == 0) { // means insert first node
        task1 = true;
      }
    }
    int height = treeHeight(root);
    std::cout << "HP tree height = " << height << "\n\n";
    return;
  }
  void Task2() {
    if(!task1) {
      std::cout << "----- Execute Mission 1 first! -----\n\n";
      return;
    }
    std::pair<int, int> result = getminandmax();
    int max = result.first;
    int min = result.second;
    std::vector <TreeNode*> search;
    int count = 0;
    rangeSearch(root, search, min, max, count);
    if(search.empty()) {
      std::cout << "No record was found in the specified range.\n";
      std::cout << "Number of visited nodes = " << count << "\n";
      std::cout << "\n";
      return;
    }
    vectorSort(search); // hp from high to low
    std::cout << "\t#\tName               \tType 1    \tTotal\tHP\tAttack\tDefense\n";
    for(int i = 0; i < search.size(); i++) {
        TreeNode* nodePtr = search[i];
        Pokemon& tmp = pokemonVector[nodePtr->id];
        std::cout << "[" << std::right << std::setw(3)  << i+1 << "]\t" << tmp.id << "\t" << std::left << std::setw(20) << tmp.name << "\t" << std::setw(10) << tmp.type1 << "\t" << std::setw(6) << tmp.total << "\t" << tmp.hp << "\t" << tmp.attack << "\t" << tmp.defense << "\n";
    }
    std::cout << "Number of visited nodes = " << count << "\n\n";
    return;
  }
  void Task3() {
  if(root == nullptr) {
    std::cout << "----- Execute Mission 1 first! -----\n\n";
    task1 = false;
    return;
  }
  if(!task1) {
    std::cout << "----- Execute Mission 1 first! -----\n\n";
    return;
  }
    int targetHP;
    if (deletemaxormin == 0) {
        targetHP = getminhp();
        deletemaxormin = 1;
    } else {
        targetHP = getmaxhp();
        deletemaxormin = 0;
    }
    TreeNode* targetNode = findNode(root, targetHP);

    if (targetNode == nullptr) { // if targetNode is nullptr means tree is empty
      return;
    }
    std::cout << "\t#\tName               \tType 1    \tTotal\tHP\tAttack\tDefense\tSp. Atk\tSp. Def\n";
    int index = 1;
    while(targetNode != nullptr) {
       Pokemon& tmp = pokemonVector[targetNode->id];
       std::cout << "[" << std::right << std::setw(3)  << index << "]\t" 
         << tmp.id << "\t" << std::left << std::setw(20) << tmp.name << "\t" << std::setw(10) << tmp.type1 << "\t" << std::setw(6) << tmp.total << "\t"  << tmp.hp << "\t" << tmp.attack << "\t"  << tmp.defense << "\t"  << std::setw(6) << tmp.special_attack << "\t" << tmp.special_defense << "\n";
      targetNode = targetNode->next;
      index++;
    }

    root = delNode(root, targetHP);
    if(root == nullptr) {
      task1 = false;
    }
    int newheight = treeHeight(root);
    std::cout << "HP tree height = " << newheight << "\n\n";
  }
  void inorder(std::vector<TreeNode*>& nodes, TreeNode* current) {
    if (current == nullptr) {
        return;
    }
    inorder(nodes, current->left);
    nodes.push_back(current);
    inorder(nodes, current->right);
    return;
  }
  TreeNode* sortedArrayToBST(std::vector<TreeNode*>& nodes, int start, int end) {
      if (start > end) {
          return nullptr;
      }

      int mid = start + (end - start) / 2;
      TreeNode* node = nodes[mid];

      node->left = sortedArrayToBST(nodes, start, mid - 1);
      node->right = sortedArrayToBST(nodes, mid + 1, end);

      return node;
  }
  void printTreeByLevel(TreeNode* root) {
    if (root == nullptr) {
      return;
    }

    std::queue<TreeNode*> q;
    q.push(root);
    int level = 1;

    std::cout << "HP tree:\n";

    while (!q.empty()) {
        int levelSize = q.size();

        std::cout << "<level " << level << "> ";

        for (int i = 0; i < levelSize; i++) {
            TreeNode* current = q.front();
            q.pop();

            std::cout << "(" << current->hp << ", ";

            TreeNode* temp = current;
            while (temp != nullptr) {
                std::cout << pokemonVector[temp->id].id;

                if (temp->next != nullptr) {
                    std::cout << "|";
                }
                temp = temp->next;
            }

            std::cout << ")";

            if (i < levelSize - 1) {
                std::cout << " ";
            }

            if (current->left != nullptr) {
                q.push(current->left);
            }
            if (current->right != nullptr) {
                q.push(current->right);
            }
        }

        std::cout << "\n";
        level++;
    }
    std::cout << "\n";
  }
  void Task4() {
    if (!task1) {
        std::cout << "----- Execute Mission 1 first! -----\n\n";
        return;
    }
    std::vector<TreeNode*> nodes;
    inorder(nodes, root);
    root = sortedArrayToBST(nodes, 0, nodes.size() - 1);
    printTreeByLevel(root);
  }

  public:
    binarySearchTree() : root(nullptr),task1(false),deletemaxormin(0) {} // create a empty binary tree
    ~binarySearchTree() {
      destroyTree(root); // delete a empty binary tree
    }
    bool ExecuteTask(double task) {
      if (task == 0) {
        return false;
      }
      else if (task == 1) {
        deletemaxormin = 0;
        std::cout << "\n";
        Task1();
      }  
      else if (task == 2) {
        std::cout << "\n";
        Task2();
      } 
      else if (task == 3) {
        std::cout << "\n";
        Task3();
      } 
      else if (task == 4) {
        deletemaxormin = 0;
        std::cout << "\n";
        Task4();
      }
      return true;
    }
};
  void Introduction() {
    std::cout <<
      "*** (^_^) Data Structure (^o^) ***\n"
      "** Binary Search Tree on Pokemon *\n"
      "* 0. QUIT                        *\n"
      "* 1. Read a file to build HP BST *\n"
      "* 2. Range search on HP field    *\n"
      "* 3. Delete the min on HP field  *\n"
      "* 4. Rebuild the balanced HP BST *\n"
      "**********************************\n"
      "Input a choice(0, 1, 2, 3, 4): ";
  }
  double Get_Rational_task_number() {
    bool first = true;
    double task;
    while (true) {
      if (first) {
        Introduction();
        first = false;
      }
      std::cin >> task; // Load the number, leave the rest to the system
      if (std::cin.fail()) { // if input is not a number (e.g. a string)
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "\nCommand does not exist!\n\n";
        first = true;
        continue;
      }
      int task_int = static_cast<int>(task); // decimal to int
      if (task_int >= 0 && task_int <= 4) {
        return task_int;
      } else {
        std::cout << "\nCommand does not exist!\n\n";
        first = true;
      }
    }
  }
  int main() {
    binarySearchTree bst;
    double task;
    do {
      task = Get_Rational_task_number();
    } while (bst.ExecuteTask(task));
    return 0;
  }