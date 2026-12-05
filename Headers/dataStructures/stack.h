#pragma once
#include "../allowedLib.h"

template <class Type>
class stackType
{

    //implementing array wise

Type* array;

int maxStackSize;

int stackTop;

public:

void initializeStack()
{

    stackTop = 0;

    // you just put the starting index as 0

} // make the stack empty

bool isEmptyStack() const
{

    if(stackTop <= 0)
    {

        return true;

    }

    return false;

}

bool isFullStack() const
{

    if(stackTop >= maxStackSize)
    {

        return true;

    }

    return false;

}

void push(const Type& newItem)
{

    // making that dynamic stack via array

    if (isFullStack())
    {

        int newSize = maxStackSize * 2;

        Type* newArray = new Type[newSize];

        for (int index = 0; index < stackTop; index++)
        {

            newArray[index] = array[index];

        }

        delete[] array;

        array = newArray;

        maxStackSize = newSize;

    }

    array[stackTop] = newItem;

    stackTop++;

}

Type top() const
{

    if(isEmptyStack())
    {

        return Type(); // return default value for only that case

    }

    return array[stackTop - 1];

}

void pop()
{

    if(stackTop <= 0)
    {

        stackTop = 0;

    }

    else
    {

        stackTop--;

    }

}

bool pop(Type& item)
{

    if(isEmptyStack())
    {

        return false;

    }

    item = array[stackTop - 1];

    stackTop--;

    return true;

}

int size() const
{

    return this->stackTop;

}

Type getAt(int index) const
{

    if(index < 0 || index >= stackTop)
    {

        return Type();

    }

    return array[index];

}

void print() const
{

    if(isEmptyStack())
    {

        cout<<"[Empty Stack]\n";
        return;

    }

    for(int index = stackTop - 1; index >= 0; index--)
    {

        cout<<array[index]<<" ";

    }

    cout<<"\n";

}

stackType(int stackSize = 100) // constructor
{

    if (stackSize <= 0)

        stackSize = 100;

    this->maxStackSize = stackSize;

    array = new Type[stackSize];

    stackTop = 0;

}

~stackType()
{

    delete[] array;

    array = nullptr;

}

// copy constructor

stackType(const stackType<Type>& otherStack)
{

    this->maxStackSize = otherStack.maxStackSize;

    this->stackTop = otherStack.stackTop;

    this->array = new Type[this->maxStackSize];

    for(int index = 0; index < this->stackTop; index++)
    {

        this->array[index] = otherStack.array[index];

    }

}

//= operator

const stackType<Type>& operator=(const stackType<Type>& otherStack)
{

    if(this != &otherStack) // different objects
    {

        delete[] this->array;

        this->maxStackSize = otherStack.maxStackSize;

        this->stackTop = otherStack.stackTop;

        this->array = new Type[this->maxStackSize];

        for(int index = 0; index < this->stackTop; index++)
        {

            this->array[index] = otherStack.array[index];

        }

    }

    return *this;

}

};
