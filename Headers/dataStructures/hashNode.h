#pragma once

#include "../allowedLib.h"



// here in hash map wee look for 

// 1) k value What you search by

// 2) v value what you get btw 
 


template <class K, class V>

class HashMap;


template <class K, class V>


// linked list implementation 


class HashNode
{

    template <class KeyType, class ValueType>

    friend class HashMap; // since i did not make public getters and setters so better to make it friend function


private:

    K key; // search

    V value; // result 

    HashNode *next;

public:


    // constructor

    HashNode(const K &key, const V &value)
    {

        this->key = key;

        this->value = value;

        this->next = nullptr;


    }

   
    // getters 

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
    


    // setters 


    void setValue(const V &newValue)
    {

        this->value = newValue;

    }

    void setNext(HashNode *nextNode)
    {

        this->next = nextNode;

    }

};
