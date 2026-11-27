#pragma once

// directed edge representing connection to another document
class LinkEdge {
private:
    int targetFileId;
    int linkCount;

public:
    // constructor
    LinkEdge() : targetFileId(0), linkCount(0) {}

    LinkEdge(int initialTargetFileId, int initialLinkCount = 1)
        : targetFileId(initialTargetFileId), linkCount(initialLinkCount) {}

    // get target document file id
    int getTargetFileId() const {
        return targetFileId;
    }

    // set target document file id
    void setTargetFileId(int newTargetFileId) {
        targetFileId = newTargetFileId;
    }

    // get total link count
    int getLinkCount() const {
        return linkCount;
    }

    // set total link count
    void setLinkCount(int newLinkCount) {
        linkCount = newLinkCount;
    }

    // increment link count
    void incrementLinkCount(int amount = 1) {
        linkCount += amount;
    }

    // decrement link count
    void decrementLinkCount(int amount = 1) {
        linkCount -= amount;
        if (linkCount < 0) {
            linkCount = 0;
        }
    }
};
