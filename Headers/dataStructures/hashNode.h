#pragma once

#include "../allowedLib.h"

template <class K, class V>
class HashMap;

template <class K, class V>
class HashNode
{

    template <class KeyType, class ValueType>
    friend class HashMap;

private:

    K key;

    V value;

    HashNode *next;

public:

    HashNode(const K &key, const V &value)
    {

        this->key = key;
        this->value = value;
        this->next = nullptr;

    }

    const K &getKey() const
    {

        return this->key;

    }

    const V &getValue() const
    {

        return this->value;

    }

    V &getValue()
    {

        return this->value;

    }

    HashNode *getNext() const
    {

        return this->next;

    }

    void setValue(const V &newValue)
    {

        this->value = newValue;

    }

    void setNext(HashNode *nextNode)
    {

        this->next = nextNode;

    }

};
