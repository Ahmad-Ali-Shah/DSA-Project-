#pragma once

#include "../allowedLib.h"

/*

as mentioned :


-> Broken : 


    every unresolved link or embed


    for each live document in FileID order.


    A document in the same folder
    as the current document is 
    printed by name

     any other by absolute path.




     eg


     root > food $ broken
     notes.txt -> ghost.txt (link)


     and similarly 


     chapter1.txt -> diagram.txt (embed)

     here 

     chapter1.txt is source


     diagram.txt  is target


     and 


     (embed) is basically type string 



     therefore we need tto store that too 


     which one is which for that broken link info is there



*/



class BrokenLinkInfo
{

private:



    int sourceFileId; 


    string sourceDisplay;


    string targetName;


    string typeStr;


public:


    // constructor


    BrokenLinkInfo(int id = 0, string src = "", string tgt = "", string t = "(link)")
    {

        this->sourceFileId = id;

        this->sourceDisplay = src;

        this->targetName = tgt;

        this->typeStr = t;

    }


    // destructor


    ~BrokenLinkInfo()
    {

    }


    // getters


    int getSourceFileId() const
    {

        return this->sourceFileId;

    }


    string getSourceDisplay() const
    {

        return this->sourceDisplay;

    }


    string getTargetName() const
    {

        return this->targetName;

    }


    string getTypeStr() const
    {

        return this->typeStr;

    }


    // setters


    void setSourceFileId(int id)
    {

        this->sourceFileId = id;

    }
    

    void setSourceDisplay(string src)
    {

        this->sourceDisplay = src;

    }


    void setTargetName(string tgt)
    {

        this->targetName = tgt;

    }


    void setTypeStr(string t)
    {

        this->typeStr = t;

    }
    
};
