#pragma once
#include "queue.h"

// adapter pattern for queue
template <typename ElementType>
class QueueAdapter {
private:
    queueType<ElementType> underlyingQueue;

public:
    // constructor
    QueueAdapter(int initialCapacity = 64) : underlyingQueue(initialCapacity) {}

    // enqueue element to back
    void enqueue(const ElementType& item) {
        underlyingQueue.addQueue(item);
    }

    // dequeue element from front
    ElementType dequeue() {
        ElementType frontElement = underlyingQueue.front();
        underlyingQueue.deleteQueue();
        return frontElement;
    }

    // inspect front element
    ElementType peek() const {
        return underlyingQueue.front();
    }

    // check if queue is empty
    bool isEmpty() const {
        return underlyingQueue.isEmptyQueue();
    }

    // get total element count
    int getSize() const {
        return underlyingQueue.size();
    }

    // clear queue
    void clear() {
        underlyingQueue.initializeQueue();
    }
};
