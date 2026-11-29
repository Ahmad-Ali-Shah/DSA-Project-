#pragma once

#include "../allowedLib.h"

// broken link element holding source file and unresolved target info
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
