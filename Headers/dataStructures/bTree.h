#pragma once

#include "../allowedLib.h"
#include "bPlusNode.h"


template <class K, class V>
class BTree
{

protected:

    BPlusNode<K, V> *root;


    int getMaxKeys() const
    {

        return bPlusTreeOrder - 1;  // Maximum number of keys any node  = m-1 

    }


    int getMinLeafKeys() const
    {

        return bPlusTreeOrder / 2; // Minimum number of keys a non-root leaf  = floor(m-1/2) = ((m-1)+2-1)/2 = (m+1-1)/2 = m/2 


    }


    // for non root its floor(m/2)-1 =   m+2-1/2 - 1 = m+1/2 -1 


    int getMinInternalKeys() const
    {


        return ((bPlusTreeOrder + 1) / 2) - 1; // m+1/2 - 1




    }

    // Insert value into a sorted DynamicArray without duplicates


    void insertSortedUnique(DynamicArray<V> &list, const V &value) const
    {

        int position = 0;


        while (position < list.size() && list[position] < value)
        {

            position++;// lesser values 

        }


        if (position < list.size() && list[position] == value)
        {

            return;  // already there 

        }

        list.push(value); // else push 



        for (int index = list.size() - 1; index > position; index--)
        {
            

            list[index] = list[index - 1]; // re sort the max agaain 


        }

        list[position] = value;

    }



    // Remove a single value from a sorted DynamicArray

    bool removeFromSortedList(DynamicArray<V> &list, const V &value) const
    {

        int position = 0;

        while (position < list.size() && list[position] < value)
        {

            position++;

        }

        if (position < list.size() && list[position] == value)
        {

            list.removeAt(position); // found and remove 
            return true;

        }


        return false;

    }

    // merge


    void mergeValues(DynamicArray<V> &result, const DynamicArray<V> &list) const
    {

        DynamicArray<V> merged;

        int index = 0;

        int listIndex = 0;


        while (index < result.size() && listIndex < list.size())
        {

            if (result[index] == list[listIndex])
            {

                merged.push(result[index]); // simply push the common values 

                index++;

                listIndex++;


            }

            else if (result[index] < list[listIndex])
            {


                merged.push(result[index++]); // then lesser 

            }

            else
            {

                merged.push(list[listIndex++]); // then larger 

            }

        }

        while (index < result.size())
        {

            merged.push(result[index++]);// then leftover from both 

        }

        while (listIndex < list.size())
        {

            merged.push(list[listIndex++]);

        }

        result = merged; // update result 


    }

    bool startsWith(const string &text, const string &prefix) const
    {

        if (text.length() < prefix.length())
        {

            return false;

        }


        for (int index = 0; index < static_cast<int>(prefix.length()); index++)
        {

            if (text[index] != prefix[index])
            {

                return false;

            }

        }

        return true; // if both starts from the same length 



    }


    // return the index of child in that layer if nop then exist below 
    
    int findChildIndex(BPlusNode<K, V> *node, const K &key) const
    {

        int childIndex = 0;


        while (childIndex < node->keyCount && key >= node->keys[childIndex])
        {

            childIndex++; // if found then increment the child count 

        }

        return childIndex;

    }


    void destroy(BPlusNode<K, V> *node)
    {

        if (node == nullptr)
        {

            return;

        }

        if (!node->isLeaf)
        {

            for (int index = 0; index <= node->keyCount; index++)
            {

                this->destroy(node->children[index]);

            }

        }

        delete node; // delete the leaf only via post order 


    }


    void printNode(BPlusNode<K, V> *node, int depth) const
    {

        if (node == nullptr)
        {

            return;

        }

        for (int index = 0; index < depth; index++)
        {

            cout << "  ";

        }

        cout << (node->isLeaf ? "[L: " : "[I: ");


        for (int index = 0; index < node->keyCount; index++)
        {

            cout << (index > 0 ? " " : "") << node->keys[index];


        }


        cout << "]" << endl;


        if (!node->isLeaf)
        {


            for (int index = 0; index <= node->keyCount; index++)
            {

                this->printNode(node->children[index], depth + 1);


            }

        }

    }

public:

    BTree()
    {

        this->root = nullptr;

    }

    virtual ~BTree()
    {

        this->destroy(this->root);
        this->root = nullptr;

    }

    bool isEmpty() const
    {

        return this->root == nullptr;

    }

    BPlusNode<K, V> *getRoot() const
    {

        return this->root;

    }

    void clear()
    {

        this->destroy(this->root);

        this->root = nullptr;


    }

    void print() const
    {

        if (this->root == nullptr)
        {

            cout << "(empty)" << endl;

        }

        else
        {

            this->printNode(this->root, 0);

        }


    }

};
