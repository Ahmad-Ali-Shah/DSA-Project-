#pragma once

#include "allowedLib.h"



/*


placed all the global 


constant value or static in one 


file so it be easy to find it 


and change it 


*/




const int bPlusTreeOrder = 3;  // m 



/*
as mentioned in pdf


a unique 64-bit number  -> unsigned long long use for that 


given to a line when it is created


*/



unsigned long long globalNextLineId = 1; // number






unsigned long long allocateGlobalLineId()  //  that is assigned to a line when created 
{


    unsigned long long assignedId = globalNextLineId;

    globalNextLineId++;

    return assignedId;


}



// as mention every allocation is tracked 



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
