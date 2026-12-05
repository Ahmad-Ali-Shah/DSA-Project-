#pragma once

#include "../allowedLib.h"
#include "dynamicArray.h"

// Order m (compile-time, at least 3): internal node has at most m children (m - 1 keys),
// leaf holds at most m - 1 keys. Arrays get one extra slot so a node can overflow before it splits.
const int BPLUS_ORDER = 3;

template <class K, class V>
class BTree;

template <class K, class V>
class BPlusTree;

template <class K, class V>
class BPlusNode
{

    template <class KeyType, class ValueType>
    friend class BTree;

    template <class KeyType, class ValueType>
    friend class BPlusTree;

private:

    bool isLeaf;

    int keyCount;

    K keys[BPLUS_ORDER];                   // max m - 1 keys, +1 slot for overflow

    BPlusNode *children[BPLUS_ORDER + 1];  // internal only: max m children, +1 for overflow

    DynamicArray<V> postings[BPLUS_ORDER]; // leaf only: postings[i] belongs to keys[i]

    BPlusNode *next;                       // leaf only: right neighbour

public:

    BPlusNode(bool isLeaf)
    {

        this->isLeaf = isLeaf;
        this->keyCount = 0;
        this->next = nullptr;
        for (int childIndex = 0; childIndex <= BPLUS_ORDER; childIndex++)
        {

            this->children[childIndex] = nullptr;

        }

    }

    bool getIsLeaf() const
    {

        return this->isLeaf;

    }

    void setIsLeaf(bool leaf)
    {

        this->isLeaf = leaf;

    }

    int getKeyCount() const
    {

        return this->keyCount;

    }

    void setKeyCount(int count)
    {

        this->keyCount = count;

    }

    BPlusNode *getNext() const
    {

        return this->next;

    }

    void setNext(BPlusNode *nextNode)
    {

        this->next = nextNode;

    }

};
