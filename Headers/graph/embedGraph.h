#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../dataStructures/stack.h"
#include "linkVertex.h"
#include "../explorer/tree1.h"

class EmbedGraph
{

private:

    DynamicArray<LinkVertex> vertices;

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

            FileNode *fn = static_cast<FileNode *>(current);

            if (fn->getFileId() == fileId)
            {

                return current;

            }

            return nullptr;

        }

        ExplorerNode *en = static_cast<ExplorerNode *>(current);

        for (int i = 0; i < en->getChildren().getCount(); i++)
        {

            treeNode *found = this->findNodeByFileId(en->getChildren().get(i), fileId);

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

        for (int i = 0; i < this->vertices.getCount(); i++)
        {

            if (this->vertices.get(i).getFileId() == fileId)
            {

                return i;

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

        int len = static_cast<int>(lineText.length());

        int i = 0;

        while (i < len)
        {

            if (i + 7 < len && lineText.substr(i, 8) == "{{embed:")
            {

                int start = i + 8;

                int end = start;

                while (end + 1 < len && !(lineText[end] == '}' && lineText[end + 1] == '}'))
                {

                    end++;

                }

                if (end + 1 < len && lineText[end] == '}' && lineText[end + 1] == '}')
                {

                    string target = lineText.substr(start, end - start);

                    if (!target.empty())
                    {

                        embedTargets.push(target);

                    }

                    i = end + 2;

                    continue;

                }

            }

            if (i + 2 < len && lineText[i] == '!' && lineText[i + 1] == '[' && lineText[i + 2] == '[')
            {

                int start = i + 3;

                int end = start;

                while (end + 1 < len && !(lineText[end] == ']' && lineText[end + 1] == ']'))
                {

                    end++;

                }

                if (end + 1 < len && lineText[end] == ']' && lineText[end + 1] == ']')
                {

                    string target = lineText.substr(start, end - start);

                    if (!target.empty())
                    {

                        embedTargets.push(target);

                    }

                    i = end + 2;

                    continue;

                }

            }

            i++;

        }

    }

    bool wouldCreateCycle(int sourceFileId, int targetFileId, DynamicArray<int> &cyclePath) const
    {

        if (sourceFileId == targetFileId)
        {

            cyclePath.push(sourceFileId);

            cyclePath.push(targetFileId);

            return true;

        }

        stackType<int> dfsStack;

        stackType<int> parentStack;

        DynamicArray<int> visitedNodes;

        DynamicArray<int> nodeParents;

        dfsStack.push(targetFileId);

        parentStack.push(sourceFileId);

        while (!dfsStack.isEmptyStack())
        {

            int current = dfsStack.top();

            dfsStack.pop();

            int parent = parentStack.top();

            parentStack.pop();

            bool alreadyVisited = false;

            for (int v = 0; v < visitedNodes.getCount(); v++)
            {

                if (visitedNodes.get(v) == current)
                {

                    alreadyVisited = true;

                    break;

                }

            }

            if (alreadyVisited)
            {

                continue;

            }

            visitedNodes.push(current);

            nodeParents.push(parent);

            if (current == sourceFileId)
            {

                DynamicArray<int> trace;

                int traceNode = current;

                trace.push(traceNode);

                while (traceNode != targetFileId)
                {

                    int idx = -1;

                    for (int v = 0; v < visitedNodes.getCount(); v++)
                    {

                        if (visitedNodes.get(v) == traceNode)
                        {

                            idx = v;

                            break;

                        }

                    }

                    if (idx == -1)
                    {

                        break;

                    }

                    traceNode = nodeParents.get(idx);

                    trace.push(traceNode);

                }

                cyclePath.clear();

                for (int t = trace.getCount() - 1; t >= 0; t--)
                {

                    cyclePath.push(trace.get(t));

                }

                cyclePath.push(targetFileId);

                return true;

            }

            int vIdx = this->findVertexIndex(current);

            if (vIdx != -1)
            {

                const DynamicArray<LinkEdge> &edges = this->vertices.get(vIdx).getOutgoingEdges();

                for (int e = edges.getCount() - 1; e >= 0; e--)
                {

                    int nextNode = edges.get(e).getTargetFileId();

                    dfsStack.push(nextNode);

                    parentStack.push(current);

                }

            }

        }

        return false;

    }

    void addEmbedEdge(int sourceFileId, int targetFileId)
    {

        this->ensureVertexExists(sourceFileId);

        this->ensureVertexExists(targetFileId);

        int srcIdx = this->findVertexIndex(sourceFileId);

        if (srcIdx != -1)
        {

            LinkVertex srcVertex = this->vertices.get(srcIdx);

            srcVertex.addOrUpdateOutgoingEdge(targetFileId, 1);

            this->vertices.setData(srcIdx, srcVertex);

        }

        int tgtIdx = this->findVertexIndex(targetFileId);

        if (tgtIdx != -1)
        {

            LinkVertex tgtVertex = this->vertices.get(tgtIdx);

            tgtVertex.addOrUpdateIncomingEdge(sourceFileId, 1);

            this->vertices.setData(tgtIdx, tgtVertex);

        }

    }

    void removeEmbedEdge(int sourceFileId, int targetFileId)
    {

        int srcIdx = this->findVertexIndex(sourceFileId);

        if (srcIdx != -1)
        {

            LinkVertex srcVertex = this->vertices.get(srcIdx);

            srcVertex.removeOutgoingEdge(targetFileId);

            this->vertices.setData(srcIdx, srcVertex);

        }

        int tgtIdx = this->findVertexIndex(targetFileId);

        if (tgtIdx != -1)
        {

            LinkVertex tgtVertex = this->vertices.get(tgtIdx);

            tgtVertex.removeIncomingEdge(sourceFileId);

            this->vertices.setData(tgtIdx, tgtVertex);

        }

    }

    void onDocumentRemoved(int fileId)
    {

        int vIdx = this->findVertexIndex(fileId);

        if (vIdx == -1)
        {

            return;

        }

        LinkVertex removedVertex = this->vertices.get(vIdx);

        for (int i = 0; i < removedVertex.getOutgoingEdges().getCount(); i++)
        {

            int targetId = removedVertex.getOutgoingEdges().get(i).getTargetFileId();

            int tgtIdx = this->findVertexIndex(targetId);

            if (tgtIdx != -1)
            {

                LinkVertex tgtVertex = this->vertices.get(tgtIdx);

                tgtVertex.removeIncomingEdge(fileId);

                this->vertices.setData(tgtIdx, tgtVertex);

            }

        }

        for (int i = 0; i < removedVertex.getIncomingEdges().getCount(); i++)
        {

            int sourceId = removedVertex.getIncomingEdges().get(i).getTargetFileId();

            int srcIdx = this->findVertexIndex(sourceId);

            if (srcIdx != -1)
            {

                LinkVertex srcVertex = this->vertices.get(srcIdx);

                srcVertex.removeOutgoingEdge(fileId);

                this->vertices.setData(srcIdx, srcVertex);

            }

        }

        this->vertices.removeAt(vIdx);

    }

    string formatCyclePath(const DynamicArray<int> &path, treeNode *rootNode) const
    {

        string result = "  ";

        for (int i = 0; i < path.getCount(); i++)
        {

            treeNode *node = this->findNodeByFileId(rootNode, path.get(i));

            string name = (node != nullptr) ? node->getName() : ("F" + to_string(path.get(i)));

            result += name;

            if (i < path.getCount() - 1)
            {

                result += " -> ";

            }

        }

        return result;

    }

};
