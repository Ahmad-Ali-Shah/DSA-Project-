#pragma once

#include "allowedLib.h"
#include "dynamicArray.h"
#include "linkVertex.h"
#include "queue.h"
#include "stack.h"
#include "tree1.h"

// link graph managing document relationships and traversals
class LinkGraph
{

private:

    DynamicArray<LinkVertex> vertices;


    // private helpers

    static treeNode *resolveTargetInTree(const std::string &target, treeNode *sourceFolder, Tree1 *tree)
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

            std::string folderPath = tree->absPath(sourceFolder);

            std::string fullPath = (folderPath == "/") ? ("/" + target) : (folderPath + "/" + target);

            node = tree->resolve(fullPath);

            if (node != nullptr && !node->isFolder())
            {

                return node;

            }

        }

        return nullptr;

    }


    static treeNode *findNodeByFileId(treeNode *node, int fileId)
    {

        if (node == nullptr)
        {

            return nullptr;

        }

        if (!node->isFolder())
        {

            FileNode *fn = static_cast<FileNode *>(node);

            if (fn->getFileId() == fileId)
            {

                return node;

            }

            return nullptr;

        }

        ExplorerNode *en = static_cast<ExplorerNode *>(node);

        DynamicArray<treeNode *> &children = en->getChildren();

        for (int i = 0; i < children.getCount(); i++)
        {

            treeNode *res = findNodeByFileId(children[i], fileId);

            if (res != nullptr)
            {

                return res;

            }

        }

        return nullptr;

    }


    static std::string formatDocDisplay(treeNode *targetNode, treeNode *currentFolder, Tree1 *tree)
    {

        if (targetNode == nullptr || tree == nullptr)
        {

            return "";

        }

        if (targetNode->getParent() == currentFolder)
        {

            return targetNode->getName();

        }

        return tree->absPath(targetNode);

    }


    static void collectAllLiveFiles(treeNode *node, DynamicArray<FileNode *> &filesOut)
    {

        if (node == nullptr)
        {

            return;

        }

        if (!node->isFolder())
        {

            filesOut.push(static_cast<FileNode *>(node));

            return;

        }

        ExplorerNode *en = static_cast<ExplorerNode *>(node);

        DynamicArray<treeNode *> &children = en->getChildren();

        for (int i = 0; i < children.getCount(); i++)
        {

            collectAllLiveFiles(children[i], filesOut);

        }

    }


public:

    // helper structs

    struct BfsItem
    {

        int fileId;

        int distance;

        BfsItem(int id = 0, int d = 0)
        {

            this->fileId = id;

            this->distance = d;

        }

    };


    struct RelatedResult
    {

        int distance;

        std::string displayDoc;

        RelatedResult(int d = 0, std::string doc = "")
        {

            this->distance = d;

            this->displayDoc = doc;

        }

    };


    struct BrokenLinkInfo
    {

        int sourceFileId;

        std::string sourceDisplay;

        std::string targetName;

        std::string typeStr;

        BrokenLinkInfo(int id = 0, std::string src = "", std::string tgt = "", std::string t = "(link)")
        {

            this->sourceFileId = id;

            this->sourceDisplay = src;

            this->targetName = tgt;

            this->typeStr = t;

        }

    };


    // constructor

    LinkGraph()
    {

    }


    // destructor

    ~LinkGraph()
    {

    }


    // getters

    DynamicArray<LinkVertex> &getVertices()
    {

        return this->vertices;

    }

    const DynamicArray<LinkVertex> &getVertices() const
    {

        return this->vertices;

    }


    // setters


    // allowed public methods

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


    int getOrCreateVertexIndex(int fileId)
    {

        int index = this->findVertexIndex(fileId);

        if (index != -1)
        {

            return index;

        }

        LinkVertex newVertex(fileId);

        this->vertices.push(newVertex);

        return this->vertices.getCount() - 1;

    }


    static void parseWikiLinks(const std::string &line, DynamicArray<std::string> &linksOut)
    {

        int length = static_cast<int>(line.length());

        int i = 0;

        while (i + 3 < length)
        {

            if (line[i] == '[' && line[i + 1] == '[')
            {

                // handle extra leading brackets like [[[nested.txt]]]
                while (i + 2 < length && line[i + 2] == '[')
                {

                    i++;

                }

                int start = i + 2;

                int closeIndex = -1;

                int nestedOpenIndex = -1;

                for (int j = start; j + 1 < length; j++)
                {

                    if (line[j] == '[' && line[j + 1] == '[')
                    {

                        nestedOpenIndex = j;

                        break;

                    }

                    if (line[j] == ']' && line[j + 1] == ']')
                    {

                        closeIndex = j;

                        break;

                    }

                }

                if (nestedOpenIndex != -1)
                {

                    i = nestedOpenIndex;

                    continue;

                }

                if (closeIndex != -1)
                {

                    if (closeIndex > start)
                    {

                        std::string target = line.substr(start, closeIndex - start);

                        linksOut.push(target);

                    }

                    i = closeIndex + 2;

                    continue;

                }

            }

            i++;

        }

    }


    void addLink(int sourceFileId, const std::string &targetName, treeNode *sourceFolder, Tree1 *tree)
    {

        int sourceVertexIdx = this->getOrCreateVertexIndex(sourceFileId);

        treeNode *targetNode = resolveTargetInTree(targetName, sourceFolder, tree);

        if (targetNode != nullptr && !targetNode->isFolder())
        {

            FileNode *targetFile = static_cast<FileNode *>(targetNode);

            int targetFileId = targetFile->getFileId();

            int targetVertexIdx = this->getOrCreateVertexIndex(targetFileId);

            LinkVertex sourceVert = this->vertices.get(sourceVertexIdx);

            sourceVert.addOrUpdateOutgoingEdge(targetFileId, 1);

            this->vertices.setData(sourceVertexIdx, sourceVert);

            LinkVertex targetVert = this->vertices.get(targetVertexIdx);

            targetVert.addOrUpdateIncomingEdge(sourceFileId, 1);

            this->vertices.setData(targetVertexIdx, targetVert);

        }
        else
        {

            LinkVertex sourceVert = this->vertices.get(sourceVertexIdx);

            sourceVert.addOrUpdateUnresolvedLink(targetName, 1);

            this->vertices.setData(sourceVertexIdx, sourceVert);

        }

    }


    void removeLink(int sourceFileId, const std::string &targetName, treeNode *sourceFolder, Tree1 *tree)
    {

        int sourceVertexIdx = this->findVertexIndex(sourceFileId);

        if (sourceVertexIdx == -1)
        {

            return;

        }

        treeNode *targetNode = resolveTargetInTree(targetName, sourceFolder, tree);

        if (targetNode != nullptr && !targetNode->isFolder())
        {

            FileNode *targetFile = static_cast<FileNode *>(targetNode);

            int targetFileId = targetFile->getFileId();

            int targetVertexIdx = this->findVertexIndex(targetFileId);

            LinkVertex sourceVert = this->vertices.get(sourceVertexIdx);

            int outIdx = sourceVert.findOutgoingEdgeIndex(targetFileId);

            if (outIdx != -1)
            {

                LinkEdge edge = sourceVert.getOutgoingEdges().get(outIdx);

                if (edge.getLinkCount() <= 1)
                {

                    sourceVert.removeOutgoingEdge(targetFileId);

                }
                else
                {

                    edge.setLinkCount(edge.getLinkCount() - 1);

                    sourceVert.getOutgoingEdges().setData(outIdx, edge);

                }

                this->vertices.setData(sourceVertexIdx, sourceVert);

            }

            if (targetVertexIdx != -1)
            {

                LinkVertex targetVert = this->vertices.get(targetVertexIdx);

                int inIdx = targetVert.findIncomingEdgeIndex(sourceFileId);

                if (inIdx != -1)
                {

                    LinkEdge edge = targetVert.getIncomingEdges().get(inIdx);

                    if (edge.getLinkCount() <= 1)
                    {

                        targetVert.removeIncomingEdge(sourceFileId);

                    }
                    else
                    {

                        edge.setLinkCount(edge.getLinkCount() - 1);

                        targetVert.getIncomingEdges().setData(inIdx, edge);

                    }

                    this->vertices.setData(targetVertexIdx, targetVert);

                }

            }

        }
        else
        {

            LinkVertex sourceVert = this->vertices.get(sourceVertexIdx);

            int unresIdx = sourceVert.findUnresolvedLinkIndex(targetName);

            if (unresIdx != -1)
            {

                UnresolvedLink unres = sourceVert.getUnresolvedLinks().get(unresIdx);

                if (unres.getLinkCount() <= 1)
                {

                    sourceVert.removeUnresolvedLink(targetName);

                }
                else
                {

                    unres.setLinkCount(unres.getLinkCount() - 1);

                    sourceVert.getUnresolvedLinks().setData(unresIdx, unres);

                }

                this->vertices.setData(sourceVertexIdx, sourceVert);

            }

        }

    }


    void detachDocument(int fileId, const std::string &docName, const std::string &docAbsPath = "", treeNode *detachedFolder = nullptr, Tree1 *tree = nullptr)
    {

        int vIdx = this->findVertexIndex(fileId);

        if (vIdx == -1)
        {

            return;

        }

        LinkVertex currentVert = this->vertices.get(vIdx);

        for (int i = 0; i < currentVert.getOutgoingEdges().getCount(); i++)
        {

            LinkEdge outEdge = currentVert.getOutgoingEdges().get(i);

            int targetFileId = outEdge.getTargetFileId();

            if (targetFileId == fileId)
            {

                continue;

            }

            int targetVIdx = this->findVertexIndex(targetFileId);

            if (targetVIdx != -1)
            {

                LinkVertex targetVert = this->vertices.get(targetVIdx);

                targetVert.removeIncomingEdge(fileId);

                this->vertices.setData(targetVIdx, targetVert);

            }

        }

        for (int i = 0; i < currentVert.getIncomingEdges().getCount(); i++)
        {

            LinkEdge inEdge = currentVert.getIncomingEdges().get(i);

            int sourceFileId = inEdge.getTargetFileId();

            if (sourceFileId == fileId)
            {

                continue;

            }

            int count = inEdge.getLinkCount();

            int sourceVIdx = this->findVertexIndex(sourceFileId);

            if (sourceVIdx != -1)
            {

                LinkVertex sourceVert = this->vertices.get(sourceVIdx);

                sourceVert.removeOutgoingEdge(fileId);

                std::string unresolvedTarget = docName;

                if (tree != nullptr && detachedFolder != nullptr && !docAbsPath.empty())
                {

                    treeNode *sourceNode = findNodeByFileId(tree->getRoot(), sourceFileId);

                    if (sourceNode != nullptr && sourceNode->getParent() != detachedFolder)
                    {

                        unresolvedTarget = docAbsPath;

                    }

                }

                sourceVert.addOrUpdateUnresolvedLink(unresolvedTarget, count);

                this->vertices.setData(sourceVIdx, sourceVert);

            }

        }

        this->vertices.removeAt(vIdx);

    }


    void detachSubtree(treeNode *node, Tree1 *tree)
    {

        if (node == nullptr || tree == nullptr)
        {

            return;

        }

        if (!node->isFolder())
        {

            FileNode *fn = static_cast<FileNode *>(node);

            std::string absP = tree->absPath(node);

            this->detachDocument(fn->getFileId(), node->getName(), absP, node->getParent(), tree);

            return;

        }

        ExplorerNode *en = static_cast<ExplorerNode *>(node);

        DynamicArray<treeNode *> &children = en->getChildren();

        for (int i = 0; i < children.getCount(); i++)
        {

            this->detachSubtree(children[i], tree);

        }

    }


    void healUnresolvedLinks(int newFileId, const std::string &newDocName, treeNode *newDocFolder, Tree1 *tree)
    {

        (void)newDocName;

        (void)newDocFolder;

        if (tree == nullptr)
        {

            return;

        }

        for (int i = 0; i < this->vertices.getCount(); i++)
        {

            LinkVertex currentVert = this->vertices.get(i);

            int sourceFileId = currentVert.getFileId();

            if (sourceFileId == newFileId)
            {

                continue;

            }

            treeNode *sourceNode = findNodeByFileId(tree->getRoot(), sourceFileId);

            treeNode *sourceFolder = (sourceNode != nullptr) ? sourceNode->getParent() : nullptr;

            DynamicArray<UnresolvedLink> &unresList = currentVert.getUnresolvedLinks();

            for (int j = 0; j < unresList.getCount(); )
            {

                UnresolvedLink unres = unresList.get(j);

                std::string targetName = unres.getTargetDocumentName();

                bool matches = false;

                treeNode *resolved = resolveTargetInTree(targetName, sourceFolder, tree);

                if (resolved != nullptr && !resolved->isFolder())
                {

                    FileNode *resolvedFile = static_cast<FileNode *>(resolved);

                    if (resolvedFile->getFileId() == newFileId)
                    {

                        matches = true;

                    }

                }

                if (matches)
                {

                    int count = unres.getLinkCount();

                    unresList.removeAt(j);

                    currentVert.addOrUpdateOutgoingEdge(newFileId, count);

                    int targetVertexIdx = this->getOrCreateVertexIndex(newFileId);

                    LinkVertex targetVert = this->vertices.get(targetVertexIdx);

                    targetVert.addOrUpdateIncomingEdge(sourceFileId, count);

                    this->vertices.setData(targetVertexIdx, targetVert);

                }
                else
                {

                    j++;

                }

            }

            this->vertices.setData(i, currentVert);

        }

    }


    void healSubtree(treeNode *node, Tree1 *tree)
    {

        if (node == nullptr || tree == nullptr)
        {

            return;

        }

        if (!node->isFolder())
        {

            FileNode *fn = static_cast<FileNode *>(node);

            this->healUnresolvedLinks(fn->getFileId(), node->getName(), node->getParent(), tree);

            return;

        }

        ExplorerNode *en = static_cast<ExplorerNode *>(node);

        DynamicArray<treeNode *> &children = en->getChildren();

        for (int i = 0; i < children.getCount(); i++)
        {

            this->healSubtree(children[i], tree);

        }

    }


    DynamicArray<std::string> getBacklinks(int currentFileId, treeNode *currentFolder, Tree1 *tree) const
    {

        DynamicArray<std::string> result;

        int vIdx = this->findVertexIndex(currentFileId);

        if (vIdx == -1)
        {

            return result;

        }

        const LinkVertex &v = this->vertices.get(vIdx);

        const DynamicArray<LinkEdge> &inEdges = v.getIncomingEdges();

        for (int i = 0; i < inEdges.getCount(); i++)
        {

            int sourceId = inEdges.get(i).getTargetFileId();

            treeNode *srcNode = findNodeByFileId(tree->getRoot(), sourceId);

            if (srcNode != nullptr)
            {

                result.push(formatDocDisplay(srcNode, currentFolder, tree));

            }

        }

        return result;

    }


    DynamicArray<RelatedResult> getRelated(int startFileId, int maxHops, treeNode *currentFolder, Tree1 *tree)
    {

        DynamicArray<RelatedResult> results;

        if (maxHops <= 0)
        {

            return results;

        }

        // using queueType directly from queue.h
        queueType<BfsItem> queue;

        DynamicArray<int> visited;

        visited.push(startFileId);

        queue.addQueue(BfsItem(startFileId, 0));

        while (!queue.isEmptyQueue())
        {

            BfsItem current = queue.front();

            queue.deleteQueue();

            if (current.distance >= maxHops)
            {

                continue;

            }

            int vIdx = this->findVertexIndex(current.fileId);

            if (vIdx == -1)
            {

                continue;

            }

            const LinkVertex &v = this->vertices.get(vIdx);

            const DynamicArray<LinkEdge> &outEdges = v.getOutgoingEdges();

            for (int i = 0; i < outEdges.getCount(); i++)
            {

                int targetFileId = outEdges.get(i).getTargetFileId();

                bool alreadyVisited = false;

                for (int j = 0; j < visited.getCount(); j++)
                {

                    if (visited.get(j) == targetFileId)
                    {

                        alreadyVisited = true;

                        break;

                    }

                }

                if (!alreadyVisited)
                {

                    visited.push(targetFileId);

                    int nextDist = current.distance + 1;

                    treeNode *targetNode = findNodeByFileId(tree->getRoot(), targetFileId);

                    if (targetNode != nullptr)
                    {

                        std::string docDisplay = formatDocDisplay(targetNode, currentFolder, tree);

                        results.push(RelatedResult(nextDist, docDisplay));

                    }

                    queue.addQueue(BfsItem(targetFileId, nextDist));

                }

            }

        }

        return results;

    }


    DynamicArray<BrokenLinkInfo> getBrokenLinks(treeNode *currentFolder, Tree1 *tree) const
    {

        DynamicArray<BrokenLinkInfo> broken;

        DynamicArray<FileNode *> liveFiles;

        collectAllLiveFiles(tree->getRoot(), liveFiles);

        for (int i = 0; i < liveFiles.getCount() - 1; i++)
        {

            for (int j = 0; j < liveFiles.getCount() - i - 1; j++)
            {

                if (liveFiles.get(j)->getFileId() > liveFiles.get(j + 1)->getFileId())
                {

                    FileNode *temp = liveFiles.get(j);

                    liveFiles.setData(j, liveFiles.get(j + 1));

                    liveFiles.setData(j + 1, temp);

                }

            }

        }

        for (int i = 0; i < liveFiles.getCount(); i++)
        {

            FileNode *fn = liveFiles.get(i);

            int fId = fn->getFileId();

            int vIdx = this->findVertexIndex(fId);

            if (vIdx != -1)
            {

                const LinkVertex &v = this->vertices.get(vIdx);

                const DynamicArray<UnresolvedLink> &unres = v.getUnresolvedLinks();

                std::string srcDisplay = formatDocDisplay(fn, currentFolder, tree);

                for (int j = 0; j < unres.getCount(); j++)
                {

                    broken.push(BrokenLinkInfo(fId, srcDisplay, unres.get(j).getTargetDocumentName(), "(link)"));

                }

            }

        }

        return broken;

    }


    DynamicArray<std::string> getOrphans(treeNode *currentFolder, Tree1 *tree) const
    {

        DynamicArray<std::string> orphans;

        DynamicArray<FileNode *> liveFiles;

        collectAllLiveFiles(tree->getRoot(), liveFiles);

        for (int i = 0; i < liveFiles.getCount() - 1; i++)
        {

            for (int j = 0; j < liveFiles.getCount() - i - 1; j++)
            {

                if (liveFiles.get(j)->getFileId() > liveFiles.get(j + 1)->getFileId())
                {

                    FileNode *temp = liveFiles.get(j);

                    liveFiles.setData(j, liveFiles.get(j + 1));

                    liveFiles.setData(j + 1, temp);

                }

            }

        }

        for (int i = 0; i < liveFiles.getCount(); i++)
        {

            FileNode *fn = liveFiles.get(i);

            int fId = fn->getFileId();

            int vIdx = this->findVertexIndex(fId);

            bool hasIncoming = false;

            if (vIdx != -1)
            {

                const LinkVertex &v = this->vertices.get(vIdx);

                if (v.getIncomingEdges().getCount() > 0)
                {

                    hasIncoming = true;

                }

            }

            if (!hasIncoming)
            {

                orphans.push(formatDocDisplay(fn, currentFolder, tree));

            }

        }

        return orphans;

    }

};
