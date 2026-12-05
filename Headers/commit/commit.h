#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../document/operation.h"
#include "../dataStructures/bloomFilter.h"
#include "../dataStructures/tokenizer.h"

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

    BloomFilter filter;

    int stampA;

    int stampB;

public:

    Commit(int identifier, Commit *firstParent, Commit *secondParent, int createdTick,
           int commitDepth, const DynamicArray<Operation> &commitOperations)
    {

        this->commitId = identifier;

        this->parent1 = firstParent;

        this->parent2 = secondParent;

        this->tick = createdTick;

        this->depth = commitDepth;

        this->refCount = 1;

        this->operations = commitOperations;

        this->stampA = 0;

        this->stampB = 0;

        if (firstParent != nullptr)
        {

            this->filter = firstParent->filter;

        }

        if (secondParent != nullptr)
        {

            this->filter.bitwiseOr(secondParent->filter);

        }

        for (int index = 0; index < commitOperations.size(); index++)
        {

            const Operation &operation = commitOperations[index];

            if (operation.getType() == InsertLine || operation.getType() == EditLine)
            {

                DynamicArray<string> words;

                Tokenizer().tokenize(operation.getNewText(), words);

                for (int tokenIndex = 0; tokenIndex < words.size(); tokenIndex++)
                {

                    this->filter.insert(words[tokenIndex]);

                }

            }

        }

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

    const BloomFilter &getFilter() const
    {

        return this->filter;

    }

    int getStampA() const
    {

        return this->stampA;

    }

    int getStampB() const
    {

        return this->stampB;

    }

    void setParent1(Commit *firstParent)
    {

        this->parent1 = firstParent;

    }

    void setParent2(Commit *secondParent)
    {

        this->parent2 = secondParent;

    }

    void setStampA(int stampValue)
    {

        this->stampA = stampValue;

    }

    void setStampB(int stampValue)
    {

        this->stampB = stampValue;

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
