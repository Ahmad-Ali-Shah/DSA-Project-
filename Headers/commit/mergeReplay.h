#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../dataStructures/hashMap.h"
#include "../dataStructures/stack.h"
#include "../dataStructures/queue.h"
#include "../document/avl.h"
#include "../document/operation.h"
#include "../graph/embedGraph.h"
#include "../explorer/NthtreeArrayNode.h"
#include "../explorer/fileNode.h"
#include "commitDag.h"
#include "commitHistory.h"

class MergeReplay
{

private:

    static string promptChoice(unsigned long long lineId, const string& reason, const string& curText, const string& incText, istream* inputSource)
    {

        cout << "conflict on L" << lineId << " (" << reason << ")\n";

        cout << "current : " << curText << "\n";

        cout << "incoming: " << incText << "\n";

        cout << "choose keep or take (or abort): ";

        string ans = "";

        while (true)
        {

            if (inputSource == nullptr || !getline(*inputSource, ans))
            {

                return "abort";

            }

            while (!ans.empty() && (ans[ans.length() - 1] == '\r' || ans[ans.length() - 1] == ' ' || ans[ans.length() - 1] == '\t'))
            {

                ans.pop_back();

            }

            int start = 0;

            while (start < static_cast<int>(ans.length()) && (ans[start] == ' ' || ans[start] == '\t'))
            {

                start++;

            }

            if (start > 0)
            {

                ans = ans.substr(start);

            }

            if (ans == "keep" || ans == "take" || ans == "abort")
            {

                return ans;

            }

            cout << "choose keep, take or abort:\n";

        }

    }

public:

    MergeReplay()
    {

    }

    bool execute(unsigned long long targetFileId, const string& targetName, AVLTree* targetDoc,
        unsigned long long incomingFileId, const string& incomingName, AVLTree* incomingDoc,
        CommitHistory& commitHistory, EmbedGraph& embedGraph, treeNode* treeRoot,
        treeNode* currentFolder, int tick, istream* inputSource)
    {

        if (targetDoc != nullptr && targetDoc->getStagedCount() > 0)
        {

            cout << "error: " << targetName << " has staged changes; save or discard first\n";

            return false;

        }

        if (incomingDoc != nullptr && incomingDoc->getStagedCount() > 0)
        {

            cout << "error: " << incomingName << " has staged changes; save or discard first\n";

            return false;

        }

        if (targetFileId == incomingFileId)
        {

            cout << "error: a document cannot be merged into itself\n";

            return false;

        }

        Commit* targetHead = commitHistory.initializeDocumentRoot(targetFileId, tick);

        Commit* incomingHead = commitHistory.initializeDocumentRoot(incomingFileId, tick);

        if (commitHistory.getDag().isAncestor(incomingHead, targetHead))
        {

            cout << "already up to date\n";

            return true;

        }

        int aheadTarget = 0;

        int aheadIncoming = 0;

        Commit* lca = commitHistory.getDag().findLowestCommonAncestor(targetHead, incomingHead, aheadTarget, aheadIncoming);

        if (lca == nullptr)
        {

            cout << "error: " << targetName << " and " << incomingName << " share no common ancestor\n";

            return false;

        }

        stackType<Commit*> incomingStack;

        Commit* currInc = incomingHead;

        while (currInc != nullptr && !commitHistory.getDag().isAncestor(currInc, targetHead))
        {

            incomingStack.push(currInc);

            currInc = currInc->getParent1();

        }

        HashMap<unsigned long long, bool> targetTouched;

        HashMap<unsigned long long, unsigned long long> targetDeletePrevLineId;

        Commit* currTgt = targetHead;

        while (currTgt != nullptr && !commitHistory.getDag().isAncestor(currTgt, incomingHead))
        {

            const DynamicArray<Operation>& tgtOps = currTgt->getOperations();

            for (int i = 0; i < tgtOps.size(); i++)
            {

                const Operation& op = tgtOps[i];

                if (op.getType() == EditLine || op.getType() == DeleteLine)
                {

                    targetTouched.insert(op.getLineID(), true);

                }

                if (op.getType() == DeleteLine)
                {

                    targetDeletePrevLineId.insert(op.getLineID(), op.getPrevLineID());

                }

            }

            currTgt = currTgt->getParent1();

        }

        AVLTree workingCopy;

        if (targetDoc != nullptr)
        {

            targetDoc->cloneInto(workingCopy);

        }

        int applied = 0;

        int skipped = 0;

        int kept = 0;

        int noted = 0;

        DynamicArray<Operation> appliedOps;

        HashMap<unsigned long long, string> rememberedChoices;

        while (!incomingStack.isEmptyStack())
        {

            Commit* incCommit = incomingStack.top();

            incomingStack.pop();

            const DynamicArray<Operation>& incOps = incCommit->getOperations();

            for (int opIdx = 0; opIdx < incOps.size(); opIdx++)
            {

                const Operation& op = incOps[opIdx];

                if (op.getType() == InsertLine)
                {

                    unsigned long long newLineID = op.getLineID();

                    unsigned long long anchorID = op.getPrevLineID();

                    linenode* existingNode = workingCopy.findByID(newLineID);

                    if (existingNode != nullptr)
                    {

                        skipped++;

                        continue;

                    }

                    if (anchorID == 0)
                    {

                        workingCopy.insertWithID(1, newLineID, op.getNewText(), op.getNewAuthor());

                        appliedOps.push(op);

                        applied++;

                    }
                    else
                    {

                        linenode* anchorNode = workingCopy.findByID(anchorID);

                        if (anchorNode != nullptr)
                        {

                            int anchorPos = 0;

                            for (int p = 1; p <= workingCopy.getLineCount(); p++)
                            {

                                if (workingCopy.getline(p)->getId() == anchorID)
                                {

                                    anchorPos = p;

                                    break;

                                }

                            }

                            workingCopy.insertWithID(anchorPos + 1, newLineID, op.getNewText(), op.getNewAuthor());

                            appliedOps.push(op);

                            applied++;

                        }
                        else
                        {

                            int endPos = workingCopy.getLineCount() + 1;

                            unsigned long long prevId = 0;

                            if (endPos > 1)
                            {

                                prevId = workingCopy.getline(endPos - 1)->getId();

                            }

                            if (!workingCopy.insertWithID(endPos, newLineID, op.getNewText(), op.getNewAuthor()))
                            {

                                return false;

                            }

                            cout << "note: L" << newLineID << " appended at the end because its anchor L" << anchorID << " no longer exists\n";

                            appliedOps.push(Operation::insertLine(newLineID, prevId, op.getNewText(), op.getNewAuthor()));

                            applied++;

                            noted++;

                        }

                    }

                }
                else if (op.getType() == DeleteLine)
                {

                    unsigned long long lineID = op.getLineID();

                    linenode* node = workingCopy.findByID(lineID);

                    if (node == nullptr)
                    {

                        skipped++;

                        continue;

                    }

                    if (targetTouched.contains(lineID))
                    {

                        string choice = "";

                        string* savedChoice = rememberedChoices.find(lineID);

                        if (savedChoice != nullptr)
                        {

                            choice = *savedChoice;

                        }
                        else
                        {

                            choice = promptChoice(lineID, "edit vs delete", "\"" + node->getText() + "\"", "(deleted)", inputSource);

                            rememberedChoices.insert(lineID, choice);

                        }

                        if (choice == "abort")
                        {

                            cout << "merge aborted, nothing changed\n";

                            return false;

                        }
                        else if (choice == "keep")
                        {

                            kept++;

                        }
                        else
                        {

                            int pos = 0;

                            for (int p = 1; p <= workingCopy.getLineCount(); p++)
                            {

                                if (workingCopy.getline(p)->getId() == lineID)
                                {

                                    pos = p;

                                    break;

                                }

                            }

                            linenode* deleted = workingCopy.deleteLine(pos);

                            if (deleted != nullptr)
                            {

                                delete deleted;

                            }

                            appliedOps.push(op);

                            applied++;

                        }

                    }
                    else
                    {

                        int pos = 0;

                        for (int p = 1; p <= workingCopy.getLineCount(); p++)
                        {

                            if (workingCopy.getline(p)->getId() == lineID)
                            {

                                pos = p;

                                break;

                            }

                        }

                        linenode* deleted = workingCopy.deleteLine(pos);

                        if (deleted != nullptr)
                        {

                            delete deleted;

                        }

                        appliedOps.push(op);

                        applied++;

                    }

                }
                else if (op.getType() == EditLine)
                {

                    unsigned long long lineID = op.getLineID();

                    linenode* node = workingCopy.findByID(lineID);

                    if (node == nullptr)
                    {

                        if (!targetTouched.contains(lineID))
                        {

                            skipped++;

                            continue;

                        }

                        string choice = "";

                        string* savedChoice = rememberedChoices.find(lineID);

                        if (savedChoice != nullptr)
                        {

                            choice = *savedChoice;

                        }
                        else
                        {

                            choice = promptChoice(lineID, "edit vs delete", "(deleted)", "\"" + op.getNewText() + "\"", inputSource);

                            rememberedChoices.insert(lineID, choice);

                        }

                        if (choice == "abort")
                        {

                            cout << "merge aborted, nothing changed\n";

                            return false;

                        }
                        else if (choice == "keep")
                        {

                            kept++;

                        }
                        else
                        {

                            unsigned long long prevId = 0;

                            unsigned long long* foundPrev = targetDeletePrevLineId.find(lineID);

                            if (foundPrev != nullptr)
                            {

                                prevId = *foundPrev;

                            }

                            int pos = 1;

                            if (prevId != 0)
                            {

                                linenode* prevNode = workingCopy.findByID(prevId);

                                if (prevNode != nullptr)
                                {

                                    pos = workingCopy.rank(prevNode) + 1;

                                }
                                else
                                {

                                    pos = workingCopy.getLineCount() + 1;

                                    prevId = 0;

                                    if (pos > 1)
                                    {

                                        prevId = workingCopy.getline(pos - 1)->getId();

                                    }

                                }

                            }

                            if (!workingCopy.insertWithID(pos, lineID, op.getNewText(), op.getNewAuthor()))
                            {

                                return false;

                            }

                            appliedOps.push(Operation::insertLine(lineID, prevId, op.getNewText(), op.getNewAuthor()));

                            applied++;

                        }

                    }
                    else
                    {

                        if (node->getText() == op.getNewText())
                        {

                            skipped++;

                            continue;

                        }

                        if (targetTouched.contains(lineID))
                        {

                            string choice = "";

                            string* savedChoice = rememberedChoices.find(lineID);

                            if (savedChoice != nullptr)
                            {

                                choice = *savedChoice;

                            }
                            else
                            {

                                choice = promptChoice(lineID, "edit vs edit", "\"" + node->getText() + "\"", "\"" + op.getNewText() + "\"", inputSource);

                                rememberedChoices.insert(lineID, choice);

                            }

                            if (choice == "abort")
                            {

                                cout << "merge aborted, nothing changed\n";

                                return false;

                            }
                            else if (choice == "keep")
                            {

                                kept++;

                            }
                            else
                            {

                                node->setText(op.getNewText());

                                node->setAuthor(op.getNewAuthor());

                                appliedOps.push(op);

                                applied++;

                            }

                        }
                        else
                        {

                            node->setText(op.getNewText());

                            node->setAuthor(op.getNewAuthor());

                            appliedOps.push(op);

                            applied++;

                        }

                    }

                }

            }

        }

        if (workingCopy.getLineCount() > 5000)
        {

            cout << "error: merge would exceed 5000 lines; nothing changed\n";

            return false;

        }

        DynamicArray<string> targets;

        for (int p = 1; p <= workingCopy.getLineCount(); p++)
        {

            linenode* ln = workingCopy.getline(p);

            if (ln != nullptr)
            {

                EmbedGraph::parseEmbedTokens(ln->getText(), targets);

            }

        }

        ExplorerNode* expFolder = (currentFolder != nullptr && currentFolder->isFolder()) ? static_cast<ExplorerNode*>(currentFolder) : nullptr;

        for (int t = 0; t < targets.getCount(); t++)
        {

            treeNode* targetNode = (expFolder != nullptr) ? expFolder->findChild(targets.get(t)) : nullptr;

            if (targetNode != nullptr && !targetNode->isFolder())
            {

                FileNode* targetFn = static_cast<FileNode*>(targetNode);

                int targetId = targetFn->getFileId();

                DynamicArray<int> cyclePath;

                if (embedGraph.wouldCreateCycle(static_cast<int>(targetFileId), targetId, cyclePath))
                {

                    cout << "error: merge rejected, it would create an embed cycle\n";

                    cout << embedGraph.formatCyclePath(cyclePath, treeRoot) << "\n";

                    return false;

                }

            }

        }

        if (targetDoc != nullptr)
        {

            targetDoc->erase();

            workingCopy.cloneInto(*targetDoc);

        }

        for (int t = 0; t < targets.getCount(); t++)
        {

            treeNode* targetNode = (expFolder != nullptr) ? expFolder->findChild(targets.get(t)) : nullptr;

            if (targetNode != nullptr && !targetNode->isFolder())
            {

                FileNode* targetFn = static_cast<FileNode*>(targetNode);

                embedGraph.addEmbedEdge(static_cast<int>(targetFileId), targetFn->getFileId());

            }

        }

        Commit* mergeCommit = commitHistory.getDag().createMergeCommit(targetHead, incomingHead, appliedOps, tick);

        commitHistory.setDocumentHead(targetFileId, mergeCommit);

        cout << "merged " << incomingName << " into " << targetName << " as c" << mergeCommit->getCommitId() << ": "
            << applied << " applied, " << skipped << " skipped, " << kept << " kept, " << noted << " noted\n";

        return true;

    }

};
