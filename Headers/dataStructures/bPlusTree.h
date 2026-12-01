#pragma once

#include "../allowedLib.h"
#include "dynamicArray.h"
#include "posting.h"
#include "bPlusNode.h"

// Maps each key to a sorted list of values with no duplicates.
// K needs < == >=, V needs < ==. searchPrefix only works for K = string.
template <class K, class V>
class BPlusTree
{

private:

    BPlusNode<K, V> *root;

    // Adds the value in sorted position; ignores duplicates
    void addValue(DynamicArray<V> &list, const V &value)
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

        list.push(value); // grow by one, then shift right to open the slot
        for (int i = list.size() - 1; i > position; i--)
        {

            list[i] = list[i - 1];

        }
        list[position] = value;

    }

    // Sorted union of result and list (both sorted), duplicates removed
    void mergeValues(DynamicArray<V> &result, const DynamicArray<V> &list)
    {

        DynamicArray<V> merged;
        int i = 0, j = 0;
        while (i < result.size() && j < list.size())
        {

            if (result[i] == list[j])
            {

                merged.push(result[i]);
                i++;
                j++;

            }
            else if (result[i] < list[j])
            {

                merged.push(result[i++]);

            }
            else
            {

                merged.push(list[j++]);

            }

        }
        while (i < result.size())
        {

            merged.push(result[i++]);

        }
        while (j < list.size())
        {

            merged.push(list[j++]);

        }
        result = merged;

    }

    bool startsWith(const string &text, const string &prefix)
    {

        if (prefix.length() > text.length())
        {

            return false;

        }
        for (int i = 0; i < static_cast<int>(prefix.length()); i++)
        {

            if (text[i] != prefix[i])
            {

                return false;

            }

        }
        return true;

    }

    // Child to follow for key: keys equal to a separator live in the right subtree
    int getChildIndex(BPlusNode<K, V> *Node, const K &key)
    {

        int index = 0;
        while (index < Node->keyCount && key >= Node->keys[index])
        {

            index++;

        }
        return index;

    }

    // Leaf that would hold key
    BPlusNode<K, V> *findLeaf(const K &key)
    {

        BPlusNode<K, V> *current = this->root;
        while (current && !current->isLeaf)
        {

            current = current->children[this->getChildIndex(current, key)];

        }
        return current;

    }

    // Overflowing leaf (m keys): left keeps m/2, right takes the rest, first key of right is copied up
    void splitLeaf(BPlusNode<K, V> *Node, K &promotedKey, BPlusNode<K, V> *&newRight)
    {

        int leftCount = BPLUS_ORDER / 2;
        newRight = new BPlusNode<K, V>(true);

        for (int i = leftCount; i < Node->keyCount; i++)
        {

            newRight->keys[newRight->keyCount] = Node->keys[i];
            newRight->postings[newRight->keyCount] = Node->postings[i];
            Node->postings[i].clear();
            newRight->keyCount++;

        }
        Node->keyCount = leftCount;

        newRight->next = Node->next; // keep the leaf chain linked
        Node->next = newRight;
        promotedKey = newRight->keys[0];

    }

    // Overflowing internal node (m keys, m + 1 children): middle key moves up, it stays in neither half
    void splitInternal(BPlusNode<K, V> *Node, K &promotedKey, BPlusNode<K, V> *&newRight)
    {

        int middle = BPLUS_ORDER / 2;
        newRight = new BPlusNode<K, V>(false);
        promotedKey = Node->keys[middle];

        for (int i = middle + 1; i < Node->keyCount; i++)
        {

            newRight->keys[newRight->keyCount] = Node->keys[i];
            newRight->children[newRight->keyCount] = Node->children[i];
            Node->children[i] = nullptr;
            newRight->keyCount++;

        }
        newRight->children[newRight->keyCount] = Node->children[Node->keyCount]; // last child
        Node->children[Node->keyCount] = nullptr;
        Node->keyCount = middle;

    }

    // Returns true if Node split; promotedKey and newRight then describe the new right sibling
    bool insertRecursive(BPlusNode<K, V> *Node, const K &key, const V &value,
                         K &promotedKey, BPlusNode<K, V> *&newRight)
    {

        if (Node->isLeaf)
        {

            int position = 0;
            while (position < Node->keyCount && Node->keys[position] < key)
            {

                position++;

            }

            // key already indexed: just add the value
            if (position < Node->keyCount && Node->keys[position] == key)
            {

                this->addValue(Node->postings[position], value);
                return false;

            }

            // shift right to open a slot for the new key
            for (int i = Node->keyCount; i > position; i--)
            {

                Node->keys[i] = Node->keys[i - 1];
                Node->postings[i] = Node->postings[i - 1];

            }
            Node->keys[position] = key;
            Node->postings[position].clear();
            Node->postings[position].push(value);
            Node->keyCount++;

            if (Node->keyCount < BPLUS_ORDER) // at most m - 1 keys
            {

                return false;

            }
            this->splitLeaf(Node, promotedKey, newRight);
            return true;

        }

        int childIndex = this->getChildIndex(Node, key);
        K childKey;
        BPlusNode<K, V> *childRight = nullptr;
        if (!this->insertRecursive(Node->children[childIndex], key, value, childKey, childRight))
        {

            return false;

        }

        // child split: put its separator at childIndex and its new sibling right after it
        for (int i = Node->keyCount; i > childIndex; i--)
        {

            Node->keys[i] = Node->keys[i - 1];
            Node->children[i + 1] = Node->children[i];

        }
        Node->keys[childIndex] = childKey;
        Node->children[childIndex + 1] = childRight;
        Node->keyCount++;

        if (Node->keyCount < BPLUS_ORDER) // at most m children
        {

            return false;

        }
        this->splitInternal(Node, promotedKey, newRight);
        return true;

    }

    void destroy(BPlusNode<K, V> *Node)
    {

        if (!Node)
        {

            return;

        }
        if (!Node->isLeaf)
        {

            for (int i = 0; i <= Node->keyCount; i++)
            {

                this->destroy(Node->children[i]);

            }

        }
        delete Node;

    }

    void printNode(BPlusNode<K, V> *Node, int depth)
    {

        if (!Node)
        {

            return;

        }
        for (int i = 0; i < depth; i++)
        {

            cout << "    ";

        }
        cout << (Node->isLeaf ? "leaf [" : "[");
        for (int i = 0; i < Node->keyCount; i++)
        {

            cout << (i ? " " : "") << Node->keys[i];

        }
        cout << "]" << endl;
        if (!Node->isLeaf)
        {

            for (int i = 0; i <= Node->keyCount; i++)
            {

                this->printNode(Node->children[i], depth + 1);

            }

        }

    }

public:

    BPlusTree()
    {

        this->root = nullptr;

    }

    ~BPlusTree()
    {

        this->destroy(this->root);

    }

    BPlusTree(const BPlusTree &) = delete;

    BPlusTree &operator=(const BPlusTree &) = delete;

    // Adds value to key's list, creating the key if needed
    void insert(const K &key, const V &value)
    {

        if (!this->root)
        {

            this->root = new BPlusNode<K, V>(true);
            this->root->keys[0] = key;
            this->root->postings[0].push(value);
            this->root->keyCount = 1;
            return;

        }

        K promotedKey;
        BPlusNode<K, V> *newRight = nullptr;
        if (this->insertRecursive(this->root, key, value, promotedKey, newRight))
        {

            // root split: tree grows one level
            BPlusNode<K, V> *newRoot = new BPlusNode<K, V>(false);
            newRoot->keys[0] = promotedKey;
            newRoot->children[0] = this->root;
            newRoot->children[1] = newRight;
            newRoot->keyCount = 1;
            this->root = newRoot;

        }

    }

    // Exact lookup: value list of key, or nullptr if the key is not indexed
    const DynamicArray<V> *search(const K &key)
    {

        BPlusNode<K, V> *leaf = this->findLeaf(key);
        if (!leaf)
        {

            return nullptr;

        }
        for (int i = 0; i < leaf->keyCount; i++)
        {

            if (leaf->keys[i] == key)
            {

                return &leaf->postings[i];

            }

        }
        return nullptr;

    }

    // Range scan from the first key >= prefix along the leaf links while keys start with prefix.
    // result gets the merged, sorted value lists with duplicates removed.
    void searchPrefix(const string &prefix, DynamicArray<V> &result)
    {

        BPlusNode<K, V> *leaf = this->findLeaf(prefix);
        int index = 0;
        if (leaf)
        {

            while (index < leaf->keyCount && leaf->keys[index] < prefix)
            {

                index++;

            }

        }

        while (leaf)
        {

            for (; index < leaf->keyCount; index++)
            {

                if (!this->startsWith(leaf->keys[index], prefix))
                {

                    return; // keys are sorted, so nothing further can match

                }
                this->mergeValues(result, leaf->postings[index]);

            }
            leaf = leaf->next;
            index = 0;

        }

    }

    bool isEmpty()
    {

        return this->root == nullptr;

    }

    // Indented structure, for testing against the spec traces
    void print()
    {

        if (!this->root)
        {

            cout << "(empty)" << endl;

        }
        else
        {

            this->printNode(this->root, 0);

        }

    }

};
