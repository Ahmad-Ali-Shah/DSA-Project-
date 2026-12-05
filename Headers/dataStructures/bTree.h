#pragma once

#include "../allowedLib.h"
#include "bPlusNode.h"

// Base B-Tree class providing shared order-m node management, traversal,
// key lookup, destruction, printing, and structural validation helpers.
template <class K, class V>
class BTree
{

protected:

    BPlusNode<K, V> *root;

    int getMaxKeys() const
    {

        return bPlusTreeOrder - 1;

    }

    int getMinLeafKeys() const
    {

        return bPlusTreeOrder / 2;

    }

    int getMinInternalKeys() const
    {

        return ((bPlusTreeOrder + 1) / 2) - 1;

    }

    // Insert value into a sorted DynamicArray without duplicates
    void insertSortedUnique(DynamicArray<V> &list, const V &value) const
    {

        int position = 0;

        while (position < list.size() && list[position] < value)
        {

            position++;

        }

        if (position < list.size() && list[position] == value)
        {

            return;

        }

        list.push(value);

        for (int index = list.size() - 1; index > position; index--)
        {

            list[index] = list[index - 1];

        }

        list[position] = value;

    }

    // Remove a single value from a sorted DynamicArray; returns true if removed
    bool removeFromSortedList(DynamicArray<V> &list, const V &value) const
    {

        int position = 0;

        while (position < list.size() && list[position] < value)
        {

            position++;

        }

        if (position < list.size() && list[position] == value)
        {

            list.removeAt(position);
            return true;

        }

        return false;

    }

    // Merge two sorted arrays into result, keeping it sorted and duplicate-free
    void mergeValues(DynamicArray<V> &result, const DynamicArray<V> &list) const
    {

        DynamicArray<V> merged;
        int index = 0;
        int listIndex = 0;

        while (index < result.size() && listIndex < list.size())
        {

            if (result[index] == list[listIndex])
            {

                merged.push(result[index]);
                index++;
                listIndex++;

            }
            else if (result[index] < list[listIndex])
            {

                merged.push(result[index++]);

            }
            else
            {

                merged.push(list[listIndex++]);

            }

        }

        while (index < result.size())
        {

            merged.push(result[index++]);

        }

        while (listIndex < list.size())
        {

            merged.push(list[listIndex++]);

        }

        result = merged;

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

        return true;

    }

    // Child index to descend into for a given key in an internal node
    int findChildIndex(BPlusNode<K, V> *node, const K &key) const
    {

        int childIndex = 0;

        while (childIndex < node->keyCount && key >= node->keys[childIndex])
        {

            childIndex++;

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

        delete node;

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
