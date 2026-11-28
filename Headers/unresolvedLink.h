#pragma once

#include "allowedLib.h"

// unresolved link to a document not yet created
class UnresolvedLink
{

private:

    std::string targetDocumentName;

    int edgeWeight; // edge count representing unresolved multi-links as weight


public:

    // constructor

    UnresolvedLink(std::string name = "", int weight = 1)
    {

        this->targetDocumentName = name;

        this->edgeWeight = weight;

    }


    // destructor

    ~UnresolvedLink()
    {

    }


    // getters

    std::string getTargetDocumentName() const
    {

        return this->targetDocumentName;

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

    void setTargetDocumentName(std::string name)
    {

        this->targetDocumentName = name;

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
