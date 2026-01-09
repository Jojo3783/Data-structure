//11327235 喬立侖
#include <iostream>
#include <string>
#include <cmath>//for
struct Term {//a struct contain coefficient, power and next
  double coefficient;
  int power;
  Term* next;
  
  Term(double coef, int pow) : coefficient(coef), power(pow), next(nullptr) {}//constructor
};

class Polynomial {
 private:
  Term* raw_head;//input directly
  Term* reduced_head;//input with sequence
  bool finish_task1;//check task1 run do not and isn,t 0
  
  bool Finish_Task1() {//have finish task1 or not
    if (finish_task1  && reduced_head->coefficient != 0) {
      return true;
    }
    std::cout << "\nCommand 1 first!\n\n";
    return false;
  }
  
  void AddRawTerm(double coefficient, int power) {//add new term to raw_head
    Term* newTerm = new Term(coefficient, power);//create new term
    
    if (raw_head == nullptr) {//is first
      raw_head = newTerm;//new term become head
    } 
    else {//if not first
      Term* current = raw_head;//for find last term
      while (current->next != nullptr) {//find last term
        current = current->next;
      }
      current->next = newTerm;//connect last->next to newterm
    }
  }
  
  void ReducePolynomial() {
    ClearList(reduced_head);
    reduced_head = nullptr;
    
    Term* current = raw_head;
    while (current != nullptr) {
      Term* found = FindPowerInList(reduced_head, current->power);
      //use current->power to find is it exist same power in reduced_head
      //if yes just add
      //if not create a new term in reduced_head
      if (found != nullptr) {//found!!!
        found->coefficient += current->coefficient;
      } else {
        //if reduced_head == nullptr it create a term and become reduced_head
        //else(reduced_head != nullptr) it connect new term after last term
        AddReducedTerm(current->coefficient, current->power);
      }
      
      current = current->next;//check next
    }
    
    SortByPowerAndCoefficient(reduced_head);//sort it by power
  }
  
  Term* FindPowerInList(Term* head, int power) {//head is reduced_head, power is the power need to find in reduced_head
    Term* current = head;
    while (current != nullptr) {
      if (current->power == power) {
        return current;
      }
      current = current->next;
    }
    return nullptr;
  }
  
  void AddReducedTerm(double coefficient, int power) {
    Term* newTerm = new Term(coefficient, power);//create a new term
    
    if (reduced_head == nullptr) {//first term
      reduced_head = newTerm;//term become new head
    } 
    else {//not first term
      Term* current = reduced_head;//for find last term
      while (current->next != nullptr) {//find last term
        current = current->next;
      }
      current->next = newTerm;//connect last node->next to new term
    }
    return;
  }
  
  void SortByPowerAndCoefficient(Term*& head) {//for raw_coefficient to sort raw_coefficient
    if (head == nullptr || head->next == nullptr) {//sort
        return;
    }
    
    bool swapped;
    do {
        swapped = false;
        Term* current = head;
        Term* prev = nullptr;
        
        while (current->next != nullptr) {
            bool shouldSwap = false;
            
            // Primary sort: by power (ascending)
            if (current->power > current->next->power) {
                shouldSwap = true;
            }
            // Secondary sort: if powers are equal, sort by coefficient (descending)
            else if (current->power == current->next->power && 
                     current->coefficient > current->next->coefficient) {
                shouldSwap = true;
            }
            
            if (shouldSwap) {
                // Perform the swap
                Term* temp = current->next;
                current->next = temp->next;
                temp->next = current;
                
                if (prev == nullptr) {
                    head = temp;
                } else {
                    prev->next = temp;
                }
                
                prev = temp;
                swapped = true;
            } else {
                // Move to next pair
                prev = current;
                current = current->next;
            }
        }
    } while (swapped);

    Term* current = head;//delete 0
    Term* prev = nullptr;
    while (current != nullptr) {
      if (current->coefficient == 0) {
        Term* toDelete = current;
        if (prev == nullptr) {
          head = current->next;
          current = head;
        } 
        else {
          prev->next = current->next;
          current = current->next;
        }
        delete toDelete;
      } 
      else {
        prev = current;
        current = current->next;
      }
    }
  }
  /*
  head -> [5x^3] -> [2x] -> [3x^2] -> nullptr(original)
  current = 5x^3;
  prev = nullptr;      //init
  head->next != nullptr

  check current->power(3) > current->next->power(1)
  Term* temp = current->next(2x);
  current->next = temp->next; 5x^3->next = 3x^2
  temp->next = current; 2x->next->5x^3
  prev == nullptr
  head = temp(2x)
  prev = temp(2x)
  swapped = 1
  head -> [2x] -> [5x^3]-> [3x^2] -> nullptr
          prev      current

  check current->power(3) > current->next->power(2)
  Term* temp = current->next;temp = 3x+2
  current->next = temp->next;5x+3->next = nullptr
  temp->next = current;3x+2->next=5x+3
  prev->next = temp;2x->next = 3x+2
  prev = 3x+2
  head -> [2x] -> [3x^2]-> [5x^3] -> nullptr
                    prev     current

  while (swapped);
  swapped = false;
  Term* current = head;
  Term* prev = nullptr;
  head -> [2x] -> [3x^2]-> [5x^3] -> nullptr
        current

  check current->power(1) > current->next->power(2)
  no swap
  prev = current;prev = 2x
  current = current->next;current = 3x^2
  head -> [2x] -> [3x^2]-> [5x^3] -> nullptr
          prev    current
  check current->power(2) > current->next->power(3)
  no swap
  prev = current;prev = 3x^2
  current = current->next;current = 5x^3
  head -> [2x] -> [3x^2]-> [5x^3] -> nullptr
                   prev    current

  current->next == nullptr
  while (swapped);swapped = 0
  end
  */
 void PrintList(Term* head) {
  Term* current = head;
  bool is_first = true;
  bool has_non_zero = false;  // 追蹤是否有非零項
  std::cout << "\t";
  if (current == nullptr) {
    std::cout << "0";
    return;
  }
  
  // 先檢查是否所有項都是 0
  Term* check = head;
  while (check != nullptr) {
    if (check->coefficient != 0) {
      has_non_zero = true;
      break;
    }
    check = check->next;
  }
  
  // 如果全部都是 0，只輸出一個 0
  if (!has_non_zero) {
    std::cout << "0";
    return;
  }
  
  // 正常輸出（跳過係數為 0 的項）
  while (current != nullptr) {
    // 跳過係數為 0 的項
    if (current->coefficient == 0) {
      current = current->next;
      continue;
    }
    
    // 處理正負號（非第一項且係數為正才加 +）
    if (!is_first && current->coefficient > 0) {
      std::cout << "+";
    }
    
    // 處理常數項（power == 0）
    if (current->power == 0) {
      std::cout << current->coefficient;
    }
    // 處理 x 項（power >= 1）
    else {
      // 處理係數
      if (current->coefficient == 1) {
        std::cout << "x";
      } else if (current->coefficient == -1) {
        std::cout << "-x";
      } else {
        std::cout << current->coefficient << "x";
      }
      
      // 處理次方（power > 1 才印）
      if (current->power > 1) {
        std::cout << "^" << current->power;
      }
    }
    
    std::cout << "\t";
    is_first = false;
    current = current->next;
  }
}
  
  void PrintResult() {
    std::cout << "The input polynomial:";
    PrintList(raw_head);
    std::cout << "\n";
    
    std::cout << "The reduced polynomial:";
    PrintList(reduced_head);
    std::cout << "\n";
  }
  
  void ClearList(Term*& head) {
    Term* current = head;
    while (current != nullptr) {
      Term* temp = current;
      current = current->next;
      delete temp;
    }
    head = nullptr;
  }
  
  Term* CopyList(Term* head) {
    if (head == nullptr) return nullptr;
    
    Term* newHead = new Term(head->coefficient, head->power);
    Term* current = head->next;
    Term* newCurrent = newHead;
    
    while (current != nullptr) {
      newCurrent->next = new Term(current->coefficient, current->power);
      newCurrent = newCurrent->next;
      current = current->next;
    }
    
    return newHead;
  }
  
  int Inputpower() {
    std::string power_s;
    int power;
    while (1) {
      std::cout << "Input the power: ";
      std::getline(std::cin, power_s);
      if (power_s.empty()) {
        continue;
      }
      try {
        power = stoi(power_s);
        if (power < 0) {
          std::cout << "### Not a non-negative integer! ###\n";
          continue;
        }
        break;
      } 
      catch (const std::invalid_argument& e) {
        std::cout << "### Not a non-negative integer! ###\n";
      } 
      catch (const std::out_of_range&) {
        std::cout << "### Not a non-negative integer! ###\n";
      }
    }
    return power;
  }

  double Inputcoefficient() {
    std::string coefficient_s;
    double coefficient;
    
    while (1) {
      std::cout << "Input the coefficient: ";
      std::getline(std::cin, coefficient_s);
      if (coefficient_s.empty()) {
        continue;
      }
      try {
        coefficient = stod(coefficient_s);

        if (std::isnan(coefficient) || std::isinf(coefficient)) {
          std::cout << "### Not a floating-point number! ###\n";
          continue;
        }

        break;
      } catch (const std::invalid_argument& e) {
        std::cout << "### Not a floating-point number! ###\n";
      } catch (const std::out_of_range&) {
        std::cout << "### Not a floating-point number! ###\n";
      }
    }
    return coefficient;
  }
  
  void task1() {
    std::string s;
    double coefficient = Inputcoefficient();
    int power = Inputpower();
    AddRawTerm(coefficient, power);
    std::cout << "Input one more term? [q/Q to quit]\n";
    std::getline(std::cin, s);//read from keyboard input
    //raw_polynomial is input ok but not sort
    if (s == "q" || s == "Q") {
      SortByPowerAndCoefficient(raw_head);//sort raw_polynomial and remove 0
      //raw_polynomial is ok
      ReducePolynomial();//clear reduced_polynomial and use raw_head to get data and combine same power data(power is chaos and 0 may appear after calculate) then use SortByPowerAndCoefficient finish reduced_polynomial
      PrintResult();
      std::cout << "\n";//for next introduction
      finish_task1 = true;//for task2 and 3 check
      return;
    }
    
    else {
      task1();
    }
  }
  
  void task2() {//need old reduced_polynomial new raw_polynomial and reduced_polynomial and store on new reduced_polynomial
    std::string s;
    double coefficient = Inputcoefficient();
    int power = Inputpower();
    AddRawTerm(coefficient, power);
    std::cout << "Input one more term? [q/Q to quit]\n";
    std::getline(std::cin, s);
    
    
    if (s == "q" || s == "Q") {
      SortByPowerAndCoefficient(raw_head);//sort raw_polynomial and remove 0
      //new raw_polynomial is ok
      Term* old = CopyList(reduced_head);//copy old reduced_head because new reduced_polynomial will be create in next step
      ReducePolynomial();//clear reduced_polynomial and use raw_head to copy data and combine same power data(power is chaos and 0 may appear after calculate) then use SortByPowerAndCoefficient finish reduced_polynomial 
      PrintResult();
      PrintAdditionResult(old);//calculate the result and updata reduced_head result
      ClearList(old);//old is no need to use
      return;
    } 
    else {
      task2();
    }
  }
  
  void PrintAdditionResult(Term* old) {
    Term* result = CopyList(reduced_head);
    Term* current = old;
    while (current != nullptr) {
      Term* found = FindPowerInList(result, current->power);
      if (found != nullptr) {
        found->coefficient += current->coefficient;
      } 
      else {
        Term* newTerm = new Term(current->coefficient, current->power);
        if (result == nullptr) {
          result = newTerm;
        } 
        else {
          Term* last = result;
          while (last->next != nullptr) {
            last = last->next;
          }
          last->next = newTerm;
        }
      }
      current = current->next;
    }
    
    SortByPowerAndCoefficient(result);
    PrintList(old);
    std::cout << "\n[+]";
    PrintList(reduced_head);
    ClearList(reduced_head);
    reduced_head = CopyList(result);
    std::cout << "\n------------------------------\n";
    PrintList(result);
    std::cout << "\n\n";
    ClearList(result);
  }
  
  void task3() {
    std::string s;
    double coefficient = Inputcoefficient();
    int power = Inputpower();
    AddRawTerm(coefficient, power);
    std::cout << "Input one more term? [q/Q to quit]\n";
    std::getline(std::cin, s);
    
    
    if (s == "q" || s == "Q") {
      SortByPowerAndCoefficient(raw_head);//sort raw_polynomial and remove 0
      //new raw_polynomial is ok
      Term* old = CopyList(reduced_head);//copy old reduced_head because new reduced_polynomial will be create in next step
      ReducePolynomial();//clear reduced_polynomial and use raw_head to copy data and combine same power data(power is chaos and 0 may appear after calculate) then use SortByPowerAndCoefficient finish reduced_polynomial 
      PrintResult();
      PrintSubtractionResult(old);
      ClearList(old);//old is no need to use
      return;
    }
    else {
      task3();
    }
  }
  void PrintSubtractionResult(Term* old) {
    Term* result = CopyList(old);  // Start with the first polynomial (minuend)
    
    Term* current = reduced_head;  // Iterate through subtrahend
    while (current != nullptr) {
      Term* found = FindPowerInList(result, current->power);
      if (found != nullptr) {
        found->coefficient -= current->coefficient;  // old - subtrahend
      } 
      else {
        // Add the negated term
        Term* newTerm = new Term(-(current->coefficient), current->power);
        if (result == nullptr) {
          result = newTerm;
        } 
        else {
          Term* last = result;
          while (last->next != nullptr) {
            last = last->next;
          }
          last->next = newTerm;
        }
      }
      current = current->next;
    }
    
    SortByPowerAndCoefficient(result);
    
    PrintList(old);
    std::cout << "\n[-]";
    PrintList(reduced_head);
    ClearList(reduced_head);
    reduced_head = CopyList(result);
    std::cout << "\n------------------------------\n";
    PrintList(result);
    std::cout << "\n\n";
    ClearList(result);
}
  void firstpolynomial() {
    std::string s;
    double coefficient = Inputcoefficient();
    int power = Inputpower();
    AddRawTerm(coefficient, power);
    std::cout << "Input one more term? [q/Q to quit]\n";
    std::getline(std::cin, s);
    
    if (s == "q" || s == "Q") {
      SortByPowerAndCoefficient(raw_head);
      ReducePolynomial();
      PrintResult();
      return;
    } 
    else {
      firstpolynomial();
    }
  }
  void secondpolynomial() {
    std::string s;
    double coefficient = Inputcoefficient();
    int power = Inputpower();
    AddRawTerm(coefficient, power);
    std::cout << "Input one more term? [q/Q to quit]\n";
    std::getline(std::cin, s);
    
    if (s == "q" || s == "Q") {
      SortByPowerAndCoefficient(raw_head);
      ReducePolynomial();
      PrintResult();
      return;
    } 
    else {
      secondpolynomial();
    }
  }
  void printmultiplyresult(Term* old) {
    ClearList(raw_head);//use raw to store unsort result
    Term* current = reduced_head;
    Term* old_current = old;
    while(current != nullptr) {//reduced
      Term* old_current = old;
      while(old_current != nullptr) {//old
        int power = current->power+old_current->power;
        double coefficient = current->coefficient*old_current->coefficient;
        AddRawTerm(coefficient, power);
        old_current = old_current->next;
      }
      current = current->next;
    }
    ReducePolynomial();
  }
  void task4() {
    Term* oldreduced_head = CopyList(reduced_head);
    std::cout << "\nInput the 1st polynomial...\n"
              << "Input each term as a pair of coefficient and power.\n";
    ClearList(raw_head);
    firstpolynomial();
    ClearList(raw_head);
    Term* FirstReducedPolynomial = CopyList(reduced_head);
    std::cout << "\nInput the 2nd polynomial...\n"
              << "Input each term as a pair of coefficient and power.\n";
    secondpolynomial();
    ClearList(raw_head);

    PrintList(FirstReducedPolynomial);
    std::cout << "\n[*]";
    PrintList(reduced_head);
    std::cout << "\n------------------------------\n";
    printmultiplyresult(FirstReducedPolynomial);//no print
    PrintList(reduced_head);
    ClearList(FirstReducedPolynomial);  // Clean up the copy
    ClearList(reduced_head);
    reduced_head = CopyList(oldreduced_head);
    ClearList(oldreduced_head);
    std::cout << "\n\n";
  }
  public:
  Polynomial() : raw_head(nullptr), reduced_head(nullptr), finish_task1(false) {}//constructor
  
  ~Polynomial() {//destructor
    ClearList(raw_head);
    ClearList(reduced_head);
  }
  
  void Process(int task) {
    if (task == 0) {
      return;
    } 
    else if (task == 1) {
      ClearList(raw_head);
      std::cout << "\nInput one polynomial...\n";//in this spot because it just need one time
      std::cout << "Input each term as a pair of coefficient and power.\n";//in this spot because it just need one time
      task1();
    } 
    else if (task == 2) {
      ClearList(raw_head);
      if (!Finish_Task1()) {
        return;
      }
      std::cout << "\nInput the addend...\n";
      std::cout << "Input each term as a pair of coefficient and power.\n";
      task2();
    } 
    else if (task == 3) {
      ClearList(raw_head);
      if (!Finish_Task1()) {
        return;
      }
      std::cout << "\nInput the subtrahend...\n";
      std::cout << "Input each term as a pair of coefficient and power.\n";
      task3();
    } 
    else {
      task4();
    }
  }
};

void Introduction() {
  std::cout << "*** (^_^) Data Structure (^o^) ***\n"
            << "***** Polynomial Calculation *****\n"
            << "* 0. Quit                        *\n"
            << "* 1. Create a reduced polynomial *\n"
            << "* 2. Polynomial addition         *\n"
            << "* 3. Polynomial subtraction      *\n"
            << "* 4. Polynomial multiplication   *\n"
            << "**********************************\n"
            << "Input a command: ";
}

double Get_Rational_task_number() {
  std::string task_s;
  double task;
  
  while (1) {
    Introduction();
    try {
      std::getline(std::cin, task_s);
      if (task_s.empty()) {//like \n will be empty
        return 0;
      }
      task = std::stod(task_s);
      if (task == 0 || task == 1 || task == 2 || task == 3 || task == 4) {
        return task;
      } else {
        std::cout << "\nCommand does not exist!\n\n";
      }
    } catch (const std::invalid_argument& e) {//當參數無效時拋出的例外 int num = std::stoi("abc");
      std::cout << "\nCommand does not exist!\n\n";
    } catch (const std::out_of_range&) {
      std::cout << "\nCommand does not exist!\n\n";
    }
  }
}

int main() {
  Polynomial p;
  int task = -1;
  while (task != 0) {
    task = Get_Rational_task_number();
    p.Process(task);
  }
  return 0;
}