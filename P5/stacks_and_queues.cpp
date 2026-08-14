#include <iostream>
#include <string>

using namespace std;

struct Node {
  Node *next = nullptr;
  int value;
};

struct StrNode {
  StrNode *next = nullptr;
  string value;
};

struct Stack {
  Node *top = nullptr;

  // Number of nodes currently in the chain. push and pop are the only methods
  // that change the chain, so keeping this up to date there is enough.
  int size = 0;

  void push(int value) {
    Node *new_node = new Node;
    new_node->value = value;
    new_node->next = top;
    top = new_node;
    size = size + 1;
  }

  int peek() {
    if (top == nullptr) {
      throw "Stack is empty";
    }
    return top->value;
  }

  int pop() {
    if (top == nullptr) {
      throw "Stack is empty";
    }
    int result = top->value;
    Node *new_top = top->next;
    delete top;
    top = new_top;
    size = size - 1;
    return result;
  }

  // TASK 1
  // Time complexity: O(1). It reads one variable and never looks at the chain,
  // so the number of items on the stack makes no difference. Counting the nodes
  // here instead would follow every link and be O(n).
  int current_size() {
    return size;
  }
};

struct LinkedQueue {
  // TASK 2
  // front is the end items leave from, rear is the end they arrive at. Both
  // ends are needed: with only front, enqueue would have to follow every link
  // to find the last node, which is O(n) instead of O(1).
  StrNode *front = nullptr;
  StrNode *rear = nullptr;

  // Time complexity: O(1). The new node is joined straight onto rear.
  void enqueue(string item) {
    StrNode *new_node = new StrNode;
    new_node->value = item;

    if (is_empty()) {
      // First item, so it is both the front and the rear of the queue.
      front = new_node;
    } else {
      rear->next = new_node;
    }

    rear = new_node;
  }

  // Time complexity: O(1). Only the front node is touched.
  string dequeue() {
    if (is_empty()) {
      throw "Queue is empty";
    }

    string result = front->value;
    StrNode *new_front = front->next;
    delete front;
    front = new_front;

    // The queue is now empty, so rear is still pointing at the deleted node.
    if (front == nullptr) {
      rear = nullptr;
    }

    return result;
  }

  string peek() {
    if (is_empty()) {
      throw "Queue is empty";
    }
    return front->value;
  }

  bool is_empty() {
    return front == nullptr;
  }
};

int main() {
  Stack stack;
  LinkedQueue queue;

  string menu = "1. Push a value onto the stack\n2. Pop the top value off the stack\n3. Peek at "
                "the top of the stack\n4. Enqueue a value into the queue\n5. Dequeue the front "
                "value from the queue\n6. Peek at the front of the queue\n7. See the current "
                "stack size\n8. See the menu again\n9. Quit";

  cout << menu << endl;
  int command = 0;
  cout << "Enter command (1-9):" << endl;
  cin >> command;

  while (command != 9) {
    // The stack/queue methods throw when they are empty, so we wrap
    // each action in a try/catch and report the error instead of crashing.
    try {
      if (command == 1) {
        cout << "Enter the value to push:" << endl;
        int value;
        cin >> value;
        stack.push(value);
      } else if (command == 2) {
        cout << "Popped: " << stack.pop() << endl;
      } else if (command == 3) {
        cout << "Top of stack: " << stack.peek() << endl;
      } else if (command == 4) {
        cout << "Enter the value to enqueue:" << endl;
        string value;
        cin >> value;
        queue.enqueue(value);
      } else if (command == 5) {
        cout << "Dequeued: " << queue.dequeue() << endl;
      } else if (command == 6) {
        cout << "Front of queue: " << queue.peek() << endl;
      } else if (command == 7) {
        cout << "Stack size: " << stack.current_size() << endl;
      } else if (command == 8) {
        cout << menu << endl;
      } else {
        cout << "Unknown command." << endl;
      }
    } catch (const char *error) {
      cout << "Error: " << error << endl;
    }

    cout << "Enter command (1-9):" << endl;
    cin >> command;
  }

  return 0;
}
