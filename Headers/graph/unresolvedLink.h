#pragma once

#include "../allowedLib.h"

// unresolved link to a document not yet created
class UnresolvedLink
{

private:

    string targetDocumentName;

    int edgeWeight; // edge count representing unresolved multi-links as weight


public:

    // constructor

    UnresolvedLink(string name = "", int weight = 1)
    {

        this->targetDocumentName = name;

        this->edgeWeight = weight;

    }


    // destructor

    ~UnresolvedLink()
    {

    }


    // getters

    string getTargetDocumentName() const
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

    void setTargetDocumentName(string name)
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
