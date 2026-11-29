#pragma once

#include "../allowedLib.h"

// queue element holding BFS traversal state
class BfsItem
{

private:

    int fileId;

    int distance;


public:

    // constructor

    BfsItem(int id = 0, int d = 0)
    {

        this->fileId = id;

        this->distance = d;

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

    void setFileId(int id)
    {

        this->fileId = id;

    }

    void setDistance(int d)
    {

        this->distance = d;

    }

};
