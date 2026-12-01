#pragma once

#include "../allowedLib.h"

template <class T>
class circularqueue
{

private:

    int siz;

    int cap;

    int front;

    int rear;

    T *arr;

    void growarray()
    {

        int newcap = cap * 2;
        T *array = new T[newcap];

        try
        {

            for (int i = 0; i < siz; i++)
            {

                array[i] = get(i);

            }

        }
        catch (...)
        {

            delete[] array;
            throw;

        }

        delete[] arr;
        arr = array;
        cap = newcap;
        front = 0;
        rear = siz;

    }

    template <class U>
    void swapvalue(U &a, U &b)
    {

        U old = a;
        a = b;
        b = old;

    }

public:

    circularqueue()
    {

        this->siz = 0;
        this->cap = 4;
        this->front = 0;
        this->rear = 0;
        this->arr = new T[this->cap];

    }

    ~circularqueue()
    {

        delete[] arr;

    }

    circularqueue(const circularqueue &) = delete;

    circularqueue &operator=(const circularqueue &) = delete;

    void swap(circularqueue &other)
    {

        swapvalue(arr, other.arr);
        swapvalue(siz, other.siz);
        swapvalue(cap, other.cap);
        swapvalue(front, other.front);
        swapvalue(rear, other.rear);

    }

    bool isempty() const
    {

        return siz == 0;

    }

    bool isfull() const
    {

        return siz == cap;

    }

    int size() const
    {

        return siz;

    }

    const T &get(int x) const
    {

        return arr[(front + x) % cap];

    }

    void push(T x)
    {

        if (isfull())
        {

            growarray();

        }

        arr[rear] = x;
        rear = (rear + 1) % cap;
        siz++;

    }

    bool pop(T &x)
    {

        if (isempty())
        {

            return false;

        }

        x = arr[front];
        front = (front + 1) % cap;
        siz--;
        return true;

    }

    T &prepareBack()
    {

        if (isfull())
        {

            growarray();

        }

        return arr[rear];

    }

    void commitBack()
    {

        rear = (rear + 1) % cap;
        siz++;

    }

};
