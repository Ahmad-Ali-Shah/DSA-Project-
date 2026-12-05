#pragma once

#include "../allowedLib.h"
#include "NthtreeArrayNode.h"

class BinItem
{

private:


    int assignedBinId; // unique monotonic id assigned to this deleted item


    treeNode *node; // pointer to actual file or folder that was removed


    treeNode *originalParent; // pointer to folder where this item originally lived
    

    string originalPath;


    int filesCount;


public:


    // constructor 



    BinItem()
    {

        this->assignedBinId = 0;


        this->node = nullptr;


        this->originalParent = nullptr;


        this->originalPath = "";


        this->filesCount = 0;


    }


    BinItem(int binIdentifier, treeNode *itemNode, treeNode *originalParent, const string &originalPath, int numberOfFiles = 0)
    {

        this->assignedBinId = binIdentifier;

        this->node = itemNode;

        this->originalParent = originalParent;

        this->originalPath = originalPath;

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
    

    string getOriginalPath() const
    {

        return this->originalPath;

    }

    int getFilesCount() const
    {

        return this->filesCount;

    }

    // setters

    void setAssignedBinId(int binIdentifier)
    {

        this->assignedBinId = binIdentifier;

    }

    void setBinId(int binIdentifier)
    {

        this->assignedBinId = binIdentifier;

    }

    void setNode(treeNode *itemNode)
    {

        this->node = itemNode;

    }

    void setOriginalParent(treeNode *originalParent)
    {

        this->originalParent = originalParent;

    }

    void setOriginalPath(const string &path)
    {

        this->originalPath = path;

    }

    void setfilesCount(int filesnum)
    {

        this->filesCount = filesnum;

    }

};
