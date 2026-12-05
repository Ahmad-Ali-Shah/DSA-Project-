#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../dataStructures/stack.h"
#include "linkVertex.h"
#include "brokenLinkInfo.h"
#include "../explorer/tree1.h"

class EmbedGraph
{

private:

    DynamicArray<LinkVertex> vertices;

    // helpers

    treeNode *resolveTargetInTree(const string &target, treeNode *sourceFolder, Tree1 *tree) const
    {

        if (tree == nullptr)
        {

            return nullptr;

        }

        if (!target.empty() && target[0] == '/')
        {

            treeNode *node = tree->resolve(target);

            if (node != nullptr && !node->isFolder())
            {

                return node;

            }

            return nullptr;

        }

        treeNode *node = tree->findNode(target, sourceFolder);

        if (node != nullptr && !node->isFolder())
        {

            return node;

        }

        if (sourceFolder != nullptr)
        {

            string folderPath = tree->absPath(sourceFolder);

            string fullPath = (folderPath == "/") ? ("/" + target) : (folderPath + "/" + target);

            node = tree->resolve(fullPath);

            if (node != nullptr && !node->isFolder())
            {

                return node;

            }

        }

        return nullptr;

    }

    treeNode *findNodeByFileId(treeNode *current, int fileId) const
    {

        if (current == nullptr)
        {

            return nullptr;

        }

        if (!current->isFolder())
        {

            FileNode *fileNode = static_cast<FileNode *>(current);

            if (fileNode->getFileId() == fileId)
            {

                return current;

            }

            return nullptr;

        }

        ExplorerNode *edgeIndex = static_cast<ExplorerNode *>(current);

        for (int index = 0; index < edgeIndex->getChildren().getCount(); index++)
        {

            treeNode *found = this->findNodeByFileId(edgeIndex->getChildren().get(index), fileId);

            if (found != nullptr)
            {

                return found;

            }

        }

        return nullptr;

    }

public:

    EmbedGraph()
    {

    }

    ~EmbedGraph()
    {

    }

    DynamicArray<LinkVertex> &getVertices()
    {

        return this->vertices;

    }

    const DynamicArray<LinkVertex> &getVertices() const
    {

        return this->vertices;

    }

    int findVertexIndex(int fileId) const
    {

        for (int index = 0; index < this->vertices.getCount(); index++)
        {

            if (this->vertices.get(index).getFileId() == fileId)
            {

                return index;

            }

        }

        return -1;

    }

    void ensureVertexExists(int fileId)
    {

        if (this->findVertexIndex(fileId) == -1)
        {

            this->vertices.push(LinkVertex(fileId));

        }

    }

    static void parseEmbedTokens(const string &lineText, DynamicArray<string> &embedTargets)
    {

        int lineLength = static_cast<int>(lineText.length());

        int index = 0;

        while (index < lineLength)
        {

            if (index + 7 < lineLength && lineText.substr(index, 8) == "{{embed:")
            {

                int start = index + 8;

                int end = start;

                while (end + 1 < lineLength && !(lineText[end] == '}' && lineText[end + 1] == '}'))
                {

                    end++;

                }

                if (end + 1 < lineLength && lineText[end] == '}' && lineText[end + 1] == '}')
                {

                    string target = lineText.substr(start, end - start);

                    if (!target.empty())
                    {

                        embedTargets.push(target);

                    }

                    index = end + 2;

                    continue;

                }

            }

            if (index + 2 < lineLength && lineText[index] == '!' && lineText[index + 1] == '[' && lineText[index + 2] == '[')
            {

                int start = index + 3;

                int end = start;

                while (end + 1 < lineLength && !(lineText[end] == ']' && lineText[end + 1] == ']'))
                {

                    end++;

                }

                if (end + 1 < lineLength && lineText[end] == ']' && lineText[end + 1] == ']')
                {

                    string target = lineText.substr(start, end - start);

                    if (!target.empty())
                    {

                        embedTargets.push(target);

                    }

                    index = end + 2;

                    continue;

                }

            }

            index++;

        }

    }

    /*

    menu.txt  -->  starters.txt  -->  sauces.txt

    Now

    sauces.txt (sourceFileId) wants to embed

    menu.txt (targetFileId).

    so we check weather a walk is possible

    if possible embed and return true elsee falsee

    */

    bool wouldCreateCycle(int sourceFileId, int targetFileId, DynamicArray<int> &cyclePath) const
    {

        if (sourceFileId == targetFileId)
        {

            cyclePath.push(sourceFileId);

            cyclePath.push(targetFileId);

            return true;

        }

        /*

        here index used two

        stack for traversing

        dfs and parent stack

        and two custom made dynamic arrays

        */

        stackType<int> dfsStack;

        stackType<int> parentStack;

        DynamicArray<int> visitedNodes;

        DynamicArray<int> nodeParents;

        // push the initial item and its parent

        dfsStack.push(targetFileId);

        parentStack.push(sourceFileId);

        while (!dfsStack.isEmptyStack())
        {

            // dfs

            int current = dfsStack.top(); // take current

            dfsStack.pop();// pop out from main stack

            // parent

            int parent = parentStack.top();

            parentStack.pop();

            bool alreadyVisited = false;

            for (int vertexEntry = 0; vertexEntry < visitedNodes.getCount(); vertexEntry++)
            {

                if (visitedNodes.get(vertexEntry) == current)
                {

                    alreadyVisited = true; // skip the previously alreeady visited ones

                    break;

                }

            }

            if (alreadyVisited)
            {

                continue;

            }

            // update the visited notes

            visitedNodes.push(current);

            nodeParents.push(parent);

            if (current == sourceFileId) // for handling a cyclic path
            {

                DynamicArray<int> trace;

                int traceNode = current; // start at the looped part

                trace.push(traceNode); // pushed that part

                while (traceNode != targetFileId) // push all element in cyclic form
                {

                    int index = -1;

                    for (int vertexEntry = 0; vertexEntry < visitedNodes.getCount(); vertexEntry++)
                    {

                        if (visitedNodes.get(vertexEntry) == traceNode)
                        {

                            index = vertexEntry;

                            break;

                        }

                    }

                    if (index == -1)
                    {

                        break; // no loop

                    }

                    traceNode = nodeParents.get(index);

                    trace.push(traceNode);

                }

                cyclePath.clear(); // updatee thee cyclic path

                for (int targetIndex = trace.getCount() - 1; targetIndex >= 0; targetIndex--)
                {

                    cyclePath.push(trace.get(targetIndex));

                }

                cyclePath.push(targetFileId);

                return true;

            }

            int vertexIndex = this->findVertexIndex(current);

            if (vertexIndex != -1)
            {

                const DynamicArray<LinkEdge> &edges = this->vertices.get(vertexIndex).getOutgoingEdges(); // get the next edge

                // push all the outgoing edge
                for (int edgeEntry = edges.getCount() - 1; edgeEntry >= 0; edgeEntry--)
                {

                    int nextNode = edges.get(edgeEntry).getTargetFileId();

                    dfsStack.push(nextNode);

                    parentStack.push(current);

                }

            }

        }

        return false;

    }

    // simple calls

    void addEmbedEdge(int sourceFileId, int targetFileId)
    {

        this->ensureVertexExists(sourceFileId);

        this->ensureVertexExists(targetFileId);

        int sourceVertexIndex = this->findVertexIndex(sourceFileId);

        if (sourceVertexIndex != -1)
        {

            LinkVertex sourceVertex = this->vertices.get(sourceVertexIndex);

            sourceVertex.addOrUpdateOutgoingEdge(targetFileId, 1);

            this->vertices.setData(sourceVertexIndex, sourceVertex);

        }

        int targetVertexIndex = this->findVertexIndex(targetFileId);

        if (targetVertexIndex != -1)
        {

            LinkVertex targetVertex = this->vertices.get(targetVertexIndex);

            targetVertex.addOrUpdateIncomingEdge(sourceFileId, 1);

            this->vertices.setData(targetVertexIndex, targetVertex);

        }

    }

    void removeEmbedEdge(int sourceFileId, int targetFileId)
    {

        int sourceVertexIndex = this->findVertexIndex(sourceFileId);

        if (sourceVertexIndex != -1)
        {

            LinkVertex sourceVertex = this->vertices.get(sourceVertexIndex);

            sourceVertex.removeOutgoingEdge(targetFileId);

            this->vertices.setData(sourceVertexIndex, sourceVertex);

        }

        int targetVertexIndex = this->findVertexIndex(targetFileId);

        if (targetVertexIndex != -1)
        {

            LinkVertex targetVertex = this->vertices.get(targetVertexIndex);

            targetVertex.removeIncomingEdge(sourceFileId);

            this->vertices.setData(targetVertexIndex, targetVertex);

        }

    }

    void onDocumentRemoved(int fileId)
    {

        int vertexIndex = this->findVertexIndex(fileId);

        if (vertexIndex == -1)
        {

            return;

        }

        LinkVertex removedVertex = this->vertices.get(vertexIndex);

        for (int index = 0; index < removedVertex.getOutgoingEdges().getCount(); index++)
        {

            int targetId = removedVertex.getOutgoingEdges().get(index).getTargetFileId();

            int targetVertexIndex = this->findVertexIndex(targetId);

            if (targetVertexIndex != -1)
            {

                LinkVertex targetVertex = this->vertices.get(targetVertexIndex);

                targetVertex.removeIncomingEdge(fileId);

                this->vertices.setData(targetVertexIndex, targetVertex);

            }

        }

        for (int index = 0; index < removedVertex.getIncomingEdges().getCount(); index++)
        {

            int sourceId = removedVertex.getIncomingEdges().get(index).getTargetFileId();

            int sourceVertexIndex = this->findVertexIndex(sourceId);

            if (sourceVertexIndex != -1)
            {

                LinkVertex sourceVertex = this->vertices.get(sourceVertexIndex);

                sourceVertex.removeOutgoingEdge(fileId);

                this->vertices.setData(sourceVertexIndex, sourceVertex);

            }

        }

        this->vertices.removeAt(vertexIndex);

    }

    void addUnresolvedEmbed(int sourceFileId, const string &targetName)
    {

        int sourceVertexIndex = this->findVertexIndex(sourceFileId);

        if (sourceVertexIndex == -1)
        {

            this->vertices.push(LinkVertex(sourceFileId));

            sourceVertexIndex = this->vertices.getCount() - 1;

        }

        LinkVertex sourceVertex = this->vertices.get(sourceVertexIndex);

        sourceVertex.addOrUpdateUnresolvedLink(targetName, 1);

        this->vertices.setData(sourceVertexIndex, sourceVertex);

    }

    void healUnresolvedEmbeds(int newFileId, Tree1 *tree)
    {

        if (tree == nullptr)
        {

            return;

        }

        for (int index = 0; index < this->vertices.getCount(); index++)
        {

            LinkVertex currentVertex = this->vertices.get(index);

            int sourceFileId = currentVertex.getFileId();

            if (sourceFileId == newFileId)
            {

                continue;

            }

            treeNode *sourceNode = this->findNodeByFileId(tree->getRoot(), sourceFileId);

            treeNode *sourceFolder = (sourceNode != nullptr) ? sourceNode->getParent() : nullptr;

            DynamicArray<UnresolvedLink> &unresolvedList = currentVertex.getUnresolvedLinks();

            for (int innerIndex = 0; innerIndex < unresolvedList.getCount(); )
            {

                string targetName = unresolvedList.get(innerIndex).getTargetDocumentName();

                treeNode *resolvedNode = this->resolveTargetInTree(targetName, sourceFolder, tree);

                if (resolvedNode != nullptr && !resolvedNode->isFolder())
                {

                    FileNode *resolvedFile = static_cast<FileNode *>(resolvedNode);

                    if (resolvedFile->getFileId() == newFileId)
                    {

                        unresolvedList.removeAt(innerIndex);

                        this->vertices.setData(index, currentVertex);

                        DynamicArray<int> cyclePath;

                        if (!this->wouldCreateCycle(sourceFileId, newFileId, cyclePath))
                        {

                            this->addEmbedEdge(sourceFileId, newFileId);

                        }

                        currentVertex = this->vertices.get(index);

                        continue;

                    }

                }

                innerIndex++;

            }

        }

    }

    DynamicArray<BrokenLinkInfo> getBrokenEmbeds(treeNode *currentFolder, Tree1 *tree) const
    {

        DynamicArray<BrokenLinkInfo> brokenEmbeds;

        if (tree == nullptr)
        {

            return brokenEmbeds;

        }

        for (int index = 0; index < this->vertices.getCount(); index++)
        {

            const LinkVertex &currentVertex = this->vertices.get(index);

            int sourceFileId = currentVertex.getFileId();

            treeNode *sourceNode = this->findNodeByFileId(tree->getRoot(), sourceFileId);

            if (sourceNode == nullptr || sourceNode->isFolder())
            {

                continue;

            }

            string sourceDisplay = (sourceNode->getParent() == currentFolder) ? sourceNode->getName() : tree->absPath(sourceNode);

            const DynamicArray<UnresolvedLink> &unresolvedList = currentVertex.getUnresolvedLinks();

            for (int innerIndex = 0; innerIndex < unresolvedList.getCount(); innerIndex++)
            {

                brokenEmbeds.push(BrokenLinkInfo(sourceFileId, sourceDisplay, unresolvedList.get(innerIndex).getTargetDocumentName(), "(embed)"));

            }

        }

        return brokenEmbeds;

    }

    string formatCyclePath(const DynamicArray<int> &path, treeNode *rootNode) const
    {

        string result = "  ";

        for (int index = 0; index < path.getCount(); index++)
        {

            treeNode *node = this->findNodeByFileId(rootNode, path.get(index));

            string name = (node != nullptr) ? node->getName() : ("F" + to_string(path.get(index)));

            result += name;

            if (index < path.getCount() - 1)
            {

                result += " -> ";

            }

        }

        return result;

    }

};
