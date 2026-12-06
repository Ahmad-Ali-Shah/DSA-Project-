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

        // post order 

        if (node == nullptr)
        {

            return;

        }

        if (node->isFolder())
        {

            // visit 

            ExplorerNode *folder = static_cast<ExplorerNode *>(node);

            DynamicArray<treeNode *> &children = folder->getChildren();

            for (int index = 0; index < children.getCount(); index++)
            {

                this->freeNodeRecursive(children[index]);

            }

            children.clear();


        }


        // update at last 



        delete node; // delete the file and folder by moving in folder delete all files then move to folder

    }



public:




    // constructor 


    RecycleBin()
    {

        this->nextBinId = 1;

    }



    // destructor 



    ~RecycleBin()
    {


        for (int index = 0; index < this->items.getCount(); index++)
        {

            if (this->items[index].getNode() != nullptr)
            {


                this->freeNodeRecursive(this->items[index].getNode());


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



    int addItem(treeNode *node, treeNode *originalParent, const string &originalPath, int filesCount)
    {


        int assignedIdentifier = this->nextBinId;


        this->nextBinId++;


        BinItem item(assignedIdentifier, node, originalParent, originalPath, filesCount); // insert that bin item with the unqiue value 


        this->items.push(item);


        return assignedIdentifier;



    }



    int findIndex(int binId) const
    {

        for (int index = 0; index < this->items.getCount(); index++)
        {

            if (this->items[index].getAssignedBinId() == binId)
            {

                return index;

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

        int foundIndex = this->findIndex(binId);


        if (foundIndex == -1)
        {

            return BinItem(); // returns a dummy object

        }


        BinItem restoredItem = this->items[foundIndex];


        this->items.removeAt(foundIndex);


        return restoredItem;
        

    }


    int emptyBin() // delete all elements in bin
    {

        int count = this->items.getCount();

        for (int index = 0; index < this->items.getCount(); index++)
        {

            if (this->items[index].getNode() != nullptr)
            {

                this->freeNodeRecursive(this->items[index].getNode());

            }

        }

        this->items.clear();

        return count;

    }
    

};
