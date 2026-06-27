#ifndef PRI_QUEUE_H
#define PRI_QUEUE_H

#include <iostream>
using namespace std;

#include "priNode.h"

//This class implements the priority queue as a sorted list (Linked List)
//The item with highest priority is at the front of the queue
template <typename T>
class priQueue
{
private:
    priNode<T>* head;
    int count;

public:
    priQueue() : head(nullptr), count(0) {}

    ~priQueue() {
        T tmp;
        while (dequeue(tmp));
    }

    //insert the new node in its correct position according to its priority
    bool enqueue(const T& data, int priority) {
        priNode<T>* newNode = new priNode<T>(data, priority);

        if (head == nullptr || priority > head->getPri()) {
            newNode->setNext(head);
            head = newNode;
        } else {
            priNode<T>* current = head;        
            while (current->getNext() && priority <= current->getNext()->getPri()) {
                current = current->getNext();
            }
            newNode->setNext(current->getNext());
            current->setNext(newNode);
        }
        count++;
        return true;
    }

    // Dequeue with priority parameter (original interface)
    bool dequeue(T& topEntry, int& pri) {
        if (isEmpty())
            return false;

        topEntry = head->getItem(pri);
        priNode<T>* temp = head;
        head = head->getNext();
        delete temp;
        count--;
        return true;
    }

    // Dequeue without priority parameter (for compatibility)
    bool dequeue(T& topEntry) {
        int pri;
        return dequeue(topEntry, pri);
    }

    bool peek(T& topEntry, int& pri) {
        if (isEmpty())
            return false;

        topEntry = head->getItem(pri);
        return true;
    }

    // Peek without priority parameter (for compatibility)
    bool peek(T& topEntry) {
        int pri;
        return peek(topEntry, pri);
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int getCount() const {
        return count;
    }

    void print() const {
        if (isEmpty()) {
            cout << "Priority Queue is empty" << endl;
            return;
        }

        priNode<T>* current = head;
        cout << "PriQueue contents (" << count << " items, by priority): ";
        while (current != nullptr) {
            int pri;
            T item = current->getItem(pri);
            cout << "[" << item << ",P:" << pri << "] ";
            current = current->getNext();
        }
        cout << endl;
    }
};

#endif
