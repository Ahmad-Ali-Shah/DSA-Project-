#pragma once

#include "../allowedLib.h"

/*

as mentioned

related <h>: every document within h links

found by breadth-first search

along outgoing links with a ring queue

printed in BFS order with its distance.

eg

root > food > recipes.txt $ related 2
1 breakfast.txt
1 shopping.txt
2 market.txt

here 1 , 2 are hop count mentioned here by distance ie telling

"HOW MANY LINKS FAR THAT DOCUMENT IS FROM THE STARTING ONE ??"

*/





class BfsItem
{

private:

    int fileId; // id of traversed node

    int distance; // distance away from starting node

public:



    // constructor



    BfsItem(int targetFileId = 0, int hopDistance = 0)
    {

        this->fileId = targetFileId;

        this->distance = hopDistance;

    }





    // destructor



    ~BfsItem()
    {

    }



    // getters


    int getFileId() const
    {

        return this->fileId;

    }

    int getDistance() const
    {

        return this->distance;

    }


    // setters



    void setFileId(int targetFileId)
    {

        this->fileId = targetFileId;

    }

    void setDistance(int hopDistance)
    {

        this->distance = hopDistance;

    }
    

    
};
