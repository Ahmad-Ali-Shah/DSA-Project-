#pragma once
#include "allowedLib.h"
#include "dynamicArray.h"
#include "linkVertex.h"
#include "queueAdapter.h"
#include "tree1.h"

// link graph managing document relationships and traversals
class LinkGraph {
private:
    DynamicArray<LinkVertex> vertices;

public:
    // constructor
    LinkGraph() {}

    // get vertices array
    DynamicArray<LinkVertex>& getVertices() {
        return vertices;
    }

    const DynamicArray<LinkVertex>& getVertices() const {
        return vertices;
    }

    // find vertex index by file id
    int findVertexIndex(int fileId) const {
        for (int i = 0; i < vertices.getCount(); i++) {
            if (vertices.get(i).getFileId() == fileId) {
                return i;
            }
        }
        return -1;
    }

    // get or create vertex for file id
    int getOrCreateVertexIndex(int fileId) {
        int index = findVertexIndex(fileId);
        if (index != -1) {
            return index;
        }
        LinkVertex newVertex(fileId);
        vertices.push(newVertex);
        return vertices.getCount() - 1;
    }

    // extract all wiki links [[target]] from a text line
    static void parseWikiLinks(const std::string& line, DynamicArray<std::string>& linksOut) {
        int length = static_cast<int>(line.length());
        int i = 0;
        while (i + 3 < length) {
            if (line[i] == '[' && line[i + 1] == '[') {
                int start = i + 2;
                int closeIndex = -1;
                for (int j = start; j + 1 < length; j++) {
                    if (line[j] == ']' && line[j + 1] == ']') {
                        closeIndex = j;
                        break;
                    }
                }
                if (closeIndex != -1) {
                    std::string target = line.substr(start, closeIndex - start);
                    linksOut.push(target);
                    i = closeIndex + 2;
                    continue;
                }
            }
            i++;
        }
    }

    // helper to resolve target path or name against current folder / root in tree
    static treeNode* resolveTargetInTree(const std::string& target, treeNode* sourceFolder, Tree1* tree) {
        if (tree == nullptr) {
            return nullptr;
        }
        if (!target.empty() && target[0] == '/') {
            treeNode* node = tree->resolve(target);
            if (node != nullptr && !node->isFolder()) {
                return node;
            }
            return nullptr;
        }
        // relative to sourceFolder
        treeNode* node = tree->findNode(target, sourceFolder);
        if (node != nullptr && !node->isFolder()) {
            return node;
        }
        // also try resolving as relative path through tree->resolve
        if (sourceFolder != nullptr) {
            std::string folderPath = tree->absPath(sourceFolder);
            std::string fullPath = (folderPath == "/") ? ("/" + target) : (folderPath + "/" + target);
            node = tree->resolve(fullPath);
            if (node != nullptr && !node->isFolder()) {
                return node;
            }
        }
        return nullptr;
    }

    // add a link from source file to target
    void addLink(int sourceFileId, const std::string& targetName, treeNode* sourceFolder, Tree1* tree) {
        int sourceVertexIdx = getOrCreateVertexIndex(sourceFileId);
        treeNode* targetNode = resolveTargetInTree(targetName, sourceFolder, tree);

        if (targetNode != nullptr && !targetNode->isFolder()) {
            FileNode* targetFile = static_cast<FileNode*>(targetNode);
            int targetFileId = targetFile->getFileId();
            int targetVertexIdx = getOrCreateVertexIndex(targetFileId);

            // add or increment outgoing edge on source
            LinkVertex sourceVert = vertices.get(sourceVertexIdx);
            sourceVert.addOrUpdateOutgoingEdge(targetFileId, 1);
            vertices.setData(sourceVertexIdx, sourceVert);

            // add or increment incoming edge on target
            LinkVertex targetVert = vertices.get(targetVertexIdx);
            targetVert.addOrUpdateIncomingEdge(sourceFileId, 1);
            vertices.setData(targetVertexIdx, targetVert);
        } else {
            // target does not exist as a live document; keep in unresolved list
            LinkVertex sourceVert = vertices.get(sourceVertexIdx);
            sourceVert.addOrUpdateUnresolvedLink(targetName, 1);
            vertices.setData(sourceVertexIdx, sourceVert);
        }
    }

    // remove a link from source file to target
    void removeLink(int sourceFileId, const std::string& targetName, treeNode* sourceFolder, Tree1* tree) {
        int sourceVertexIdx = findVertexIndex(sourceFileId);
        if (sourceVertexIdx == -1) {
            return;
        }

        treeNode* targetNode = resolveTargetInTree(targetName, sourceFolder, tree);
        if (targetNode != nullptr && !targetNode->isFolder()) {
            FileNode* targetFile = static_cast<FileNode*>(targetNode);
            int targetFileId = targetFile->getFileId();
            int targetVertexIdx = findVertexIndex(targetFileId);

            LinkVertex sourceVert = vertices.get(sourceVertexIdx);
            int outIdx = sourceVert.findOutgoingEdgeIndex(targetFileId);
            if (outIdx != -1) {
                LinkEdge edge = sourceVert.getOutgoingEdges().get(outIdx);
                if (edge.getLinkCount() <= 1) {
                    sourceVert.removeOutgoingEdge(targetFileId);
                } else {
                    edge.setLinkCount(edge.getLinkCount() - 1);
                    sourceVert.getOutgoingEdges().setData(outIdx, edge);
                }
                vertices.setData(sourceVertexIdx, sourceVert);
            }

            if (targetVertexIdx != -1) {
                LinkVertex targetVert = vertices.get(targetVertexIdx);
                int inIdx = targetVert.findIncomingEdgeIndex(sourceFileId);
                if (inIdx != -1) {
                    LinkEdge edge = targetVert.getIncomingEdges().get(inIdx);
                    if (edge.getLinkCount() <= 1) {
                        targetVert.removeIncomingEdge(sourceFileId);
                    } else {
                        edge.setLinkCount(edge.getLinkCount() - 1);
                        targetVert.getIncomingEdges().setData(inIdx, edge);
                    }
                    vertices.setData(targetVertexIdx, targetVert);
                }
            }
        } else {
            LinkVertex sourceVert = vertices.get(sourceVertexIdx);
            int unresIdx = sourceVert.findUnresolvedLinkIndex(targetName);
            if (unresIdx != -1) {
                UnresolvedLink unres = sourceVert.getUnresolvedLinks().get(unresIdx);
                if (unres.getLinkCount() <= 1) {
                    sourceVert.removeUnresolvedLink(targetName);
                } else {
                    unres.setLinkCount(unres.getLinkCount() - 1);
                    sourceVert.getUnresolvedLinks().setData(unresIdx, unres);
                }
                vertices.setData(sourceVertexIdx, sourceVert);
            }
        }
    }

    // detach document when moved to recycle bin (rm)
    // edges disappear from neighbours lists, and links that pointed at it become unresolved
    void detachDocument(int fileId, const std::string& docName, const std::string& docAbsPath = "") {
        (void)docAbsPath;
        int vIdx = findVertexIndex(fileId);
        if (vIdx == -1) {
            return;
        }

        LinkVertex currentVert = vertices.get(vIdx);

        // 1. Outgoing edges from this document: decrement incoming on target documents
        for (int i = 0; i < currentVert.getOutgoingEdges().getCount(); i++) {
            LinkEdge outEdge = currentVert.getOutgoingEdges().get(i);
            int targetFileId = outEdge.getTargetFileId();
            int targetVIdx = findVertexIndex(targetFileId);
            if (targetVIdx != -1) {
                LinkVertex targetVert = vertices.get(targetVIdx);
                targetVert.removeIncomingEdge(fileId);
                vertices.setData(targetVIdx, targetVert);
            }
        }

        // 2. Incoming edges pointing to this document: convert them into unresolved links on source documents
        for (int i = 0; i < currentVert.getIncomingEdges().getCount(); i++) {
            LinkEdge inEdge = currentVert.getIncomingEdges().get(i);
            int sourceFileId = inEdge.getTargetFileId();
            int count = inEdge.getLinkCount();
            int sourceVIdx = findVertexIndex(sourceFileId);
            if (sourceVIdx != -1) {
                LinkVertex sourceVert = vertices.get(sourceVIdx);
                sourceVert.removeOutgoingEdge(fileId);
                // add as unresolved link using docName
                sourceVert.addOrUpdateUnresolvedLink(docName, count);
                vertices.setData(sourceVIdx, sourceVert);
            }
        }

        // 3. Remove this vertex from graph
        vertices.removeAt(vIdx);
    }

    // auto-healing: scan unresolved lists of all documents when new document is created/restored/forked
    void healUnresolvedLinks(int newFileId, const std::string& newDocName, treeNode* newDocFolder, Tree1* tree) {
        if (tree == nullptr) {
            return;
        }
        std::string newDocAbsPath = tree->absPath(newDocFolder);
        if (newDocAbsPath == "/") {
            newDocAbsPath = "/" + newDocName;
        } else {
            newDocAbsPath = newDocAbsPath + "/" + newDocName;
        }

        for (int i = 0; i < vertices.getCount(); i++) {
            LinkVertex currentVert = vertices.get(i);
            int sourceFileId = currentVert.getFileId();
            if (sourceFileId == newFileId) {
                continue;
            }

            treeNode* sourceNode = findNodeByFileId(tree->getRoot(), sourceFileId);
            treeNode* sourceFolder = (sourceNode != nullptr) ? sourceNode->getParent() : nullptr;

            DynamicArray<UnresolvedLink>& unresList = currentVert.getUnresolvedLinks();
            for (int j = 0; j < unresList.getCount(); ) {
                UnresolvedLink unres = unresList.get(j);
                std::string targetName = unres.getTargetDocumentName();

                bool matches = false;
                if (!targetName.empty() && targetName[0] == '/') {
                    if (targetName == newDocAbsPath) {
                        matches = true;
                    }
                } else {
                    if (sourceFolder == newDocFolder && targetName == newDocName) {
                        matches = true;
                    }
                }

                if (matches) {
                    int count = unres.getLinkCount();
                    unresList.removeAt(j); // remove from unresolved

                    // promote to edge
                    currentVert.addOrUpdateOutgoingEdge(newFileId, count);
                    int targetVertexIdx = getOrCreateVertexIndex(newFileId);
                    LinkVertex targetVert = vertices.get(targetVertexIdx);
                    targetVert.addOrUpdateIncomingEdge(sourceFileId, count);
                    vertices.setData(targetVertexIdx, targetVert);
                } else {
                    j++;
                }
            }
            vertices.setData(i, currentVert);
        }
    }

    // find treeNode by fileId recursively
    static treeNode* findNodeByFileId(treeNode* node, int fileId) {
        if (node == nullptr) {
            return nullptr;
        }
        if (!node->isFolder()) {
            FileNode* fn = static_cast<FileNode*>(node);
            if (fn->getFileId() == fileId) {
                return node;
            }
            return nullptr;
        }
        ExplorerNode* en = static_cast<ExplorerNode*>(node);
        DynamicArray<treeNode*>& children = en->getChildren();
        for (int i = 0; i < children.getCount(); i++) {
            treeNode* res = findNodeByFileId(children[i], fileId);
            if (res != nullptr) {
                return res;
            }
        }
        return nullptr;
    }

    // format document name: same folder -> bare filename; other folder -> absolute path
    static std::string formatDocDisplay(treeNode* targetNode, treeNode* currentFolder, Tree1* tree) {
        if (targetNode == nullptr || tree == nullptr) {
            return "";
        }
        if (targetNode->getParent() == currentFolder) {
            return targetNode->getName();
        }
        std::string p = tree->absPath(targetNode);
        return p;
    }

    // backlinks: incoming list of the current document
    DynamicArray<std::string> getBacklinks(int currentFileId, treeNode* currentFolder, Tree1* tree) const {
        DynamicArray<std::string> result;
        int vIdx = findVertexIndex(currentFileId);
        if (vIdx == -1) {
            return result;
        }

        const LinkVertex& v = vertices.get(vIdx);
        const DynamicArray<LinkEdge>& inEdges = v.getIncomingEdges();
        for (int i = 0; i < inEdges.getCount(); i++) {
            int sourceId = inEdges.get(i).getTargetFileId();
            treeNode* srcNode = findNodeByFileId(tree->getRoot(), sourceId);
            if (srcNode != nullptr) {
                result.push(formatDocDisplay(srcNode, currentFolder, tree));
            }
        }
        return result;
    }

    // BFS item for related search
    struct BfsItem {
        int fileId;
        int distance;
        BfsItem() : fileId(0), distance(0) {}
        BfsItem(int id, int d) : fileId(id), distance(d) {}
    };

    // result item for related command
    struct RelatedResult {
        int distance;
        std::string displayDoc;
        RelatedResult() : distance(0), displayDoc("") {}
        RelatedResult(int d, const std::string& doc) : distance(d), displayDoc(doc) {}
    };

    // related <h>: BFS along outgoing links up to h hops using QueueAdapter
    DynamicArray<RelatedResult> getRelated(int startFileId, int maxHops, treeNode* currentFolder, Tree1* tree) {
        DynamicArray<RelatedResult> results;
        if (maxHops <= 0) {
            return results;
        }

        QueueAdapter<BfsItem> queue;
        DynamicArray<int> visited;

        visited.push(startFileId);
        queue.enqueue(BfsItem(startFileId, 0));

        while (!queue.isEmpty()) {
            BfsItem current = queue.dequeue();
            if (current.distance >= maxHops) {
                continue;
            }

            int vIdx = findVertexIndex(current.fileId);
            if (vIdx == -1) {
                continue;
            }

            const LinkVertex& v = vertices.get(vIdx);
            const DynamicArray<LinkEdge>& outEdges = v.getOutgoingEdges();

            for (int i = 0; i < outEdges.getCount(); i++) {
                int targetFileId = outEdges.get(i).getTargetFileId();

                // check if targetFileId already visited
                bool alreadyVisited = false;
                for (int j = 0; j < visited.getCount(); j++) {
                    if (visited.get(j) == targetFileId) {
                        alreadyVisited = true;
                        break;
                    }
                }

                if (!alreadyVisited) {
                    visited.push(targetFileId);
                    int nextDist = current.distance + 1;
                    treeNode* targetNode = findNodeByFileId(tree->getRoot(), targetFileId);
                    if (targetNode != nullptr) {
                        std::string docDisplay = formatDocDisplay(targetNode, currentFolder, tree);
                        results.push(RelatedResult(nextDist, docDisplay));
                    }
                    queue.enqueue(BfsItem(targetFileId, nextDist));
                }
            }
        }

        return results;
    }

    // broken link representation
    struct BrokenLinkInfo {
        int sourceFileId;
        std::string sourceDisplay;
        std::string targetName;
        std::string typeStr; // "(link)" or "(embed)"
        BrokenLinkInfo() : sourceFileId(0), sourceDisplay(""), targetName(""), typeStr("(link)") {}
        BrokenLinkInfo(int id, const std::string& src, const std::string& tgt, const std::string& t)
            : sourceFileId(id), sourceDisplay(src), targetName(tgt), typeStr(t) {}
    };

    // broken: unresolved links across all live documents in FileID order
    DynamicArray<BrokenLinkInfo> getBrokenLinks(treeNode* currentFolder, Tree1* tree) const {
        DynamicArray<BrokenLinkInfo> broken;

        // collect all live files
        DynamicArray<FileNode*> liveFiles;
        collectAllLiveFiles(tree->getRoot(), liveFiles);

        // sort live files by fileId ascending
        for (int i = 0; i < liveFiles.getCount() - 1; i++) {
            for (int j = 0; j < liveFiles.getCount() - i - 1; j++) {
                if (liveFiles.get(j)->getFileId() > liveFiles.get(j + 1)->getFileId()) {
                    FileNode* temp = liveFiles.get(j);
                    liveFiles.setData(j, liveFiles.get(j + 1));
                    liveFiles.setData(j + 1, temp);
                }
            }
        }

        for (int i = 0; i < liveFiles.getCount(); i++) {
            FileNode* fn = liveFiles.get(i);
            int fId = fn->getFileId();
            int vIdx = findVertexIndex(fId);
            if (vIdx != -1) {
                const LinkVertex& v = vertices.get(vIdx);
                const DynamicArray<UnresolvedLink>& unres = v.getUnresolvedLinks();
                std::string srcDisplay = formatDocDisplay(fn, currentFolder, tree);
                for (int j = 0; j < unres.getCount(); j++) {
                    broken.push(BrokenLinkInfo(fId, srcDisplay, unres.get(j).getTargetDocumentName(), "(link)"));
                }
            }
        }

        return broken;
    }

    // orphans: live documents with no incoming links (embeds do not count), in FileID order
    DynamicArray<std::string> getOrphans(treeNode* currentFolder, Tree1* tree) const {
        DynamicArray<std::string> orphans;

        DynamicArray<FileNode*> liveFiles;
        collectAllLiveFiles(tree->getRoot(), liveFiles);

        // sort live files by fileId ascending
        for (int i = 0; i < liveFiles.getCount() - 1; i++) {
            for (int j = 0; j < liveFiles.getCount() - i - 1; j++) {
                if (liveFiles.get(j)->getFileId() > liveFiles.get(j + 1)->getFileId()) {
                    FileNode* temp = liveFiles.get(j);
                    liveFiles.setData(j, liveFiles.get(j + 1));
                    liveFiles.setData(j + 1, temp);
                }
            }
        }

        for (int i = 0; i < liveFiles.getCount(); i++) {
            FileNode* fn = liveFiles.get(i);
            int fId = fn->getFileId();
            int vIdx = findVertexIndex(fId);

            bool hasIncoming = false;
            if (vIdx != -1) {
                const LinkVertex& v = vertices.get(vIdx);
                if (v.getIncomingEdges().getCount() > 0) {
                    hasIncoming = true;
                }
            }

            if (!hasIncoming) {
                orphans.push(formatDocDisplay(fn, currentFolder, tree));
            }
        }

        return orphans;
    }

    // helper to recursively collect all live files
    static void collectAllLiveFiles(treeNode* node, DynamicArray<FileNode*>& filesOut) {
        if (node == nullptr) {
            return;
        }
        if (!node->isFolder()) {
            filesOut.push(static_cast<FileNode*>(node));
            return;
        }
        ExplorerNode* en = static_cast<ExplorerNode*>(node);
        DynamicArray<treeNode*>& children = en->getChildren();
        for (int i = 0; i < children.getCount(); i++) {
            collectAllLiveFiles(children[i], filesOut);
        }
    }
};
