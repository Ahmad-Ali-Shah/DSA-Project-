#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "NthtreeArrayNode.h"
#include "fileNode.h"

class ExplorerNode : public treeNode
{

private:


    DynamicArray<treeNode *> children; // as mentioneed hold the dynamic array of childers 

public:



    // constructor 


    ExplorerNode(string folderName = "", treeNode *parentNode = nullptr)
    {


        this->name = folderName;


        this->type = "folder";


        this->parent = parentNode;


    }


    ~ExplorerNode()
    {

        this->freeChildren();

    }


    // since childern be stored dynamically so we need to delete them when folder node is elimated 



    void freeChildren()
    {

        for (int childIndex = 0; childIndex < this->children.getCount(); childIndex++)
        {

            treeNode *child = this->children[childIndex];


            if (child != nullptr)
            {


                if (child->isFolder())
                {


                    delete static_cast<ExplorerNode *>(child); // delete as folder


                }


                else
                {


                    delete static_cast<FileNode *>(child); // delete as file 


                }

            }

        }


        this->children.clear();


    }


    // getters

    DynamicArray<treeNode *> &getChildren()
    {

        return this->children;

    }

    const DynamicArray<treeNode *> &getChildren() const
    {

        return this->children;

    }

    int getChildCount() const
    {

        return this->children.getCount();

    }


    // operations


    bool addChild(treeNode *child)
    {

        if (child == nullptr)
        {

            return false;

        }


        this->children.push(child);


        child->setParent(this); // here durning insertion it can be child or folder so we are inserting as well as setting current folder its parent 


        return true;


    }


    treeNode *findChild(string childName) const
    {


        for (int childIndex = 0; childIndex < this->children.getCount(); childIndex++)
        {


            if (this->children[childIndex]->getName() == childName)
            {


                return this->children[childIndex];


            }


        }

        return nullptr;


    }


    bool removeChild(treeNode *child)
    {

        if (child == nullptr)
        {

            return false;

        }



        for (int childIndex = 0; childIndex < this->children.getCount(); childIndex++)
        {


            if (this->children[childIndex] == child)
            {

                this->children.removeAt(childIndex); 


                child->setParent(nullptr);


                return true;


            }



        }

        return false;

    }


    bool removeChildByName(string childName)
    {


        treeNode *child = this->findChild(childName);


        if (child != nullptr)
        {


            return this->removeChild(child);


        }


        return false;



    }
    

};
