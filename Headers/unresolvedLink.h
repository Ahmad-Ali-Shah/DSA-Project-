#pragma once

#include "allowedLib.h"

// unresolved link to a document not yet created
class UnresolvedLink
{

private:

    std::string targetDocumentName;

    int linkCount;


public:

    // constructor

    UnresolvedLink(std::string name = "", int count = 1)
    {

        this->targetDocumentName = name;

        this->linkCount = count;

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

    int getLinkCount() const
    {

        return this->linkCount;

    }


    // setters

    void setTargetDocumentName(std::string name)
    {

        this->targetDocumentName = name;

    }

    void setLinkCount(int count)
    {

        this->linkCount = count;

    }

};
