#pragma once

#include "../allowedLib.h"
#include "dynamicArray.h"
#include "similarityPair.h"

class MinHeap
{

private:

    DynamicArray<SimilarityPair> heap;


    int capacity;


    bool isSmaller(const SimilarityPair &first, const SimilarityPair &second)
    {


        if (first.getScore() != second.getScore())
        {


            return first.getScore() < second.getScore();


        }

        return first.getVisitNumber() > second.getVisitNumber();
        

    }

    void swapNodes(int firstIndex, int secondIndex)
    {

        SimilarityPair temp = heap[firstIndex];
        heap[firstIndex] = heap[secondIndex];
        heap[secondIndex] = temp;

    }

    void heapifyUp(int index)
    {

        while (index > 0)
        {

            int parentIndex = (index - 1) / 2;
            if (!isSmaller(heap[index], heap[parentIndex]))
            {

                break;

            }
            swapNodes(index, parentIndex);
            index = parentIndex;

        }

    }

    void heapifyDown(int index)
    {

        int count = heap.size();
        while (true)
        {

            int leftChild = 2 * index + 1;
            int rightChild = 2 * index + 2;
            int smallestIndex = index;
            if (leftChild < count && isSmaller(heap[leftChild], heap[smallestIndex]))
            {

                smallestIndex = leftChild;

            }
            if (rightChild < count && isSmaller(heap[rightChild], heap[smallestIndex]))
            {

                smallestIndex = rightChild;

            }
            if (smallestIndex == index)
            {

                break; // heap property holds

            }
            swapNodes(index, smallestIndex);
            index = smallestIndex;

        }

    }

public:

    MinHeap(int capacity)
    {

        this->capacity = capacity;

    }

    int getSize()
    {

        return heap.size();

    }

    bool isEmpty()
    {

        return heap.isEmpty();

    }

    // false if empty
    bool getMin(SimilarityPair &pair)
    {

        if (heap.isEmpty())
        {

            return false;

        }
        pair = heap[0];
        return true;

    }

    void insert(const SimilarityPair &pair)
    {

        if (capacity <= 0)
        {

            return;

        }
        if (heap.size() < capacity)
        {

            heap.push(pair);
            heapifyUp(heap.size() - 1);

        }
        else if (isSmaller(heap[0], pair))
        {

            heap[0] = pair;
            heapifyDown(0);

        }

    }

    // False if empty
    bool removeMin(SimilarityPair &pair)
    {

        if (heap.isEmpty())
        {

            return false;

        }
        pair = heap[0];
        heap[0] = heap[heap.size() - 1];
        heap.popBack();
        if (!heap.isEmpty())
        {

            heapifyDown(0);

        }
        return true;

    }

    // Empties the heap into result, largest first (equal scores in visit order)
    void getDescending(DynamicArray<SimilarityPair> &result)
    {

        DynamicArray<SimilarityPair> ascending;
        SimilarityPair pair;
        while (removeMin(pair))
        {

            ascending.push(pair);

        }
        for (int index = ascending.size() - 1; index >= 0; index--)
        {

            result.push(ascending[index]);

        }

    }

};
