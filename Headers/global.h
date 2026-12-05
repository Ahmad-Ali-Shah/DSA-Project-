#pragma once

#include "allowedLib.h"



/*


placed all the global 


constant value or static in one 


file so it be easy to find it 


and change it 


*/




const int bPlusTreeOrder = 3;  // m 





unsigned long long globalNextLineId = 1; // unique number given to line when created 






unsigned long long allocateGlobalLineId()  //  that is assigned to a line when created 
{


    unsigned long long assignedId = globalNextLineId;

    globalNextLineId++;

    return assignedId;


}



// as mention every allocation is tracked 



unsigned long long globalAllocationsMade = 0; // count every allocations 



unsigned long long globalAllocationsFreed = 0; // count every deletion 





bool globalAllocationTrackingEnabled = true; // its normally use for two concept 



/*


when globalAllocationTrackingEnabled  


-> is one its counting each allocation and deletion


-> is off :


during the exit command 

normally all the commands are ended

suppose you wrote

cout<< some statement that make the call of new allocation then 

it be incremented

which it must not do


so yeah for that global allocation tracker then make it zero 


*/






// record allocations and de allocations 


void recordGlobalAllocation()
{

    if (globalAllocationTrackingEnabled)
    {

        globalAllocationsMade++; // if enable then increment 

    }

}

void recordGlobalDeallocation()
{

    if (globalAllocationTrackingEnabled)
    {

        globalAllocationsFreed++;// if enable then increment

    }

}






unsigned long long getGlobalLiveAllocations()
{

    if (globalAllocationsMade >= globalAllocationsFreed)
    {

        return globalAllocationsMade - globalAllocationsFreed; // total live allocations = total allocations done - total de allocations 

    }

    return 0;

}




// when exit is clicked all the all the allocation and de allocations are printed 


// by running that function 


bool printGlobalAllocationReportAndCheckLeaks()
{



    globalAllocationTrackingEnabled = false; // set the tracker false so further allocation dont effect the current allocations and de allocaitons made so far 
    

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


// as mentioned in project pdf 


// in the heading of hash function


/*


integer keys use 


hash(id) = (id × 2654435761) mod 2^32

and ull for 64 bits 

handling 



*/


unsigned long long hashIntegerKey(unsigned long long identifier) 
{


   
    return (identifier * 2654435761ULL) % 4294967296ULL; // 2^32 = 4,294,967,296 



}







unsigned long long hashSignedIntegerKey(int identifier)
{

    
    return hashIntegerKey(static_cast<unsigned long long>(identifier)); // for commit we are using int so it be cast back to ull



}



/*

hash fnv-1a 32 bit 

for strings algoritham



strings use FNV-1a 32-bit 

(

->start 2166136261;
->for each byte:
->XOR the byte, 
->multiply by 16777619,
->mod 2^32
  
)



2^32 = 4,294,967,296 


*/




unsigned long long hashStringFnv1a(const string &text)
{

    unsigned long long hashValue = 2166136261ULL; // start 2166136261


    

    for (int index = 0; index < static_cast<int>(text.length()); index++) // for each byte
    {


        hashValue ^= static_cast<unsigned char>(text[index]); // XOR the byte by hash value

         

        

        hashValue = (hashValue * 16777619ULL) % 4294967296ULL;  // multiply and mod at same time



    }

    return hashValue;

}



/*

as mentioned in pdf



 (

-> djb2
 
 ->start 5381
 
 ->then h = h×33 + byte
 
 
 ) 


*/


unsigned long long hashStringDjb2(const string &text)
{

    unsigned long long hashValue = 5381ULL; // start 5381


    for (int index = 0; index < static_cast<int>(text.length()); index++)
    {

         

        
        hashValue = ((hashValue * 33ULL) + static_cast<unsigned char>(text[index])) & 0xFFFFFFFFULL; // update hash by  h×33 + byte 



       

    }

    return hashValue;

}



int roundHalfUpValue(double value)
{


    return static_cast<int>(floor(value + 0.5)); // as mentioned "rounded to whole percent, halves up"



} // as whole percentage so round to int 


