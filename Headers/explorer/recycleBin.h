#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "NthtreeArrayNode.h"
#include "explorerNode.h"
#include "binItem.h"




class RecycleBin
{

private:

    DynamicArray<BinItem> items; 

    int nextBinId; 


    void freeNodeRecursive(treeNode *node)
    {

        if (node == nullptr)
        {

            return;

        }

        if (node->isFolder())
        {

            ExplorerNode *folder = static_cast<ExplorerNode *>(node);

            DynamicArray<treeNode *> &children = folder->getChildren();

            for (int i = 0; i < children.getCount(); i++)
            {

                this->freeNodeRecursive(children[i]);

            }

        }

        delete node; // delete the file and folder by moving in folder delete all files then move to folder


    }


public:

    RecycleBin()
    {

        this->nextBinId = 1;

    }

    ~RecycleBin()
    {

        for (int i = 0; i < this->items.getCount(); i++)
        {

            if (this->items[i].getNode() != nullptr)
            {

                this->freeNodeRecursive(this->items[i].getNode());

            }

        }

    }


    // getters


    int getCount() const
    {

        return this->items.getCount();

    }

    const BinItem &getItemAt(int index) const
    {

        return this->items[index];

    }




    // other method 




    int addItem(treeNode *node, treeNode *origParent, const string &origPath, int filesCount)
    {

        int id = this->nextBinId;

        this->nextBinId++;

        BinItem item(id, node, origParent, origPath, filesCount);

        this->items.push(item);

        return id;

    }


    int findIndex(int binId) const
    {

        for (int i = 0; i < this->items.getCount(); i++)
        {

            if (this->items[i].getAssignedBinId() == binId)
            {

                return i;

            }

        }

        return -1;

    }




    // POINT I DONT USE POINTER

    // IF THE ELEMENT NEED TO BE DELETED 

    // IS DELETED WHEN 

    // THE ADDRESS THEN UPDATES

    // EITHER NULLPTR 

    // OR WRITTEN MEMORY 

    // HENCE CORRUPTED DATA IS RETURNED

    // SO OBJECT POINTEER IS USED


    
    BinItem takeItem(int binId)
    {

        int idx = this->findIndex(binId);

        if (idx == -1)
        {

            return BinItem(); // returns a dummy object 

        }

        BinItem it = this->items[idx];


        this->items.removeAt(idx);

        return it;

    }

    int emptyBin() // delete all elements in bin
    {

        int count = this->items.getCount();

        for (int i = 0; i < this->items.getCount(); i++)
        {

            if (this->items[i].getNode() != nullptr)
            {

                this->freeNodeRecursive(this->items[i].getNode());

            }

        }

        this->items.clear();

        return count;

    }

};
