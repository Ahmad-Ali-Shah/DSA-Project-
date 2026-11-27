#pragma once

#include "allowedLib.h"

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

        for (int i = 0; i < this->count; i++)
        {

            newData[i] = this->data[i];
        }

        delete[] this->data;

        this->data = newData;

        this->capacity = newCapacity;
    }

    // merge sort helpers

    std::string toLowerString(std::string s) const
    {
        for (int i = 0; i < (int)s.length(); i++)
        {
            s[i] = std::tolower(s[i]);
        }
        return s;
    }

    // for handling integer values edge cases 



    std::string toLowerString(int x) const
    {
        return std::to_string(x); // convert integer to string 
    }

    std::string getExtension(int) const
    {
        return ""; // no extension in string 
    }



    // For .txt identification

    std::string getExtension(std::string s) const
    {
        int dotIndex = -1;

        for (int i = 0; i < static_cast<int>(s.length()); i++)
        {
            if (s[i] == '.')
            {
                dotIndex = i;
            }
        }

        if (dotIndex == -1)
        {
            return ""; // no dot
        }

        return s.substr(dotIndex, s.length() - dotIndex); // return the extension type
    }

    // 1. MERGE SORT BY NAME

    void mergeByName(DynamicArray<T> &input, int left, int mid, int right, bool ascending)
    {

        // size of left and right array

        int n1 = mid - left + 1;

        int n2 = right - mid;

        // left and right array

        T *leftArr = new T[n1];

        T *rightArr = new T[n2];

        // copy all left element of input to left arr from mid

        for (int i = 0; i < n1; i++)

            leftArr[i] = input[left + i];

        // copy all right from mid

        for (int j = 0; j < n2; j++)

            rightArr[j] = input[mid + 1 + j];

        int i = 0, j = 0, k = left;

        while (i < n1 && j < n2)
        {

            std::string nameL = this->toLowerString(leftArr[i]);

            std::string nameR = this->toLowerString(rightArr[j]);

            // only that line change its about what data to pick up

            bool pickLeft = ascending ? (nameL <= nameR) : (nameL >= nameR);

            // simply append the picked up data to the input array

            if (pickLeft)
            {

                input[k] = leftArr[i];

                k++;

                i++;
            }

            else
            {
                input[k] = rightArr[j];

                k++;

                j++;
            }
        }

        // for the left overs

        while (i < n1)

            input[k++] = leftArr[i++];

        while (j < n2)

            input[k++] = rightArr[j++];

        delete[] leftArr;

        delete[] rightArr;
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

        int n1 = mid - left + 1;

        int n2 = right - mid;

        // left and right array

        T *leftArr = new T[n1];

        T *rightArr = new T[n2];

        // copy left and right element

        for (int i = 0; i < n1; i++)

            leftArr[i] = input[left + i];

        for (int j = 0; j < n2; j++)

            rightArr[j] = input[mid + 1 + j];

        int i = 0, j = 0, k = left;

        while (i < n1 && j < n2)
        {
            std::string extL = this->toLowerString(this->getExtension(leftArr[i]));

            std::string extR = this->toLowerString(this->getExtension(rightArr[j]));

            bool pickLeft = ascending ? (extL <= extR) : (extL >= extR);

            if (pickLeft)
            {

                input[k++] = leftArr[i++];
            }

            else
            {

                input[k++] = rightArr[j++];
            }
        }

        while (i < n1)

            input[k++] = leftArr[i++];

        while (j < n2)

            input[k++] = rightArr[j++];

        delete[] leftArr;

        delete[] rightArr;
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

        int n1 = mid - left + 1;

        int n2 = right - mid;

        T *leftArr = new T[n1];

        T *rightArr = new T[n2];

        for (int i = 0; i < n1; i++)

            leftArr[i] = input[left + i];

        for (int j = 0; j < n2; j++)

            rightArr[j] = input[mid + 1 + j];

        int i = 0, j = 0, k = left;

        while (i < n1 && j < n2)
        {

            T sizeL = leftArr[i];

            T sizeR = rightArr[j];

            bool pickLeft = ascending ? (sizeL <= sizeR) : (sizeL >= sizeR);

            if (pickLeft)
            {

                input[k++] = leftArr[i++];
            }

            else
            {

                input[k++] = rightArr[j++];
            }
        }

        while (i < n1)
            input[k++] = leftArr[i++];

        while (j < n2)
            input[k++] = rightArr[j++];

        delete[] leftArr;

        delete[] rightArr;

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


        int n1 = mid - left + 1;

        int n2 = right - mid;

        T *leftArr = new T[n1];

        T *rightArr = new T[n2];

        int *leftSizes = new int[n1];

        int *rightSizes = new int[n2];

        for (int i = 0; i < n1; i++)
        {
            leftArr[i] = input[left + i];

            leftSizes[i] = sizes[left + i];

        }

        for (int j = 0; j < n2; j++)
        {
            rightArr[j] = input[mid + 1 + j];

            rightSizes[j] = sizes[mid + 1 + j];

        }

        int i = 0, j = 0, k = left;

        while (i < n1 && j < n2)
        {
            int sizeL = leftSizes[i];

            int sizeR = rightSizes[j];


            bool pickLeft = ascending ? (sizeL <= sizeR) : (sizeL >= sizeR);


            if (pickLeft)
            {
                input[k] = leftArr[i];

                sizes[k] = leftSizes[i];

                i++;

                k++;

                
            }
            else
            {

                input[k] = rightArr[j];

                sizes[k] = rightSizes[j];

                j++;

                k++;

            }

        }

        while (i < n1)
        {
            input[k] = leftArr[i];

            sizes[k] = leftSizes[i];

            i++;

            k++;

        }

        while (j < n2)
        {
            input[k] = rightArr[j];

            sizes[k] = rightSizes[j];

            j++;

            k++;

        }

        delete[] leftArr;

        delete[] rightArr;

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


    DynamicArray(int size){

        this->capacity = size;


        this->count = 0;


        this->data = new T[capacity];


    }



    DynamicArray(const DynamicArray &other)
    {

        this->count = other.count;

        this->capacity = other.capacity;

        this->data = new T[this->capacity];

        for (int i = 0; i < this->count; i++)
        {

            this->data[i] = other.data[i];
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


    bool isFull(){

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

        for (int i = index; i < this->count - 1; i++)
        {

            this->data[i] = this->data[i + 1];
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

        for (int i = 0; i < this->count; i++)
        {

            this->data[i] = other.data[i];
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

        std::cout << "Present data : ";

        for (int i = 0; i < this->count; i++)
        {

            std::cout << this->data[i] << "  ";
        }

        std::cout << '\n';
    }

    void stableSort(DynamicArray<T> &input, std::string caseToHandle, bool ascending = true)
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


    void stableSort(DynamicArray<T> &input, DynamicArray<int> &sizes, std::string caseToHandle, bool ascending = true)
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
            for (int i = 0; i < this->size(); i++)
            {
                if (this->data[i] != other.data[i])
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

