/************************************************************
 CMP2003 - Data Structures
 LAB 5 - Linked List  (linkedListType)
 ------------------------------------------------------------
 THIS IS THE ONLY FILE YOU EDIT AND SUBMIT.

 Build & run (no other files needed):
     make run
 or  g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main

 Check your score any time with:  make grade

 YOUR TASKS  (edit ONLY the 8 functions marked TODO below)
   Task 1 - insertFirst / insertLast         15 pts
   Task 2 - insertAt(int index, item)        15 pts
   Task 3 - removeAt(int index)              20 pts
   Task 4 - removeAll(const Type& item)      20 pts
   Task 5 - deep copy: copyList / operator=  15 pts
   Task 6 - reverse()                        15 pts
************************************************************/
#include <iostream>
#include <cassert>
#include <stdexcept>
using namespace std;

// ==========================================================
// NODE  (given)
// ==========================================================
template <class Type>
struct nodeType {
    Type info;               // the data
    nodeType<Type>* link;    // pointer to the next node (nullptr = end)
};

// ==========================================================
// CLASS
// ==========================================================
template <class Type>
class linkedListType {
public:
    // ---------- given (already working) ----------
    linkedListType();
    linkedListType(const linkedListType<Type>& otherList);   // deep copy
    ~linkedListType();

    void initializeList();
    bool isEmptyList() const;
    int  length() const;
    void print() const;
    void destroyList();
    Type front() const;
    Type back() const;
    bool search(const Type& searchItem) const;
    void deleteNode(const Type& deleteItem);

    // ---------- YOUR TASKS ----------
    void insertFirst(const Type& newItem);            // Task 1
    void insertLast(const Type& newItem);             // Task 1
    void insertAt(int index, const Type& newItem);    // Task 2
    void removeAt(int index);                         // Task 3
    int  removeAll(const Type& item);                 // Task 4
    const linkedListType<Type>& operator=(const linkedListType<Type>& otherList);   // Task 5
    void reverse();                                   // Task 6

protected:
    void copyList(const linkedListType<Type>& otherList);   // Task 5

    int count;                 // number of nodes
    nodeType<Type>* first;     // pointer to the first node
    nodeType<Type>* last;      // pointer to the last node
};

// ==========================================================
// PROVIDED IMPLEMENTATIONS (already working - do not change)
// ==========================================================
template <class Type>
linkedListType<Type>::linkedListType() {
    first = nullptr;
    last = nullptr;
    count = 0;
}

template <class Type>
linkedListType<Type>::linkedListType(const linkedListType<Type>& otherList) {
    first = nullptr;
    last = nullptr;
    count = 0;
    copyList(otherList);                       // your Task 5
}

template <class Type>
linkedListType<Type>::~linkedListType() {
    destroyList();
}

template <class Type>
void linkedListType<Type>::initializeList() {
    destroyList();
}

template <class Type>
bool linkedListType<Type>::isEmptyList() const {
    return first == nullptr;
}

template <class Type>
int linkedListType<Type>::length() const {
    return count;
}

template <class Type>
void linkedListType<Type>::print() const {
    for (nodeType<Type>* cur = first; cur != nullptr; cur = cur->link)
        cout << cur->info << " ";
}

template <class Type>
void linkedListType<Type>::destroyList() {
    while (first != nullptr) {
        nodeType<Type>* temp = first;
        first = first->link;
        delete temp;
    }
    last = nullptr;
    count = 0;
}

template <class Type>
Type linkedListType<Type>::front() const {
    assert(first != nullptr);
    return first->info;
}

template <class Type>
Type linkedListType<Type>::back() const {
    assert(last != nullptr);
    return last->info;
}

template <class Type>
bool linkedListType<Type>::search(const Type& searchItem) const {
    for (nodeType<Type>* cur = first; cur != nullptr; cur = cur->link)
        if (cur->info == searchItem)
            return true;
    return false;
}

template <class Type>
void linkedListType<Type>::deleteNode(const Type& deleteItem) {
    if (first == nullptr) {
        cerr << "Cannot delete from an empty list." << endl;
        return;
    }
    if (first->info == deleteItem) {              // delete the first node
        nodeType<Type>* current = first;
        first = first->link;
        if (first == nullptr)
            last = nullptr;
        delete current;
        count--;
        return;
    }
    nodeType<Type>* trailCurrent = first;         // node before current
    nodeType<Type>* current = first->link;
    while (current != nullptr && !(current->info == deleteItem)) {
        trailCurrent = current;
        current = current->link;
    }
    if (current == nullptr) {
        cerr << "The item to be deleted is not in the list." << endl;
        return;
    }
    trailCurrent->link = current->link;
    if (current == last)
        last = trailCurrent;
    delete current;
    count--;
}

// ==========================================================
// YOUR WORK STARTS HERE
// ==========================================================

// Task 1a - insertFirst
template <class Type>
void linkedListType<Type>::insertFirst(const Type& newItem) {
    nodeType<Type>* newNode = new nodeType<Type>;
    newNode->info = newItem;
    newNode->link = first;
    first = newNode;
    if (last == nullptr)          // list was empty
        last = newNode;
    count++;
}

// Task 1b - insertLast (O(1), uses `last`)
template <class Type>
void linkedListType<Type>::insertLast(const Type& newItem) {
    nodeType<Type>* newNode = new nodeType<Type>;
    newNode->info = newItem;
    newNode->link = nullptr;
    if (first == nullptr) {       // empty list
        first = last = newNode;
    } else {
        last->link = newNode;
        last = newNode;
    }
    count++;
}

// Task 2 - insertAt
template <class Type>
void linkedListType<Type>::insertAt(int index, const Type& newItem) {
    if (index < 0 || index > count) {
        cerr << "insertAt: invalid index " << index << endl;
        return;
    }
    if (index == 0) {
        insertFirst(newItem);
        return;
    }
    if (index == count) {
        insertLast(newItem);
        return;
    }

    nodeType<Type>* prev = first;
    for (int i = 0; i < index - 1; i++)       // stop at the node before the position
        prev = prev->link;

    nodeType<Type>* newNode = new nodeType<Type>;
    newNode->info = newItem;
    newNode->link = prev->link;
    prev->link = newNode;
    count++;
}

// Task 3 - removeAt
template <class Type>
void linkedListType<Type>::removeAt(int index) {
    if (index < 0 || index >= count) {
        cerr << "removeAt: invalid index " << index << endl;
        return;
    }
    if (index == 0) {
        nodeType<Type>* temp = first;
        first = first->link;
        if (first == nullptr)                 // removed the only node
            last = nullptr;
        delete temp;
        count--;
        return;
    }

    nodeType<Type>* prev = first;
    for (int i = 0; i < index - 1; i++)       // node before the one to remove
        prev = prev->link;

    nodeType<Type>* cur = prev->link;
    prev->link = cur->link;
    if (cur == last)                          // removed the last node
        last = prev;
    delete cur;
    count--;
}

// Task 4 - removeAll (one pass, O(n))
template <class Type>
int linkedListType<Type>::removeAll(const Type& item) {
    int removed = 0;

    // 1) remove matches at the front
    while (first != nullptr && first->info == item) {
        nodeType<Type>* temp = first;
        first = first->link;
        delete temp;
        removed++;
    }
    if (first == nullptr) {                   // everything was removed
        last = nullptr;
        count = 0;
        return removed;
    }

    // 2) first does not match; walk with prev and look at prev->link
    nodeType<Type>* prev = first;
    while (prev->link != nullptr) {
        if (prev->link->info == item) {
            nodeType<Type>* cur = prev->link;
            prev->link = cur->link;
            delete cur;
            removed++;                        // do NOT advance prev
        } else {
            prev = prev->link;
        }
    }
    last = prev;                              // prev is the final node here
    count -= removed;
    return removed;
}

// Task 5a - copyList (deep copy helper; this list is empty when called)
template <class Type>
void linkedListType<Type>::copyList(const linkedListType<Type>& otherList) {
    for (nodeType<Type>* cur = otherList.first; cur != nullptr; cur = cur->link)
        insertLast(cur->info);
}

// Task 5b - operator= (deep copy)
template <class Type>
const linkedListType<Type>& linkedListType<Type>::operator=(const linkedListType<Type>& otherList) {
    if (this != &otherList) {                 // self-assignment check
        destroyList();                        // free the old nodes
        copyList(otherList);                  // copy into new nodes
    }
    return *this;                             // so c = b = a; works
}

// Task 6 - reverse (iterative, in place)
template <class Type>
void linkedListType<Type>::reverse() {
    nodeType<Type>* prev = nullptr;
    nodeType<Type>* current = first;
    last = first;                             // old first becomes last
    while (current != nullptr) {
        nodeType<Type>* next = current->link;
        current->link = prev;                 // turn the arrow around
        prev = current;
        current = next;
    }
    first = prev;                             // old last becomes first
}

// ==========================================================
// YOUR WORK ENDS HERE
// ==========================================================

// ==========================================================
// EXAMPLE MAIN (the autograder compiles this file without it)
// ==========================================================
#ifndef AUTOGRADING

template <class Type>
void show(const char* label, const linkedListType<Type>& list) {
    cout << label << "{ ";
    list.print();
    cout << "}  (size " << list.length() << ")" << endl;
}

int main() {
    // ---------------- Task 1 ----------------
    cout << "=== Task 1: insertFirst / insertLast ===" << endl;
    try {
        linkedListType<int> z;
        z.insertLast(20);
        z.insertLast(30);
        z.insertFirst(10);
        show("20, 30, then 10 : ", z);        // { 10 20 30 }
        cout << "front / back    : " << z.front() << " / " << z.back() << endl;   // 10 / 30
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    // ---------------- Task 2 ----------------
    cout << "\n=== Task 2: insertAt ===" << endl;
    try {
        linkedListType<int> a;
        for (int x : {10, 20, 30}) a.insertLast(x);
        show("before          : ", a);
        a.insertAt(1, 99);
        show("insertAt(1, 99) : ", a);        // { 10 99 20 30 }
        a.insertAt(0, 5);
        show("insertAt(0, 5)  : ", a);        // { 5 10 99 20 30 }
        a.insertAt(5, 77);
        show("insertAt(5, 77) : ", a);        // { 5 10 99 20 30 77 }
        cout << "back()          : " << a.back() << endl;   // 77
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    // ---------------- Task 3 ----------------
    cout << "\n=== Task 3: removeAt ===" << endl;
    try {
        linkedListType<int> b;
        for (int x : {10, 20, 30, 40}) b.insertLast(x);
        show("before          : ", b);
        b.removeAt(1);
        show("removeAt(1)     : ", b);        // { 10 30 40 }
        b.removeAt(2);
        show("removeAt(2)     : ", b);        // { 10 30 }
        b.insertLast(99);
        show("insertLast(99)  : ", b);        // { 10 30 99 }
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    // ---------------- Task 4 ----------------
    cout << "\n=== Task 4: removeAll ===" << endl;
    try {
        linkedListType<int> c;
        for (int x : {7, 5, 7, 7, 3, 7}) c.insertLast(x);
        show("before          : ", c);
        int removed = c.removeAll(7);
        show("removeAll(7)    : ", c);        // { 5 3 }
        cout << "removed         : " << removed << endl;   // 4
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    // ---------------- Task 5 ----------------
    cout << "\n=== Task 5: deep copy ===" << endl;
    try {
        linkedListType<int> original;
        for (int x : {1, 2, 3}) original.insertLast(x);
        linkedListType<int> copy1(original);
        linkedListType<int> copy2;
        copy2.insertLast(100);
        copy2 = original;
        copy1.insertLast(4);
        copy2.insertFirst(0);
        original = original;                           // self-assignment
        show("original        : ", original);           // { 1 2 3 }
        show("copy1 + 4       : ", copy1);              // { 1 2 3 4 }
        show("0 + copy2       : ", copy2);              // { 0 1 2 3 }
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    // ---------------- Task 6 ----------------
    cout << "\n=== Task 6: reverse ===" << endl;
    try {
        linkedListType<int> d;
        for (int x : {1, 2, 3, 4, 5}) d.insertLast(x);
        show("before          : ", d);
        d.reverse();
        show("reverse()       : ", d);        // { 5 4 3 2 1 }
        cout << "front / back    : " << d.front() << " / " << d.back() << endl;   // 5 / 1
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "\n=== DONE ===  (run 'make grade' to see your score)" << endl;
    return 0;
}
#endif
