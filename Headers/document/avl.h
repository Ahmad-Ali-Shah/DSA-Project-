#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "lineNode.h"
#include "operation.h"
#include "../dataStructures/circularqueue.h"

class AVLTree
{

private:

    linenode *root;

    static unsigned long long &getNextLineIDRef()
    {

        static unsigned long long id = 1;
        return id;

    }

    circularqueue<Operation> staging;

public:

    AVLTree()
    {

        this->root = nullptr;

    }

    int getSize(linenode *node) const
    {

        if (node == nullptr)
        {

            return 0;

        }
        return node->siz;

    }

    int getLineCount() const
    {

        return getSize(this->root);

    }

    int getStagedCount() const
    {

        return this->staging.size();

    }

    int height(linenode *root)
    {

        if (root == nullptr)
        {

            return 0;

        }
        return root->height;

    }

    void updateNode(linenode *node)
    {

        int leftHeight = height(node->left);
        int rightHeight = height(node->right);

        if (leftHeight > rightHeight)
        {

            node->height = 1 + leftHeight;

        }
        else
        {

            node->height = 1 + rightHeight;

        }

        node->siz = 1 + getSize(node->left) + getSize(node->right);

    }

    linenode *rotateleft(linenode *x)
    {

        linenode *oldparent = x->parent;
        linenode *y = x->right;
        linenode *z = y->left;

        y->left = x;
        x->right = z;

        x->parent = y;
        y->parent = oldparent;

        if (z != nullptr)
        {

            z->parent = x;

        }

        if (oldparent == nullptr)
        {

            root = y;

        }
        else if (oldparent->left == x)
        {

            oldparent->left = y;

        }
        else
        {

            oldparent->right = y;

        }

        updateNode(x);
        updateNode(y);

        return y;

    }

    linenode *rotateright(linenode *x)
    {

        linenode *oldparent = x->parent;
        linenode *y = x->left;
        linenode *z = y->right;

        y->right = x;
        x->left = z;

        x->parent = y;
        y->parent = oldparent;

        if (z != nullptr)
        {

            z->parent = x;

        }

        if (oldparent == nullptr)
        {

            root = y;

        }
        else if (oldparent->left == x)
        {

            oldparent->left = y;

        }
        else
        {

            oldparent->right = y;

        }

        updateNode(x);
        updateNode(y);

        return y;

    }

    int balancefactor(linenode *x)
    {

        if (x == nullptr)
        {

            return 0;

        }
        return (height(x->left) - height(x->right));

    }

    void balance(linenode *x)
    {

        if (x == nullptr)
        {

            return;

        }

        updateNode(x);
        int bal = balancefactor(x);

        if (bal > 1 && balancefactor(x->left) >= 0)
        {

            rotateright(x);

        }
        else if (bal > 1 && balancefactor(x->left) < 0)
        {

            rotateleft(x->left);
            rotateright(x);

        }
        else if (bal < -1 && balancefactor(x->right) <= 0)
        {

            rotateleft(x);

        }
        else if (bal < -1 && balancefactor(x->right) > 0)
        {

            rotateright(x->right);
            rotateleft(x);

        }

    }

    linenode *selectt(linenode *root, int pos)
    {

        if (root == nullptr || pos < 1 || pos > getSize(root))
        {

            return nullptr;

        }

        int currentPos = getSize(root->left) + 1;

        if (pos == currentPos)
        {

            return root;

        }
        if (pos < currentPos)
        {

            return selectt(root->left, pos);

        }
        return selectt(root->right, pos - currentPos);

    }

    void createnode(linenode *)
    {

    }

    bool insert(linenode *&node, linenode *parent, int pos, unsigned long long id,
                const string &text, const string &author)
    {

        if (pos < 1 || pos > getSize(node) + 1)
        {

            return false;

        }

        if (node == nullptr)
        {

            node = new linenode(id, text, author);
            node->parent = parent;
            return true;

        }

        int currentpos = getSize(node->left) + 1;
        bool inserted;

        if (pos <= currentpos)
        {

            inserted = insert(node->left, node, pos, id, text, author);

        }
        else
        {

            inserted = insert(node->right, node, pos - currentpos, id, text, author);

        }

        if (inserted)
        {

            balance(node);

        }

        return inserted;

    }

    bool insert(int pos, const string &text, const string &author)
    {

        bool inserted = insert(root, nullptr, pos, getNextLineIDRef(), text, author);
        if (inserted)
        {

            getNextLineIDRef()++;

        }
        return inserted;

    }

    bool insertWithID(int pos, unsigned long long id, const string &text, const string &author)
    {

        return insert(root, nullptr, pos, id, text, author);

    }

    int rank(linenode *node)
    {

        if (node == nullptr)
        {

            return 0;

        }

        int pos = getSize(node->left) + 1;

        while (node->parent != nullptr)
        {

            linenode *parent = node->parent;

            if (node == parent->right)
            {

                pos += getSize(parent->left) + 1;

            }

            node = parent;

        }

        return pos;

    }

    bool editLine(int pos, const string &newtext, const string &newauthor)
    {

        linenode *y = selectt(root, pos);
        if (y == nullptr)
        {

            return false;

        }
        y->text = newtext;
        y->author = newauthor;
        return true;

    }

    linenode *findmin(linenode *x)
    {

        linenode *current = x;
        while (current != nullptr && current->left != nullptr)
        {

            current = current->left;

        }
        return current;

    }

    linenode *deleteLine(int pos)
    {

        linenode *y = selectt(root, pos);

        if (y == nullptr)
        {

            return nullptr;

        }

        linenode *temp = y;
        linenode *parent = y->parent;
        linenode *start = parent;

        if (y->left == nullptr && y->right == nullptr)
        {

            y = nullptr;

        }
        else if (y->left == nullptr)
        {

            y = y->right;

        }
        else if (y->right == nullptr)
        {

            y = y->left;

        }
        else
        {

            linenode *yy = findmin(y->right);

            if (yy == y->right)
            {

                start = yy;

            }
            else
            {

                start = yy->parent;
                start->left = yy->right;

                if (yy->right != nullptr)
                {

                    yy->right->parent = start;

                }

                yy->right = y->right;
                yy->right->parent = yy;

            }

            yy->left = y->left;
            yy->left->parent = yy;
            y = yy;

        }

        if (parent == nullptr)
        {

            root = y;

        }
        else if (parent->left == temp)
        {

            parent->left = y;

        }
        else
        {

            parent->right = y;

        }

        if (y != nullptr)
        {

            y->parent = parent;

        }

        temp->left = nullptr;
        temp->right = nullptr;
        temp->parent = nullptr;
        updateNode(temp);

        while (start != nullptr)
        {

            linenode *next = start->parent;
            balance(start);
            start = next;

        }

        return temp;

    }

    void showLines(linenode *node, int &lineNumber)
    {

        if (node == nullptr)
        {

            return;

        }

        showLines(node->left, lineNumber);

        cout << lineNumber << " [" << node->author << "] "
             << node->text << '\n';
        lineNumber++;

        showLines(node->right, lineNumber);

    }

    void show()
    {

        int lineNumber = 1;
        showLines(root, lineNumber);

    }

    void countAuthors(linenode *node, string names[], int counts[], int &used)
    {

        if (node == nullptr)
        {

            return;

        }

        countAuthors(node->left, names, counts, used);

        bool found = false;
        for (int i = 0; i < used; i++)
        {

            if (node->author == names[i])
            {

                counts[i]++;
                found = true;
                break;

            }

        }

        if (!found)
        {

            names[used] = node->author;
            counts[used] = 1;
            used++;

        }

        countAuthors(node->right, names, counts, used);

    }

    void authors()
    {

        int total = getSize(root);
        if (total == 0)
        {

            return;

        }

        string *names = new string[total];
        int *counts = new int[total];
        int used = 0;

        countAuthors(root, names, counts, used);

        for (int i = 0; i < used; i++)
        {

            cout << names[i] << " " << counts[i];
            if (counts[i] == 1)
            {

                cout << " line\n";

            }
            else
            {

                cout << " lines\n";

            }

        }

        delete[] names;
        delete[] counts;

    }

    bool add(const string &text, const string &author)
    {

        int pos = getSize(root) + 1;
        return insert(pos, text, author);

    }

    void clear(linenode *node)
    {

        if (node == nullptr)
        {

            return;

        }
        clear(node->left);
        clear(node->right);
        delete node;

    }

    void erase()
    {

        clear(root);
        root = nullptr;

    }

    ~AVLTree()
    {

        erase();

    }

    AVLTree(const AVLTree &) = delete;

    AVLTree &operator=(const AVLTree &) = delete;

    linenode *getline(int pos)
    {

        return selectt(root, pos);

    }

    bool stageEdit(int pos, const string &newtext, const string &newauthor)
    {

        linenode *x = getline(pos);
        if (x == nullptr || newtext.size() > 200)
        {

            return false;

        }
        Operation op;
        op.type = EditLine;
        op.lineID = x->id;
        op.oldText = x->text;
        op.oldAuthor = x->author;
        op.newText = newtext;
        op.newAuthor = newauthor;

        staging.push(op);

        x->text.swap(op.newText);
        x->author.swap(op.newAuthor);

        return true;

    }

    bool stageDelete(int pos)
    {

        linenode *x = getline(pos);

        if (x == nullptr)
        {

            return false;

        }

        Operation op;
        op.type = DeleteLine;
        op.lineID = x->id;
        op.oldText = x->text;
        op.oldAuthor = x->author;

        if (pos == 1)
        {

            op.prevLineID = 0;

        }
        else
        {

            op.prevLineID = getline(pos - 1)->id;

        }

        staging.push(op);

        linenode *removed = deleteLine(pos);
        delete removed;

        return true;

    }

    bool stageInsert(int pos, const string &text, const string &author)
    {

        int total = getSize(root);

        if (pos < 1 || pos > total + 1 || total >= 5000 || text.size() > 200)
        {

            return false;

        }

        Operation op;
        op.type = InsertLine;
        op.lineID = getNextLineIDRef();
        op.newText = text;
        op.newAuthor = author;

        if (pos == 1)
        {

            op.prevLineID = 0;

        }
        else
        {

            op.prevLineID = getline(pos - 1)->id;

        }

        staging.prepareBack() = op;

        if (!insert(pos, text, author))
        {

            return false;

        }

        staging.commitBack();
        return true;

    }

    bool stageAdd(const string &text, const string &author)
    {

        int pos = getSize(root) + 1;
        return stageInsert(pos, text, author);

    }

    linenode *findByID(linenode *node, unsigned long long id)
    {

        if (node == nullptr)
        {

            return nullptr;

        }

        if (node->id == id)
        {

            return node;

        }

        linenode *found = findByID(node->left, id);
        if (found != nullptr)
        {

            return found;

        }

        return findByID(node->right, id);

    }

    linenode *findByID(unsigned long long id)
    {

        return findByID(this->root, id);

    }

    const Operation &getLastStagedOp() const
    {

        return this->staging.get(this->staging.size() - 1);

    }

    DynamicArray<Operation> drainStagedOperations()
    {

        DynamicArray<Operation> drained;
        int total = this->staging.size();
        for (int i = 0; i < total; i++)
        {

            drained.push(this->staging.get(i));

        }
        circularqueue<Operation> empty;
        this->staging.swap(empty);
        return drained;

    }

    void copySubtreeInOrder(linenode *node, AVLTree &target) const
    {

        if (node == nullptr)
        {

            return;

        }
        copySubtreeInOrder(node->left, target);
        target.insertWithID(target.getLineCount() + 1, node->id, node->text, node->author);
        copySubtreeInOrder(node->right, target);

    }

    void cloneInto(AVLTree &target) const
    {

        copySubtreeInOrder(this->root, target);

    }

    void discard()
    {

        int total = staging.size();

        if (total == 0)
        {

            cout << "nothing to discard\n";
            return;

        }

        circularqueue<Operation> empty;

        for (int i = total - 1; i >= 0; i--)
        {

            const Operation &op = staging.get(i);

            if (op.type == EditLine)
            {

                linenode *node = findByID(root, op.lineID);
                node->text = op.oldText;
                node->author = op.oldAuthor;

            }
            else if (op.type == InsertLine)
            {

                linenode *node = findByID(root, op.lineID);
                int pos = rank(node);

                linenode *removed = deleteLine(pos);
                delete removed;

            }
            else if (op.type == DeleteLine)
            {

                int pos = 1;

                if (op.prevLineID != 0)
                {

                    linenode *previous = findByID(root, op.prevLineID);
                    pos = rank(previous) + 1;

                }

                insert(root, nullptr, pos, op.lineID,
                       op.oldText, op.oldAuthor);

            }

        }

        staging.swap(empty);

        cout << "discarded " << total << " staged ";
        if (total == 1)
        {

            cout << "op\n";

        }
        else
        {

            cout << "ops\n";

        }

    }

};
