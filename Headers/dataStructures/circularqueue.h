#pragma once

#include "../allowedLib.h"

template <class T>
class circularqueue
{

private:

    int itemCount;

    int capacity;

    int front;

    int rear;

    T *elements;

    void growarray()
    {

        int newCapacity = capacity * 2;
        T *array = new T[newCapacity];

        try
        {

            for (int index = 0; index < itemCount; index++)
            {

                array[index] = get(index);

            }

        }
        catch (...)
        {

            delete[] array;
            throw;

        }

        delete[] elements;
        elements = array;
        capacity = newCapacity;
        front = 0;
        rear = itemCount;

    }

    template <class U>
    void swapvalue(U &firstValue, U &secondValue)
    {

        U old = firstValue;
        firstValue = secondValue;
        secondValue = old;

    }

public:

    circularqueue()
    {

        this->itemCount = 0;
        this->capacity = 4;
        this->front = 0;
        this->rear = 0;
        this->elements = new T[this->capacity];

    }

    ~circularqueue()
    {

        delete[] elements;

    }

    circularqueue(const circularqueue &) = delete;

    circularqueue &operator=(const circularqueue &) = delete;

    void swap(circularqueue &other)
    {

        swapvalue(elements, other.elements);
        swapvalue(itemCount, other.itemCount);
        swapvalue(capacity, other.capacity);
        swapvalue(front, other.front);
        swapvalue(rear, other.rear);

    }

    bool isempty() const
    {

        return itemCount == 0;

    }

    bool isfull() const
    {

        return itemCount == capacity;

    }

    int size() const
    {

        return itemCount;

    }

    const T &get(int value) const
    {

        return elements[(front + value) % capacity];

    }

    void push(T value)
    {

        if (isfull())
        {

            growarray();

        }

        elements[rear] = value;
        rear = (rear + 1) % capacity;
        itemCount++;

    }

    bool pop(T &value)
    {

        if (isempty())
        {

            return false;

        }

        value = elements[front];
        front = (front + 1) % capacity;
        itemCount--;
        return true;

    }

    T &prepareBack()
    {

        if (isfull())
        {

            growarray();

        }

        return elements[rear];

    }

    void commitBack()
    {

        rear = (rear + 1) % capacity;
        itemCount++;

    }

};
