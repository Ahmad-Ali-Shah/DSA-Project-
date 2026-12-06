#pragma once

#include "../global.h"
#include "dynamicArray.h"
#include "hashNode.h"

template <class K, class V>
class HashMap
{

private:


    unsigned long long hashKey(unsigned long long identifier) const
    {

        return hashIntegerKey(identifier);


    }


    unsigned long long hashKey(int identifier) const
    {


        return hashSignedIntegerKey(identifier);


    }


    unsigned long long hashKey(const string &text) const
    {

        return hashStringFnv1a(text); // hash for string 


    }


    HashNode<K, V> **buckets; // slots in hash table 


    int bucketCount;


    int count;


    int getIndex(const K &key) const
    {


         // as mentioned

         /*
         
         hash(id) = (id × 2654435761) mod 2^32
         
         bucket = hash mod buckets
            
         L1: hash 2654435761 -> bucket 1   
         
         L9: hash 2415085369 -> bucket 1
         
         
         */


        return static_cast<int>(hashKey(key) % static_cast<unsigned long long>(bucketCount));


        

    }




    void appendNode(HashNode<K, V> *Node)
    {

    
        Node->next = nullptr;


        int index = getIndex(Node->key);



        if (!buckets[index]) // if no exist bugets then we shall insert node simply 
        {

            buckets[index] = Node;


            return;



        }


        HashNode<K, V> *current = buckets[index];


        while (current->next)
        {

            current = current->next; // travese to the end CHANNING 


        }

        current->next = Node; //  INSERT THERE 


    }

    


    /*

     AS MENTIONED 


     Separate chaining

     
     when size / buckets becomes strictly greater than 0.75 
     

     after an insert

    
     double the buckets and reinsert every entry
    
    
    
    */


    void rehash()
    {

        HashNode<K, V> **oldBuckets = buckets;


        int oldBucketCount = bucketCount; 



        bucketCount *= 2; // SINCE UPCOMING ADD EXTRA SLOTS FOR THAT SO COLLISIONS DROPS THERE 



        buckets = new HashNode<K, V> *[bucketCount];


        
        for (int index = 0; index < bucketCount; index++)
        {

            buckets[index] = nullptr;

        }


        for (int index = 0; index < oldBucketCount; index++)
        {


            HashNode<K, V> *current = oldBuckets[index];

            while (current) // push the child to there so it saves collision 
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


            HashNode<K, V> * current = buckets[index];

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

                appendNode(new HashNode<K, V>(current->key, current->value)); // copy values and update 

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

        destroyNodes(); // proper de allocations 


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

            *existing = value; // updatee with value since its by value so updating that never change 

            return false;


        }


        appendNode(new HashNode<K, V>(key, value));


        count++;



        // as mentioned

        /*
        


        count / bucketCount > 0.75


        count / bucketCount > 3/4


        4 count > 3 bucket count 

        */


        if (count * 4 > bucketCount * 3)
        {

            rehash();

        }



        return true;


    }

    // Pointer to the value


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


    // Copies the value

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


    // simply linked list deletion 


    bool remove(const K &key)
    {

        int index = getIndex(key);

        HashNode<K, V> *current = buckets[index];


        HashNode<K, V> *previous = nullptr;


        while (current)
        {


            // if found update parent move and deletee

            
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


            // if not found simplee linked list traversal


            previous = current;
            current = current->next;

        }
        return false;

    }


    void clear()
    {

        destroyNodes();

    }

    // getters 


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
