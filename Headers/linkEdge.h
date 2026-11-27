#pragma once

#include "allowedLib.h"

// edge representing a directed link to another document
class LinkEdge
{

private:

    int targetFileId;

    int linkCount;


public:

    // constructor

    LinkEdge(int targetId = 0, int count = 1)
    {

        this->targetFileId = targetId;

        this->linkCount = count;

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

        return this->linkCount;

    }


    // setters

    void setTargetFileId(int targetId)
    {

        this->targetFileId = targetId;

    }

    void setLinkCount(int count)
    {

        this->linkCount = count;

    }

};
