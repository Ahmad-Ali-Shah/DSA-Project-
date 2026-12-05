#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../dataStructures/hashMap.h"
#include "lineNode.h"
#include "operation.h"
#include "../dataStructures/circularqueue.h"

class AVLTree
{

private:

    linenode *root;

    HashMap<unsigned long long, linenode *> lineIdMap;

    static unsigned long long &getNextLineIDRef()
    {

        static unsigned long long lineIdentifier = 1;
        return lineIdentifier;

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
        return node->subtreeSize;

    }

    int getLineCount() const
    {

        return getSize(this->root);

    }

    int getStagedCount() const
    {

        return this->staging.size();

    }

    int height(linenode *root) const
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

        node->subtreeSize = 1 + getSize(node->left) + getSize(node->right);

    }

    linenode *rotateleft(linenode *pivotNode)
    {

        linenode *oldparent = pivotNode->parent;
        linenode *targetNode = pivotNode->right;
        linenode *transferredChild = targetNode->left;

        targetNode->left = pivotNode;
        pivotNode->right = transferredChild;

        pivotNode->parent = targetNode;
        targetNode->parent = oldparent;

        if (transferredChild != nullptr)
        {

            transferredChild->parent = pivotNode;

        }

        if (oldparent == nullptr)
        {

            root = targetNode;

        }
        else if (oldparent->left == pivotNode)
        {

            oldparent->left = targetNode;

        }
        else
        {

            oldparent->right = targetNode;

        }

        updateNode(pivotNode);
        updateNode(targetNode);

        return targetNode;

    }

    linenode *rotateright(linenode *pivotNode)
    {

        linenode *oldparent = pivotNode->parent;
        linenode *targetNode = pivotNode->left;
        linenode *transferredChild = targetNode->right;

        targetNode->right = pivotNode;
        pivotNode->left = transferredChild;

        pivotNode->parent = targetNode;
        targetNode->parent = oldparent;

        if (transferredChild != nullptr)
        {

            transferredChild->parent = pivotNode;

        }

        if (oldparent == nullptr)
        {

            root = targetNode;

        }
        else if (oldparent->left == pivotNode)
        {

            oldparent->left = targetNode;

        }
        else
        {

            oldparent->right = targetNode;

        }

        updateNode(pivotNode);
        updateNode(targetNode);

        return targetNode;

    }

    int balancefactor(linenode *pivotNode)
    {

        if (pivotNode == nullptr)
        {

            return 0;

        }
        return (height(pivotNode->left) - height(pivotNode->right));

    }

    void balance(linenode *pivotNode)
    {

        if (pivotNode == nullptr)
        {

            return;

        }

        updateNode(pivotNode);
        int balanceValue = balancefactor(pivotNode);

        if (balanceValue > 1 && balancefactor(pivotNode->left) >= 0)
        {

            rotateright(pivotNode);

        }
        else if (balanceValue > 1 && balancefactor(pivotNode->left) < 0)
        {

            rotateleft(pivotNode->left);
            rotateright(pivotNode);

        }
        else if (balanceValue < -1 && balancefactor(pivotNode->right) <= 0)
        {

            rotateleft(pivotNode);

        }
        else if (balanceValue < -1 && balancefactor(pivotNode->right) > 0)
        {

            rotateright(pivotNode->right);
            rotateleft(pivotNode);

        }

    }

    linenode *selectt(linenode *root, int position)
    {

        if (root == nullptr || position < 1 || position > getSize(root))
        {

            return nullptr;

        }

        int currentPosition = getSize(root->left) + 1;

        if (position == currentPosition)
        {

            return root;

        }
        if (position < currentPosition)
        {

            return selectt(root->left, position);

        }
        return selectt(root->right, position - currentPosition);

    }

    void createnode(linenode *)
    {

    }

    bool insert(linenode *&node, linenode *parent, int position, unsigned long long lineIdentifier,
                const string &text, const string &author)
    {

        if (position < 1 || position > getSize(node) + 1)
        {

            return false;

        }

        if (node == nullptr)
        {

            node = new linenode(lineIdentifier, text, author);
            node->parent = parent;
            this->lineIdMap.insert(lineIdentifier, node);
            return true;

        }

        int currentPosition = getSize(node->left) + 1;
        bool inserted;

        if (position <= currentPosition)
        {

            inserted = insert(node->left, node, position, lineIdentifier, text, author);

        }
        else
        {

            inserted = insert(node->right, node, position - currentPosition, lineIdentifier, text, author);

        }

        if (inserted)
        {

            balance(node);

        }

        return inserted;

    }

    bool insert(int position, const string &text, const string &author)
    {

        bool inserted = insert(root, nullptr, position, getNextLineIDRef(), text, author);
        if (inserted)
        {

            getNextLineIDRef()++;

        }
        return inserted;

    }

    bool insertWithID(int position, unsigned long long lineIdentifier, const string &text, const string &author)
    {

        return insert(root, nullptr, position, lineIdentifier, text, author);

    }

    int rank(linenode *node)
    {

        if (node == nullptr)
        {

            return 0;

        }

        int position = getSize(node->left) + 1;

        while (node->parent != nullptr)
        {

            linenode *parent = node->parent;

            if (node == parent->right)
            {

                position += getSize(parent->left) + 1;

            }

            node = parent;

        }

        return position;

    }

    bool editLine(int position, const string &newtext, const string &newauthor)
    {

        linenode *targetNode = selectt(root, position);
        if (targetNode == nullptr)
        {

            return false;

        }
        targetNode->text = newtext;
        targetNode->author = newauthor;
        return true;

    }

    linenode *findmin(linenode *pivotNode)
    {

        linenode *current = pivotNode;
        while (current != nullptr && current->left != nullptr)
        {

            current = current->left;

        }
        return current;

    }

    linenode *deleteLine(int position)
    {

        linenode *targetNode = selectt(root, position);

        if (targetNode == nullptr)
        {

            return nullptr;

        }

        linenode *temp = targetNode;
        this->lineIdMap.remove(temp->lineIdentifier);
        linenode *parent = targetNode->parent;
        linenode *start = parent;

        if (targetNode->left == nullptr && targetNode->right == nullptr)
        {

            targetNode = nullptr;

        }
        else if (targetNode->left == nullptr)
        {

            targetNode = targetNode->right;

        }
        else if (targetNode->right == nullptr)
        {

            targetNode = targetNode->left;

        }
        else
        {

            linenode *successorNode = findmin(targetNode->right);

            if (successorNode == targetNode->right)
            {

                start = successorNode;

            }
            else
            {

                start = successorNode->parent;
                start->left = successorNode->right;

                if (successorNode->right != nullptr)
                {

                    successorNode->right->parent = start;

                }

                successorNode->right = targetNode->right;
                successorNode->right->parent = successorNode;

            }

            successorNode->left = targetNode->left;
            successorNode->left->parent = successorNode;
            targetNode = successorNode;

        }

        if (parent == nullptr)
        {

            root = targetNode;

        }
        else if (parent->left == temp)
        {

            parent->left = targetNode;

        }
        else
        {

            parent->right = targetNode;

        }

        if (targetNode != nullptr)
        {

            targetNode->parent = parent;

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
        for (int index = 0; index < used; index++)
        {

            if (node->author == names[index])
            {

                counts[index]++;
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

        for (int index = 0; index < used; index++)
        {

            cout << names[index] << " " << counts[index];
            if (counts[index] == 1)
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

        int position = getSize(root) + 1;
        return insert(position, text, author);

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
        this->lineIdMap.clear();

    }

    ~AVLTree()
    {

        erase();

    }

    AVLTree(const AVLTree &) = delete;

    AVLTree &operator=(const AVLTree &) = delete;

    linenode *getline(int position)
    {

        return selectt(root, position);

    }

    bool stageEdit(int position, const string &newtext, const string &newauthor)
    {

        linenode *pivotNode = getline(position);
        if (pivotNode == nullptr || newtext.size() > 200)
        {

            return false;

        }
        Operation operation;
        operation.type = EditLine;
        operation.lineID = pivotNode->lineIdentifier;
        operation.oldText = pivotNode->text;
        operation.oldAuthor = pivotNode->author;
        operation.newText = newtext;
        operation.newAuthor = newauthor;

        staging.push(operation);

        pivotNode->text.swap(operation.newText);
        pivotNode->author.swap(operation.newAuthor);

        return true;

    }

    bool stageDelete(int position)
    {

        linenode *pivotNode = getline(position);

        if (pivotNode == nullptr)
        {

            return false;

        }

        Operation operation;
        operation.type = DeleteLine;
        operation.lineID = pivotNode->lineIdentifier;
        operation.oldText = pivotNode->text;
        operation.oldAuthor = pivotNode->author;

        if (position == 1)
        {

            operation.prevLineID = 0;

        }
        else
        {

            operation.prevLineID = getline(position - 1)->lineIdentifier;

        }

        staging.push(operation);

        linenode *removed = deleteLine(position);
        delete removed;

        return true;

    }

    bool stageInsert(int position, const string &text, const string &author)
    {

        int total = getSize(root);

        if (position < 1 || position > total + 1 || total >= 5000 || text.size() > 200)
        {

            return false;

        }

        Operation operation;
        operation.type = InsertLine;
        operation.lineID = getNextLineIDRef();
        operation.newText = text;
        operation.newAuthor = author;

        if (position == 1)
        {

            operation.prevLineID = 0;

        }
        else
        {

            operation.prevLineID = getline(position - 1)->lineIdentifier;

        }

        staging.prepareBack() = operation;

        if (!insert(position, text, author))
        {

            return false;

        }

        staging.commitBack();
        return true;

    }

    bool stageAdd(const string &text, const string &author)
    {

        int position = getSize(root) + 1;
        return stageInsert(position, text, author);

    }

    linenode *findByID(linenode *node, unsigned long long lineIdentifier)
    {

        if (node == this->root)
        {

            linenode **mapped = this->lineIdMap.find(lineIdentifier);
            return (mapped != nullptr) ? *mapped : nullptr;

        }

        if (node == nullptr)
        {

            return nullptr;

        }

        if (node->lineIdentifier == lineIdentifier)
        {

            return node;

        }

        linenode *found = findByID(node->left, lineIdentifier);
        if (found != nullptr)
        {

            return found;

        }

        return findByID(node->right, lineIdentifier);

    }

    linenode *findByID(unsigned long long lineIdentifier)
    {

        linenode **mapped = this->lineIdMap.find(lineIdentifier);
        return (mapped != nullptr) ? *mapped : nullptr;

    }

    bool verifyNodeInvariants(linenode *node, linenode *expectedParent, int &countedNodes, string &errorDetail) const
    {

        if (node == nullptr)
        {

            return true;

        }

        if (node->parent != expectedParent)
        {

            errorDetail = "AVL parent pointer mismatch";
            return false;

        }

        countedNodes++;

        linenode *const *mappedNode = this->lineIdMap.find(node->lineIdentifier);

        if (mappedNode == nullptr || *mappedNode != node)
        {

            errorDetail = "AVL LineID hash map mismatch";
            return false;

        }

        if (!this->verifyNodeInvariants(node->left, node, countedNodes, errorDetail))
        {

            return false;

        }

        if (!this->verifyNodeInvariants(node->right, node, countedNodes, errorDetail))
        {

            return false;

        }

        int leftHeight = this->height(node->left);
        int rightHeight = this->height(node->right);
        int expectedHeight = 1 + ((leftHeight > rightHeight) ? leftHeight : rightHeight);

        if (node->height != expectedHeight)
        {

            errorDetail = "AVL height mismatch";
            return false;

        }

        int balance = leftHeight - rightHeight;

        if (balance < -1 || balance > 1)
        {

            errorDetail = "AVL balance factor out of range";
            return false;

        }

        int expectedSize = 1 + this->getSize(node->left) + this->getSize(node->right);

        if (node->subtreeSize != expectedSize)
        {

            errorDetail = "AVL subtree size mismatch";
            return false;

        }

        return true;

    }

    bool verifyInvariants(string &errorDetail) const
    {

        int countedNodes = 0;

        if (!this->verifyNodeInvariants(this->root, nullptr, countedNodes, errorDetail))
        {

            return false;

        }

        if (countedNodes != this->lineIdMap.getSize())
        {

            errorDetail = "AVL LineID map size does not match node count";
            return false;

        }

        return true;

    }

    const Operation &getLastStagedOp() const
    {

        return this->staging.get(this->staging.size() - 1);

    }

    DynamicArray<Operation> drainStagedOperations()
    {

        DynamicArray<Operation> drained;
        int total = this->staging.size();
        for (int index = 0; index < total; index++)
        {

            drained.push(this->staging.get(index));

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
        target.insertWithID(target.getLineCount() + 1, node->lineIdentifier, node->text, node->author);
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

        for (int index = total - 1; index >= 0; index--)
        {

            const Operation &operation = staging.get(index);

            if (operation.type == EditLine)
            {

                linenode *node = findByID(root, operation.lineID);
                node->text = operation.oldText;
                node->author = operation.oldAuthor;

            }
            else if (operation.type == InsertLine)
            {

                linenode *node = findByID(root, operation.lineID);
                int position = rank(node);

                linenode *removed = deleteLine(position);
                delete removed;

            }
            else if (operation.type == DeleteLine)
            {

                int position = 1;

                if (operation.prevLineID != 0)
                {

                    linenode *previous = findByID(root, operation.prevLineID);
                    position = rank(previous) + 1;

                }

                insert(root, nullptr, position, operation.lineID,
                       operation.oldText, operation.oldAuthor);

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
