#pragma once

#include "../allowedLib.h"

// result element holding hop distance and display path for related BFS command
class RelatedResult
{

private:

    int distance;

    string displayDoc;


public:

    // constructor

    RelatedResult(int d = 0, string doc = "")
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

    string getDisplayDoc() const
    {

        return this->displayDoc;

    }


    // setters

    void setDistance(int d)
    {

        this->distance = d;

    }

    void setDisplayDoc(string doc)
    {

        this->displayDoc = doc;

    }

};
