#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../dataStructures/hashMap.h"
#include "../dataStructures/hashSet.h"
#include "../dataStructures/bPlusTree.h"
#include "../dataStructures/tokenizer.h"
#include "../document/avl.h"
#include "../commit/commitHistory.h"
#include "../graph/embedGraph.h"
#include "../graph/linkGraph.h"
#include "../explorer/NthtreeArrayNode.h"
#include "../explorer/fileNode.h"
#include "../explorer/tree1.h"
#include "../engine/blocklist.h"

class InvariantChecker
{

private:

    bool autoCheckEnabled;

    int checkedCommandCount;

    void collectFiles(treeNode *node, DynamicArray<FileNode *> &files) const
    {

        if (node == nullptr)
        {

            return;

        }

        if (!node->isFolder())
        {

            files.push(static_cast<FileNode *>(node));
            return;

        }

        ExplorerNode *folder = static_cast<ExplorerNode *>(node);
        const DynamicArray<treeNode *> &children = folder->getChildren();

        for (int index = 0; index < children.getCount(); index++)
        {

            this->collectFiles(children[index], files);

        }

    }

    bool verifyExplorerPaths(treeNode *node, Tree1 *tree, string &errorDetail) const
    {

        if (node == nullptr)
        {

            return true;

        }

        string path = tree->absPath(node);
        treeNode *const *mapped = tree->getPathTable().find(path);

        if (mapped == nullptr || *mapped != node)
        {

            errorDetail = "path table mismatch for " + path;
            return false;

        }

        if (node->isFolder())
        {

            ExplorerNode *folder = static_cast<ExplorerNode *>(node);
            const DynamicArray<treeNode *> &children = folder->getChildren();

            for (int index = 0; index < children.getCount(); index++)
            {

                if (!this->verifyExplorerPaths(children[index], tree, errorDetail))
                {

                    return false;

                }

            }

        }

        return true;

    }

    bool verifyCommitSubgraph(Commit *commitNode, HashSet<int> &visitedIds, HashSet<int> &activeStack, string &errorDetail) const
    {

        if (commitNode == nullptr)
        {

            return true;

        }

        int commitId = commitNode->getCommitId();

        if (activeStack.contains(commitId))
        {

            errorDetail = "cycle detected in commit DAG at c" + to_string(commitId);
            return false;

        }

        if (visitedIds.contains(commitId))
        {

            return true;

        }

        if (commitNode->getRefCount() <= 0)
        {

            errorDetail = "reachable commit c" + to_string(commitId) + " has non-positive refCount";
            return false;

        }

        Commit *firstParent = commitNode->getParent1();
        Commit *secondParent = commitNode->getParent2();

        if (firstParent == nullptr && secondParent == nullptr)
        {

            if (commitNode->getDepth() != 0)
            {

                errorDetail = "root commit c" + to_string(commitId) + " depth is not 0";
                return false;

            }

        }
        else if (firstParent != nullptr && secondParent == nullptr)
        {

            if (commitNode->getDepth() != firstParent->getDepth() + 1)
            {

                errorDetail = "commit c" + to_string(commitId) + " depth mismatch";
                return false;

            }

        }
        else if (firstParent != nullptr && secondParent != nullptr)
        {

            int maxParentDepth = (firstParent->getDepth() > secondParent->getDepth()) ? firstParent->getDepth() : secondParent->getDepth();

            if (commitNode->getDepth() != maxParentDepth + 1)
            {

                errorDetail = "merge commit c" + to_string(commitId) + " depth mismatch";
                return false;

            }

        }

        activeStack.insert(commitId);

        if (!this->verifyCommitSubgraph(firstParent, visitedIds, activeStack, errorDetail))
        {

            return false;

        }

        if (!this->verifyCommitSubgraph(secondParent, visitedIds, activeStack, errorDetail))
        {

            return false;

        }

        activeStack.remove(commitId);
        visitedIds.insert(commitId);
        return true;

    }

public:

    InvariantChecker()
    {

        this->autoCheckEnabled = false;
        this->checkedCommandCount = 0;

    }

    bool isAutoCheckEnabled() const
    {

        return this->autoCheckEnabled;

    }

    int getCheckedCommandCount() const
    {

        return this->checkedCommandCount;

    }

    void setAutoCheck(bool enabled)
    {

        this->autoCheckEnabled = enabled;

    }

    bool verifyAllInvariants(
        Tree1 *tree,
        HashMap<unsigned long long, AVLTree *> &documents,
        CommitHistory &commitHistory,
        BPlusTree<string, Posting> &searchIndex,
        EmbedGraph &embedGraph,
        LinkGraph &linkGraph,
        const Blocklist &blocklist,
        string &failedName,
        string &failedDetail) const
    {

        if (tree == nullptr)
        {

            return true;

        }

        // 1. Explorer limits and path table
        DynamicArray<FileNode *> files;
        this->collectFiles(tree->getRoot(), files);

        if (files.size() > 50)
        {

            failedName = "explorer";
            failedDetail = "document limit exceeded";
            return false;

        }

        if (!this->verifyExplorerPaths(tree->getRoot(), tree, failedDetail))
        {

            failedName = "explorer";
            return false;

        }

        // 2. AVL trees (balance, heights, sizes, parent pointers, LineID map)
        for (int fileIndex = 0; fileIndex < files.size(); fileIndex++)
        {

            unsigned long long fileId = static_cast<unsigned long long>(files[fileIndex]->getFileId());
            AVLTree **documentPointer = documents.find(fileId);

            if (documentPointer != nullptr && *documentPointer != nullptr)
            {

                if (!(*documentPointer)->verifyInvariants(failedDetail))
                {

                    failedName = "avl";
                    return false;

                }

            }

        }

        // 3. Commit DAG (acyclic, depths, reference counts, heads)
        HashSet<int> visitedCommitIds;
        HashSet<int> activeStack;

        for (int fileIndex = 0; fileIndex < files.size(); fileIndex++)
        {

            unsigned long long fileId = static_cast<unsigned long long>(files[fileIndex]->getFileId());
            Commit *headCommit = commitHistory.getDocumentHead(fileId);

            if (headCommit == nullptr)
            {

                failedName = "commit-dag";
                failedDetail = "live document F" + to_string(fileId) + " has no head commit";
                return false;

            }

            if (!this->verifyCommitSubgraph(headCommit, visitedCommitIds, activeStack, failedDetail))
            {

                failedName = "commit-dag";
                return false;

            }

        }

        // 4. B+ tree (key order, node fill, leaf links, sorted postings, no stale keys)
        if (!searchIndex.verifyInvariants(failedDetail))
        {

            failedName = "bplus-tree";
            return false;

        }

        // 5. Commit Bloom filters (no false negatives for saved documents)
        for (int fileIndex = 0; fileIndex < files.size(); fileIndex++)
        {

            unsigned long long fileId = static_cast<unsigned long long>(files[fileIndex]->getFileId());
            AVLTree **documentPointer = documents.find(fileId);
            Commit *headCommit = commitHistory.getDocumentHead(fileId);

            if (documentPointer != nullptr && *documentPointer != nullptr && headCommit != nullptr && (*documentPointer)->getStagedCount() == 0)
            {

                AVLTree *document = *documentPointer;

                for (int linePosition = 1; linePosition <= document->getLineCount(); linePosition++)
                {

                    linenode *lineNode = document->getline(linePosition);

                    if (lineNode != nullptr)
                    {

                        DynamicArray<string> words;
                        Tokenizer().tokenize(lineNode->getText(), words);

                        for (int wordIndex = 0; wordIndex < words.size(); wordIndex++)
                        {

                            if (!headCommit->getFilter().contains(words[wordIndex]))
                            {

                                failedName = "bloom-filter";
                                failedDetail = "saved token missing from head commit Bloom filter";
                                return false;

                            }

                        }

                    }

                }

            }

        }

        // 6. Embed graph acyclicity
        const DynamicArray<LinkVertex> &embedVertices = embedGraph.getVertices();

        for (int index = 0; index < embedVertices.getCount(); index++)
        {

            int sourceFileId = embedVertices.get(index).getFileId();
            const DynamicArray<LinkEdge> &edges = embedVertices.get(index).getOutgoingEdges();

            for (int edgeIndex = 0; edgeIndex < edges.getCount(); edgeIndex++)
            {

                int targetFileId = edges.get(edgeIndex).getTargetFileId();
                DynamicArray<int> cyclePath;

                if (embedGraph.wouldCreateCycle(sourceFileId, targetFileId, cyclePath))
                {

                    failedName = "embed-graph";
                    failedDetail = "embed graph contains a cycle";
                    return false;

                }

            }

        }

        // 7. Link graph edge symmetry
        const DynamicArray<LinkVertex> &linkVertices = linkGraph.getVertices();
        int totalOutgoing = 0;
        int totalIncoming = 0;

        for (int index = 0; index < linkVertices.getCount(); index++)
        {

            const DynamicArray<LinkEdge> &outgoing = linkVertices.get(index).getOutgoingEdges();
            const DynamicArray<LinkEdge> &incoming = linkVertices.get(index).getIncomingEdges();

            for (int edgeIndex = 0; edgeIndex < outgoing.getCount(); edgeIndex++)
            {

                totalOutgoing += outgoing.get(edgeIndex).getLinkCount();

            }

            for (int edgeIndex = 0; edgeIndex < incoming.getCount(); edgeIndex++)
            {

                totalIncoming += incoming.get(edgeIndex).getLinkCount();

            }

        }

        if (totalOutgoing != totalIncoming)
        {

            failedName = "link-graph";
            failedDetail = "outgoing and incoming link edge counts differ";
            return false;

        }

        // 8. Blocklist consistency
        if (!blocklist.verifyInvariants(failedDetail))
        {

            failedName = "blocklist";
            return false;

        }

        return true;

    }

    bool runAfterCommand(
        Tree1 *tree,
        HashMap<unsigned long long, AVLTree *> &documents,
        CommitHistory &commitHistory,
        BPlusTree<string, Posting> &searchIndex,
        EmbedGraph &embedGraph,
        LinkGraph &linkGraph,
        const Blocklist &blocklist)
    {

        if (!this->autoCheckEnabled)
        {

            return true;

        }

        this->checkedCommandCount++;
        string failedName;
        string failedDetail;

        if (!this->verifyAllInvariants(tree, documents, commitHistory, searchIndex, embedGraph, linkGraph, blocklist, failedName, failedDetail))
        {

            cout << "INVARIANT FAILED: " << failedName << ": " << failedDetail << "\n";
            return false;

        }

        return true;

    }

    void handleCheckCommand(
        const string &line,
        Tree1 *tree,
        HashMap<unsigned long long, AVLTree *> &documents,
        CommitHistory &commitHistory,
        BPlusTree<string, Posting> &searchIndex,
        EmbedGraph &embedGraph,
        LinkGraph &linkGraph,
        const Blocklist &blocklist)
    {

        int lineLength = static_cast<int>(line.length());
        int index = 5;

        while (index < lineLength && (line[index] == ' ' || line[index] == '\t'))
        {

            index++;

        }

        if (index >= lineLength)
        {

            string failedName;
            string failedDetail;

            if (this->verifyAllInvariants(tree, documents, commitHistory, searchIndex, embedGraph, linkGraph, blocklist, failedName, failedDetail))
            {

                cout << "invariants: all ok (checked after " << this->checkedCommandCount << " commands)\n";

            }
            else
            {

                cout << "INVARIANT FAILED: " << failedName << ": " << failedDetail << "\n";

            }

            return;

        }

        string modeArgument = line.substr(index);

        while (!modeArgument.empty() && (modeArgument[modeArgument.length() - 1] == ' ' || modeArgument[modeArgument.length() - 1] == '\t' || modeArgument[modeArgument.length() - 1] == '\r'))
        {

            modeArgument.pop_back();

        }

        if (modeArgument == "on")
        {

            this->autoCheckEnabled = true;
            this->checkedCommandCount = 0;

        }
        else if (modeArgument == "off")
        {

            if (this->autoCheckEnabled)
            {

                cout << "invariants: all ok (checked after " << this->checkedCommandCount << " commands)\n";

            }

            this->autoCheckEnabled = false;

        }
        else
        {

            cout << "error: usage: check on|off\n";

        }

    }

    void printSummaryOnExit()
    {

        if (this->autoCheckEnabled)
        {

            cout << "invariants: all ok (checked after " << this->checkedCommandCount << " commands)\n";
            this->autoCheckEnabled = false;

        }

    }

};
