#pragma once
#include "dynamicArray.h"
#include "linkEdge.h"
#include "unresolvedLink.h"

// vertex representing a document in the link graph
class LinkVertex {
private:
    int fileId;
    DynamicArray<LinkEdge> outgoingEdges;
    DynamicArray<LinkEdge> incomingEdges;
    DynamicArray<UnresolvedLink> unresolvedLinks;

public:
    // constructor
    LinkVertex() : fileId(0) {}

    LinkVertex(int initialFileId) : fileId(initialFileId) {}

    // get file id of this vertex
    int getFileId() const {
        return fileId;
    }

    // set file id of this vertex
    void setFileId(int newFileId) {
        fileId = newFileId;
    }

    // get outgoing edges array
    DynamicArray<LinkEdge>& getOutgoingEdges() {
        return outgoingEdges;
    }

    const DynamicArray<LinkEdge>& getOutgoingEdges() const {
        return outgoingEdges;
    }

    // get incoming edges array
    DynamicArray<LinkEdge>& getIncomingEdges() {
        return incomingEdges;
    }

    const DynamicArray<LinkEdge>& getIncomingEdges() const {
        return incomingEdges;
    }

    // get unresolved links array
    DynamicArray<UnresolvedLink>& getUnresolvedLinks() {
        return unresolvedLinks;
    }

    const DynamicArray<UnresolvedLink>& getUnresolvedLinks() const {
        return unresolvedLinks;
    }

    // find outgoing edge index by target file id
    int findOutgoingEdgeIndex(int targetFileId) const {
        for (int i = 0; i < outgoingEdges.getCount(); i++) {
            if (outgoingEdges.get(i).getTargetFileId() == targetFileId) {
                return i;
            }
        }
        return -1;
    }

    // find incoming edge index by source file id
    int findIncomingEdgeIndex(int sourceFileId) const {
        for (int i = 0; i < incomingEdges.getCount(); i++) {
            if (incomingEdges.get(i).getTargetFileId() == sourceFileId) {
                return i;
            }
        }
        return -1;
    }

    // find unresolved link index by target name
    int findUnresolvedLinkIndex(const string& targetName) const {
        for (int i = 0; i < unresolvedLinks.getCount(); i++) {
            if (unresolvedLinks.get(i).getTargetDocumentName() == targetName) {
                return i;
            }
        }
        return -1;
    }

    // add or update outgoing edge
    void addOrUpdateOutgoingEdge(int targetFileId, int count) {
        int index = findOutgoingEdgeIndex(targetFileId);
        if (index != -1) {
            LinkEdge existingEdge = outgoingEdges.get(index);
            existingEdge.setLinkCount(existingEdge.getLinkCount() + count);
            outgoingEdges.setData(index, existingEdge);
        } else {
            outgoingEdges.push(LinkEdge(targetFileId, count));
        }
    }

    // add or update incoming edge
    void addOrUpdateIncomingEdge(int sourceFileId, int count) {
        int index = findIncomingEdgeIndex(sourceFileId);
        if (index != -1) {
            LinkEdge existingEdge = incomingEdges.get(index);
            existingEdge.setLinkCount(existingEdge.getLinkCount() + count);
            incomingEdges.setData(index, existingEdge);
        } else {
            incomingEdges.push(LinkEdge(sourceFileId, count));
        }
    }

    // remove outgoing edge to target
    void removeOutgoingEdge(int targetFileId) {
        int index = findOutgoingEdgeIndex(targetFileId);
        if (index != -1) {
            outgoingEdges.removeAt(index);
        }
    }

    // remove incoming edge from source
    void removeIncomingEdge(int sourceFileId) {
        int index = findIncomingEdgeIndex(sourceFileId);
        if (index != -1) {
            incomingEdges.removeAt(index);
        }
    }

    // add or update unresolved link
    void addOrUpdateUnresolvedLink(const string& targetName, int count) {
        int index = findUnresolvedLinkIndex(targetName);
        if (index != -1) {
            UnresolvedLink existingLink = unresolvedLinks.get(index);
            existingLink.setLinkCount(existingLink.getLinkCount() + count);
            unresolvedLinks.setData(index, existingLink);
        } else {
            unresolvedLinks.push(UnresolvedLink(targetName, count));
        }
    }

    // remove unresolved link
    void removeUnresolvedLink(const string& targetName) {
        int index = findUnresolvedLinkIndex(targetName);
        if (index != -1) {
            unresolvedLinks.removeAt(index);
        }
    }

    // clear all connections
    void clearAllConnections() {
        outgoingEdges.clear();
        incomingEdges.clear();
        unresolvedLinks.clear();
    }
};
