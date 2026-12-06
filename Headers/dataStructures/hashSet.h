#pragma once

#include "../allowedLib.h"
#include "hashMap.h"

template <class K>


class HashSet
{

private:


    HashMap<K, bool> map; //map only keeys and check weather there or not 


public:


    HashSet(int initialBuckets = 8) : map(initialBuckets)
    {

    }


    bool insert(const K &key)
    {

        return map.insert(key, true); // false if already present


    }

    bool contains(const K &key) const
    {

        return map.contains(key);


    }


    bool remove(const K &key)
    {


        return map.remove(key);


    }


    void clear()
    {

        map.clear();


    }

    void getKeys(DynamicArray<K> &keys) const
    {


        map.getKeys(keys);


    }

    int getSize() const
    {

        return map.getSize();

    }

    bool isEmpty() const
    {

        return map.isEmpty();

    }

};
