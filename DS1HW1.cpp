//11327235 喬立侖
#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
#include <climits>
#include <vector>
#include <chrono>
int Get_number() {
  int N;
  std::cout << "Input a number: ";
  while (1) {
    if(!(std::cin >> N)) {
      std::cout << "\n";
      std::cin.clear();//clear error flag
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');//ingore all the char in N until meet "\n"
      std::cout << "Input a number: ";
    }
    else if(N == 0 || N > 99999) {
      std::cout << "### The number must be in [1,999999] ###\n\n";
      std::cout << "Input a number: ";
    }
    else {
      break;
    }
  }
  return N;
}
int Get_number_for_task3and4() {
  int N;
  std::cout << "Input a number: ";
  while (1) {
    if(!(std::cin >> N)) {
      std::cout << "\n";
      std::cin.clear();//clear error flag
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');//ingore all the char in N until meet "\n"
      std::cout << "Input a number: ";
    }
    else if(N > 10 || N < 1) {
      std::cout << "\n";
      std::cout << "### The number must be in [1,10] ###\n\n";
      std::cout << "Input a number: ";
    }
    else {
      break;
    }
  }
  return N;
}

void Introduction() {
  std::cout << "*** (^_^) Data Structure (^o^) ***\n"
            << "*** Fibonacci Series Generator ***\n"
            << "* 0. Quit                        *\n"
            << "* 1. Iterative Fib. generation   *\n"
            << "* 2. Recursive Fib. generation   *\n"
            << "* 3. M-digit Combination in 0..9 *\n"
            << "* 4. M-digit Permutation in 0..9 *\n"
            << "**********************************\n"
            << "Input a command(0, 1, 2, 3, 4): ";
  return;
}

void fibonacciRecursive(unsigned long long int* arr, int n, int& OuterLoopCount, bool& overflow, int& last_valid) {
    if (n == 1) { // Base case
        arr[0] = 0;
        arr[1] = 1;
        arr[2] = 1;//base case
        last_valid = 2;//for overflow so i can know how many fib() i need to cout without overflow occur
        OuterLoopCount++;
        return;
    }

    fibonacciRecursive(arr, n - 1, OuterLoopCount, overflow, last_valid);
    
    if (!overflow) {
        if (arr[n] > ULLONG_MAX - arr[n - 1]) { //check overflow
            overflow = true;
            return;
        }
        //n start from 2 to last_valid so use n+1 to calculate fib(3)
        arr[n + 1] = arr[n] + arr[n - 1];
        last_valid = n + 1;//find the last_valid number
        OuterLoopCount++;
    }
}

void findMinFactorsRecursive(
    unsigned long long int arr[], int index, 
    unsigned long long int i, unsigned long long int &innerLoopCount, 
    unsigned long long int &mindiff, 
    unsigned long long int &num1, 
    unsigned long long int &num2
) {
    if (i * i > arr[index]) {
      return;
    }

    innerLoopCount++;

    if (arr[index] % i == 0) {
        unsigned long long int factor1 = i;
        unsigned long long int factor2 = arr[index] / i;
        unsigned long long int diff = factor2 - factor1;

        if (diff < mindiff) {
            mindiff = diff;
            num1 = factor1;
            num2 = factor2;
        }

        if (factor1 == factor2) {
          return;
        }
    }

    findMinFactorsRecursive(arr, index, i + 1, innerLoopCount, mindiff, num1, num2);
}


int Combination_Counter = 0; // for combination Counting
void combination(int i, std::vector<int>& chosen, int M) {
    if (M == 0) {
        std::cout << "[" << ++Combination_Counter << "]";
        for (int x : chosen) std::cout << " " << x;
        std::cout << "\n";
        return;
    }
    if (i == 10) {
      return;
    }

    chosen.push_back(i);
    combination(i+1, chosen, M-1);
    chosen.pop_back();
    combination(i+1, chosen, M);
}

int Permutation_counter = 0;
bool used[10] = {false};
void Permutation(std::vector<int>& chosen, int M) {
  if (chosen.size() == M) {
        std::cout << "[" << ++Permutation_counter << "]";
        for (int x : chosen) std::cout<<" " << x;
        std::cout << "\n";
        return;
  }
  for(int i = 0;i < 10; i++) {
    if (!used[i]) {
      used[i] = true;
      chosen.push_back(i);
      Permutation(chosen, M);
      chosen.pop_back();
      used[i] = false;
    }
  }
}

void InterativeFib(int N) {
  int OuterLoopCount = 0;
  unsigned long long int *arr = new unsigned long long int[N+2];
  arr[0] = 0;
  arr[1] = 1;//base case
  arr[2] = 1;
  

  bool overflow = false;
  int last_valid_index = N + 1;
  
  for (int i = 3; i < N+2; i++) {//for arr[3] start to calculate fib
    if (arr[i-1] > ULLONG_MAX - arr[i-2]) {//check overflow
      overflow = true;
      last_valid_index = i - 1;//if arr[n] is overflow means last_valid_index is n-1
      break;
    }
    arr[i] = arr[i-1] + arr[i-2];
    OuterLoopCount++;
  }

  for(int i = 2; i <= last_valid_index; i++) {
    unsigned long long int InnerLoopCount = 0;
    unsigned long long int num1 = 1;
    unsigned long long int num2 = arr[i];
    unsigned long long int best_diff = arr[i] - 1;
    
    for(unsigned long long int j = 1; j * j <= arr[i]; j++) {//find factor
      InnerLoopCount++;
      if(arr[i] % j == 0) {
        unsigned long long int factor1 = j;
        unsigned long long int factor2 = arr[i] / j;//base factor
        unsigned long long int diff = factor2 - factor1;
        
        
        if (diff < best_diff) {
          best_diff = diff;
          num1 = factor1;
          num2 = factor2;
        }
        
        if (factor1 == factor2) {
          break;
        }
      }
    }
    
    std::cout << "[" << std::right << std::setw(3) << i-1 << "] "//print result
              << arr[i] << " = " << num1 << " * " << num2
              << "\t(Inner loop:" << std::right << "          "
              << InnerLoopCount << " times)\n";
  }
  
  if (overflow) {//overflow 
    std::cout << "Stop here due to ULLONG overflow\n";
  }

  std::cout<< "<Outer loop:" << std::right << std::setw(4)
           << OuterLoopCount << " times>\n\n";

  delete[] arr;
  return;
}

void JudgeAndProcess(int option) {
  if (option == 1) {
    int N = Get_number();
    InterativeFib(N);
  }
  else if (option == 2) {
    int N = Get_number();
    unsigned long long int* arr = new unsigned long long int[N+2];
    int OuterLoopCount = 0;
    bool overflow = false;
    int last_valid = N + 1;//default
    
    fibonacciRecursive(arr, N, OuterLoopCount, overflow, last_valid);//this will update last_valid if overflow
    
    for (int i = 2; i <= last_valid; i++) {
        unsigned long long int InnerLoopCount = 0;
        unsigned long long int minDiff = arr[i];
        unsigned long long int Factor1 = 1;
        unsigned long long int Factor2 = arr[i];
        findMinFactorsRecursive(arr, i, 1, InnerLoopCount, minDiff, Factor1, Factor2);
        std::cout << "[" << std::right << std::setw(3) << i-1 << "] "
                  << arr[i] << " = " << Factor1 << " * "  << Factor2
                  << "\t(Inner recursion:" << std::right << "          "
                  << InnerLoopCount << " times)\n";
    }
    
    if (overflow) {
      std::cout << "Stop here due to ULLONG overflow\n";
    }
    
    std::cout<< "<Outer recursion:" << std::right << std::setw(4)
             << OuterLoopCount << " times>\n\n";
    delete[] arr;
  }
  else if (option == 3) {
    int M = Get_number_for_task3and4();
    std::vector<int> chosen;
    Combination_Counter = 0;
    auto start = std::chrono::high_resolution_clock::now();
    combination(0, chosen, M);
    auto end = std::chrono::high_resolution_clock::now();
    auto time = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Mission 3: " << Combination_Counter << " combinations\n";
    std::cout << "T = " << time.count() <<" ms\n\n";
  }
  else if (option == 4) {
    int M = Get_number_for_task3and4();
    std::vector<int> chosen;
    Permutation_counter = 0;
    auto start = std::chrono::high_resolution_clock::now();
    Permutation(chosen, M);
    auto end = std::chrono::high_resolution_clock::now();
    auto time = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Mission 4: " << Permutation_counter << " permutations\n";
    std::cout << "T = " << time.count() <<" ms\n\n";
  }
  else if (option == 0) {
    return;
  }
  else {
    std::cout << "Command does not exist!\n";
    return;
  }
}

int main() 
{
  int option = -1;
  while(option != 0) {
    Introduction();
    std::cin >> option;
    std::cout << "\n";
    JudgeAndProcess(option);
  }
  return 0;
}