#pragma once

#include "../global.h"





class CountingBloomFilter
{

private:


    int counterCount;


    int hashCount;


    unsigned char *counters;// for checking  that How many currently blocked words hashed to slot i

   


public:


    CountingBloomFilter(int initialCounterCount = 16, int initialHashCount = 2)
    {

        this->counterCount = (initialCounterCount > 0) ? initialCounterCount : 16;


        this->hashCount = (initialHashCount > 0) ? initialHashCount : 2;
        

        this->counters = new unsigned char[this->counterCount];


        for (int index = 0; index < this->counterCount; index++)
        {

            this->counters[index] = 0;

        }

    }


    ~CountingBloomFilter()
    {

        if (this->counters != nullptr)
        {

            delete[] this->counters;

            this->counters = nullptr;

        }

    }


    CountingBloomFilter(const CountingBloomFilter &other)
    {

        this->counterCount = other.counterCount;

        this->hashCount = other.hashCount;

        this->counters = new unsigned char[this->counterCount];

        for (int index = 0; index < this->counterCount; index++)
        {

            this->counters[index] = other.counters[index];

        }

    }


    CountingBloomFilter &operator=(const CountingBloomFilter &other)
    {

        if (this != &other)
        {

            if (this->counters != nullptr)
            {

                delete[] this->counters;

            }

            this->counterCount = other.counterCount;

            this->hashCount = other.hashCount;

            this->counters = new unsigned char[this->counterCount];

            for (int index = 0; index < this->counterCount; index++)
            {

                this->counters[index] = other.counters[index];

            }

        }

        return *this;

    }


    int getCounterCount() const
    {

        return this->counterCount;

    }

    int getHashCount() const
    {

        return this->hashCount;

    }



    void insert(const string &token)
    {

        if (this->counterCount <= 0 || token.empty())
        {

            return;

        }

        // same algoritham of hashing for the bloom filter


        unsigned long long firstHash = hashStringFnv1a(token);


        unsigned long long secondHash = hashStringDjb2(token) | 1ULL;


        for (int index = 0; index < this->hashCount; index++)
        {

            unsigned long long counterPosition = (firstHash + static_cast<unsigned long long>(index) * secondHash) % static_cast<unsigned long long>(this->counterCount);


            if (this->counters[counterPosition] < 15)
            {

                this->counters[counterPosition]++; // add increment if there 

            }

        }

    }

    void remove(const string &token)
    {

        if (this->counterCount <= 0 || token.empty())
        {

            return;

        }

        unsigned long long firstHash = hashStringFnv1a(token);

        unsigned long long secondHash = hashStringDjb2(token) | 1ULL;

        for (int index = 0; index < this->hashCount; index++)
        {

            unsigned long long counterPosition = (firstHash + static_cast<unsigned long long>(index) * secondHash) % static_cast<unsigned long long>(this->counterCount);

            if (this->counters[counterPosition] > 0 && this->counters[counterPosition] < 15)
            {

                this->counters[counterPosition]--; // remove decrement 

            }

        }

    }

    bool contains(const string &token) const
    {

        if (this->counterCount <= 0 || token.empty())
        {

            return false;

        }

        unsigned long long firstHash = hashStringFnv1a(token);

        unsigned long long secondHash = hashStringDjb2(token) | 1ULL;

        for (int index = 0; index < this->hashCount; index++)
        {

            unsigned long long counterPosition = (firstHash + static_cast<unsigned long long>(index) * secondHash) % static_cast<unsigned long long>(this->counterCount);

            if (this->counters[counterPosition] == 0)
            {

                return false; // definately no 

            }

        }

        return true; 

        // here we have furtheer two checks


        // if mapped to same bit

        // and in the broken one 

        // set that to true positive its bad true

        // if not then false positive 

        

    }

    int getSaturatedCount() const
    {

        int count = 0;

        for (int index = 0; index < this->counterCount; index++)
        {

            if (this->counters[index] == 15)
            {

                count++;

            }

        }

        return count;

    }

    bool verifyCountersWithinLimit() const
    {

        for (int index = 0; index < this->counterCount; index++)
        {

            if (this->counters[index] > 15)
            {

                return false;

            }

        }

        return true;

    }

    void clear()
    {

        for (int index = 0; index < this->counterCount; index++)
        {

            this->counters[index] = 0;

        }

    }

};


