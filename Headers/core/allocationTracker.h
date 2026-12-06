#pragma once

#include "../global.h"

class AllocationTracker
{

public:

    unsigned long long getMadeCount() const
    {

        return globalAllocationsMade;

    }

    unsigned long long getFreedCount() const
    {

        return globalAllocationsFreed;

    }

    unsigned long long getLiveCount() const
    {

        return getGlobalLiveAllocations();

    }

    bool printReportAndCheckLeaks() const
    {

        return printGlobalAllocationReportAndCheckLeaks();

    }

};



/*


__SANITIZE_ADDRESS__ 


->is a built-in macro 

->hat g++ automatically defines


->only when you compile with 


->-fsanitize=address which is a build in memory bug detector 



*/



#if !defined(__SANITIZE_ADDRESS__)

void *operator new(size_t size)
{

    if (size == 0)
    {

        size = 1;

    }

    void *memory = malloc(size);

    if (memory == nullptr)
    {

        throw bad_alloc();

    }

    recordGlobalAllocation();
    return memory;

}

void *operator new[](size_t size)
{

    if (size == 0)
    {

        size = 1;

    }

    void *memory = malloc(size);

    if (memory == nullptr)
    {

        throw bad_alloc();

    }

    recordGlobalAllocation();
    return memory;

}

void operator delete(void *memory) noexcept
{

    if (memory == nullptr)
    {

        return;

    }

    recordGlobalDeallocation();
    free(memory);

}

void operator delete[](void *memory) noexcept
{

    if (memory == nullptr)
    {

        return;

    }

    recordGlobalDeallocation();
    free(memory);

}

void operator delete(void *memory, size_t) noexcept
{

    if (memory == nullptr)
    {

        return;

    }

    recordGlobalDeallocation();
    free(memory);

}

void operator delete[](void *memory, size_t) noexcept
{

    if (memory == nullptr)
    {

        return;

    }

    recordGlobalDeallocation();
    free(memory);

}
#endif
