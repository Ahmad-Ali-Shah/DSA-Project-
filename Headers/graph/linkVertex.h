#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "linkEdge.h"
#include "unresolvedLink.h"

/*

as mentioned 


The link graph has one vertex per live document

and per vertex

->Two dynamic-array adjacency lists


   *)outgoing edges 
   
   *)incoming edges (backlinks)



->Vertex identity is FileID.





*/


class LinkVertex
{

private:




    int fileId;



    DynamicArray<LinkEdge> outgoingEdges;


    DynamicArray<LinkEdge> incomingEdges; // backlinks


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


        // if edge is there


        if (index != -1)
        {


            LinkEdge existingEdge = this->outgoingEdges.get(index);// get the edge at that index


            existingEdge.setEdgeWeight(existingEdge.getEdgeWeight() + weight); // update its weight by VALUE


            this->outgoingEdges.setData(index, existingEdge); // re update the edge  


        }


        // if not found 


        else
        {

            this->outgoingEdges.push(LinkEdge(targetFileId, weight)); // create a link edge object and push it simply 


        }

    }


    // same rule for incoming edge  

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


        // if found remove the dynamic array 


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


    // for un resolved one 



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
