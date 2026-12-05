#pragma once

#include "../global.h"

class BloomFilter
{

private:

    int bitCount;

    int hashCount;

    int byteCount;

    unsigned char *bits;

public:

    BloomFilter(int initialBitCount = 32768, int initialHashCount = 3)
    {

        this->bitCount = (initialBitCount > 0) ? initialBitCount : 32768;

        this->hashCount = (initialHashCount > 0) ? initialHashCount : 3;

        this->byteCount = (this->bitCount + 7) / 8;

        this->bits = new unsigned char[this->byteCount];

        for (int index = 0; index < this->byteCount; index++)
        {

            this->bits[index] = 0;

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

        for (int index = 0; index < this->byteCount; index++)
        {

            this->bits[index] = other.bits[index];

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

            for (int index = 0; index < this->byteCount; index++)
            {

                this->bits[index] = other.bits[index];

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

        unsigned long long firstHash = hashStringFnv1a(token);

        unsigned long long secondHash = hashStringDjb2(token) | 1ULL;

        for (int index = 0; index < this->hashCount; index++)
        {

            unsigned long long bitPosition = (firstHash + static_cast<unsigned long long>(index) * secondHash) % static_cast<unsigned long long>(this->bitCount);

            this->bits[bitPosition / 8] |= static_cast<unsigned char>(1 << (bitPosition % 8));

        }

    }

    bool contains(const string &token) const
    {

        if (this->bitCount <= 0 || token.empty())
        {

            return false;

        }

        unsigned long long firstHash = hashStringFnv1a(token);

        unsigned long long secondHash = hashStringDjb2(token) | 1ULL;

        for (int index = 0; index < this->hashCount; index++)
        {

            unsigned long long bitPosition = (firstHash + static_cast<unsigned long long>(index) * secondHash) % static_cast<unsigned long long>(this->bitCount);

            if ((this->bits[bitPosition / 8] & static_cast<unsigned char>(1 << (bitPosition % 8))) == 0)
            {

                return false;

            }

        }

        return true;

    }

    void bitwiseOr(const BloomFilter &other)
    {

        int limit = (this->byteCount < other.byteCount) ? this->byteCount : other.byteCount;

        for (int index = 0; index < limit; index++)
        {

            this->bits[index] |= other.bits[index];

        }

    }

    void clear()
    {

        for (int index = 0; index < this->byteCount; index++)
        {

            this->bits[index] = 0;

        }

    }

    int countSetBits() const
    {

        int count = 0;

        for (int index = 0; index < this->byteCount; index++)
        {

            unsigned char currentByte = this->bits[index];

            while (currentByte > 0)
            {

                count += (currentByte & 1);

                currentByte >>= 1;

            }

        }

        return count;

    }

};
