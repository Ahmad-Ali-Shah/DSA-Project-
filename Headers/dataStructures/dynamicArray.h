#pragma once

#include "../allowedLib.h"

template <class T>
class DynamicArray
{

private:

    T *data;

    int count;

    int capacity;

    void resize()
    {

        int newCapacity = this->capacity * 2;


        T *newData = new T[newCapacity];


        for (int leftIndex = 0; leftIndex < this->count; leftIndex++)
        {

            newData[leftIndex] = this->data[leftIndex];

        }

        delete[] this->data;

        this->data = newData;

        this->capacity = newCapacity;

    }

    // merge sort helpers


    string toLowerString(string inputText) const
    {

        for (int leftIndex = 0; leftIndex < static_cast<int>(inputText.length()); leftIndex++)
        {

            inputText[leftIndex] = tolower(inputText[leftIndex]);

        }
        return inputText;

    }


    // for handling integer values edge cases
    

    string toLowerString(int numberValue) const
    {

        return to_string(numberValue); // convert integer to string

    }


    string getExtension(int) const
    {

        return ""; // no extension in string

    }


    // For .txt identification

    
    string getExtension(string inputText) const
    {

        int dotIndex = -1;

        for (int leftIndex = 0; leftIndex < static_cast<int>(inputText.length()); leftIndex++)
        {

            if (inputText[leftIndex] == '.')
            {

                dotIndex = leftIndex;

            }

        }

        if (dotIndex == -1)
        {

            return ""; // no dot

        }

        return inputText.substr(dotIndex, inputText.length() - dotIndex); // return the extension type

    }

    // 1. MERGE SORT BY NAME

    void mergeByName(DynamicArray<T> &input, int left, int mid, int right, bool ascending)
    {

        // size of left and right array

        int leftCount = mid - left + 1;

        int rightCount = right - mid;

        // left and right array

        T *leftArray = new T[leftCount];

        T *rightArray = new T[rightCount];

        // copy all left element of input to left arr from mid

        for (int leftIndex = 0; leftIndex < leftCount; leftIndex++)

            leftArray[leftIndex] = input[left + leftIndex];

        // copy all right from mid

        for (int rightIndex = 0; rightIndex < rightCount; rightIndex++)

            rightArray[rightIndex] = input[mid + 1 + rightIndex];

        int leftIndex = 0, rightIndex = 0, mergedIndex = left;

        while (leftIndex < leftCount && rightIndex < rightCount)
        {

            string leftName = this->toLowerString(leftArray[leftIndex]);

            string rightName = this->toLowerString(rightArray[rightIndex]);

            // only that line change its about what data to pick up

            bool pickLeft = ascending ? (leftName <= rightName) : (leftName >= rightName);

            // simply append the picked up data to the input array

            if (pickLeft)
            {

                input[mergedIndex] = leftArray[leftIndex];

                mergedIndex++;

                leftIndex++;

            }

            else
            {

                input[mergedIndex] = rightArray[rightIndex];

                mergedIndex++;

                rightIndex++;

            }

        }

        // for the left overs

        while (leftIndex < leftCount)

            input[mergedIndex++] = leftArray[leftIndex++];

        while (rightIndex < rightCount)

            input[mergedIndex++] = rightArray[rightIndex++];

        delete[] leftArray;

        delete[] rightArray;

    }

    void mergeSortByName(DynamicArray<T> &input, int left, int right, bool ascending)
    {

        if (left >= right)

            return;

        int mid = left + (right - left) / 2;

        this->mergeSortByName(input, left, mid, ascending); // left half

        this->mergeSortByName(input, mid + 1, right, ascending); // right half

        this->mergeByName(input, left, mid, right, ascending);

    }

    // 2. MERGE SORT BY EXTENSION

    void mergeByExtension(DynamicArray<T> &input, int left, int mid, int right, bool ascending)
    {

        // size of left and right array

        int leftCount = mid - left + 1;

        int rightCount = right - mid;

        // left and right array

        T *leftArray = new T[leftCount];

        T *rightArray = new T[rightCount];

        // copy left and right element

        for (int leftIndex = 0; leftIndex < leftCount; leftIndex++)

            leftArray[leftIndex] = input[left + leftIndex];

        for (int rightIndex = 0; rightIndex < rightCount; rightIndex++)

            rightArray[rightIndex] = input[mid + 1 + rightIndex];

        int leftIndex = 0, rightIndex = 0, mergedIndex = left;

        while (leftIndex < leftCount && rightIndex < rightCount)
        {

            string leftExtension = this->toLowerString(this->getExtension(leftArray[leftIndex]));

            string rightExtension = this->toLowerString(this->getExtension(rightArray[rightIndex]));

            bool pickLeft = ascending ? (leftExtension <= rightExtension) : (leftExtension >= rightExtension);

            if (pickLeft)
            {

                input[mergedIndex++] = leftArray[leftIndex++];

            }

            else
            {

                input[mergedIndex++] = rightArray[rightIndex++];

            }

        }

        while (leftIndex < leftCount)

            input[mergedIndex++] = leftArray[leftIndex++];

        while (rightIndex < rightCount)

            input[mergedIndex++] = rightArray[rightIndex++];

        delete[] leftArray;

        delete[] rightArray;

    }

    void mergeSortByExtension(DynamicArray<T> &input, int left, int right, bool ascending)
    {

        if (left >= right)

            return;

        int mid = left + (right - left) / 2;

        this->mergeSortByExtension(input, left, mid, ascending);

        this->mergeSortByExtension(input, mid + 1, right, ascending);

        this->mergeByExtension(input, left, mid, right, ascending);

    }

    // 3. MERGE SORT BY SIZE

    void mergeBySize(DynamicArray<T> &input, int left, int mid, int right, bool ascending)
    {

        int leftCount = mid - left + 1;

        int rightCount = right - mid;

        T *leftArray = new T[leftCount];

        T *rightArray = new T[rightCount];

        for (int leftIndex = 0; leftIndex < leftCount; leftIndex++)

            leftArray[leftIndex] = input[left + leftIndex];

        for (int rightIndex = 0; rightIndex < rightCount; rightIndex++)

            rightArray[rightIndex] = input[mid + 1 + rightIndex];

        int leftIndex = 0, rightIndex = 0, mergedIndex = left;

        while (leftIndex < leftCount && rightIndex < rightCount)
        {

            T leftSize = leftArray[leftIndex];

            T rightSize = rightArray[rightIndex];

            bool pickLeft = ascending ? (leftSize <= rightSize) : (leftSize >= rightSize);

            if (pickLeft)
            {

                input[mergedIndex++] = leftArray[leftIndex++];

            }

            else
            {

                input[mergedIndex++] = rightArray[rightIndex++];

            }

        }

        while (leftIndex < leftCount)
            input[mergedIndex++] = leftArray[leftIndex++];

        while (rightIndex < rightCount)
            input[mergedIndex++] = rightArray[rightIndex++];

        delete[] leftArray;

        delete[] rightArray;

    }

    void mergeSortBySize(DynamicArray<T> &input, int left, int right, bool ascending)
    {

        if (left >= right)

            return;

        int mid = left + (right - left) / 2;

        this->mergeSortBySize(input, left, mid, ascending);

        this->mergeSortBySize(input, mid + 1, right, ascending);

        this->mergeBySize(input, left, mid, right, ascending);

    }

    void mergeSortedArraysBySizes(DynamicArray<T> &input, DynamicArray<int> &sizes, int left, int mid, int right, bool ascending)
    {

        // HERE WE ARE SORTING ARRAY OF INPUT ON THE BASIS OF SIZES

        int leftCount = mid - left + 1;

        int rightCount = right - mid;

        T *leftArray = new T[leftCount];

        T *rightArray = new T[rightCount];

        int *leftSizes = new int[leftCount];

        int *rightSizes = new int[rightCount];

        for (int leftIndex = 0; leftIndex < leftCount; leftIndex++)
        {

            leftArray[leftIndex] = input[left + leftIndex];

            leftSizes[leftIndex] = sizes[left + leftIndex];

        }

        for (int rightIndex = 0; rightIndex < rightCount; rightIndex++)
        {

            rightArray[rightIndex] = input[mid + 1 + rightIndex];

            rightSizes[rightIndex] = sizes[mid + 1 + rightIndex];

        }

        int leftIndex = 0, rightIndex = 0, mergedIndex = left;

        while (leftIndex < leftCount && rightIndex < rightCount)
        {

            int leftSize = leftSizes[leftIndex];

            int rightSize = rightSizes[rightIndex];

            bool pickLeft = ascending ? (leftSize <= rightSize) : (leftSize >= rightSize);

            if (pickLeft)
            {

                input[mergedIndex] = leftArray[leftIndex];

                sizes[mergedIndex] = leftSizes[leftIndex];

                leftIndex++;

                mergedIndex++;

            }
            else
            {

                input[mergedIndex] = rightArray[rightIndex];

                sizes[mergedIndex] = rightSizes[rightIndex];

                rightIndex++;

                mergedIndex++;

            }

        }

        while (leftIndex < leftCount)
        {

            input[mergedIndex] = leftArray[leftIndex];

            sizes[mergedIndex] = leftSizes[leftIndex];

            leftIndex++;

            mergedIndex++;

        }

        while (rightIndex < rightCount)
        {

            input[mergedIndex] = rightArray[rightIndex];

            sizes[mergedIndex] = rightSizes[rightIndex];

            rightIndex++;

            mergedIndex++;

        }

        delete[] leftArray;

        delete[] rightArray;

        delete[] leftSizes;

        delete[] rightSizes;

    }

    void mergeSortBySizes(DynamicArray<T> &input, DynamicArray<int> &sizes, int left, int right, bool ascending)
    {

        if (left >= right)
            return;

        int mid = left + (right - left) / 2;

        this->mergeSortBySizes(input, sizes, left, mid, ascending);

        this->mergeSortBySizes(input, sizes, mid + 1, right, ascending);

        this->mergeSortedArraysBySizes(input, sizes, left, mid, right, ascending);

    }

public:

    DynamicArray()
    {

        this->count = 0;

        this->capacity = 4;

        this->data = new T[this->capacity];

    }

    DynamicArray(int size)
    {

        this->capacity = size;

        this->count = 0;

        this->data = new T[capacity];

    }

    DynamicArray(const DynamicArray &other)
    {

        this->count = other.count;

        this->capacity = other.capacity;

        this->data = new T[this->capacity];

        for (int leftIndex = 0; leftIndex < this->count; leftIndex++)
        {

            this->data[leftIndex] = other.data[leftIndex];

        }

    }

    ~DynamicArray()
    {

        delete[] this->data;

        this->data = nullptr;

        this->count = 0;

        this->capacity = 0;

    }

    void push(const T &input)
    {

        if (this->count == this->capacity)
        {

            this->resize();

        }

        this->data[this->count] = input;

        this->count++;

    }

    T &get(int index)
    {

        return this->data[index];

    }

    const T &get(int index) const
    {

        return this->data[index];

    }

    int size() const
    {

        return this->count;

    }

    // getters

    T *getData() const
    {

        return this->data;

    }

    int getCount() const
    {

        return this->count;

    }

    int getCapacity() const
    {

        return this->capacity;

    }

    bool isEmpty() const
    {

        return this->count == 0;

    }

    bool isFull()
    {

        return this->count == this->capacity;

    }

    // setter

    void setData(int index, const T &input)
    {

        this->data[index] = input;

    }

    void popBack()
    {

        if (this->count > 0)
        {

            this->count--;

        }

    }

    void removeAt(int index)
    {

        if (index < 0 || index >= this->count)
        {

            return;

        }

        for (int leftIndex = index; leftIndex < this->count - 1; leftIndex++)
        {

            this->data[leftIndex] = this->data[leftIndex + 1];

        }

        this->count--;

    }

    void clear()
    {

        delete[] this->data;

        this->count = 0;

        this->capacity = 4;

        this->data = new T[this->capacity];

    }

    // operators

    DynamicArray &operator=(const DynamicArray &other)
    {

        if (this == &other)
        {

            return *this;

        }

        delete[] this->data;

        this->count = other.count;

        this->capacity = other.capacity;

        this->data = new T[this->capacity];

        for (int leftIndex = 0; leftIndex < this->count; leftIndex++)
        {

            this->data[leftIndex] = other.data[leftIndex];

        }

        return *this;

    }

    T &operator[](int index)
    {

        return this->data[index];

    }

    const T &operator[](int index) const
    {

        return this->data[index];

    }

    // print

    void print()
    {

        cout << "Present data : ";

        for (int leftIndex = 0; leftIndex < this->count; leftIndex++)
        {

            cout << this->data[leftIndex] << "  ";

        }

        cout << '\n';

    }

    void stableSort(DynamicArray<T> &input, string caseToHandle, bool ascending = true)
    {

        if (input.getCount() <= 1)
        {

            return;

        }

        if (caseToHandle == "name")
        {

            this->mergeSortByName(input, 0, input.getCount() - 1, ascending);

        }
        else if (caseToHandle == "ext")
        {

            this->mergeSortByExtension(input, 0, input.getCount() - 1, ascending);

        }
        else if (caseToHandle == "size" || caseToHandle == "modified")
        {

            this->mergeSortBySize(input, 0, input.getCount() - 1, ascending);

        }

    }

    // STABLEE SORT BUT FOR TWO SORTED ARRAYS

    void stableSort(DynamicArray<T> &input, DynamicArray<int> &sizes, string caseToHandle, bool ascending = true)
    {

        if (input.getCount() <= 1)
        {

            return;

        }

        if (caseToHandle == "name")
        {

            this->mergeSortByName(input, 0, input.getCount() - 1, ascending);

        }
        else if (caseToHandle == "ext")
        {

            this->mergeSortByExtension(input, 0, input.getCount() - 1, ascending);

        }
        else if (caseToHandle == "size" || caseToHandle == "modified")
        {

            if (sizes.getCount() == input.getCount())
            {

                this->mergeSortBySizes(input, sizes, 0, input.getCount() - 1, ascending);

            }

        }

    }

    // equal operator the compare weather the array be equal or not

    bool operator==(const DynamicArray<T> &other) const
    {

        if (this == &other)
        {

            // same pointer
            return true;

        }
        else if (this->size() != other.size())
        {

            // unequal size so neglect
            return false;

        }
        // o(n)
        else
        {

            for (int leftIndex = 0; leftIndex < this->size(); leftIndex++)
            {

                if (this->data[leftIndex] != other.data[leftIndex])
                {

                    return false;

                }

            }

            return true;

        }

    }

    bool operator!=(const DynamicArray<T> &other) const
    {

        return !(*this == other);

    }

};

// we have 4 dynamic array

// 1) name (string) filee namee ki basis pr sort krna

// 2) ext (string) extension ki basis pr sort krna

// 3) size (int) ya file size aka integer ki array hni ha

// 4) modified is also int but of time of execusion
