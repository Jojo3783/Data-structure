// DS1HW4_12_11327235喬立侖_11327240林佳融
#include <iostream>
#include <string>
#include <fstream>
#include <chrono> // for time
#include <iomanip> // set precision

struct Order {
  int order_id;
  int order_time;
  int duration;
  int timeout;
};
struct Abort {
  int order_id;
  int abort;
  int delay;
  int cook_id;
};
struct Timeout {
  int order_id;
  int departure;
  int delay;
  int cook_id;
};
template <class T>
class Queue {
 private:
  T* queueArray;
  int capacity;
  int front;
  int rear;
  int count;

 public:
  Queue(int size = 10) {
    capacity = size;
    queueArray = new T[capacity];
    front = 0;
    rear = -1;
    count = 0;
  }

  ~Queue() {
    delete[] queueArray;
  }

  // disable copy to avoid shallow-copying internal pointer
  Queue(const Queue&) = delete;
  Queue& operator=(const Queue&) = delete;

  // allow moves (simple move)
  Queue(Queue&& other) noexcept
    : queueArray(other.queueArray),
      capacity(other.capacity),
      front(other.front),
      rear(other.rear),
      count(other.count) {
    other.queueArray = nullptr; // Nullify the source queue pointer
    other.capacity = other.front = other.rear = other.count = 0; // Reset source queue metadata
  }

  Queue& operator=(Queue&& other) noexcept {
    if (this != &other) {
      delete[] queueArray;
      queueArray = other.queueArray; // Take ownership of other queue's memory
      capacity = other.capacity;
      front = other.front;
      rear = other.rear;
      count = other.count;
      other.queueArray = nullptr; // Nullify source
      other.capacity = other.front = other.rear = other.count = 0; // Reset source
    }
    return *this;
  }

  bool isEmpty() const {
    return count == 0;
  }

  bool isFull() const {
    return count == capacity;
  }

  void enqueue(T item) {
    if (isFull()) {
      resize(); // Double the array size if full
    }
    rear = (rear + 1) % capacity; // Move rear index forward circularly
    queueArray[rear] = item; // Insert new element at rear
    count++;
  }

  T dequeue() {
    if (isEmpty()) {
      throw std::runtime_error("Queue is empty!");
    }
    T item = queueArray[front];
    front = (front + 1) % capacity; // Move front index forward circularly
    count--;
    return item;
  }

  T peek() const {
    if (isEmpty()) {
      throw std::runtime_error("Queue is empty!");
    }
    return queueArray[front]; // Return front element without removing
  }

  int getSize() const {
    return count;
  }

 private:
  void resize() {
    int newCapacity = capacity * 2;
    T* newArray = new T[newCapacity];
    int current = front;
    for (int i = 0; i < count; i++) {
      newArray[i] = queueArray[current]; // Copy elements in order
      current = (current + 1) % capacity; // Wrap around if needed
    }
    delete[] queueArray;
    queueArray = newArray;
    capacity = newCapacity;
    front = 0;
    rear = count - 1; // Reset rear to last element
  }
};
class cook {
 private:
  int id;
  int freeTime;
  Queue<Order> orderQueue;

 public:
  cook() : id(0), freeTime(0) {}

  cook(int cookId) : id(cookId), freeTime(0) {} // initialize cook id and free time

  int getId() const { return id; }
  int getFreeTime() const { return freeTime; }
  void setFreeTime(int time) { freeTime = time; }
  int getQueueSize() const { return orderQueue.getSize(); }
  bool isQueueEmpty() const { return orderQueue.isEmpty(); }
  void enqueueOrder(const Order& order) {
    orderQueue.enqueue(order); // Add a new order to the cook's queue
  }
  Order dequeueOrder() {
    return orderQueue.dequeue(); // Remove and return the front order from the queue
  }
  Order peekOrder() const {
    return orderQueue.peek(); // Peek at the front order without removing it
  }
};
class OrderSystem {
 private:
  Order* orderArray;
  int orderCount;
  bool hasSimulatedOne;
  std::string current_filename;
  std::string fileNumber;

  bool CheckFileExist(std::string& filename) {
    std::ifstream fin(filename);
    return fin.good();
  }
  void AskFileNumber() {
    std::cout << "\nInput a file number (e.g., 401, 402, 403, ...): ";
  }
  // Task1: Loading and Sorting
  void Task1() {
    int fileNum; // store int file number
    AskFileNumber(); // aks for number
    std::cin >> fileNum; // get number(int)
    std::string filename = std::to_string(fileNum); // convert to string
    std::ifstream inputFile("input" + filename + ".txt"); // file name

    if (!inputFile.is_open()) {
      std::cout << "\n### input" << filename << ".txt does not exist! ###\n\n";
      return;
    }

    auto start_read = std::chrono::high_resolution_clock::now(); // start timing file read
    std::string header;
    std::getline(inputFile, header); // skip header line

    int capacity = 10;
    int count = 0;
    Order* tempArray = new Order[capacity]; // dynamic array to store orders
    Order tmp;

    while (inputFile >> tmp.order_id >> tmp.order_time >> tmp.duration >> tmp.timeout) { // read file and store in temparray
      if (count >= capacity) {
        Order* newArray = new Order[capacity * 2];
        for (int i = 0; i < count; i++) {
          newArray[i] = tempArray[i]; // copy old data
        }
        delete[] tempArray;
        tempArray = newArray;
        capacity *= 2;
      }
      tempArray[count++] = tmp;
    }

    auto end_read = std::chrono::high_resolution_clock::now();
    std::chrono::microseconds read_time =
      std::chrono::duration_cast<std::chrono::microseconds>(end_read - start_read);
    inputFile.close();

    // output the order
    std::cout << "\n\tOID\tArrival\tDuration\tTimeOut\n" << std::flush; // output header
    for (int i = 0; i < count; i++) {
      std::cout << "(" << i + 1 << ") \t"
                << tempArray[i].order_id << "\t"
                << tempArray[i].order_time << "\t"
                << tempArray[i].duration << "\t"
                << tempArray[i].timeout << "\n";
    }

    auto start_sort = std::chrono::high_resolution_clock::now(); // start timing sort
    int gap = count / 2; // initial gap for Shell sort
    
    // Shell sort by order_time, then by order_id if times are equal
    while (gap > 0) {
      for (int i = gap; i < count; i++) {
        Order key = tempArray[i];
        int j = i;
        while (j >= gap &&
              (tempArray[j - gap].order_time > key.order_time ||
              (tempArray[j - gap].order_time == key.order_time &&
               tempArray[j - gap].order_id > key.order_id))) {
          tempArray[j] = tempArray[j - gap];
          j -= gap;
        }
        tempArray[j] = key;
      }
      gap /= 2;
    }

    auto end_sort = std::chrono::high_resolution_clock::now(); // end timing sort
    std::chrono::microseconds sort_time =
      std::chrono::duration_cast<std::chrono::microseconds>(end_sort - start_sort);

    auto start_write = std::chrono::high_resolution_clock::now(); // start timing write
    std::ofstream outFile("sorted" + filename + ".txt");

    outFile << "OID\tArrival\tDuration\tTimeOut\n";
    for (int i = 0; i < count; i++) {
      outFile << tempArray[i].order_id << "\t"
              << tempArray[i].order_time << "\t"
              << tempArray[i].duration << "\t"
              << tempArray[i].timeout << "\n";
    }

    outFile.close();
    auto end_write = std::chrono::high_resolution_clock::now(); // end timing write
    std::chrono::microseconds write_time =
      std::chrono::duration_cast<std::chrono::microseconds>(end_write - start_write);

    std::cout << "\nReading data: " << read_time.count() << " us.\n";
    std::cout << "\nSorting data: " << sort_time.count() << " us.\n";
    std::cout << "\nWriting data: " << write_time.count() << " us.\n\n";

    if (orderArray) {
      delete[] orderArray;
    }
    orderArray = tempArray;
    orderCount = count;
  }
  int findShortestQueue(cook* cooks, int n, int order_time) {
    int bestIndex = -1;

    for (int i = 0; i < n; i++) {
      // determine if the cook is idle
      bool isIdle = cooks[i].getFreeTime() <= order_time;

      if (bestIndex == -1) {
        bestIndex = i;
        continue;
      }

      // determine if the cook bestIndex is idle
      bool bestIsIdle = cooks[bestIndex].getFreeTime() <= order_time;

      // Compare
      if (isIdle && !bestIsIdle) {
        // Rule 1: idle cook is better than busy cook
        bestIndex = i;
      } else if (isIdle == bestIsIdle) {
        // same stasus, compare queue size
        if (cooks[i].getQueueSize() < cooks[bestIndex].getQueueSize()) {
          bestIndex = i;
        } else if (cooks[i].getQueueSize() == cooks[bestIndex].getQueueSize()) {
          // queue size is same, compare cook id
          if (cooks[i].getId() < cooks[bestIndex].getId()) {
            bestIndex = i;
          }
        }
      }
    }
    return bestIndex;
  } // end findShortestQueue
  // Helper: process orders until a specific time
  void processcookOrdersUntil(cook& cook, int untilTime,
                                Queue<Abort>& abortQueue,
                                Queue<Timeout>& timeoutQueue,
                                int cookId) {
    while (!cook.isQueueEmpty()) {
      Order front = cook.peekOrder();
      // Determine when cook can start this order
      int startTime = (cook.getFreeTime() > front.order_time) ?
                      cook.getFreeTime() : front.order_time;

      if (startTime > untilTime) { // Stop if start time exceeds the limit
        break;
      }

      Order processing = cook.dequeueOrder();
      int pickupTime = cook.getFreeTime(); // Time cook starts processing

      if (processing.timeout < cook.getFreeTime()) {
        Abort abortOrder;
        abortOrder.order_id = processing.order_id;
        abortOrder.abort = cook.getFreeTime();
        abortOrder.delay = cook.getFreeTime() - processing.order_time;
        abortOrder.cook_id = cookId + 1;
        abortQueue.enqueue(abortOrder); // Add to abort queue
        continue; // Skip processing this order
      }

      // Calculate actual start time again in case cook was free earlier
      startTime = (cook.getFreeTime() > processing.order_time) ?
                  cook.getFreeTime() : processing.order_time;
      int finishTime = startTime + processing.duration;

      // Check if order will timeout during processing
      if (processing.timeout < finishTime) {
        Timeout timeoutOrder;
        timeoutOrder.order_id = processing.order_id;
        timeoutOrder.departure = finishTime;
        timeoutOrder.delay = pickupTime - processing.order_time;
        timeoutOrder.cook_id = cookId + 1;
        timeoutQueue.enqueue(timeoutOrder); // Add to timeout queue
      }
      cook.setFreeTime(finishTime); // Update cook's next free time
    }
  } // end processcookOrdersUntil

  // SimulatedMultiple: Multiple Queue Simulation
  void SimulatedMultiple(std::ifstream& inputFile, int n,int task) {
    bool showOutput = ((n == 1) && (task == 2)); // n == 1 means task2
    if (showOutput) {
      std::cout << "\n\tOID\tArrival\tDuration\tTimeOut\n";
    }

    // Load and display orders
    std::string header;
    std::getline(inputFile, header);  // Load header

    Order tmp;
    int displayCount = 1;
    while (inputFile >> tmp.order_id >> tmp.order_time >> tmp.duration >> tmp.timeout) {
      if (showOutput) {
        std::cout << "(" << displayCount++ << ") \t"
                  << tmp.order_id << "\t"
                  << tmp.order_time << "\t"
                  << tmp.duration << "\t"
                  << tmp.timeout << "\n";
      }
    }
    if (showOutput) std::cout << "\n";

    // Return to the beginning of the file
    inputFile.clear();
    inputFile.seekg(0, std::ios::beg);
    std::getline(inputFile, header); // Skip header again

    cook* cooks = new cook[n];
    for (int i = 0; i < n; i++) { // init cook
      cooks[i] = cook(i);
    }

    Queue<Abort> abortQueue;
    Queue<Timeout> timeoutQueue;
    int count = 0; // how many orders

    // Main Loop
    while (inputFile >> tmp.order_id >> tmp.order_time >> tmp.duration >> tmp.timeout) {
      if (tmp.duration <= 0 || tmp.order_time + tmp.duration > tmp.timeout) {
        continue;
      }
      count++;

      // Update all cooks' queues until the current order's arrival time
      for (int i = 0; i < n; i++) {
        processcookOrdersUntil(cooks[i], tmp.order_time, abortQueue, timeoutQueue, i);
        /*
        void processcookOrdersUntil(cook& cook, int untilTime,
                                Queue<Abort>& abortQueue,
                                Queue<Timeout>& timeoutQueue,
                                int cookId) {
    while (!cook.isQueueEmpty()) {
      Order front = cook.peekOrder();
      // Determine when cook can start this order
      int startTime = (cook.getFreeTime() > front.order_time) ?
                      cook.getFreeTime() : front.order_time;

      if (startTime > untilTime) { // Stop if start time exceeds the limit
        break;
      }

      Order processing = cook.dequeueOrder();
      int pickupTime = cook.getFreeTime(); // Time cook starts processing

      if (processing.timeout < cook.getFreeTime()) {
        Abort abortOrder;
        abortOrder.order_id = processing.order_id;
        abortOrder.abort = cook.getFreeTime();
        abortOrder.delay = cook.getFreeTime() - processing.order_time;
        abortOrder.cook_id = cookId + 1;
        abortQueue.enqueue(abortOrder); // Add to abort queue
        continue; // Skip processing this order
      }

      // Calculate actual start time again in case cook was free earlier
      startTime = (cook.getFreeTime() > processing.order_time) ?
                  cook.getFreeTime() : processing.order_time;
      int finishTime = startTime + processing.duration;

      // Check if order will timeout during processing
      if (processing.timeout < finishTime) {
        Timeout timeoutOrder;
        timeoutOrder.order_id = processing.order_id;
        timeoutOrder.departure = finishTime;
        timeoutOrder.delay = pickupTime - processing.order_time;
        timeoutOrder.cook_id = cookId + 1;
        timeoutQueue.enqueue(timeoutOrder); // Add to timeout queue
      }
      cook.setFreeTime(finishTime); // Update cook's next free time
    }
  }
        */
      }

      // Use SQF to select the best cook
      int selectedcook = findShortestQueue(cooks, n, tmp.order_time);

      if (cooks[selectedcook].getQueueSize() >= 3) {
        Abort abortOrder;
        abortOrder.order_id = tmp.order_id;
        abortOrder.abort = tmp.order_time;
        abortOrder.delay = 0;
        abortOrder.cook_id = 0; // System Reject (Queue Full)
        abortQueue.enqueue(abortOrder);
      } else {
        cooks[selectedcook].enqueueOrder(tmp);
      }
    }

    // Cleanup Phase
    while (true) {
      int targetcook = -1;
      int minFreeTime = 2147483647; // INT_MAX

      // Find the cook with the earliest free time
      for (int i = 0; i < n; i++) {
        if (!cooks[i].isQueueEmpty()) {
          if (cooks[i].getFreeTime() < minFreeTime) {
            minFreeTime = cooks[i].getFreeTime();
            targetcook = i;
          }
        }
      }

      if (targetcook == -1) {
        break;
      }

      // Process the order at the front of the selected cook's queue
      int i = targetcook;
      Order processing = cooks[i].dequeueOrder();
      int pickupTime = cooks[i].getFreeTime();

      // Check if the order is aborted
      if (processing.timeout < cooks[i].getFreeTime()) {
        Abort abortOrder;
        abortOrder.order_id = processing.order_id;
        abortOrder.abort = cooks[i].getFreeTime();
        abortOrder.delay = cooks[i].getFreeTime() - processing.order_time;
        abortOrder.cook_id = i + 1;
        abortQueue.enqueue(abortOrder);
        continue;
      }

      int startTime = (cooks[i].getFreeTime() > processing.order_time) ? cooks[i].getFreeTime() : processing.order_time;
      int finishTime = startTime + processing.duration;

      // Check if the order times out during processing
      if (processing.timeout < finishTime) {
        Timeout timeoutOrder;
        timeoutOrder.order_id = processing.order_id;
        timeoutOrder.departure = finishTime;
        timeoutOrder.delay = pickupTime - processing.order_time;
        timeoutOrder.cook_id = i + 1;
        timeoutQueue.enqueue(timeoutOrder);
      }
      cooks[i].setFreeTime(finishTime);
    }

    // Wrie to file
    std::ofstream files;
    std::string filename;
    if (n == 1) filename = "one" + fileNumber + ".txt";
    else if (n == 2) filename = "two" + fileNumber + ".txt";
    else filename = "any" + fileNumber + ".txt";

    files.open(filename);

    files << "[Abort List]\n";
    files << "\tOID\tCID\tDelay\tAbort\n";

    int index = 1;
    int failure_count = 0;
    int totalDelay = 0;

    while (!abortQueue.isEmpty()) {
      Abort a = abortQueue.dequeue();
      files << "[" << index++ << "]\t"
            << a.order_id << "\t"
            << a.cook_id << "\t"
            << a.delay << "\t"
            << a.abort << "\n";
      failure_count++;
      totalDelay += a.delay;
    }

    files << "\t[Timeout List]\n";
    files << "\tOID\tCID\tDelay\tDeparture\n";

    index = 1;
    while (!timeoutQueue.isEmpty()) {
      Timeout t = timeoutQueue.dequeue();
      files << "[" << index++ << "]\t"
            << t.order_id << "\t"
            << t.cook_id << "\t"
            << t.delay << "\t"
            << t.departure << "\n";
      failure_count++;
      totalDelay += t.delay;
    }

    files << "[Total Delay]\n";
    files << totalDelay << " min.\n";

    double failurePercent = (failure_count == 0) ? 0.0 : (double)(failure_count) / (double)(count) * 100.0;
    files << "[Failure Percentage]\n";
    files << std::fixed << std::setprecision(2) << failurePercent << " %\n";

    files.close();
    delete[] cooks;
  } // end SimulatedMultiple
  void Task2() {
    int fileNum;
    AskFileNumber();
    std::cin >> fileNum;
    std::string filename = std::to_string(fileNum);
    fileNumber = filename;
    current_filename = "sorted" + filename + ".txt";
    std::ifstream inputFile(current_filename);
    if (!inputFile.is_open()) {
      std::cout << "\n### sorted" << filename << ".txt does not exist! ###\n\n";
      return;
    }
    hasSimulatedOne = true;
    SimulatedMultiple(inputFile, 1, 2);
    inputFile.close();
  } // end Task2
  void Task3() {
    if (!hasSimulatedOne) {
      std::cout << "### Execute command 2 first! ###\n\n";
      return;
    }
    std::ifstream inputFile(current_filename);
    if (!inputFile.is_open()) {
      std::cout << "\n### " << current_filename << " does not exist! ###\n\n";
      return;
    }

    SimulatedMultiple(inputFile, 2,3);
    inputFile.close();
  } // end Task3
  void Task4() {
    if (!hasSimulatedOne) {
      std::cout << "### Execute command 2 first! ###\n\n";
      return;
    }
    int n;
    while (true) {
      std::cout << "Input the number of queues: ";
      std::cin >> n;
      std::cin.ignore();
      std::cout << "\n";
      if (n >= 1 && n <= 19) {
        break;
      }
      std::cout << "\n### It is NOT in [1,19] ###\n";
    }
    std::ifstream inputFile(current_filename);
    if (!inputFile.is_open()) {
      std::cout << "\n### " << current_filename << " does not exist! ###\n\n";
      return;
    }

    SimulatedMultiple(inputFile, n, 4);
    inputFile.close();
  } // end Task4
 public:
  OrderSystem() {
    orderArray = nullptr;
    orderCount = 0;
    hasSimulatedOne = false;
  }
  ~OrderSystem() {
    if (orderArray) delete[] orderArray;
  }
  bool ExecuteTask(double task) {
    if (task == 0) return false;
    else if (task == 1) {
      Task1();
    } else if (task == 2) {
      Task2();
    } else if (task == 3) {
      std::cout << "\n";
      Task3();
    } else if (task == 4) {
      std::cout << "\n";
      Task4();
    }
    return true;
  }
};
void Introduction() {
  std::cout <<
    "*** (^_^) Data Structure (^o^) ***\n"
    "** Simulate FIFO Queues by SQF ***\n"
    "* 0. Quit                        *\n"
    "* 1. Sort a file                 *\n"
    "* 2. Simulate one FIFO queue     *\n"
    "* 3. Simulate two queues by SQF  *\n"
    "* 4. Simulate some queues by SQF *\n"
    "**********************************\n"
    "Input a command(0, 1, 2, 3, 4): ";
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
      exit(0);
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
  OrderSystem system;
  double task;
  do {
    task = Get_Rational_task_number();
  } while (system.ExecuteTask(task));
  return 0;
}