#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "linkEdge.h"
#include "unresolvedLink.h"

// vertex representing a document in the link graph
class LinkVertex
{

private:

    int fileId;

    DynamicArray<LinkEdge> outgoingEdges;

    DynamicArray<LinkEdge> incomingEdges;

    DynamicArray<UnresolvedLink> unresolvedLinks;


public:

    // constructor

    LinkVertex(int initialFileId = 0)
    {

        this->fileId = initialFileId;

    }


    // destructor

    ~LinkVertex()
    {

    }


    // getters

    int getFileId() const
    {

        return this->fileId;

    }

    DynamicArray<LinkEdge> &getOutgoingEdges()
    {

        return this->outgoingEdges;

    }

    const DynamicArray<LinkEdge> &getOutgoingEdges() const
    {

        return this->outgoingEdges;

    }

    DynamicArray<LinkEdge> &getIncomingEdges()
    {

        return this->incomingEdges;

    }

    const DynamicArray<LinkEdge> &getIncomingEdges() const
    {

        return this->incomingEdges;

    }

    DynamicArray<UnresolvedLink> &getUnresolvedLinks()
    {

        return this->unresolvedLinks;

    }

    const DynamicArray<UnresolvedLink> &getUnresolvedLinks() const
    {

        return this->unresolvedLinks;

    }


    // setters

    void setFileId(int newFileId)
    {

        this->fileId = newFileId;

    }


    // public methods

    int findOutgoingEdgeIndex(int targetFileId) const
    {

        for (int i = 0; i < this->outgoingEdges.getCount(); i++)
        {

            if (this->outgoingEdges.get(i).getTargetFileId() == targetFileId)
            {

                return i;

            }

        }

        return -1;

    }


    int findIncomingEdgeIndex(int sourceFileId) const
    {

        for (int i = 0; i < this->incomingEdges.getCount(); i++)
        {

            if (this->incomingEdges.get(i).getTargetFileId() == sourceFileId)
            {

                return i;

            }

        }

        return -1;

    }


    int findUnresolvedLinkIndex(const string &targetName) const
    {

        for (int i = 0; i < this->unresolvedLinks.getCount(); i++)
        {

            if (this->unresolvedLinks.get(i).getTargetDocumentName() == targetName)
            {

                return i;

            }

        }

        return -1;

    }


    void addOrUpdateOutgoingEdge(int targetFileId, int weight)
    {

        int index = this->findOutgoingEdgeIndex(targetFileId);

        if (index != -1)
        {

            LinkEdge existingEdge = this->outgoingEdges.get(index);

            existingEdge.setEdgeWeight(existingEdge.getEdgeWeight() + weight);

            this->outgoingEdges.setData(index, existingEdge);

        }
        else
        {

            this->outgoingEdges.push(LinkEdge(targetFileId, weight));

        }

    }


    void addOrUpdateIncomingEdge(int sourceFileId, int weight)
    {

        int index = this->findIncomingEdgeIndex(sourceFileId);

        if (index != -1)
        {

            LinkEdge existingEdge = this->incomingEdges.get(index);

            existingEdge.setEdgeWeight(existingEdge.getEdgeWeight() + weight);

            this->incomingEdges.setData(index, existingEdge);

        }
        else
        {

            this->incomingEdges.push(LinkEdge(sourceFileId, weight));

        }

    }


    void removeOutgoingEdge(int targetFileId)
    {

        int index = this->findOutgoingEdgeIndex(targetFileId);

        if (index != -1)
        {

            this->outgoingEdges.removeAt(index);

        }

    }


    void removeIncomingEdge(int sourceFileId)
    {

        int index = this->findIncomingEdgeIndex(sourceFileId);

        if (index != -1)
        {

            this->incomingEdges.removeAt(index);

        }

    }


    void addOrUpdateUnresolvedLink(const string &targetName, int weight)
    {

        int index = this->findUnresolvedLinkIndex(targetName);

        if (index != -1)
        {

            UnresolvedLink existingLink = this->unresolvedLinks.get(index);

            existingLink.setEdgeWeight(existingLink.getEdgeWeight() + weight);

            this->unresolvedLinks.setData(index, existingLink);

        }
        else
        {

            this->unresolvedLinks.push(UnresolvedLink(targetName, weight));

        }

    }


    void removeUnresolvedLink(const string &targetName)
    {

        int index = this->findUnresolvedLinkIndex(targetName);

        if (index != -1)
        {

            this->unresolvedLinks.removeAt(index);

        }

    }


    void clearAllConnections()
    {

        this->outgoingEdges.clear();

        this->incomingEdges.clear();

        this->unresolvedLinks.clear();

    }

};
