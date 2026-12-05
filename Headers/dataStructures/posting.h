#pragma once

#include "../allowedLib.h"

class Posting
{

private:

    unsigned long long fileID;

    unsigned long long lineID;

public:

    Posting(unsigned long long fileID = 0, unsigned long long lineID = 0)
    {

        this->fileID = fileID;
        this->lineID = lineID;

    }

    unsigned long long getFileID() const
    {

        return this->fileID;

    }

    unsigned long long getLineID() const
    {

        return this->lineID;

    }

    void setFileID(unsigned long long identifier)
    {

        this->fileID = identifier;

    }

    void setLineID(unsigned long long identifier)
    {

        this->lineID = identifier;

    }

    bool operator<(const Posting &other) const
    {

        if (this->fileID != other.fileID)
        {

            return this->fileID < other.fileID;

        }
        return this->lineID < other.lineID;

    }

    bool operator==(const Posting &other) const
    {

        return this->fileID == other.fileID && this->lineID == other.lineID;

    }

};
