#pragma once

#include "../allowedLib.h"

class BloomFilter
{

private:

    int bitCount;

    int hashCount;

    int byteCount;

    unsigned char *bits;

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

    BloomFilter(int m = 32768, int k = 3)
    {

        this->bitCount = (m > 0) ? m : 32768;

        this->hashCount = (k > 0) ? k : 3;

        this->byteCount = (this->bitCount + 7) / 8;

        this->bits = new unsigned char[this->byteCount];

        for (int i = 0; i < this->byteCount; i++)
        {

            this->bits[i] = 0;

        }

    }

    ~BloomFilter()
    {

        if (this->bits != nullptr)
        {

            delete[] this->bits;

            this->bits = nullptr;

        }

    }

    BloomFilter(const BloomFilter &other)
    {

        this->bitCount = other.bitCount;

        this->hashCount = other.hashCount;

        this->byteCount = other.byteCount;

        this->bits = new unsigned char[this->byteCount];

        for (int i = 0; i < this->byteCount; i++)
        {

            this->bits[i] = other.bits[i];

        }

    }

    BloomFilter &operator=(const BloomFilter &other)
    {

        if (this != &other)
        {

            if (this->bits != nullptr)
            {

                delete[] this->bits;

            }

            this->bitCount = other.bitCount;

            this->hashCount = other.hashCount;

            this->byteCount = other.byteCount;

            this->bits = new unsigned char[this->byteCount];

            for (int i = 0; i < this->byteCount; i++)
            {

                this->bits[i] = other.bits[i];

            }

        }

        return *this;

    }

    int getBitCount() const
    {

        return this->bitCount;

    }

    int getHashCount() const
    {

        return this->hashCount;

    }

    void insert(const string &token)
    {

        if (this->bitCount <= 0 || token.empty())
        {

            return;

        }

        unsigned long long h1 = static_cast<unsigned long long>(this->fnv1a(token));

        unsigned long long h2 = static_cast<unsigned long long>(this->djb2(token));

        for (int i = 0; i < this->hashCount; i++)
        {

            unsigned long long pos = (h1 + static_cast<unsigned long long>(i) * h2) % static_cast<unsigned long long>(this->bitCount);

            this->bits[pos / 8] |= static_cast<unsigned char>(1 << (pos % 8));

        }

    }

    bool contains(const string &token) const
    {

        if (this->bitCount <= 0 || token.empty())
        {

            return false;

        }

        unsigned long long h1 = static_cast<unsigned long long>(this->fnv1a(token));

        unsigned long long h2 = static_cast<unsigned long long>(this->djb2(token));

        for (int i = 0; i < this->hashCount; i++)
        {

            unsigned long long pos = (h1 + static_cast<unsigned long long>(i) * h2) % static_cast<unsigned long long>(this->bitCount);

            if ((this->bits[pos / 8] & static_cast<unsigned char>(1 << (pos % 8))) == 0)
            {

                return false;

            }

        }

        return true;

    }

    void bitwiseOr(const BloomFilter &other)
    {

        int limit = (this->byteCount < other.byteCount) ? this->byteCount : other.byteCount;

        for (int i = 0; i < limit; i++)
        {

            this->bits[i] |= other.bits[i];

        }

    }

    void clear()
    {

        for (int i = 0; i < this->byteCount; i++)
        {

            this->bits[i] = 0;

        }

    }

    int countSetBits() const
    {

        int count = 0;

        for (int i = 0; i < this->byteCount; i++)
        {

            unsigned char b = this->bits[i];

            while (b > 0)
            {

                count += (b & 1);

                b >>= 1;

            }

        }

        return count;

    }

};
