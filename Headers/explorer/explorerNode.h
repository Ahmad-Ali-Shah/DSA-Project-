#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "NthtreeArrayNode.h"
#include "fileNode.h"

class ExplorerNode : public treeNode
{

private:

    DynamicArray<treeNode *> children;

public:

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

    void freeChildren()
    {

        for (int i = 0; i < this->children.getCount(); i++)
        {

            treeNode *child = this->children[i];


            if (child != nullptr)
            {

                if (child->isFolder())
                {

                    delete static_cast<ExplorerNode *>(child); 

                }

                else
                {

                    delete static_cast<FileNode *>(child);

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


        child->setParent(this);


        return true;

    }

    treeNode *findChild(string childName) const
    {

        for (int i = 0; i < this->children.getCount(); i++)
        {

            if (this->children[i]->getName() == childName)
            {

                return this->children[i];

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


        for (int i = 0; i < this->children.getCount(); i++)
        {

            if (this->children[i] == child)
            {

                this->children.removeAt(i);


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
