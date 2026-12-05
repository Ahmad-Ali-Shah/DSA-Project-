#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../dataStructures/hashMap.h"
#include "../dataStructures/stack.h"
#include "../dataStructures/queue.h"
#include "commit.h"

class CommitDag
{

private:

    HashMap<int, Commit *> commitById;

    int nextCommitId;

    int stampCounter;

    void stampAllAncestors(Commit *startHead, int stampValue, bool isFirstDoc)
    {

        if (startHead == nullptr)
        {

            return;

        }

        queueType<Commit *> frontier;
        frontier.addQueue(startHead);

        while (!frontier.isEmptyQueue())
        {

            Commit *currentCommit = frontier.front();
            frontier.deleteQueue();

            int existingStamp = isFirstDoc ? currentCommit->getStampA() : currentCommit->getStampB();
            if (existingStamp == stampValue)
            {

                continue;

            }

            if (isFirstDoc)
            {

                currentCommit->setStampA(stampValue);

            }
            else
            {

                currentCommit->setStampB(stampValue);

            }

            if (currentCommit->getParent1() != nullptr)
            {

                frontier.addQueue(currentCommit->getParent1());

            }
            if (currentCommit->getParent2() != nullptr)
            {

                frontier.addQueue(currentCommit->getParent2());

            }

        }

    }

    void collectAncestors(Commit *startHead, int stampValue, bool isFirstDoc, DynamicArray<Commit *> &visited) const
    {

        if (startHead == nullptr)
        {

            return;

        }

        HashMap<int, bool> seen;
        queueType<Commit *> frontier;
        frontier.addQueue(startHead);
        seen.insert(startHead->getCommitId(), true);

        while (!frontier.isEmptyQueue())
        {

            Commit *currentCommit = frontier.front();
            frontier.deleteQueue();

            int mark = isFirstDoc ? currentCommit->getStampA() : currentCommit->getStampB();
            if (mark == stampValue)
            {

                visited.push(currentCommit);

            }

            Commit *firstParent = currentCommit->getParent1();
            if (firstParent != nullptr && !seen.contains(firstParent->getCommitId()))
            {

                seen.insert(firstParent->getCommitId(), true);
                frontier.addQueue(firstParent);

            }

            Commit *secondParent = currentCommit->getParent2();
            if (secondParent != nullptr && !seen.contains(secondParent->getCommitId()))
            {

                seen.insert(secondParent->getCommitId(), true);
                frontier.addQueue(secondParent);

            }

        }

    }

public:

    CommitDag()
    {

        this->nextCommitId = 1;
        this->stampCounter = 0;

    }

    ~CommitDag()
    {

        DynamicArray<int> ids;
        this->commitById.getKeys(ids);
        for (int index = 0; index < ids.size(); index++)
        {

            Commit **currentNode = this->commitById.find(ids[index]);
            if (currentNode != nullptr && *currentNode != nullptr)
            {

                delete *currentNode;

            }

        }
        this->commitById.clear();

    }

    CommitDag(const CommitDag &) = delete;

    CommitDag &operator=(const CommitDag &) = delete;

    Commit *createRootCommit(int tick)
    {

        DynamicArray<Operation> emptyOps;
        Commit *rootCommit = new Commit(this->nextCommitId++, nullptr, nullptr, tick, 0, emptyOps);
        this->commitById.insert(rootCommit->getCommitId(), rootCommit);
        return rootCommit;

    }

    Commit *appendCommit(Commit *parentHead, const DynamicArray<Operation> &operations, int tick)
    {

        int newDepth = (parentHead != nullptr) ? (parentHead->getDepth() + 1) : 0;
        Commit *newCommit = new Commit(this->nextCommitId++, parentHead, nullptr, tick, newDepth, operations);
        if (parentHead != nullptr)
        {

            parentHead->addRef();

        }
        this->commitById.insert(newCommit->getCommitId(), newCommit);
        return newCommit;

    }

    Commit *createMergeCommit(Commit *parent1, Commit *parent2, const DynamicArray<Operation> &operations, int tick)
    {

        int firstDepth = (parent1 != nullptr) ? parent1->getDepth() : 0;
        int secondDepth = (parent2 != nullptr) ? parent2->getDepth() : 0;
        int newDepth = 1 + (firstDepth > secondDepth ? firstDepth : secondDepth);
        Commit *newCommit = new Commit(this->nextCommitId++, parent1, parent2, tick, newDepth, operations);
        if (parent1 != nullptr)
        {

            parent1->addRef();

        }
        if (parent2 != nullptr)
        {

            parent2->addRef();

        }
        this->commitById.insert(newCommit->getCommitId(), newCommit);
        return newCommit;

    }

    bool isAncestor(Commit *candAncestor, Commit *startNode) const
    {

        if (candAncestor == nullptr || startNode == nullptr)
        {

            return false;

        }

        if (candAncestor == startNode)
        {

            return true;

        }

        queueType<Commit *> frontier;
        HashMap<int, bool> visited;
        frontier.addQueue(startNode);
        visited.insert(startNode->getCommitId(), true);

        while (!frontier.isEmptyQueue())
        {

            Commit *current = frontier.front();
            frontier.deleteQueue();

            if (current == candAncestor)
            {

                return true;

            }

            Commit *firstParent = current->getParent1();
            if (firstParent != nullptr && !visited.contains(firstParent->getCommitId()))
            {

                visited.insert(firstParent->getCommitId(), true);
                frontier.addQueue(firstParent);

            }

            Commit *secondParent = current->getParent2();
            if (secondParent != nullptr && !visited.contains(secondParent->getCommitId()))
            {

                visited.insert(secondParent->getCommitId(), true);
                frontier.addQueue(secondParent);

            }

        }

        return false;

    }

    void releaseCommitBranch(Commit *commitNode)
    {

        if (commitNode == nullptr)
        {

            return;

        }

        stackType<Commit *> pending;
        pending.push(commitNode);

        while (!pending.isEmptyStack())
        {

            Commit *currentCommit = pending.top();
            pending.pop();

            currentCommit->releaseRef();
            if (currentCommit->getRefCount() <= 0)
            {

                Commit *firstParent = currentCommit->getParent1();
                Commit *secondParent = currentCommit->getParent2();
                this->commitById.remove(currentCommit->getCommitId());
                delete currentCommit;

                if (firstParent != nullptr)
                {

                    pending.push(firstParent);

                }
                if (secondParent != nullptr)
                {

                    pending.push(secondParent);

                }

            }

        }

    }

    Commit *findCommitById(int commitId) const
    {

        Commit **found = this->commitById.find(commitId);
        return (found != nullptr) ? *found : nullptr;

    }

    DynamicArray<Commit *> buildFirstParentHistory(Commit *headCommit) const
    {

        DynamicArray<Commit *> history;
        Commit *currentCommit = headCommit;
        while (currentCommit != nullptr)
        {

            history.push(currentCommit);
            currentCommit = currentCommit->getParent1();

        }
        return history;

    }

    bool collectReplayPath(Commit *headCommit, int targetCommitId, stackType<Commit *> &replayStack) const
    {

        Commit *currentCommit = headCommit;
        while (currentCommit != nullptr && currentCommit->getCommitId() != targetCommitId)
        {

            currentCommit = currentCommit->getParent1();

        }

        if (currentCommit == nullptr)
        {

            return false;

        }

        while (currentCommit != nullptr)
        {

            replayStack.push(currentCommit);
            currentCommit = currentCommit->getParent1();

        }
        return true;

    }

    Commit *findLowestCommonAncestor(Commit *headA, Commit *headB, int &aheadA, int &aheadB)
    {

        aheadA = 0;
        aheadB = 0;

        if (headA == nullptr || headB == nullptr)
        {

            return nullptr;

        }

        this->stampCounter++;
        int currentStamp = this->stampCounter;

        this->stampAllAncestors(headA, currentStamp, true);
        this->stampAllAncestors(headB, currentStamp, false);

        DynamicArray<Commit *> ancestorsA;
        DynamicArray<Commit *> ancestorsB;

        this->collectAncestors(headA, currentStamp, true, ancestorsA);
        this->collectAncestors(headB, currentStamp, false, ancestorsB);

        Commit *bestLcaCommit = nullptr;
        for (int index = 0; index < ancestorsA.size(); index++)
        {

            Commit *candidateCommit = ancestorsA[index];
            if (candidateCommit->getStampB() == currentStamp)
            {

                if (bestLcaCommit == nullptr ||
                    candidateCommit->getDepth() > bestLcaCommit->getDepth() ||
                    (candidateCommit->getDepth() == bestLcaCommit->getDepth() && candidateCommit->getCommitId() < bestLcaCommit->getCommitId()))
                {

                    bestLcaCommit = candidateCommit;

                }

            }
            else
            {

                aheadA++;

            }

        }

        for (int index = 0; index < ancestorsB.size(); index++)
        {

            if (ancestorsB[index]->getStampA() != currentStamp)
            {

                aheadB++;

            }

        }

        return bestLcaCommit;

    }

};
