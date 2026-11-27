#pragma once

#include "allowedLib.h"
#include "NthtreeArrayNode.h"

class BinItem
{

private:

    int assignedBinId; // unique monotonic id assigned to this deleted item

    treeNode *node; // pointer to actual file or folder that was removed 

    treeNode *originalParent; // pointer to folder where this item originally lived

    std::string originalPath; 

    int filesCount;


public:

    BinItem()
    {

        this->assignedBinId = 0;

        this->node = nullptr;

        this->originalParent = nullptr;

        this->originalPath = "";

        this->filesCount = 0;

    }

    BinItem(int id, treeNode *n, treeNode *origParent, const std::string &origPath, int numberOfFiles = 0)
    {

        this->assignedBinId = id;

        this->node = n;

        this->originalParent = origParent;

        this->originalPath = origPath;

        this->filesCount = numberOfFiles;

    }

    // getters

    int getAssignedBinId() const
    {

        return this->assignedBinId;

    }

    int getBinId() const
    {

        return this->assignedBinId;

    }

    treeNode *getNode() const
    {

        return this->node;

    }

    treeNode *getOriginalParent() const
    {

        return this->originalParent;

    }

    std::string getOriginalPath() const
    {

        return this->originalPath;

    }

    int getFilesCount() const
    {

        return this->filesCount;

    }

    // setters

    void setAssignedBinId(int id)
    {

        this->assignedBinId = id;

    }

    void setBinId(int id)
    {

        this->assignedBinId = id;

    }

    void setNode(treeNode *n)
    {

        this->node = n;

    }

    void setOriginalParent(treeNode *origParent)
    {

        this->originalParent = origParent;

    }

    void setOriginalPath(const std::string &path)
    {

        this->originalPath = path;

    }

    void setfilesCount(int filesnum)
    {

        this->filesCount = filesnum;

    }

};
