#pragma once

#include "../allowedLib.h"

class AVLTree;
class OperationApplier;

class linenode
{

    friend class AVLTree;

    friend class OperationApplier;

private:

    unsigned long long id;

    string text;

    string author;

    linenode *left;

    linenode *right;

    linenode *parent;

    int height;

    int siz;

public:

    linenode(unsigned long long lineID, const string &lineText, const string &lineAuthor)
    {

        this->id = lineID;
        this->text = lineText;
        this->author = lineAuthor;
        this->left = nullptr;
        this->right = nullptr;
        this->parent = nullptr;
        this->height = 1;
        this->siz = 1;

    }

    unsigned long long getId() const
    {

        return this->id;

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

        return this->siz;

    }

    void setText(const string &t)
    {

        this->text = t;

    }

    void setAuthor(const string &a)
    {

        this->author = a;

    }

    void setLeft(linenode *l)
    {

        this->left = l;

    }

    void setRight(linenode *r)
    {

        this->right = r;

    }

    void setParent(linenode *p)
    {

        this->parent = p;

    }

    void setHeight(int h)
    {

        this->height = h;

    }

    void setSize(int s)
    {

        this->siz = s;

    }

};
