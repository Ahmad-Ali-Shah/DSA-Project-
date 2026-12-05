#pragma once

#include "allowedLib.h"

// Compile-time B+ tree order (at least 3)
const int bPlusTreeOrder = 3;

// Global monotonic LineID counter (shared across all documents)
unsigned long long globalNextLineId = 1;

unsigned long long allocateGlobalLineId()
{

    unsigned long long assignedId = globalNextLineId;
    globalNextLineId++;
    return assignedId;

}

void resetGlobalLineId()
{

    globalNextLineId = 1;

}

// Global command tick counter read through now()
int globalCommandTick = 0;

int now()
{

    return globalCommandTick;

}

int advanceNowTick()
{

    globalCommandTick++;
    return globalCommandTick;

}

void resetNowTick()
{

    globalCommandTick = 0;

}

// Global allocation tracking state
unsigned long long globalAllocationsMade = 0;

unsigned long long globalAllocationsFreed = 0;

bool globalAllocationTrackingEnabled = true;

void recordGlobalAllocation()
{

    if (globalAllocationTrackingEnabled)
    {

        globalAllocationsMade++;

    }

}

void recordGlobalDeallocation()
{

    if (globalAllocationTrackingEnabled)
    {

        globalAllocationsFreed++;

    }

}

unsigned long long getGlobalLiveAllocations()
{

    if (globalAllocationsMade >= globalAllocationsFreed)
    {

        return globalAllocationsMade - globalAllocationsFreed;

    }

    return 0;

}

bool printGlobalAllocationReportAndCheckLeaks()
{

    globalAllocationTrackingEnabled = false;
    unsigned long long madeCount = globalAllocationsMade;
    unsigned long long freedCount = globalAllocationsFreed;
    unsigned long long liveCount = (madeCount >= freedCount) ? (madeCount - freedCount) : 0;

    cout << "allocations: " << madeCount << " made, " << freedCount << " freed, " << liveCount << " live\n";

    if (liveCount > 0)
    {

        cout << "LEAK: " << liveCount << " live allocations\n";
        return false;

    }

    return true;

}

// Global hash functions required by the specification
unsigned long long hashIntegerKey(unsigned long long identifier)
{

    return (identifier * 2654435761ULL) % 4294967296ULL;

}

unsigned long long hashSignedIntegerKey(int identifier)
{

    return hashIntegerKey(static_cast<unsigned long long>(identifier));

}

unsigned long long hashStringFnv1a(const string &text)
{

    unsigned long long hashValue = 2166136261ULL;

    for (int index = 0; index < static_cast<int>(text.length()); index++)
    {

        hashValue ^= static_cast<unsigned char>(text[index]);
        hashValue = (hashValue * 16777619ULL) % 4294967296ULL;

    }

    return hashValue;

}

unsigned long long hashStringDjb2Odd(const string &text)
{

    unsigned long long hashValue = 5381ULL;

    for (int index = 0; index < static_cast<int>(text.length()); index++)
    {

        hashValue = ((hashValue * 33ULL) + static_cast<unsigned char>(text[index])) & 0xFFFFFFFFULL;

    }

    return hashValue | 1ULL;

}

int roundHalfUpValue(double value)
{

    return static_cast<int>(floor(value + 0.5));

}
