#pragma once

#include "../global.h"
#include "dynamicArray.h"

template <class K, class V>

class BTree;


template <class K, class V>

class BPlusTree;


template <class K, class V>


// one b+ trees for mapping the tree tokkens 



class BPlusNode

{

    // no implementation of getters and setter so passing both as free variables 

    template <class KeyType, class ValueType>

    friend class BTree;

    template <class KeyType, class ValueType>

    friend class BPlusTree;





private:




    bool isLeaf; // for checking weather its leaf or inteernal node 


    int keyCount; // counts for keys 



    K keys[bPlusTreeOrder];   // its a compile time constant and by pdf the order of tree is set to 3 



    BPlusNode *children[bPlusTreeOrder + 1];  


    DynamicArray<V> postings[bPlusTreeOrder]; // its a sorted , duplicate free array of file id and line id as mentioned in pdf 
    
    


    BPlusNode *next;     // linked list for the childerns keys only 

    
    

public:

    BPlusNode(bool isLeaf)
    {

        this->isLeaf = isLeaf;

        this->keyCount = 0;

        this->next = nullptr;

        for (int childIndex = 0; childIndex <= bPlusTreeOrder; childIndex++)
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
