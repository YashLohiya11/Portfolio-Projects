#ifndef QUEUE_HPP
#define QUEUE_HPP

#include <stdexcept>

// ============================================================
// Queue<T> - FIFO structure backed by a singly linked list
// Enqueue / Dequeue / Front all O(1)
// ============================================================
template <typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(nullptr) {}
    };

    Node* headPtr;
    Node* tailPtr;
    size_t count;

public:
    Queue() : headPtr(nullptr), tailPtr(nullptr), count(0) {}

    ~Queue() {
        while (headPtr) {
            Node* temp = headPtr;
            headPtr = headPtr->next;
            delete temp;
        }
    }

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void enqueue(const T& val) {
        Node* node = new Node(val);
        if (!tailPtr) {
            headPtr = tailPtr = node;
        } else {
            tailPtr->next = node;
            tailPtr = node;
        }
        ++count;
    }

    void dequeue() {
        if (empty()) throw std::underflow_error("Queue::dequeue() called on empty queue");
        Node* temp = headPtr;
        headPtr = headPtr->next;
        if (!headPtr) tailPtr = nullptr;
        delete temp;
        --count;
    }

    T& front() {
        if (empty()) throw std::underflow_error("Queue::front() called on empty queue");
        return headPtr->data;
    }

    const T& front() const {
        if (empty()) throw std::underflow_error("Queue::front() called on empty queue");
        return headPtr->data;
    }

    bool empty() const { return count == 0; }
    size_t size() const { return count; }
};

#endif // QUEUE_HPP
