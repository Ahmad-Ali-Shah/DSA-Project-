#pragma once

#include "../global.h"

class BloomFilter
{

private:

    int bitCount; // Total number of bits in the Bloom filter

    int hashCount; // Number of hash positions checked

    int byteCount; // How many bytes are needed to hold bitCount bits

    unsigned char *bits; // Dynamic byte array  storing all the bits (0 or 1) use unsigned as it starts from 0-255 


public:

    BloomFilter(int initialBitCount = 32768, int initialHashCount = 3)
    {


        /*
        
        as mentioned

        Every commit holds a Bloom filter 
        (default 4 KB, k = 3, tunable)
        
        over the tokens of the document 

        as of that commit.
        
        
        
        
        */


        this->bitCount = (initialBitCount > 0) ? initialBitCount : 32768; // 4kb = 32768 bits 


        this->hashCount = (initialHashCount > 0) ? initialHashCount : 3;



        // sincee c++ integer divisons round 

        // and we need to round it up

        // that's why 

        // we are ceiling it 

        // ie = (n+d-1)/d  ie n+ 8-1/8 = n+7/8 so it round up and cover all left over bits 



        
        this->byteCount = (this->bitCount + 7) / 8;


        this->bits = new unsigned char[this->byteCount];



        for (int index = 0; index < this->byteCount; index++)
        {


            this->bits[index] = 0; // set whole bits to zero 

 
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

        if (this != &other) // different instance 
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


    /*
    
    as mentioned

    Bloom filters use h1 = FNV-1a(token) and h2 = djb2(token) | 1 
    
    (djb2: start 5381, then h = h × 33 + byte)  done in global one 
    
    with position(i) = (h1 + i · h2)
    
    
    mod m in 64-bit arithmetic
    
    
    
    */
    void insert(const string &token)
    {

        if (this->bitCount <= 0 || token.empty())
        {

            return;

        }

        unsigned long long firstHash = hashStringFnv1a(token); // global helpers can be used any time 


        unsigned long long secondHash = hashStringDjb2(token) | 1ULL;


        for (int index = 0; index < this->hashCount; index++)
        {

            // h1+h2*i and we must cast to long long and then mode it in 64 bits architecture ie nothing but ull

            unsigned long long bitPosition = (firstHash + static_cast<unsigned long long>(index) * secondHash) % static_cast<unsigned long long>(this->bitCount);


            this->bits[bitPosition / 8] |= static_cast<unsigned char>(1 << (bitPosition % 8));


        }

    }

    // insert use | to insert that key and contain creates the same mask and check weather its there or not


    // we have use bool insted of char as bool take more space then of char 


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

    // counts how many total bits in the entire Bloom filter are currently 1


    int countSetBits() const
    {

        int count = 0;

        for (int index = 0; index < this->byteCount; index++)
        {

            unsigned char currentByte = this->bits[index];

            while (currentByte > 0)
            {

                count += (currentByte & 1); // take the and of right most byte and check weather one 

                currentByte >>= 1; // if so move forward 

            }

        }

        return count;

    }

};
