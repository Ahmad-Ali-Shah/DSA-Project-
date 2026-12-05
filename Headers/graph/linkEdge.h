#pragma once

#include "../allowedLib.h"



class LinkEdge
{

private:

/*

As mentioned in pdf

An edge is (other FileID, count)



*/


    int targetFileId; // file id

    int edgeWeight; // file count

public:

    // constructor

    LinkEdge(int targetId = 0, int weight = 1)
    {

        this->targetFileId = targetId;

        this->edgeWeight = weight;

    }

    // destructor

    ~LinkEdge()
    {

    }

    // getters

    int getTargetFileId() const
    {

        return this->targetFileId;

    }

    int getLinkCount() const
    {

        return this->edgeWeight;

    }

    // setters

    void setTargetFileId(int targetId)
    {

        this->targetFileId = targetId;

    }

    void setLinkCount(int count)
    {

        this->edgeWeight = count;

    }

};
