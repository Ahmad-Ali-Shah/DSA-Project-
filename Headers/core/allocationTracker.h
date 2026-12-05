#pragma once

#include "../allowedLib.h"

class AllocationTracker
{

private:

    static unsigned long long &getMadeRef()
    {

        static unsigned long long allocationsMade = 0;

        return allocationsMade;

    }

    static unsigned long long &getFreedRef()
    {

        static unsigned long long allocationsFreed = 0;

        return allocationsFreed;

    }

    static bool &getEnabledRef()
    {

        static bool trackingEnabled = true;

        return trackingEnabled;

    }

public:

    static void recordAllocation()
    {

        if (getEnabledRef())
        {

            getMadeRef()++;

        }

    }

    static void recordDeallocation()
    {

        if (getEnabledRef())
        {

            getFreedRef()++;

        }

    }

    static unsigned long long getMadeCount()
    {

        return getMadeRef();

    }

    static unsigned long long getFreedCount()
    {

        return getFreedRef();

    }

    static unsigned long long getLiveCount()
    {

        if (getMadeRef() >= getFreedRef())
        {

            return getMadeRef() - getFreedRef();

        }

        return 0;

    }

    static bool printReportAndCheckLeaks()
    {

        getEnabledRef() = false;

        unsigned long long made = getMadeCount();

        unsigned long long freed = getFreedCount();

        unsigned long long live = getLiveCount();

        cout << "allocations: " << made << " made, " << freed << " freed, " << live << " live\n";

        if (live > 0)
        {

            cout << "LEAK: " << live << " live allocations\n";

            return false;

        }

        return true;

    }

};

#if !defined(__SANITIZE_ADDRESS__)
void *operator new(size_t size)
{

    AllocationTracker::recordAllocation();

    void *memory = malloc(size == 0 ? 1 : size);

    if (memory == nullptr)
    {

        throw bad_alloc();

    }

    return memory;

}

void *operator new[](size_t size)
{

    AllocationTracker::recordAllocation();

    void *memory = malloc(size == 0 ? 1 : size);

    if (memory == nullptr)
    {

        throw bad_alloc();

    }

    return memory;

}

void operator delete(void *memory) noexcept
{

    if (memory != nullptr)
    {

        AllocationTracker::recordDeallocation();

        free(memory);

    }

}

void operator delete[](void *memory) noexcept
{

    if (memory != nullptr)
    {

        AllocationTracker::recordDeallocation();

        free(memory);

    }

}

void operator delete(void *memory, size_t) noexcept
{

    if (memory != nullptr)
    {

        AllocationTracker::recordDeallocation();

        free(memory);

    }

}

void operator delete[](void *memory, size_t) noexcept
{

    if (memory != nullptr)
    {

        AllocationTracker::recordDeallocation();

        free(memory);

    }

}
#endif
