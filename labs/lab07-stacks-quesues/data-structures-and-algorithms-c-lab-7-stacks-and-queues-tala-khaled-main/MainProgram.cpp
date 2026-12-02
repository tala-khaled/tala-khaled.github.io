/************************************************************
 CMP2003 - Data Structures
 LAB 7 - Stacks and Queues
 ------------------------------------------------------------
 THIS IS THE ONLY FILE YOU EDIT AND SUBMIT.

 Build & run (no other files needed):
     make run
 or  g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main

 ERROR RULES (the tests check them)
   - push / addQueue on a FULL structure: print a message to
     cerr and change nothing
   - pop / deleteQueue on an EMPTY structure: print a message
     to cerr and change nothing (do NOT crash)
   - top / front / back on an EMPTY structure: use assert()
   - every node you remove must be deleted (no memory leaks)
   - no std::stack, std::queue, std::vector or other STL
     containers in your solution
************************************************************/
#include <iostream>
#include <string>
#include <cassert>
#include <stdexcept>
using namespace std;

// ##########################################################
//  PART A - ARRAY STACK
// ##########################################################
template <class Type>
class stackType {
public:
    stackType(int stackSize = 100);
    ~stackType();
    stackType(const stackType&) = delete;              // copying is not part of this lab
    stackType& operator=(const stackType&) = delete;

    void initializeStack();
    bool isEmptyStack() const;
    bool isFullStack() const;
    int  size() const;

    void push(const Type& newItem);     // Q1
    Type top() const;                   // Q2
    void pop();                         // Q2

protected:
    int maxStackSize;    // capacity of the array
    int stackTop;        // number of elements (top element is list[stackTop - 1])
    Type* list;          // the array
};

// ---------- given ----------
template <class Type>
stackType<Type>::stackType(int stackSize) {
    maxStackSize = (stackSize > 0) ? stackSize : 100;
    stackTop = 0;
    list = new Type[maxStackSize];
}
template <class Type>
stackType<Type>::~stackType() { delete[] list; }
template <class Type>
void stackType<Type>::initializeStack() { stackTop = 0; }
template <class Type>
bool stackType<Type>::isEmptyStack() const { return stackTop == 0; }
template <class Type>
bool stackType<Type>::isFullStack() const { return stackTop == maxStackSize; }
template <class Type>
int stackType<Type>::size() const { return stackTop; }

// ----------------------------------------------------------
// Q1 - push  (10 pts)
// ----------------------------------------------------------
template <class Type>
void stackType<Type>::push(const Type& newItem) {
    if (isFullStack()) {
        cerr << "Error: push on a full stack" << endl;
        return;
    }
    list[stackTop] = newItem;
    stackTop++;
}

// ----------------------------------------------------------
// Q2 - top and pop  (15 pts)
// ----------------------------------------------------------
template <class Type>
Type stackType<Type>::top() const {
    assert(!isEmptyStack());
    return list[stackTop - 1];
}

template <class Type>
void stackType<Type>::pop() {
    if (isEmptyStack()) {
        cerr << "Error: pop on an empty stack" << endl;
        return;
    }
    stackTop--;
}


// ##########################################################
//  PART B - LINKED STACK
// ##########################################################
template <class Type>
struct nodeType {
    Type info;
    nodeType<Type>* link;
};

template <class Type>
class linkedStackType {
public:
    linkedStackType();
    ~linkedStackType();
    linkedStackType(const linkedStackType&) = delete;
    linkedStackType& operator=(const linkedStackType&) = delete;

    void initializeStack();             // deletes all nodes
    bool isEmptyStack() const;

    void push(const Type& newItem);     // Q3
    Type top() const;                   // Q3
    void pop();                         // Q3

protected:
    nodeType<Type>* stackTop;           // top node (nullptr = empty)
};

// ---------- given ----------
template <class Type>
linkedStackType<Type>::linkedStackType() { stackTop = nullptr; }
template <class Type>
linkedStackType<Type>::~linkedStackType() { initializeStack(); }
template <class Type>
void linkedStackType<Type>::initializeStack() {
    while (stackTop != nullptr) {
        nodeType<Type>* temp = stackTop;
        stackTop = stackTop->link;
        delete temp;
    }
}
template <class Type>
bool linkedStackType<Type>::isEmptyStack() const { return stackTop == nullptr; }

// ----------------------------------------------------------
// Q3 - linked stack push / top / pop  (15 pts)
// ----------------------------------------------------------
template <class Type>
void linkedStackType<Type>::push(const Type& newItem) {
    nodeType<Type>* newNode = new nodeType<Type>;
    newNode->info = newItem;
    newNode->link = stackTop;
    stackTop = newNode;
}

template <class Type>
Type linkedStackType<Type>::top() const {
    assert(stackTop != nullptr);
    return stackTop->info;
}

template <class Type>
void linkedStackType<Type>::pop() {
    if (stackTop == nullptr) {
        cerr << "Error: pop on an empty stack" << endl;
        return;
    }
    nodeType<Type>* temp = stackTop;
    stackTop = stackTop->link;
    delete temp;
}


// ##########################################################
//  PART C - CIRCULAR ARRAY QUEUE
// ##########################################################
template <class Type>
class queueType {
public:
    queueType(int queueSize = 100);
    ~queueType();
    queueType(const queueType&) = delete;
    queueType& operator=(const queueType&) = delete;

    void initializeQueue();
    bool isEmptyQueue() const;
    bool isFullQueue() const;
    int  size() const;

    void addQueue(const Type& newItem); // Q4  (enqueue)
    Type front() const;                 // Q5
    Type back() const;                  // Q5
    void deleteQueue();                 // Q5  (dequeue)

protected:
    int maxQueueSize;   // capacity of the array
    int count;          // number of elements
    int queueFront;     // index of the first element
    int queueRear;      // index of the last element
    Type* list;         // the array
};

// ---------- given ----------
template <class Type>
queueType<Type>::queueType(int queueSize) {
    maxQueueSize = (queueSize > 0) ? queueSize : 100;
    list = new Type[maxQueueSize];
    initializeQueue();
}
template <class Type>
queueType<Type>::~queueType() { delete[] list; }
template <class Type>
void queueType<Type>::initializeQueue() {
    queueFront = 0;
    queueRear = maxQueueSize - 1;   // so that the first addQueue puts the item at index 0
    count = 0;
}
template <class Type>
bool queueType<Type>::isEmptyQueue() const { return count == 0; }
template <class Type>
bool queueType<Type>::isFullQueue() const { return count == maxQueueSize; }
template <class Type>
int queueType<Type>::size() const { return count; }

// ----------------------------------------------------------
// Q4 - addQueue  (enqueue)  (15 pts)
// ----------------------------------------------------------
template <class Type>
void queueType<Type>::addQueue(const Type& newItem) {
    if (isFullQueue()) {
        cerr << "Error: addQueue on a full queue" << endl;
        return;
    }
    queueRear = (queueRear + 1) % maxQueueSize;
    list[queueRear] = newItem;
    count++;
}

// ----------------------------------------------------------
// Q5 - front / back / deleteQueue  (dequeue)  (15 pts)
// ----------------------------------------------------------
template <class Type>
Type queueType<Type>::front() const {
    assert(!isEmptyQueue());
    return list[queueFront];
}

template <class Type>
Type queueType<Type>::back() const {
    assert(!isEmptyQueue());
    return list[queueRear];
}

template <class Type>
void queueType<Type>::deleteQueue() {
    if (isEmptyQueue()) {
        cerr << "Error: deleteQueue on an empty queue" << endl;
        return;
    }
    queueFront = (queueFront + 1) % maxQueueSize;
    count--;
}


// ##########################################################
//  PART D - LINKED QUEUE
// ##########################################################
template <class Type>
class linkedQueueType {
public:
    linkedQueueType();
    ~linkedQueueType();
    linkedQueueType(const linkedQueueType&) = delete;
    linkedQueueType& operator=(const linkedQueueType&) = delete;

    void initializeQueue();             // deletes all nodes
    bool isEmptyQueue() const;

    void addQueue(const Type& newItem); // Q6  (enqueue)
    void deleteQueue();                 // Q6  (dequeue)
    Type front() const;                 // given
    Type back() const;                  // given

protected:
    nodeType<Type>* queueFront;         // first node (nullptr = empty)
    nodeType<Type>* queueRear;          // last node  (nullptr = empty)
};

// ---------- given ----------
template <class Type>
linkedQueueType<Type>::linkedQueueType() { queueFront = nullptr; queueRear = nullptr; }
template <class Type>
linkedQueueType<Type>::~linkedQueueType() { initializeQueue(); }
template <class Type>
void linkedQueueType<Type>::initializeQueue() {
    while (queueFront != nullptr) {
        nodeType<Type>* temp = queueFront;
        queueFront = queueFront->link;
        delete temp;
    }
    queueRear = nullptr;
}
template <class Type>
bool linkedQueueType<Type>::isEmptyQueue() const { return queueFront == nullptr; }
template <class Type>
Type linkedQueueType<Type>::front() const {
    assert(queueFront != nullptr);
    return queueFront->info;
}
template <class Type>
Type linkedQueueType<Type>::back() const {
    assert(queueRear != nullptr);
    return queueRear->info;
}

// ----------------------------------------------------------
// Q6 - linked queue addQueue / deleteQueue  (15 pts)
// ----------------------------------------------------------
template <class Type>
void linkedQueueType<Type>::addQueue(const Type& newItem) {
    nodeType<Type>* newNode = new nodeType<Type>;
    newNode->info = newItem;
    newNode->link = nullptr;
    if (queueFront == nullptr) {        // empty: new node is front AND rear
        queueFront = newNode;
        queueRear = newNode;
    } else {
        queueRear->link = newNode;
        queueRear = newNode;
    }
}

template <class Type>
void linkedQueueType<Type>::deleteQueue() {
    if (queueFront == nullptr) {
        cerr << "Error: deleteQueue on an empty queue" << endl;
        return;
    }
    nodeType<Type>* temp = queueFront;
    queueFront = queueFront->link;
    delete temp;
    if (queueFront == nullptr)          // queue became empty
        queueRear = nullptr;
}


// ##########################################################
//  PART E - APPLICATION
// ##########################################################

// ----------------------------------------------------------
// Q7 - isBalanced  (15 pts)
// ----------------------------------------------------------
bool isBalanced(const string& text) {
    linkedStackType<char> s;
    for (char c : text) {
        if (c == '(' || c == '[' || c == '{') {
            s.push(c);
        } else if (c == ')' || c == ']' || c == '}') {
            if (s.isEmptyStack()) return false;     // nothing to close
            char open = s.top();
            if ((c == ')' && open != '(') ||
                (c == ']' && open != '[') ||
                (c == '}' && open != '{'))
                return false;                       // wrong partner
            s.pop();
        }
    }
    return s.isEmptyStack();                        // leftovers = not closed
}


// ==========================================================
// EXAMPLE MAIN - try your functions here, add your own tests!
// (the tests compile this file without this main)
// ==========================================================
#ifndef AUTOGRADING
int main() {
    cout << "=== Q1-Q2: array stack ===" << endl;
    try {
        stackType<int> s(5);
        s.push(10);
        s.push(20);
        s.push(30);
        cout << "pushed 10 20 30, size = " << s.size() << endl;      // 3
        cout << "top = " << s.top() << endl;                          // 30
        s.pop();
        cout << "after pop, top = " << s.top() << endl;               // 20
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "\n=== Q3: linked stack ===" << endl;
    try {
        linkedStackType<string> ls;
        ls.push("a");
        ls.push("b");
        ls.push("c");
        cout << "pop order (LIFO): ";
        while (!ls.isEmptyStack()) {
            cout << ls.top() << " ";                                   // c b a
            ls.pop();
        }
        cout << endl;
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "\n=== Q4-Q5: circular queue ===" << endl;
    try {
        queueType<int> q(3);
        q.addQueue(1);
        q.addQueue(2);
        q.addQueue(3);
        cout << "front / back = " << q.front() << " / " << q.back() << endl;    // 1 / 3
        q.deleteQueue();
        q.addQueue(4);                                                // wraps around to index 0
        cout << "after delete + add 4: front / back = "
             << q.front() << " / " << q.back() << endl;               // 2 / 4
        cout << "dequeue order (FIFO): ";
        while (!q.isEmptyQueue()) {
            cout << q.front() << " ";                                  // 2 3 4
            q.deleteQueue();
        }
        cout << endl;
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "\n=== Q6: linked queue ===" << endl;
    try {
        linkedQueueType<int> lq;
        for (int x : {5, 6, 7}) lq.addQueue(x);
        cout << "dequeue order (FIFO): ";
        while (!lq.isEmptyQueue()) {
            cout << lq.front() << " ";                                 // 5 6 7
            lq.deleteQueue();
        }
        cout << endl;
        lq.addQueue(8);                                               // works only if queueRear was reset
        cout << "after emptying + add 8: front / back = "
             << lq.front() << " / " << lq.back() << endl;             // 8 / 8
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "\n=== Q7: isBalanced ===" << endl;
    try {
        for (string t : {"{[()()]}", "if (a[i]) { x(); }", "([)]", "(()", "())"})
            cout << (isBalanced(t) ? "true " : "false") << "  " << t << endl;
        // true, true, false, false, false
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "\n=== DONE ===  (push to GitHub to see your score)" << endl;
    return 0;
}
#endif
