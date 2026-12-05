#pragma once

#include "../allowedLib.h"

class CountingBloomFilter
{

private:

    int counterCount;

    int hashCount;

    unsigned char *counters;

    unsigned int fnv1a(const string &token) const
    {

        unsigned int hash = 2166136261ULL;

        for (int i = 0; i < static_cast<int>(token.length()); i++)
        {

            hash ^= static_cast<unsigned char>(token[i]);

            hash = (hash * 16777619ULL) & 0xFFFFFFFFULL;

        }

        return hash;

    }

    unsigned int djb2(const string &token) const
    {

        unsigned int hash = 5381ULL;

        for (int i = 0; i < static_cast<int>(token.length()); i++)
        {

            hash = ((hash * 33ULL) + static_cast<unsigned char>(token[i])) & 0xFFFFFFFFULL;

        }

        return (hash | 1ULL);

    }

public:

    CountingBloomFilter(int m = 16, int k = 2)
    {

        this->counterCount = (m > 0) ? m : 16;

        this->hashCount = (k > 0) ? k : 2;

        this->counters = new unsigned char[this->counterCount];

        for (int i = 0; i < this->counterCount; i++)
        {

            this->counters[i] = 0;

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

        for (int i = 0; i < this->counterCount; i++)
        {

            this->counters[i] = other.counters[i];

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

            for (int i = 0; i < this->counterCount; i++)
            {

                this->counters[i] = other.counters[i];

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

        unsigned long long h1 = static_cast<unsigned long long>(this->fnv1a(token));

        unsigned long long h2 = static_cast<unsigned long long>(this->djb2(token));

        for (int i = 0; i < this->hashCount; i++)
        {

            unsigned long long pos = (h1 + static_cast<unsigned long long>(i) * h2) % static_cast<unsigned long long>(this->counterCount);

            if (this->counters[pos] < 15)
            {

                this->counters[pos]++;

            }

        }

    }

    void remove(const string &token)
    {

        if (this->counterCount <= 0 || token.empty())
        {

            return;

        }

        unsigned long long h1 = static_cast<unsigned long long>(this->fnv1a(token));

        unsigned long long h2 = static_cast<unsigned long long>(this->djb2(token));

        for (int i = 0; i < this->hashCount; i++)
        {

            unsigned long long pos = (h1 + static_cast<unsigned long long>(i) * h2) % static_cast<unsigned long long>(this->counterCount);

            if (this->counters[pos] > 0 && this->counters[pos] < 15)
            {

                this->counters[pos]--;

            }

        }

    }

    bool contains(const string &token) const
    {

        if (this->counterCount <= 0 || token.empty())
        {

            return false;

        }

        unsigned long long h1 = static_cast<unsigned long long>(this->fnv1a(token));

        unsigned long long h2 = static_cast<unsigned long long>(this->djb2(token));

        for (int i = 0; i < this->hashCount; i++)
        {

            unsigned long long pos = (h1 + static_cast<unsigned long long>(i) * h2) % static_cast<unsigned long long>(this->counterCount);

            if (this->counters[pos] == 0)
            {

                return false;

            }

        }

        return true;

    }

    int getSaturatedCount() const
    {

        int count = 0;

        for (int i = 0; i < this->counterCount; i++)
        {

            if (this->counters[i] == 15)
            {

                count++;

            }

        }

        return count;

    }

    void clear()
    {

        for (int i = 0; i < this->counterCount; i++)
        {

            this->counters[i] = 0;

        }

    }

};
