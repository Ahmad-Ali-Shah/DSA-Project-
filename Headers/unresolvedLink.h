#pragma once
#include <string>
using namespace std;

// unresolved link pointing to a document that does not yet exist
class UnresolvedLink {
private:
    string targetDocumentName;
    int linkCount;

public:
    // constructor
    UnresolvedLink() : targetDocumentName(""), linkCount(0) {}

    UnresolvedLink(const string& initialTargetDocumentName, int initialLinkCount = 1)
        : targetDocumentName(initialTargetDocumentName), linkCount(initialLinkCount) {}

    // get target document name
    string getTargetDocumentName() const {
        return targetDocumentName;
    }

    // set target document name
    void setTargetDocumentName(const string& newTargetDocumentName) {
        targetDocumentName = newTargetDocumentName;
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
