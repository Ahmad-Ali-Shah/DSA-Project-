#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../dataStructures/hashMap.h"
#include "../dataStructures/stack.h"
#include "../document/avl.h"
#include "../document/applyOperation.h"
#include "commit.h"
#include "commitDag.h"

class CommitHistory
{

private:

    CommitDag commitGraph;

    HashMap<unsigned long long, Commit *> headByFileId;

    string formatUniqueAuthors(const DynamicArray<Operation> &operations) const
    {

        DynamicArray<string> uniqueAuthors;
        for (int index = 0; index < operations.size(); index++)
        {

            string author = (operations[index].getType() == DeleteLine) ? operations[index].getOldAuthor() : operations[index].getNewAuthor();
            if (author.empty())
            {

                continue;

            }

            bool exists = false;
            for (int innerIndex = 0; innerIndex < uniqueAuthors.size(); innerIndex++)
            {

                if (uniqueAuthors[innerIndex] == author)
                {

                    exists = true;
                    break;

                }

            }
            if (!exists)
            {

                uniqueAuthors.push(author);

            }

        }

        string joined = "";
        for (int index = 0; index < uniqueAuthors.size(); index++)
        {

            if (index > 0)
            {

                joined += ", ";

            }
            joined += uniqueAuthors[index];

        }
        return joined;

    }

public:

    CommitHistory()
    {

    }

    CommitDag &getDag()
    {

        return this->commitGraph;

    }

    const HashMap<unsigned long long, Commit *> &getHeadMap() const
    {

        return this->headByFileId;

    }

    void releaseDocumentHistory(unsigned long long fileId)
    {

        Commit **headPointer = this->headByFileId.find(fileId);

        if (headPointer == nullptr)
        {

            return;

        }

        Commit *headCommit = *headPointer;
        this->headByFileId.remove(fileId);
        this->commitGraph.releaseCommitBranch(headCommit);

    }

    const CommitDag &getDag() const
    {

        return this->commitGraph;

    }

    void setDocumentHead(unsigned long long fileId, Commit *newHead)
    {

        Commit *oldHead = this->getDocumentHead(fileId);
        if (oldHead != nullptr)
        {

            this->commitGraph.releaseCommitBranch(oldHead);

        }
        this->headByFileId.insert(fileId, newHead);

    }

    Commit *getDocumentHead(unsigned long long fileId) const
    {

        Commit **found = this->headByFileId.find(fileId);
        return (found != nullptr) ? *found : nullptr;

    }

    Commit *initializeDocumentRoot(unsigned long long fileId, int tick)
    {

        Commit *existing = this->getDocumentHead(fileId);
        if (existing != nullptr)
        {

            return existing;

        }

        Commit *rootCommit = this->commitGraph.createRootCommit(tick);
        this->headByFileId.insert(fileId, rootCommit);
        return rootCommit;

    }

    void saveDocument(unsigned long long fileId, AVLTree *document, int tick)
    {

        if (document == nullptr || document->getStagedCount() == 0)
        {

            cout << "nothing to save\n";
            return;

        }

        Commit *oldHead = this->initializeDocumentRoot(fileId, tick);
        DynamicArray<Operation> operations = document->drainStagedOperations();
        Commit *newHead = this->commitGraph.appendCommit(oldHead, operations, tick);
        this->commitGraph.releaseCommitBranch(oldHead);
        this->headByFileId.insert(fileId, newHead);

        int opCount = operations.size();
        cout << "saved c" << newHead->getCommitId() << " (" << opCount << (opCount == 1 ? " op)\n" : " ops)\n");

    }

    void showCommitLog(unsigned long long fileId, int tick)
    {

        Commit *headCommit = this->initializeDocumentRoot(fileId, tick);
        DynamicArray<Commit *> chain = this->commitGraph.buildFirstParentHistory(headCommit);

        for (int index = 0; index < chain.size(); index++)
        {

            Commit *currentCommit = chain[index];
            if (currentCommit->getParent1() == nullptr)
            {

                cout << "c" << currentCommit->getCommitId() << " t=" << currentCommit->getTick() << " depth 0 root\n";

            }
            else
            {

                const DynamicArray<Operation> &operations = currentCommit->getOperations();
                cout << "c" << currentCommit->getCommitId() << " t=" << currentCommit->getTick()
                     << " depth " << currentCommit->getDepth() << " ops " << operations.size();

                if (currentCommit->getParent2() != nullptr)
                {

                    cout << " merges c" << currentCommit->getParent2()->getCommitId();

                }

                string authors = this->formatUniqueAuthors(operations);
                if (!authors.empty())
                {

                    cout << " authors " << authors;

                }
                cout << "\n";

            }

        }

    }

    void viewCommitSnapshot(unsigned long long fileId, const string &docName, int targetCommitId, int tick)
    {

        Commit *headCommit = this->initializeDocumentRoot(fileId, tick);
        stackType<Commit *> replayStack;

        if (!this->commitGraph.collectReplayPath(headCommit, targetCommitId, replayStack))
        {

            cout << "error: c" << targetCommitId << " is not in the first-parent history of " << docName << "\n";
            return;

        }

        AVLTree tempDoc;
        while (!replayStack.isEmptyStack())
        {

            Commit *commitNode = replayStack.top();
            replayStack.pop();

            const DynamicArray<Operation> &operations = commitNode->getOperations();
            for (int index = 0; index < operations.size(); index++)
            {

                OperationApplier().apply(tempDoc, operations[index]);

            }

        }

        int lines = tempDoc.getLineCount();
        cout << "view c" << targetCommitId << " (read-only, " << lines << (lines == 1 ? " line)\n" : " lines)\n");
        tempDoc.show();

    }

    bool forkDocument(unsigned long long sourceFileId, const string &sourceDocName, AVLTree *sourceDoc, unsigned long long newFileId, int tick, AVLTree *&outForkDoc)
    {

        if (sourceDoc != nullptr && sourceDoc->getStagedCount() > 0)
        {

            cout << "error: " << sourceDocName << " has staged changes; save or discard first\n";
            return false;

        }

        Commit *sharedHead = this->initializeDocumentRoot(sourceFileId, tick);
        sharedHead->addRef();
        this->headByFileId.insert(newFileId, sharedHead);

        outForkDoc = new AVLTree();
        if (sourceDoc != nullptr)
        {

            sourceDoc->cloneInto(*outForkDoc);

        }
        return true;

    }

    void findCommonAncestor(unsigned long long fileIdA, const string &nameA, unsigned long long fileIdB, const string &nameB, int tick)
    {

        Commit *headA = this->initializeDocumentRoot(fileIdA, tick);
        Commit *headB = this->initializeDocumentRoot(fileIdB, tick);

        int aheadA = 0;
        int aheadB = 0;
        Commit *lowestCommonAncestor = this->commitGraph.findLowestCommonAncestor(headA, headB, aheadA, aheadB);

        if (lowestCommonAncestor == nullptr)
        {

            cout << "error: " << nameA << " and " << nameB << " share no common ancestor\n";
            return;

        }

        cout << "common ancestor: c" << lowestCommonAncestor->getCommitId() << " (depth " << lowestCommonAncestor->getDepth() << ")\n";
        cout << nameA << " is " << aheadA << (aheadA == 1 ? " commit ahead (c" : " commits ahead (c")
             << headA->getCommitId() << ")\n";
        cout << nameB << " is " << aheadB << (aheadB == 1 ? " commit ahead (c" : " commits ahead (c")
             << headB->getCommitId() << ")\n";

    }

};
