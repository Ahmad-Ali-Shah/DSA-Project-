#pragma once

#include "../allowedLib.h"
#include "bTree.h"
#include "posting.h"

// B+ Tree (derived from BTree) for exact and prefix search.
// Internal nodes hold separator keys and child pointers.
// Leaves hold sorted keys, sorted duplicate-free posting lists, and right-sibling links.
template <class K, class V>
class BPlusTree : public BTree<K, V>
{

private:

    BPlusNode<K, V> *findLeaf(const K &key) const
    {

        BPlusNode<K, V> *current = this->root;

        while (current != nullptr && !current->isLeaf)
        {

            int childIndex = this->findChildIndex(current, key);
            current = current->children[childIndex];

        }

        return current;

    }

    // Split a full leaf (keyCount == bPlusTreeOrder).
    // Copies the first key of the new right leaf up as separator.
    void splitLeaf(BPlusNode<K, V> *node, BPlusNode<K, V> *&newRight, K &promotedKey)
    {

        int leftCount = bPlusTreeOrder / 2;
        newRight = new BPlusNode<K, V>(true);

        for (int index = leftCount; index < node->keyCount; index++)
        {

            newRight->keys[newRight->keyCount] = node->keys[index];
            newRight->postings[newRight->keyCount] = node->postings[index];
            node->postings[index].clear();
            newRight->keyCount++;

        }

        node->keyCount = leftCount;
        newRight->next = node->next;
        node->next = newRight;
        promotedKey = newRight->keys[0];

    }

    // Split a full internal node (keyCount == bPlusTreeOrder).
    // Moves the middle key up to parent.
    void splitInternal(BPlusNode<K, V> *node, BPlusNode<K, V> *&newRight, K &promotedKey)
    {

        int middleIndex = bPlusTreeOrder / 2;
        promotedKey = node->keys[middleIndex];
        newRight = new BPlusNode<K, V>(false);

        for (int index = middleIndex + 1; index < node->keyCount; index++)
        {

            newRight->keys[newRight->keyCount] = node->keys[index];
            newRight->children[newRight->keyCount] = node->children[index];
            node->children[index] = nullptr;
            newRight->keyCount++;

        }

        newRight->children[newRight->keyCount] = node->children[node->keyCount];
        node->children[node->keyCount] = nullptr;
        node->keyCount = middleIndex;

    }

    // Recursive insert; returns true if node split and fills promotedKey and newRight.
    bool insertRecursive(BPlusNode<K, V> *node, const K &key, const V &value, K &promotedKey, BPlusNode<K, V> *&newRight)
    {

        if (node->isLeaf)
        {

            int position = 0;

            while (position < node->keyCount && node->keys[position] < key)
            {

                position++;

            }

            if (position < node->keyCount && node->keys[position] == key)
            {

                this->insertSortedUnique(node->postings[position], value);
                return false;

            }

            for (int index = node->keyCount; index > position; index--)
            {

                node->keys[index] = node->keys[index - 1];
                node->postings[index] = node->postings[index - 1];

            }

            node->keys[position] = key;
            node->postings[position].clear();
            node->postings[position].push(value);
            node->keyCount++;

            if (node->keyCount == bPlusTreeOrder)
            {

                this->splitLeaf(node, newRight, promotedKey);
                return true;

            }

            return false;

        }

        int childIndex = this->findChildIndex(node, key);
        K childPromotedKey;
        BPlusNode<K, V> *childNewRight = nullptr;

        if (!this->insertRecursive(node->children[childIndex], key, value, childPromotedKey, childNewRight))
        {

            return false;

        }

        for (int index = node->keyCount; index > childIndex; index--)
        {

            node->keys[index] = node->keys[index - 1];
            node->children[index + 1] = node->children[index];

        }

        node->keys[childIndex] = childPromotedKey;
        node->children[childIndex + 1] = childNewRight;
        node->keyCount++;

        if (node->keyCount == bPlusTreeOrder)
        {

            this->splitInternal(node, newRight, promotedKey);
            return true;

        }

        return false;

    }

    // Smallest key in a non-empty subtree (used to keep internal separators fresh)
    K getLeftmostKey(BPlusNode<K, V> *node) const
    {

        BPlusNode<K, V> *cursor = node;

        while (!cursor->isLeaf)
        {

            cursor = cursor->children[0];

        }

        return cursor->keys[0];

    }

    // Replace any stale copy of deletedKey in internal nodes with the new leftmost key of its right subtree
    void refreshStaleSeparator(BPlusNode<K, V> *node, const K &deletedKey)
    {

        if (node == nullptr || node->isLeaf)
        {

            return;

        }

        for (int index = 0; index < node->keyCount; index++)
        {

            if (node->keys[index] == deletedKey)
            {

                node->keys[index] = this->getLeftmostKey(node->children[index + 1]);
                return;

            }

            if (deletedKey < node->keys[index])
            {

                this->refreshStaleSeparator(node->children[index], deletedKey);
                return;

            }

        }

        this->refreshStaleSeparator(node->children[node->keyCount], deletedKey);

    }

    // Repair an underflowing child at parent->children[childIndex]
    void repairChildUnderflow(BPlusNode<K, V> *parent, int childIndex)
    {

        BPlusNode<K, V> *child = parent->children[childIndex];

        if (child->isLeaf)
        {

            int minLeaf = this->getMinLeafKeys();

            if (child->keyCount >= minLeaf)
            {

                return;

            }

            // Try borrowing from left leaf sibling
            if (childIndex > 0)
            {

                BPlusNode<K, V> *leftSibling = parent->children[childIndex - 1];

                if (leftSibling->keyCount > minLeaf)
                {

                    for (int index = child->keyCount; index > 0; index--)
                    {

                        child->keys[index] = child->keys[index - 1];
                        child->postings[index] = child->postings[index - 1];

                    }

                    child->keys[0] = leftSibling->keys[leftSibling->keyCount - 1];
                    child->postings[0] = leftSibling->postings[leftSibling->keyCount - 1];
                    leftSibling->postings[leftSibling->keyCount - 1].clear();
                    leftSibling->keyCount--;
                    child->keyCount++;
                    parent->keys[childIndex - 1] = child->keys[0];
                    return;

                }

            }

            // Try borrowing from right leaf sibling
            if (childIndex < parent->keyCount)
            {

                BPlusNode<K, V> *rightSibling = parent->children[childIndex + 1];

                if (rightSibling->keyCount > minLeaf)
                {

                    child->keys[child->keyCount] = rightSibling->keys[0];
                    child->postings[child->keyCount] = rightSibling->postings[0];
                    child->keyCount++;

                    for (int index = 0; index < rightSibling->keyCount - 1; index++)
                    {

                        rightSibling->keys[index] = rightSibling->keys[index + 1];
                        rightSibling->postings[index] = rightSibling->postings[index + 1];

                    }

                    rightSibling->postings[rightSibling->keyCount - 1].clear();
                    rightSibling->keyCount--;
                    parent->keys[childIndex] = rightSibling->keys[0];
                    return;

                }

            }

            // Merge with left sibling if available, otherwise merge with right sibling
            if (childIndex > 0)
            {

                BPlusNode<K, V> *leftSibling = parent->children[childIndex - 1];

                for (int index = 0; index < child->keyCount; index++)
                {

                    leftSibling->keys[leftSibling->keyCount] = child->keys[index];
                    leftSibling->postings[leftSibling->keyCount] = child->postings[index];
                    leftSibling->keyCount++;

                }

                leftSibling->next = child->next;
                delete child;

                for (int index = childIndex - 1; index < parent->keyCount - 1; index++)
                {

                    parent->keys[index] = parent->keys[index + 1];
                    parent->children[index + 1] = parent->children[index + 2];

                }

                parent->children[parent->keyCount] = nullptr;
                parent->keyCount--;

            }
            else
            {

                BPlusNode<K, V> *rightSibling = parent->children[childIndex + 1];

                for (int index = 0; index < rightSibling->keyCount; index++)
                {

                    child->keys[child->keyCount] = rightSibling->keys[index];
                    child->postings[child->keyCount] = rightSibling->postings[index];
                    child->keyCount++;

                }

                child->next = rightSibling->next;
                delete rightSibling;

                for (int index = childIndex; index < parent->keyCount - 1; index++)
                {

                    parent->keys[index] = parent->keys[index + 1];
                    parent->children[index + 1] = parent->children[index + 2];

                }

                parent->children[parent->keyCount] = nullptr;
                parent->keyCount--;

            }

            return;

        }

        // Internal node underflow repair
        int minInternal = this->getMinInternalKeys();

        if (child->keyCount >= minInternal)
        {

            return;

        }

        // Try borrowing from left internal sibling
        if (childIndex > 0)
        {

            BPlusNode<K, V> *leftSibling = parent->children[childIndex - 1];

            if (leftSibling->keyCount > minInternal)
            {

                for (int index = child->keyCount; index > 0; index--)
                {

                    child->keys[index] = child->keys[index - 1];

                }

                for (int index = child->keyCount + 1; index > 0; index--)
                {

                    child->children[index] = child->children[index - 1];

                }

                child->keys[0] = parent->keys[childIndex - 1];
                child->children[0] = leftSibling->children[leftSibling->keyCount];
                leftSibling->children[leftSibling->keyCount] = nullptr;
                parent->keys[childIndex - 1] = leftSibling->keys[leftSibling->keyCount - 1];
                leftSibling->keyCount--;
                child->keyCount++;
                return;

            }

        }

        // Try borrowing from right internal sibling
        if (childIndex < parent->keyCount)
        {

            BPlusNode<K, V> *rightSibling = parent->children[childIndex + 1];

            if (rightSibling->keyCount > minInternal)
            {

                child->keys[child->keyCount] = parent->keys[childIndex];
                child->children[child->keyCount + 1] = rightSibling->children[0];
                child->keyCount++;
                parent->keys[childIndex] = rightSibling->keys[0];

                for (int index = 0; index < rightSibling->keyCount - 1; index++)
                {

                    rightSibling->keys[index] = rightSibling->keys[index + 1];

                }

                for (int index = 0; index < rightSibling->keyCount; index++)
                {

                    rightSibling->children[index] = rightSibling->children[index + 1];

                }

                rightSibling->children[rightSibling->keyCount] = nullptr;
                rightSibling->keyCount--;
                return;

            }

        }

        // Merge internal child with left sibling if available, otherwise right sibling
        if (childIndex > 0)
        {

            BPlusNode<K, V> *leftSibling = parent->children[childIndex - 1];
            leftSibling->keys[leftSibling->keyCount] = parent->keys[childIndex - 1];
            leftSibling->keyCount++;

            for (int index = 0; index < child->keyCount; index++)
            {

                leftSibling->keys[leftSibling->keyCount] = child->keys[index];
                leftSibling->children[leftSibling->keyCount] = child->children[index];
                leftSibling->keyCount++;

            }

            leftSibling->children[leftSibling->keyCount] = child->children[child->keyCount];
            delete child;

            for (int index = childIndex - 1; index < parent->keyCount - 1; index++)
            {

                parent->keys[index] = parent->keys[index + 1];
                parent->children[index + 1] = parent->children[index + 2];

            }

            parent->children[parent->keyCount] = nullptr;
            parent->keyCount--;

        }
        else
        {

            BPlusNode<K, V> *rightSibling = parent->children[childIndex + 1];
            child->keys[child->keyCount] = parent->keys[childIndex];
            child->keyCount++;

            for (int index = 0; index < rightSibling->keyCount; index++)
            {

                child->keys[child->keyCount] = rightSibling->keys[index];
                child->children[child->keyCount] = rightSibling->children[index];
                child->keyCount++;

            }

            child->children[child->keyCount] = rightSibling->children[rightSibling->keyCount];
            delete rightSibling;

            for (int index = childIndex; index < parent->keyCount - 1; index++)
            {

                parent->keys[index] = parent->keys[index + 1];
                parent->children[index + 1] = parent->children[index + 2];

            }

            parent->children[parent->keyCount] = nullptr;
            parent->keyCount--;

        }

    }

    // Recursive posting removal; returns true if the key itself was erased from a leaf
    bool removePostingRecursive(BPlusNode<K, V> *node, const K &key, const V &value, bool &keyErased)
    {

        if (node->isLeaf)
        {

            int position = 0;

            while (position < node->keyCount && node->keys[position] < key)
            {

                position++;

            }

            if (position >= node->keyCount || !(node->keys[position] == key))
            {

                return false;

            }

            if (!this->removeFromSortedList(node->postings[position], value))
            {

                return false;

            }

            if (node->postings[position].size() > 0)
            {

                return true;

            }

            // Posting list is now empty: remove key from leaf
            for (int index = position; index < node->keyCount - 1; index++)
            {

                node->keys[index] = node->keys[index + 1];
                node->postings[index] = node->postings[index + 1];

            }

            node->postings[node->keyCount - 1].clear();
            node->keyCount--;
            keyErased = true;
            return true;

        }

        int childIndex = this->findChildIndex(node, key);
        bool removed = this->removePostingRecursive(node->children[childIndex], key, value, keyErased);

        if (removed && keyErased)
        {

            this->repairChildUnderflow(node, childIndex);

        }

        return removed;

    }

    // Recursive invariant check helper for InvariantChecker
    bool verifyNodeRecursive(BPlusNode<K, V> *node, bool isRoot, int depth, int &expectedLeafDepth, BPlusNode<K, V> *&previousLeaf, string &errorDetail) const
    {

        if (node == nullptr)
        {

            return true;

        }

        if (node->keyCount > this->getMaxKeys())
        {

            errorDetail = "node exceeds maximum keys";
            return false;

        }

        if (!isRoot)
        {

            int minimumKeys = node->isLeaf ? this->getMinLeafKeys() : this->getMinInternalKeys();

            if (node->keyCount < minimumKeys)
            {

                errorDetail = "non-root node underflows minimum key fill";
                return false;

            }

        }

        // Check strict ascending key order within node
        for (int index = 1; index < node->keyCount; index++)
        {

            if (!(node->keys[index - 1] < node->keys[index]))
            {

                errorDetail = "keys inside node are not strictly sorted";
                return false;

            }

        }

        if (node->isLeaf)
        {

            if (node->keyCount == 0)
            {

                errorDetail = "empty leaf node exists";
                return false;

            }

            if (expectedLeafDepth == -1)
            {

                expectedLeafDepth = depth;

            }
            else if (depth != expectedLeafDepth)
            {

                errorDetail = "leaf depths are not uniform";
                return false;

            }

            for (int index = 0; index < node->keyCount; index++)
            {

                if (node->postings[index].size() == 0)
                {

                    errorDetail = "leaf key has empty posting list";
                    return false;

                }

                for (int postingIndex = 1; postingIndex < node->postings[index].size(); postingIndex++)
                {

                    if (!(node->postings[index][postingIndex - 1] < node->postings[index][postingIndex]))
                    {

                        errorDetail = "posting list is not strictly sorted";
                        return false;

                    }

                }

            }

            if (previousLeaf != nullptr)
            {

                if (previousLeaf->next != node)
                {

                    errorDetail = "broken leaf sibling next pointer";
                    return false;

                }

                if (!(previousLeaf->keys[previousLeaf->keyCount - 1] < node->keys[0]))
                {

                    errorDetail = "cross-leaf key ordering violated";
                    return false;

                }

            }

            previousLeaf = node;
            return true;

        }

        // Internal node checks
        for (int childIndex = 0; childIndex <= node->keyCount; childIndex++)
        {

            if (node->children[childIndex] == nullptr)
            {

                errorDetail = "null child pointer in internal node";
                return false;

            }

            if (!this->verifyNodeRecursive(node->children[childIndex], false, depth + 1, expectedLeafDepth, previousLeaf, errorDetail))
            {

                return false;

            }

        }

        // Verify internal separator keys match right-subtree leftmost keys (no stale keys)
        for (int index = 0; index < node->keyCount; index++)
        {

            K rightMin = this->getLeftmostKey(node->children[index + 1]);

            if (!(node->keys[index] == rightMin))
            {

                errorDetail = "stale internal separator key detected";
                return false;

            }

        }

        return true;

    }

public:

    BPlusTree() : BTree<K, V>()
    {

    }

    ~BPlusTree()
    {

    }

    void insert(const K &key, const V &value)
    {

        if (this->root == nullptr)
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

            BPlusNode<K, V> *newRoot = new BPlusNode<K, V>(false);
            newRoot->keys[0] = promotedKey;
            newRoot->children[0] = this->root;
            newRoot->children[1] = newRight;
            newRoot->keyCount = 1;
            this->root = newRoot;

        }

    }

    // Remove a single posting from key; removes key and rebalances tree if posting list becomes empty
    bool removePosting(const K &key, const V &value)
    {

        if (this->root == nullptr)
        {

            return false;

        }

        bool keyErased = false;
        bool removed = this->removePostingRecursive(this->root, key, value, keyErased);

        if (!removed)
        {

            return false;

        }

        if (keyErased)
        {

            if (this->root->isLeaf)
            {

                if (this->root->keyCount == 0)
                {

                    delete this->root;
                    this->root = nullptr;

                }

            }
            else
            {

                if (this->root->keyCount == 0)
                {

                    BPlusNode<K, V> *oldRoot = this->root;
                    this->root = oldRoot->children[0];
                    oldRoot->children[0] = nullptr;
                    delete oldRoot;

                }

                if (this->root != nullptr)
                {

                    this->refreshStaleSeparator(this->root, key);

                }

            }

        }

        return true;

    }

    // Purge every posting matching targetFileId across all leaves using full B+ tree deletion
    void removeAllForFile(unsigned long long targetFileId)
    {

        if (this->root == nullptr)
        {

            return;

        }

        DynamicArray<K> keysToRemove;
        DynamicArray<V> postingsToRemove;
        BPlusNode<K, V> *leaf = this->root;

        while (!leaf->isLeaf)
        {

            leaf = leaf->children[0];

        }

        while (leaf != nullptr)
        {

            for (int index = 0; index < leaf->keyCount; index++)
            {

                for (int postingIndex = 0; postingIndex < leaf->postings[index].size(); postingIndex++)
                {

                    if (leaf->postings[index][postingIndex].getFileID() == targetFileId)
                    {

                        keysToRemove.push(leaf->keys[index]);
                        postingsToRemove.push(leaf->postings[index][postingIndex]);

                    }

                }

            }

            leaf = leaf->next;

        }

        for (int index = 0; index < keysToRemove.size(); index++)
        {

            this->removePosting(keysToRemove[index], postingsToRemove[index]);

        }

    }

    // Exact lookup: pointer to the sorted value list, or nullptr if key is absent
    const DynamicArray<V> *search(const K &key) const
    {

        BPlusNode<K, V> *leaf = this->findLeaf(key);

        if (leaf == nullptr)
        {

            return nullptr;

        }

        for (int index = 0; index < leaf->keyCount; index++)
        {

            if (leaf->keys[index] == key)
            {

                return &leaf->postings[index];

            }

        }

        return nullptr;

    }

    // Range scan from the first key >= prefix along the leaf links while keys start with prefix
    void searchPrefix(const string &prefix, DynamicArray<V> &result) const
    {

        BPlusNode<K, V> *leaf = this->findLeaf(prefix);
        int index = 0;

        if (leaf != nullptr)
        {

            while (index < leaf->keyCount && leaf->keys[index] < prefix)
            {

                index++;

            }

        }

        while (leaf != nullptr)
        {

            for (; index < leaf->keyCount; index++)
            {

                if (!this->startsWith(leaf->keys[index], prefix))
                {

                    return;

                }

                this->mergeValues(result, leaf->postings[index]);

            }

            leaf = leaf->next;
            index = 0;

        }

    }

    // Verify all B+ tree invariants (key order, fill limits, leaf links, sorted postings, no stale keys)
    bool verifyInvariants(string &errorDetail) const
    {

        if (this->root == nullptr)
        {

            return true;

        }

        int expectedLeafDepth = -1;
        BPlusNode<K, V> *previousLeaf = nullptr;

        if (!this->verifyNodeRecursive(this->root, true, 0, expectedLeafDepth, previousLeaf, errorDetail))
        {

            return false;

        }

        if (previousLeaf != nullptr && previousLeaf->next != nullptr)
        {

            errorDetail = "rightmost leaf next pointer is not null";
            return false;

        }

        return true;

    }

};
