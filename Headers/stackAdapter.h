#pragma once
#include "stack.h"

// adapter pattern for stack
template <typename ElementType>
class StackAdapter {
private:
    stackType<ElementType> underlyingStack;

public:
    // constructor
    StackAdapter(int initialCapacity = 64) : underlyingStack(initialCapacity) {}

    // push element onto top
    void push(const ElementType& item) {
        underlyingStack.push(item);
    }

    // pop element from top
    ElementType pop() {
        ElementType topElement = underlyingStack.top();
        underlyingStack.pop();
        return topElement;
    }

    // inspect top element
    ElementType peek() const {
        return underlyingStack.top();
    }

    // check if stack is empty
    bool isEmpty() const {
        return underlyingStack.isEmptyStack();
    }

    // get total element count
    int getSize() const {
        return underlyingStack.size();
    }

    // clear stack
    void clear() {
        underlyingStack.initializeStack();
    }
};
