#pragma once

#include "../allowedLib.h"



/*

here we concider different document as one sperate node

and the edge in between them 

is represented by 

link edge

*/



class LinkEdge
{

private:

/*


As mentioned in pdf 


An edge is (other FileID, count)


because a document can link 


to the same target more than once


edges stay in the order they were first created.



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
