#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../document/operation.h"

class Commit
{

private:

    int commitId;

    Commit *parent1;

    Commit *parent2;

    int tick;

    int depth;

    int refCount;

    DynamicArray<Operation> operations;

    int stampA;

    int stampB;

public:

    Commit(int id, Commit *firstParent, Commit *secondParent, int createdTick, int commitDepth, const DynamicArray<Operation> &ops)
    {

        this->commitId = id;
        this->parent1 = firstParent;
        this->parent2 = secondParent;
        this->tick = createdTick;
        this->depth = commitDepth;
        this->refCount = 1;
        this->operations = ops;
        this->stampA = 0;
        this->stampB = 0;

    }

    int getCommitId() const
    {

        return this->commitId;

    }

    Commit *getParent1() const
    {

        return this->parent1;

    }

    Commit *getParent2() const
    {

        return this->parent2;

    }

    int getTick() const
    {

        return this->tick;

    }

    int getDepth() const
    {

        return this->depth;

    }

    int getRefCount() const
    {

        return this->refCount;

    }

    const DynamicArray<Operation> &getOperations() const
    {

        return this->operations;

    }

    int getStampA() const
    {

        return this->stampA;

    }

    int getStampB() const
    {

        return this->stampB;

    }

    void setParent1(Commit *p1)
    {

        this->parent1 = p1;

    }

    void setParent2(Commit *p2)
    {

        this->parent2 = p2;

    }

    void setStampA(int s)
    {

        this->stampA = s;

    }

    void setStampB(int s)
    {

        this->stampB = s;

    }

    void addRef()
    {

        this->refCount++;

    }

    void releaseRef()
    {

        this->refCount--;

    }

};
