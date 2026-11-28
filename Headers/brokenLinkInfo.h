#pragma once

#include "allowedLib.h"

// broken link element holding source file and unresolved target info
class BrokenLinkInfo
{

private:

    int sourceFileId;

    std::string sourceDisplay;

    std::string targetName;

    std::string typeStr;


public:

    // constructor

    BrokenLinkInfo(int id = 0, std::string src = "", std::string tgt = "", std::string t = "(link)")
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

    std::string getSourceDisplay() const
    {

        return this->sourceDisplay;

    }

    std::string getTargetName() const
    {

        return this->targetName;

    }

    std::string getTypeStr() const
    {

        return this->typeStr;

    }


    // setters

    void setSourceFileId(int id)
    {

        this->sourceFileId = id;

    }

    void setSourceDisplay(std::string src)
    {

        this->sourceDisplay = src;

    }

    void setTargetName(std::string tgt)
    {

        this->targetName = tgt;

    }

    void setTypeStr(std::string t)
    {

        this->typeStr = t;

    }

};
