#pragma once

#include "allowedLib.h"

/*
-> The folder structure is an N-ary tree.
Each node stores:

1) its name
2) its type ("folder" or "file")
3) its parent
4) array of children in creation order (in ExplorerNode)
5) file nodes also store a FileID (in FileNode)

A hash map from absolute path to node (the path table) makes open and link resolution O(1) expected.
Names are unique within a folder (case-sensitive).
*/

class treeNode
{

protected:

    std::string name;

    std::string type; // "folder" or "file"

    treeNode *parent; // parent link


public:

    treeNode(std::string name = "", std::string type = "", treeNode *parent = nullptr)
    {

        this->name = name;

        this->type = type;

        this->parent = parent;

    }


    virtual ~treeNode()
    {

        this->parent = nullptr;

    }

    // type checks


    bool isFolder() const
    {

        return this->type == "folder";

    }

    bool isFile() const
    {

        return this->type == "file";

    }


    // getters

    std::string getName() const
    {

        return this->name;

    }

    std::string getType() const
    {

        return this->type;

    }


    treeNode *getParent() const
    {

        return this->parent;

    }

    // setters

    void setName(std::string name)
    {
        
        this->name = name;

    }


    void setType(std::string type)
    {

        if (type == "folder" || type == "file" || type == "")
        {

            this->type = type;

        }


    }


    void setParent(treeNode *parent)
    {

        this->parent = parent;

    }

    // comparison operators


    bool operator==(const treeNode &input) const
    {

        if (&input == this)
        {

            return true;

        }


        return (

            this->name == input.name
             &&
            this->type == input.type
             &&
            this->parent == input.parent

        );

    }

    bool operator!=(const treeNode &input) const
    {

        return !(*this == input);

    }

    
};
