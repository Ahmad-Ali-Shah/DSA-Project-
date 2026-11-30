#pragma once

#include "../allowedLib.h"

/*

pre read:


-> Normally in obsedian if i type [[notex.txt]]


-> yet i did not created it then it creates an unresolved link 


-> which is nothing but an edge that has that document name and its weight


-> since it points to AN UN CREATED LINK SO IT HAS THAT ONE'S NAME AS STRING AS MENTIONED BELOW 


here is what project pdf talked about 



" A link is resolved through the path table when it is saved.

If its target is not a live document ( means doesn't exist )

it is kept in the source’s unresolved list instead."


Whenever a document is 

      ->created

      ->forked or restored
      
      
      the unresolved lists of all documents

       (at most 50)

       are scanned and matching entries
       
       become edges. 





*/



class UnresolvedLink
{

private:


    string targetDocumentName;


    int edgeWeight; // edge count for un resolved one 

    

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
