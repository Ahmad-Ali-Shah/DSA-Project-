#pragma once

#include "allowedLib.h"
#include "NthtreeArrayNode.h"

class FileNode : public treeNode
{

private:
    int fileId;

    bool starred;

    int createdTick;

    int lastModifiedTick;

public:
    FileNode(std::string fileName = "", int id = 0, treeNode *parentNode = nullptr, int tick = 0)
    {
        this->name = fileName;

        this->type = "file";

        this->parent = parentNode;

        this->fileId = id;

        this->starred = false;

        this->createdTick = tick;

        this->lastModifiedTick = tick;
    }

    ~FileNode()
    {
    }

    // getters

    int getFileId() const
    {
        return this->fileId;
    }

    bool isStarred() const
    {
        return this->starred;
    }

    int getCreatedTick() const
    {
        return this->createdTick;
    }

    int getLastModifiedTick() const
    {
        return this->lastModifiedTick;
    }

    std::string getExtension() const
    {
        int dotIndex = -1;

        for (int i = 0; i < static_cast<int>(this->name.length()); i++)
        {
            if (this->name[i] == '.')
            {
                dotIndex = i;
            }
        }

        if (dotIndex == -1 || dotIndex == static_cast<int>(this->name.length()) - 1)
        {
            return "";
        }

        return this->name.substr(dotIndex + 1);
    }

    // setters

    void setFileId(int id)
    {
        this->fileId = id;
    }

    void setStarred(bool val)
    {
        this->starred = val;
    }

    void setCreatedTick(int tick)
    {
        this->createdTick = tick;
    }

    void setLastModifiedTick(int tick)
    {
        this->lastModifiedTick = tick;
    }
};
