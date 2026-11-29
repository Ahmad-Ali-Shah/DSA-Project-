#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../dataStructures/hashMap.h"
#include "../dataStructures/stack.h"
#include "../document/avl.h"
#include "../document/applyOperation.h"
#include "commit.h"
#include "commitDag.h"

// Information Expert coordinating commit operations across document histories
class CommitHistory
{
private:
    CommitDag dag;
    HashMap<unsigned long long, Commit *> headByFileId;

    // Helper to format unique authors in a commit
    string formatUniqueAuthors(const DynamicArray<Operation> &ops) const
    {
        DynamicArray<string> uniqueAuthors;
        for (int i = 0; i < ops.size(); i++)
        {
            string author = (ops[i].getType() == DeleteLine) ? ops[i].getOldAuthor() : ops[i].getNewAuthor();
            if (author.empty())
            {
                continue;
            }

            bool exists = false;
            for (int j = 0; j < uniqueAuthors.size(); j++)
            {
                if (uniqueAuthors[j] == author)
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
        for (int i = 0; i < uniqueAuthors.size(); i++)
        {
            if (i > 0)
            {
                joined += ", ";
            }
            joined += uniqueAuthors[i];
        }
        return joined;
    }

public:
    CommitHistory()
    {
    }

    Commit *getDocumentHead(unsigned long long fileId) const
    {
        Commit **found = this->headByFileId.find(fileId);
        return (found != nullptr) ? *found : nullptr;
    }

    // Ensures the document has a root commit c1 if it is new
    Commit *initializeDocumentRoot(unsigned long long fileId, int tick)
    {
        Commit *existing = this->getDocumentHead(fileId);
        if (existing != nullptr)
        {
            return existing;
        }

        Commit *rootCommit = this->dag.createRootCommit(tick);
        this->headByFileId.insert(fileId, rootCommit);
        return rootCommit;
    }

    // Saves staged operations into a new commit node
    void saveDocument(unsigned long long fileId, AVLTree *doc, int tick)
    {
        if (doc == nullptr || doc->getStagedCount() == 0)
        {
            cout << "nothing to save\n";
            return;
        }

        Commit *oldHead = this->initializeDocumentRoot(fileId, tick);
        DynamicArray<Operation> ops = doc->drainStagedOperations();
        Commit *newHead = this->dag.appendCommit(oldHead, ops, tick);
        this->dag.releaseCommitBranch(oldHead);
        this->headByFileId.insert(fileId, newHead);

        int opCount = ops.size();
        cout << "saved c" << newHead->getCommitId() << " (" << opCount << (opCount == 1 ? " op)\n" : " ops)\n");
    }

    // Displays the first-parent commit log of a document
    void showCommitLog(unsigned long long fileId, int tick)
    {
        Commit *headCommit = this->initializeDocumentRoot(fileId, tick);
        DynamicArray<Commit *> chain = this->dag.buildFirstParentHistory(headCommit);

        for (int i = 0; i < chain.size(); i++)
        {
            Commit *currentCommit = chain[i];
            if (currentCommit->getParent1() == nullptr)
            {
                cout << "c" << currentCommit->getCommitId() << " t=" << currentCommit->getTick() << " depth 0 root\n";
            }
            else
            {
                const DynamicArray<Operation> &ops = currentCommit->getOperations();
                cout << "c" << currentCommit->getCommitId() << " t=" << currentCommit->getTick()
                     << " depth " << currentCommit->getDepth() << " ops " << ops.size();

                if (currentCommit->getParent2() != nullptr)
                {
                    cout << " merges c" << currentCommit->getParent2()->getCommitId();
                }

                string authors = this->formatUniqueAuthors(ops);
                if (!authors.empty())
                {
                    cout << " authors " << authors;
                }
                cout << "\n";
            }
        }
    }

    // Replays commits from root to targetCommitId to reconstruct read-only snapshot
    void viewCommitSnapshot(unsigned long long fileId, const string &docName, int targetCommitId, int tick)
    {
        Commit *headCommit = this->initializeDocumentRoot(fileId, tick);
        stackType<Commit *> replayStack;

        if (!this->dag.collectReplayPath(headCommit, targetCommitId, replayStack))
        {
            cout << "error: c" << targetCommitId << " is not in the first-parent history of " << docName << "\n";
            return;
        }

        AVLTree tempDoc;
        while (!replayStack.isEmptyStack())
        {
            Commit *commitNode = replayStack.top();
            replayStack.pop();

            const DynamicArray<Operation> &ops = commitNode->getOperations();
            for (int i = 0; i < ops.size(); i++)
            {
                applyOperation(tempDoc, ops[i]);
            }
        }

        int lines = tempDoc.getLineCount();
        cout << "view c" << targetCommitId << " (read-only, " << lines << (lines == 1 ? " line)\n" : " lines)\n");
        tempDoc.show();
    }

    // Creates a new branch head sharing the parent document's head commit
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

    // Reports Lowest Common Ancestor (LCA) and branch ahead counts
    void findCommonAncestor(unsigned long long fileIdA, const string &nameA, unsigned long long fileIdB, const string &nameB, int tick)
    {
        Commit *headA = this->initializeDocumentRoot(fileIdA, tick);
        Commit *headB = this->initializeDocumentRoot(fileIdB, tick);

        int aheadA = 0;
        int aheadB = 0;
        Commit *lca = this->dag.findLowestCommonAncestor(headA, headB, aheadA, aheadB);

        if (lca == nullptr)
        {
            cout << "error: " << nameA << " and " << nameB << " share no common ancestor\n";
            return;
        }

        cout << "common ancestor: c" << lca->getCommitId() << " (depth " << lca->getDepth() << ")\n";
        cout << nameA << " is " << aheadA << (aheadA == 1 ? " commit ahead (c" : " commits ahead (c")
             << headA->getCommitId() << ")\n";
        cout << nameB << " is " << aheadB << (aheadB == 1 ? " commit ahead (c" : " commits ahead (c")
             << headB->getCommitId() << ")\n";
    }
};
