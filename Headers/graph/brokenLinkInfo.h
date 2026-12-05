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

    BrokenLinkInfo(int sourceIdentifier = 0, string sourceDisplayName = "", string targetDocumentName = "", string linkType = "(link)")
    {

        this->sourceFileId = sourceIdentifier;

        this->sourceDisplay = sourceDisplayName;

        this->targetName = targetDocumentName;

        this->typeStr = linkType;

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

    void setSourceFileId(int sourceIdentifier)
    {

        this->sourceFileId = sourceIdentifier;

    }

    void setSourceDisplay(string sourceDisplayName)
    {

        this->sourceDisplay = sourceDisplayName;

    }

    void setTargetName(string targetDocumentName)
    {

        this->targetName = targetDocumentName;

    }

    void setTypeStr(string linkType)
    {

        this->typeStr = linkType;

    }

};
