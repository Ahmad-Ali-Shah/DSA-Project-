#pragma once

#include "../allowedLib.h"

class AVLTree;
class OperationApplier;

class linenode
{

    friend class AVLTree;

    friend class OperationApplier;

private:

    unsigned long long lineIdentifier;

    string text;

    string author;

    linenode *left;

    linenode *right;

    linenode *parent;

    int height;

    int subtreeSize;

public:

    linenode(unsigned long long lineID, const string &lineText, const string &lineAuthor)
    {

        this->lineIdentifier = lineID;
        this->text = lineText;
        this->author = lineAuthor;
        this->left = nullptr;
        this->right = nullptr;
        this->parent = nullptr;
        this->height = 1;
        this->subtreeSize = 1;

    }

    unsigned long long getId() const
    {

        return this->lineIdentifier;

    }

    const string &getText() const
    {

        return this->text;

    }

    const string &getAuthor() const
    {

        return this->author;

    }

    linenode *getLeft() const
    {

        return this->left;

    }

    linenode *getRight() const
    {

        return this->right;

    }

    linenode *getParent() const
    {

        return this->parent;

    }

    int getHeight() const
    {

        return this->height;

    }

    int getSize() const
    {

        return this->subtreeSize;

    }

    void setText(const string &newText)
    {

        this->text = newText;

    }

    void setAuthor(const string &newAuthor)
    {

        this->author = newAuthor;

    }

    void setLeft(linenode *newLeft)
    {

        this->left = newLeft;

    }

    void setRight(linenode *newRight)
    {

        this->right = newRight;

    }

    void setParent(linenode *newParent)
    {

        this->parent = newParent;

    }

    void setHeight(int newHeight)
    {

        this->height = newHeight;

    }

    void setSize(int newSize)
    {

        this->subtreeSize = newSize;

    }

};
