#pragma once

#include "../allowedLib.h"
#include "dynamicArray.h"
#include "hashNode.h"

template <class K, class V>
class HashMap
{

private:

    static unsigned long long hashKey(unsigned long long identifier)
    {

        return (identifier * 2654435761ULL) % 4294967296ULL;

    }

    static unsigned long long hashKey(int identifier)
    {

        return hashKey(static_cast<unsigned long long>(identifier));

    }

    static unsigned long long hashKey(const string &text)
    {

        unsigned long long hashValue = 2166136261ULL;
        for (int index = 0; index < static_cast<int>(text.length()); index++)
        {

            hashValue ^= static_cast<unsigned char>(text[index]);
            hashValue = (hashValue * 16777619ULL) % 4294967296ULL;

        }
        return hashValue;

    }

    HashNode<K, V> **buckets;

    int bucketCount;

    int count;

    int getIndex(const K &key) const
    {

        return static_cast<int>(hashKey(key) % static_cast<unsigned long long>(bucketCount));

    }

    void appendNode(HashNode<K, V> *Node)
    {

        Node->next = nullptr;
        int index = getIndex(Node->key);
        if (!buckets[index])
        {

            buckets[index] = Node;
            return;

        }
        HashNode<K, V> *current = buckets[index];
        while (current->next)
        {

            current = current->next;

        }
        current->next = Node;

    }

    // Double the buckets and relink every node
    void rehash()
    {

        HashNode<K, V> **oldBuckets = buckets;
        int oldBucketCount = bucketCount;

        bucketCount *= 2;
        buckets = new HashNode<K, V> *[bucketCount];
        for (int index = 0; index < bucketCount; index++)
        {

            buckets[index] = nullptr;

        }

        for (int index = 0; index < oldBucketCount; index++)
        {

            HashNode<K, V> *current = oldBuckets[index];
            while (current)
            {

                HashNode<K, V> *nextNode = current->next; // save before relinking
                appendNode(current);
                current = nextNode;

            }

        }
        delete[] oldBuckets;

    }

    void destroyNodes()
    {

        for (int index = 0; index < bucketCount; index++)
        {

            HashNode<K, V> *current = buckets[index];
            while (current)
            {

                HashNode<K, V> *nextNode = current->next;
                delete current;
                current = nextNode;

            }
            buckets[index] = nullptr;

        }
        count = 0;

    }

    void copyFrom(const HashMap &other)
    {

        bucketCount = other.bucketCount;
        count = 0;
        buckets = new HashNode<K, V> *[bucketCount];
        for (int index = 0; index < bucketCount; index++)
        {

            buckets[index] = nullptr;

        }

        for (int index = 0; index < other.bucketCount; index++)
        {

            HashNode<K, V> *current = other.buckets[index];
            while (current)
            {

                appendNode(new HashNode<K, V>(current->key, current->value));
                count++;
                current = current->next;

            }

        }

    }

public:

    HashMap(int initialBuckets = 8)
    {

        this->bucketCount = (initialBuckets > 0) ? initialBuckets : 8;
        this->count = 0;
        this->buckets = new HashNode<K, V> *[this->bucketCount];
        for (int index = 0; index < this->bucketCount; index++)
        {

            this->buckets[index] = nullptr;

        }

    }

    HashMap(const HashMap &other)
    {

        copyFrom(other);

    }

    HashMap &operator=(const HashMap &other)
    {

        if (this == &other)
        {

            return *this;

        }
        destroyNodes();
        delete[] buckets;
        copyFrom(other);
        return *this;

    }

    ~HashMap()
    {

        destroyNodes();
        delete[] buckets;

    }

    // True if the key is new or an existing key gets its value updated
    bool insert(const K &key, const V &value)
    {

        V *existing = find(key);
        if (existing)
        {

            *existing = value;
            return false;

        }
        appendNode(new HashNode<K, V>(key, value));
        count++;
        if (count * 4 > bucketCount * 3)
        {

            rehash();

        }
        return true;

    }

    // Pointer to the value, or nullptr if absent
    V *find(const K &key) const
    {

        HashNode<K, V> *current = buckets[getIndex(key)];
        while (current)
        {

            if (current->key == key)
            {

                return &current->value;

            }
            current = current->next;

        }
        return nullptr;

    }

    // Copies the value and returns false if absent
    bool get(const K &key, V &value) const
    {

        V *found = find(key);
        if (!found)
        {

            return false;

        }
        value = *found;
        return true;

    }

    bool contains(const K &key) const
    {

        return find(key) != nullptr;

    }

    bool remove(const K &key)
    {

        int index = getIndex(key);
        HashNode<K, V> *current = buckets[index];
        HashNode<K, V> *previous = nullptr;
        while (current)
        {

            if (current->key == key)
            {

                if (previous)
                {

                    previous->next = current->next;

                }
                else
                {

                    buckets[index] = current->next;

                }
                delete current;
                count--;
                return true;

            }
            previous = current;
            current = current->next;

        }
        return false;

    }

    void clear()
    {

        destroyNodes();

    }

    void getKeys(DynamicArray<K> &keys) const
    {

        for (int index = 0; index < bucketCount; index++)
        {

            HashNode<K, V> *current = buckets[index];
            while (current)
            {

                keys.push(current->key);
                current = current->next;

            }

        }

    }

    int getSize() const
    {

        return count;

    }

    int getBucketCount() const
    {

        return bucketCount;

    }

    bool isEmpty() const
    {

        return count == 0;

    }

};
