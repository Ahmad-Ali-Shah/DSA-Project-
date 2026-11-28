#pragma once

#include "allowedLib.h"

// result element holding hop distance and display path for related BFS command
class RelatedResult
{

private:

    int distance;

    std::string displayDoc;


public:

    // constructor

    RelatedResult(int d = 0, std::string doc = "")
    {

        this->distance = d;

        this->displayDoc = doc;

    }


    // destructor

    ~RelatedResult()
    {

    }


    // getters

    int getDistance() const
    {

        return this->distance;

    }

    std::string getDisplayDoc() const
    {

        return this->displayDoc;

    }


    // setters

    void setDistance(int d)
    {

        this->distance = d;

    }

    void setDisplayDoc(std::string doc)
    {

        this->displayDoc = doc;

    }

};
