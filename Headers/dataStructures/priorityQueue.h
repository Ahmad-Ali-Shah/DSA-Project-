#pragma once
#include "../allowedLib.h"

// overloaded function to find out the priorities
template <typename T>
int extractItemPriority(const T& item)
{

    return static_cast<int>(item);

}

template <class Type>
class priorityQueueType
{

private:

    Type* array;

    int maxSize;

    int count;

    int itemPriority(const Type& item) const
    {

        return extractItemPriority(item);

    }

public:

    /////////////////////////////

    // constructor

    ////////////////////////////

    priorityQueueType(int queueSize = 100)
    {

        if (queueSize <= 0)
            queueSize = 100;

        maxSize = queueSize;

        count = 0;

        array = new Type[maxSize];

    }

    /////////////////////////////////////////

    // Destructor

    //////////////////////////////

    ~priorityQueueType()
    {

        delete[] array;

        array = nullptr;

    }

    ///////////////////////////////

    // copy constructor

    ////////////////////////

    priorityQueueType(const priorityQueueType<Type>& other)
    {

        maxSize = other.maxSize;

        count = other.count;

        array = new Type[maxSize];

        for (int index = 0; index < count; index++)
        {

            array[index] = other.array[index];

        }

    }

    ///////////////////////////////////////////

    // Equal Operator

    ///////////////////////////////////

    priorityQueueType<Type>& operator=(const priorityQueueType<Type>& other)
    {

        if (this != &other)
        {

            delete[] array;

            maxSize = other.maxSize;

            count = other.count;

            array = new Type[maxSize];

            for (int index = 0; index < count; index++)
            {

                array[index] = other.array[index];

            }

        }

        return *this;

    }

    void initializeQueue()
    {

        count = 0;

    }

    bool isEmptyQueue() const
    {

        return count == 0;

    }

    bool isFullQueue() const
    {

        return count == maxSize;

    }

    int size() const
    {

        return count;

    }

    int capacity() const
    {

        return maxSize;

    }

    Type getAt(int index) const
    {

        if (index < 0 || index >= count)
            return Type();

        return array[index];

    }

    ///////////////////////////////////////

    // I chose unordered queue

    /////////////////////////////

    void addQueue(const Type& item)
    {

        if (isFullQueue())
        {

            // dynamic resize

            int newSize = maxSize * 2;

            Type* newArray = new Type[newSize];

            for (int index = 0; index < count; index++)
            {

                newArray[index] = array[index];

            }

            delete[] array;

            array = newArray;

            maxSize = newSize;

        }

        array[count++] = item;

    }

    // for delete helping to find best index having highest priority
    int findBestIndex() const
    {

        if (count == 0)
            return -1;

        int bestIndex = 0;

        for (int index = 1; index < count; index++)
        {

            int currentPriority = itemPriority(array[index]);

            int bestPriority = itemPriority(array[bestIndex]);

            if (currentPriority < bestPriority)
            {

                bestIndex = index;

            }

        }

        return bestIndex;

    }

    Type front() const
    {

        if (isEmptyQueue())
        {

            return Type();

        }
        int bestIndex = findBestIndex(); // front returns the best priority value

        return array[bestIndex];

    }

    void deleteQueue()
    {

        if (isEmptyQueue())
        {

            return;

        }

        int bestIndex = findBestIndex();

        for (int index = bestIndex + 1; index < count; index++)
        {

            array[index - 1] = array[index];

        }

        count--;

    }

    void print() const
    {

        if (isEmptyQueue())
        {

            cout << "[Empty Queue]\n";

            return;

        }

        for (int index = 0; index < count; index++)
        {

            cout << "[Pri: " << itemPriority(array[index]) << "] ";

        }

        cout << "\n";

    }

};
