#pragma once

#include "../allowedLib.h"

// edge representing a directed link to another document
class LinkEdge
{

private:

    int targetFileId;

    int edgeWeight; // edge count representing multi-links as weight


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

    int getEdgeWeight() const
    {

        return this->edgeWeight;

    }

    int getEdgeCount() const
    {

        return this->edgeWeight;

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

    void setEdgeWeight(int weight)
    {

        this->edgeWeight = weight;

    }

    void setEdgeCount(int count)
    {

        this->edgeWeight = count;

    }

    void setLinkCount(int count)
    {

        this->edgeWeight = count;

    }

};
