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

    string promptChoice(unsigned long long lineId, const string& reason, const string& currentText, const string& incomingText, istream* inputSource) const
    {

        cout << "conflict on L" << lineId << " (" << reason << ")\n";

        cout << "current : " << currentText << "\n";

        cout << "incoming: " << incomingText << "\n";

        cout << "choose keep or take (or abort): ";

        string userChoice = "";

        while (true)
        {

            if (inputSource == nullptr || !getline(*inputSource, userChoice))
            {

                if (inputSource != &cin)
                {

                    cout << "\n";

                }

                return "abort";

            }

            while (!userChoice.empty() && (userChoice[userChoice.length() - 1] == '\r' || userChoice[userChoice.length() - 1] == ' ' || userChoice[userChoice.length() - 1] == '\t'))
            {

                userChoice.pop_back();

            }

            int start = 0;

            while (start < static_cast<int>(userChoice.length()) && (userChoice[start] == ' ' || userChoice[start] == '\t'))
            {

                start++;

            }

            if (start > 0)
            {

                userChoice = userChoice.substr(start);

            }

            if (inputSource != &cin)
            {

                cout << userChoice << "\n";

            }

            if (userChoice == "keep" || userChoice == "take" || userChoice == "abort")
            {

                return userChoice;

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

        Commit* lowestCommonAncestor = commitHistory.getDag().findLowestCommonAncestor(targetHead, incomingHead, aheadTarget, aheadIncoming);

        if (lowestCommonAncestor == nullptr)
        {

            cout << "error: " << targetName << " and " << incomingName << " share no common ancestor\n";

            return false;

        }

        stackType<Commit*> incomingStack;

        Commit* currentIncomingCommit = incomingHead;

        while (currentIncomingCommit != nullptr && !commitHistory.getDag().isAncestor(currentIncomingCommit, targetHead))
        {

            incomingStack.push(currentIncomingCommit);

            currentIncomingCommit = currentIncomingCommit->getParent1();

        }

        HashMap<unsigned long long, bool> targetTouched;

        HashMap<unsigned long long, unsigned long long> targetDeletePrevLineId;

        Commit* currentTargetCommit = targetHead;

        while (currentTargetCommit != nullptr && !commitHistory.getDag().isAncestor(currentTargetCommit, incomingHead))
        {

            const DynamicArray<Operation>& targetOperations = currentTargetCommit->getOperations();

            for (int index = 0; index < targetOperations.size(); index++)
            {

                const Operation& operation = targetOperations[index];

                if (operation.getType() == EditLine || operation.getType() == DeleteLine)
                {

                    targetTouched.insert(operation.getLineID(), true);

                }

                if (operation.getType() == DeleteLine)
                {

                    targetDeletePrevLineId.insert(operation.getLineID(), operation.getPrevLineID());

                }

            }

            currentTargetCommit = currentTargetCommit->getParent1();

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

        DynamicArray<Operation> appliedOperations;

        HashMap<unsigned long long, string> rememberedChoices;

        while (!incomingStack.isEmptyStack())
        {

            Commit* incomingCommit = incomingStack.top();

            incomingStack.pop();

            const DynamicArray<Operation>& incomingOperations = incomingCommit->getOperations();

            for (int operationIndex = 0; operationIndex < incomingOperations.size(); operationIndex++)
            {

                const Operation& operation = incomingOperations[operationIndex];

                if (operation.getType() == InsertLine)
                {

                    unsigned long long newLineID = operation.getLineID();

                    unsigned long long anchorID = operation.getPrevLineID();

                    linenode* existingNode = workingCopy.findByID(newLineID);

                    if (existingNode != nullptr)
                    {

                        skipped++;

                        continue;

                    }

                    if (anchorID == 0)
                    {

                        workingCopy.insertWithID(1, newLineID, operation.getNewText(), operation.getNewAuthor());

                        appliedOperations.push(operation);

                        applied++;

                    }
                    else
                    {

                        linenode* anchorNode = workingCopy.findByID(anchorID);

                        if (anchorNode != nullptr)
                        {

                            int anchorPosition = 0;

                            for (int linePosition = 1; linePosition <= workingCopy.getLineCount(); linePosition++)
                            {

                                if (workingCopy.getline(linePosition)->getId() == anchorID)
                                {

                                    anchorPosition = linePosition;

                                    break;

                                }

                            }

                            workingCopy.insertWithID(anchorPosition + 1, newLineID, operation.getNewText(), operation.getNewAuthor());

                            appliedOperations.push(operation);

                            applied++;

                        }
                        else
                        {

                            int appendPosition = workingCopy.getLineCount() + 1;

                            unsigned long long previousLineID = 0;

                            if (appendPosition > 1)
                            {

                                previousLineID = workingCopy.getline(appendPosition - 1)->getId();

                            }

                            if (!workingCopy.insertWithID(appendPosition, newLineID, operation.getNewText(), operation.getNewAuthor()))
                            {

                                return false;

                            }

                            cout << "note: L" << newLineID << " appended at the end because its anchor L" << anchorID << " no longer exists\n";

                            appliedOperations.push(Operation().insertLine(newLineID, previousLineID, operation.getNewText(), operation.getNewAuthor()));

                            applied++;

                            noted++;

                        }

                    }

                }
                else if (operation.getType() == DeleteLine)
                {

                    unsigned long long lineID = operation.getLineID();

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

                            choice = promptChoice(lineID, "delete vs edit", "\"" + node->getText() + "\"", "(deleted)", inputSource);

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

                            int foundPosition = 0;

                            for (int linePosition = 1; linePosition <= workingCopy.getLineCount(); linePosition++)
                            {

                                if (workingCopy.getline(linePosition)->getId() == lineID)
                                {

                                    foundPosition = linePosition;

                                    break;

                                }

                            }

                            unsigned long long actualPrevLineId = (foundPosition > 1) ? workingCopy.getline(foundPosition - 1)->getId() : 0;

                            linenode* deleted = workingCopy.deleteLine(foundPosition);

                            string deletedText = operation.getOldText();
                            string deletedAuthor = operation.getOldAuthor();

                            if (deleted != nullptr)
                            {

                                deletedText = deleted->getText();
                                deletedAuthor = deleted->getAuthor();
                                delete deleted;

                            }

                            appliedOperations.push(Operation().makeDelete(lineID, actualPrevLineId, deletedText, deletedAuthor));

                            applied++;

                        }

                    }
                    else
                    {

                        int foundPosition = 0;

                        for (int linePosition = 1; linePosition <= workingCopy.getLineCount(); linePosition++)
                        {

                            if (workingCopy.getline(linePosition)->getId() == lineID)
                            {

                                foundPosition = linePosition;

                                break;

                            }

                        }

                        unsigned long long actualPrevLineId = (foundPosition > 1) ? workingCopy.getline(foundPosition - 1)->getId() : 0;

                        linenode* deleted = workingCopy.deleteLine(foundPosition);

                        string deletedText = operation.getOldText();
                        string deletedAuthor = operation.getOldAuthor();

                        if (deleted != nullptr)
                        {

                            deletedText = deleted->getText();
                            deletedAuthor = deleted->getAuthor();
                            delete deleted;

                        }

                        appliedOperations.push(Operation().makeDelete(lineID, actualPrevLineId, deletedText, deletedAuthor));

                        applied++;

                    }

                }
                else if (operation.getType() == EditLine)
                {

                    unsigned long long lineID = operation.getLineID();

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

                            choice = promptChoice(lineID, "edit vs delete", "(deleted)", "\"" + operation.getNewText() + "\"", inputSource);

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

                            unsigned long long previousLineID = 0;

                            unsigned long long* foundPrev = targetDeletePrevLineId.find(lineID);

                            if (foundPrev != nullptr)
                            {

                                previousLineID = *foundPrev;

                            }

                            int foundPosition = 1;

                            if (previousLineID != 0)
                            {

                                linenode* prevNode = workingCopy.findByID(previousLineID);

                                if (prevNode != nullptr)
                                {

                                    foundPosition = workingCopy.rank(prevNode) + 1;

                                }
                                else
                                {

                                    foundPosition = workingCopy.getLineCount() + 1;

                                    previousLineID = 0;

                                    if (foundPosition > 1)
                                    {

                                        previousLineID = workingCopy.getline(foundPosition - 1)->getId();

                                    }

                                }

                            }

                            if (!workingCopy.insertWithID(foundPosition, lineID, operation.getNewText(), operation.getNewAuthor()))
                            {

                                return false;

                            }

                            appliedOperations.push(Operation().insertLine(lineID, previousLineID, operation.getNewText(), operation.getNewAuthor()));

                            applied++;

                        }

                    }
                    else
                    {

                        if (node->getText() == operation.getNewText())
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

                                choice = promptChoice(lineID, "edit vs edit", "\"" + node->getText() + "\"", "\"" + operation.getNewText() + "\"", inputSource);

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

                                string previousText = node->getText();

                                string previousAuthor = node->getAuthor();

                                node->setText(operation.getNewText());

                                node->setAuthor(operation.getNewAuthor());

                                appliedOperations.push(Operation().makeEdit(lineID, previousText, operation.getNewText(), previousAuthor, operation.getNewAuthor()));

                                applied++;

                            }

                        }
                        else
                        {

                            string previousText = node->getText();

                            string previousAuthor = node->getAuthor();

                            node->setText(operation.getNewText());

                            node->setAuthor(operation.getNewAuthor());

                            appliedOperations.push(Operation().makeEdit(lineID, previousText, operation.getNewText(), previousAuthor, operation.getNewAuthor()));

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

        for (int linePosition = 1; linePosition <= workingCopy.getLineCount(); linePosition++)
        {

            linenode* lineNode = workingCopy.getline(linePosition);

            if (lineNode != nullptr)
            {

                EmbedGraph().parseEmbedTokens(lineNode->getText(), targets);

            }

        }

        ExplorerNode* explorerFolder = (currentFolder != nullptr && currentFolder->isFolder()) ? static_cast<ExplorerNode*>(currentFolder) : nullptr;

        for (int targetIndex = 0; targetIndex < targets.getCount(); targetIndex++)
        {

            treeNode* targetNode = (explorerFolder != nullptr) ? explorerFolder->findChild(targets.get(targetIndex)) : nullptr;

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

        for (int targetIndex = 0; targetIndex < targets.getCount(); targetIndex++)
        {

            treeNode* targetNode = (explorerFolder != nullptr) ? explorerFolder->findChild(targets.get(targetIndex)) : nullptr;

            if (targetNode != nullptr && !targetNode->isFolder())
            {

                FileNode* targetFn = static_cast<FileNode*>(targetNode);

                embedGraph.addEmbedEdge(static_cast<int>(targetFileId), targetFn->getFileId());

            }

        }

        Commit* mergeCommit = commitHistory.getDag().createMergeCommit(targetHead, incomingHead, appliedOperations, tick);

        commitHistory.setDocumentHead(targetFileId, mergeCommit);

        cout << "merged " << incomingName << " into " << targetName << " as c" << mergeCommit->getCommitId() << ": "
            << applied << " applied, " << skipped << " skipped, " << kept << " kept, " << noted << " noted\n";

        return true;

    }

};
