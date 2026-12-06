#pragma once

#include "../allowedLib.h"
#include "dynamicArray.h"

template <class Type>
class stackType
{

private:

    DynamicArray<Type> data;

public:

    stackType(int stackSize = 100) : data(stackSize > 0 ? stackSize : 100)
    {

    }

    ~stackType()
    {

    }

    stackType(const stackType<Type> &otherStack) : data(otherStack.data)
    {

    }

    const stackType<Type> &operator=(const stackType<Type> &otherStack)
    {

        if (this != &otherStack)
        {

            this->data = otherStack.data;

        }

        return *this;

    }

    void initializeStack()
    {

        this->data.clear();

    }

    bool isEmptyStack() const
    {

        return this->data.isEmpty();

    }

    bool isFullStack() const
    {

        return this->data.getCount() >= this->data.getCapacity();

    }

    void push(const Type &newItem)
    {

        this->data.push(newItem);

    }

    Type top() const
    {

        if (this->isEmptyStack())
        {

            return Type();

        }

        return this->data.get(this->data.size() - 1);

    }

    void pop()
    {

        this->data.popBack();

    }

    bool pop(Type &item)
    {

        if (this->isEmptyStack())
        {

            return false;

        }

        item = this->data.get(this->data.size() - 1);
        this->data.popBack();
        return true;

    }

    int size() const
    {

        return this->data.size();

    }

    Type getAt(int index) const
    {

        if (index < 0 || index >= this->data.size())
        {

            return Type();

        }

        return this->data.get(index);

    }

    void print() const
    {

        if (this->isEmptyStack())
        {

            cout << "[Empty Stack]\n";
            return;

        }

        for (int index = this->data.size() - 1; index >= 0; index--)
        {

            cout << this->data.get(index) << " ";

        }

        cout << "\n";

    }

};
