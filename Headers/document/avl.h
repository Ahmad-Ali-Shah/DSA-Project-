#pragma once

#include "../global.h"
#include "../dataStructures/dynamicArray.h"
#include "../dataStructures/hashMap.h"
#include "lineNode.h"
#include "operation.h"
#include "../dataStructures/circularqueue.h"



/*

as mentioned

->A document's text is an AVL tree 

in which the in-order sequence of nodes is the line order.  


Each node holds a 

    1)LineID

    2)the line's text

    3)the author who last wrote it

    4)left
    
    5)right

    6)parent pointers

    8) a height 

    9)subtree size.


    (mentioned in line node )


    
    Operations: 

   -> insert after a given node

   -> erase

   -> select(k) (the node at line k) 

   -> rank(node) (the line number of a node)

   
   all in O(logN).
   
   Every rotation must update heights,
   
   sizes and parent pointers.  



















*/




























class AVLTree
{

private:

    linenode *root;


    HashMap<unsigned long long, linenode *> lineIdMap;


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
        return node->getSize();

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
        return root->getHeight();

    }


    void updateNode(linenode *node)
    {

        int leftHeight = height(node->getLeft());

        int rightHeight = height(node->getRight());


        if (leftHeight > rightHeight)
        {

            node->setHeight(1 + leftHeight);

        }

        else
        {

            node->setHeight(1 + rightHeight);

        }


        node->setSize(1 + getSize(node->getLeft()) + getSize(node->getRight()));

    }




    linenode *rotateleft(linenode *pivotNode)
    {

        linenode *oldparent = pivotNode->getParent();


        linenode *targetNode = pivotNode->getRight();


        linenode *transferredChild = targetNode->getLeft();



        targetNode->setLeft(pivotNode);


        pivotNode->setRight(transferredChild);


        pivotNode->setParent(targetNode);

        targetNode->setParent(oldparent);


        // since each node traces its parent too so upating both 


        if (transferredChild != nullptr)
        {

            transferredChild->setParent(pivotNode);


        }


        if (oldparent == nullptr)
        {


            root = targetNode;


        }


        else if (oldparent->getLeft() == pivotNode)
        {

            oldparent->setLeft(targetNode);

        }

        else
        {

            oldparent->setRight(targetNode);

        }


        updateNode(pivotNode);


        updateNode(targetNode);



        return targetNode;


    }



    linenode *rotateright(linenode *pivotNode)
    {

        linenode *oldparent = pivotNode->getParent();

        linenode *targetNode = pivotNode->getLeft();

        linenode *transferredChild = targetNode->getRight();


        targetNode->setRight(pivotNode);

        pivotNode->setLeft(transferredChild);


        pivotNode->setParent(targetNode);

        targetNode->setParent(oldparent);


        if (transferredChild != nullptr)
        {

            transferredChild->setParent(pivotNode);

        }


        if (oldparent == nullptr)
        {

            root = targetNode;

        }

        else if (oldparent->getLeft() == pivotNode)
        {

            oldparent->setLeft(targetNode);

        }

        else
        {

            oldparent->setRight(targetNode);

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

        return (height(pivotNode->getLeft()) - height(pivotNode->getRight()));

    }



    void balance(linenode *pivotNode)
    {

        if (pivotNode == nullptr)
        {

            return;

        }

        updateNode(pivotNode);


        int balanceValue = balancefactor(pivotNode);


        //rr rot

        if (balanceValue > 1 && balancefactor(pivotNode->getLeft()) >= 0)
        {

            rotateright(pivotNode);

        }

        // lr rot


        else if (balanceValue > 1 && balancefactor(pivotNode->getLeft()) < 0)
        {

            rotateleft(pivotNode->getLeft());

            rotateright(pivotNode);

        }

        // ll rot


        else if (balanceValue < -1 && balancefactor(pivotNode->getRight()) <= 0)
        {

            rotateleft(pivotNode);

        }


        // rl rot


        else if (balanceValue < -1 && balancefactor(pivotNode->getRight()) > 0)
        {

            rotateright(pivotNode->getRight());
            rotateleft(pivotNode);

        }


    }



    linenode *selectt(linenode *root, int position)
    {
        // provide that node


        if (root == nullptr || position < 1 || position > getSize(root))
        {

            return nullptr;

        }




        int currentPosition = getSize(root->getLeft()) + 1;


        if (position == currentPosition)
        {

            return root;


        }

        if (position < currentPosition)
        {

            return selectt(root->getLeft(), position);

        }


        return selectt(root->getRight(), position - currentPosition);

    }


    /*
    
    insertion rule in pdf


    Insert after a node
    with a double rotation. 
    
    ->There are no keys to compare: 
        .insert 2 puts the new line right after line 1.
        
        
        
        case 1: 

        ->If the anchor has no right child the new node becomes its right child
        
        
        case 2:


        ->otherwise it becomes the left child of the leftmost node in
        
          the anchor’s right subtree (the anchor’s in-order successor). 
          
          
        ->  Then walk up
        -> update 
            height
            sizes
            rebalance.




    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    */



    bool insert(linenode *&node, linenode *parent, int position, unsigned long long lineIdentifier,  const string &text, const string &author)
    {


        // base case 1 no such pos exists 


        if (position < 1 || position > getSize(node) + 1)
        {

            return false;

        }


        if (node == nullptr)
        {


            node = new linenode(lineIdentifier, text, author);



            node->setParent(parent);



            this->lineIdMap.insert(lineIdentifier, node); // "A hash map in each document maps LineID to its AVL node"


            return true;




        }



        int currentPosition = getSize(node->getLeft()) + 1;



        bool inserted;




        if (position <= currentPosition) // go left 
        {


            linenode *leftChild = node->getLeft();


            inserted = insert(leftChild, node, position, lineIdentifier, text, author);



            if (node->getLeft() == nullptr)
            {


                node->setLeft(leftChild); // new leaf was created here, attach it


            }


        }

        else
        {


            linenode *rightChild = node->getRight();


            inserted = insert(rightChild, node, position - currentPosition, lineIdentifier, text, author);

            if (node->getRight() == nullptr)
            {


                node->setRight(rightChild); // new leaf was created here, attach it



            }



        }

        if (inserted)
        {

            balance(node);


        }



        return inserted;



    }


    bool insert(int position, const string &text, const string &author)
    {

        bool inserted = insert(root, nullptr, position, globalNextLineId, text, author);


        if (inserted)
        {


            allocateGlobalLineId(); // update all the global counts 

        }


        return inserted;



    }



    bool insertWithID(int position, unsigned long long lineIdentifier, const string &text, const string &author)
    {


        return insert(root, nullptr, position, lineIdentifier, text, author);


    }



    // returns how many lines come before it


    int rank(linenode *node)
    {


        if (node == nullptr)
        {

            return 0;

        }



        int position = getSize(node->getLeft()) + 1;



        while (node->getParent() != nullptr)
        {



            linenode *parent = node->getParent();



            if (node == parent->getRight())
            {


                position += getSize(parent->getLeft()) + 1;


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

        targetNode->setText(newtext);

        targetNode->setAuthor(newauthor);

        return true;


    }


    linenode *findmin(linenode *pivotNode)
    {


        linenode *current = pivotNode;


        while (current != nullptr && current->getLeft() != nullptr)
        {

            current = current->getLeft();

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


        this->lineIdMap.remove(temp->getId());


        linenode *parent = targetNode->getParent();



        linenode *start = parent;




        if (targetNode->getLeft() == nullptr && targetNode->getRight() == nullptr)
        {

            targetNode = nullptr;

        }



        else if (targetNode->getLeft() == nullptr)
        {

            targetNode = targetNode->getRight();

        }



        else if (targetNode->getRight() == nullptr)
        {

            targetNode = targetNode->getLeft();

        }



        else
        {


            linenode *successorNode = findmin(targetNode->getRight());


            if (successorNode == targetNode->getRight())
            {

                start = successorNode;

            }


            else
            {


                start = successorNode->getParent();

                start->setLeft(successorNode->getRight());


                if (successorNode->getRight() != nullptr)
                {

                    successorNode->getRight()->setParent(start);

                }


                successorNode->setRight(targetNode->getRight());

                successorNode->getRight()->setParent(successorNode);


            }


            successorNode->setLeft(targetNode->getLeft());

            successorNode->getLeft()->setParent(successorNode);

            targetNode = successorNode;


        }


        if (parent == nullptr)
        {

            root = targetNode;


        }

        else if (parent->getLeft() == temp)
        {


            parent->setLeft(targetNode);


        }

        else
        {

            parent->setRight(targetNode);

        }

        if (targetNode != nullptr)
        {

            targetNode->setParent(parent);

        }


        temp->setLeft(nullptr);

        temp->setRight(nullptr);

        temp->setParent(nullptr);

        updateNode(temp);


        while (start != nullptr)
        {

            linenode *next = start->getParent();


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

        showLines(node->getLeft(), lineNumber);

        cout << lineNumber << " [" << node->getAuthor() << "] " << node->getText() << '\n';

        lineNumber++;


        showLines(node->getRight(), lineNumber);




    }



    void show()
    {


        int lineNumber = 1;

        showLines(root, lineNumber);


    }

    // count how many lines havee the same name 


    void countAuthors(linenode *node, string names[], int counts[], int &used)
    {

        if (node == nullptr)
        {

            return;

        }

        countAuthors(node->getLeft(), names, counts, used);


        bool found = false;


        for (int index = 0; index < used; index++)

        {


            if (node->getAuthor() == names[index])
            {

                
                counts[index]++;

                found = true;

                break;


            }

        }


        if (!found)
        {

            names[used] = node->getAuthor();

            counts[used] = 1;


            used++;

        }


        countAuthors(node->getRight(), names, counts, used);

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

        // print all the repeted ones 
        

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

        clear(node->getLeft());

        clear(node->getRight());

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


        operation.setType(EditLine);

        operation.setLineID(pivotNode->getId());

        operation.setOldText(pivotNode->getText());

        operation.setOldAuthor(pivotNode->getAuthor());

        operation.setNewText(newtext);

        operation.setNewAuthor(newauthor);


        staging.push(operation);

        pivotNode->setText(newtext);

        pivotNode->setAuthor(newauthor);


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

        operation.setType(DeleteLine);

        operation.setLineID(pivotNode->getId());

        operation.setOldText(pivotNode->getText());

        operation.setOldAuthor(pivotNode->getAuthor());


        if (position == 1)
        {

            operation.setPrevLineID(0);

        }

        else
        {

            operation.setPrevLineID(getline(position - 1)->getId());

        }


        staging.push(operation);

        linenode *removed = deleteLine(position);

        delete removed;


        return true;


    }


    /*
    
    It saves a backup 
    of the line old text
    
    and author into the 
    
    save and delete queue
    
    then overwrites the line 
    
    with the new text and
    
    author.
    
    
    
    
    
    */


    bool stageInsert(int position, const string &text, const string &author)
    {

        int total = getSize(root);  

        if (position < 1 || position > total + 1 || total >= 5000 || text.size() > 200)
        {

            return false;

        }


        Operation operation;

        operation.setType(InsertLine);


        operation.setLineID(globalNextLineId);


        operation.setNewText(text);


        operation.setNewAuthor(author);



        if (position == 1)
        {

            operation.setPrevLineID(0);

        }

        else
        {

            operation.setPrevLineID(getline(position - 1)->getId());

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


        // if root fastest way to return that is the linked point of that 

        if (node == this->root)
        {

            linenode **mapped = this->lineIdMap.find(lineIdentifier);

            return (mapped != nullptr) ? *mapped : nullptr;


        }



        // else return recursively 


        if (node == nullptr)
        {

            return nullptr;

        }


        if (node->getId() == lineIdentifier)
        {

            return node;

        }


        linenode *found = findByID(node->getLeft(), lineIdentifier);

        if (found != nullptr)
        {

            return found;

        }


        return findByID(node->getRight(), lineIdentifier);


    }


    linenode *findByID(unsigned long long lineIdentifier)
    {


        linenode **mapped = this->lineIdMap.find(lineIdentifier);


        return (mapped != nullptr) ? *mapped : nullptr;


    }


    // check weather all inspections are correct or not


    bool verifyNodeInvariants(linenode *node, linenode *expectedParent, int &countedNodes, string &errorDetail) const
    {

        if (node == nullptr)
        {

            return true;

        }


        if (node->getParent() != expectedParent)
        {

            errorDetail = "AVL parent pointer mismatch";

            return false;

        }


        countedNodes++;


        linenode *mappedNode = nullptr;

        if (!this->lineIdMap.get(node->getId(), mappedNode) || mappedNode != node)
        {

          errorDetail = "AVL LineID hash map mismatch";

         return false;


        }




        // same checks for left and right 

        if (!this->verifyNodeInvariants(node->getLeft(), node, countedNodes, errorDetail))
        {

            return false;

        }

        if (!this->verifyNodeInvariants(node->getRight(), node, countedNodes, errorDetail))
        {

            return false;

        }

        int leftHeight = this->height(node->getLeft());


        int rightHeight = this->height(node->getRight());


        int expectedHeight = 1 + ((leftHeight > rightHeight) ? leftHeight : rightHeight);



        if (node->getHeight() != expectedHeight)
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


        int expectedSize = 1 + this->getSize(node->getLeft()) + this->getSize(node->getRight());

        if (node->getSize() != expectedSize)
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

        return this->staging.get(this->staging.size() - 1); // get last operation from queue 

    }



    DynamicArray<Operation> drainStagedOperations()
    {

        // takes are the element from the stagging queue and hand them to the new commint 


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

        copySubtreeInOrder(node->getLeft(), target);

        target.insertWithID(target.getLineCount() + 1, node->getId(), node->getText(), node->getAuthor());

        copySubtreeInOrder(node->getRight(), target);


    }

    void cloneInto(AVLTree &target) const
    {

        copySubtreeInOrder(this->root, target);

    }


    // redo all the steps done so far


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


            // we are doing redo of previous done work 


            if (operation.getType() == EditLine)
            {

                linenode *node = findByID(root, operation.getLineID());


                node->setText(operation.getOldText());
                

                node->setAuthor(operation.getOldAuthor());



            }


            else if (operation.getType() == InsertLine)
            {

                linenode *node = findByID(root, operation.getLineID());

                int position = rank(node);


                linenode *removed = deleteLine(position);


                delete removed;



            }


            else if (operation.getType() == DeleteLine)
            {

                int position = 1;


                if (operation.getPrevLineID() != 0)
                {
                    
                    linenode *previous = findByID(root, operation.getPrevLineID());


                    position = rank(previous) + 1;


                }

                insert(root, nullptr, position, operation.getLineID(), operation.getOldText(), operation.getOldAuthor());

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

