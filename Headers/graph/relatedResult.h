#pragma once

#include "../allowedLib.h"


/*


RelatedResult is the final output packet 

produced by the related <h> command

after Breadth-First Search (BFS) 

finishes running.



wrt to the pdf output 


1 file.txt

here 1 is distance ie how many links that particular file is away from that one node


file.txt is basically a display doc btw 




*/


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
