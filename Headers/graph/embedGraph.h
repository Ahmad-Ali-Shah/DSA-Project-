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
        
        here i used two 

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



            for (int v = 0; v < visitedNodes.getCount(); v++)
            {



                if (visitedNodes.get(v) == current)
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

                    for (int v = 0; v < visitedNodes.getCount(); v++)
                    {

                        if (visitedNodes.get(v) == traceNode)
                        {

                            index = v;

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



                for (int t = trace.getCount() - 1; t >= 0; t--)
                {

                    cyclePath.push(trace.get(t));

                }



                cyclePath.push(targetFileId);



                return true;

            }



            int vertexIndex = this->findVertexIndex(current);

            if (vertexIndex != -1)
            {

                const DynamicArray<LinkEdge> &edges = this->vertices.get(vertexIndex).getOutgoingEdges(); // get the next edge



                // push all the outgoing edge 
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


    // simple calls 



    void addEmbedEdge(int sourceFileId, int targetFileId)
    {


        this->ensureVertexExists(sourceFileId);

        this->ensureVertexExists(targetFileId);


        int sourceVertexIndex = this->findVertexIndex(sourceFileId);


        if (sourceVertexIndex != -1)
        {


            LinkVertex srcVertex = this->vertices.get(sourceVertexIndex);


            srcVertex.addOrUpdateOutgoingEdge(targetFileId, 1);

            
            this->vertices.setData(sourceVertexIndex, srcVertex);


        }


        int targetVertexIndex = this->findVertexIndex(targetFileId);


        if (targetVertexIndex != -1)
        {


            LinkVertex tgtVertex = this->vertices.get(targetVertexIndex);


            tgtVertex.addOrUpdateIncomingEdge(sourceFileId, 1);


            this->vertices.setData(targetVertexIndex, tgtVertex);


        }

    }

    void removeEmbedEdge(int sourceFileId, int targetFileId)
    {


        int sourceVertexIndex = this->findVertexIndex(sourceFileId);


        if (sourceVertexIndex != -1)
        {

            LinkVertex srcVertex = this->vertices.get(sourceVertexIndex);

            srcVertex.removeOutgoingEdge(targetFileId);

            this->vertices.setData(sourceVertexIndex, srcVertex);

        }

        int targetVertexIndex = this->findVertexIndex(targetFileId);

        if (targetVertexIndex != -1)
        {

            LinkVertex tgtVertex = this->vertices.get(targetVertexIndex);

            tgtVertex.removeIncomingEdge(sourceFileId);

            this->vertices.setData(targetVertexIndex, tgtVertex);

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

        for (int i = 0; i < removedVertex.getOutgoingEdges().getCount(); i++)
        {

            int targetId = removedVertex.getOutgoingEdges().get(i).getTargetFileId();

            int targetVertexIndex = this->findVertexIndex(targetId);

            if (targetVertexIndex != -1)
            {

                LinkVertex tgtVertex = this->vertices.get(targetVertexIndex);

                tgtVertex.removeIncomingEdge(fileId);

                this->vertices.setData(targetVertexIndex, tgtVertex);

            }

        }

        for (int i = 0; i < removedVertex.getIncomingEdges().getCount(); i++)
        {

            int sourceId = removedVertex.getIncomingEdges().get(i).getTargetFileId();

            int sourceVertexIndex = this->findVertexIndex(sourceId);

            if (sourceVertexIndex != -1)
            {

                LinkVertex srcVertex = this->vertices.get(sourceVertexIndex);

                srcVertex.removeOutgoingEdge(fileId);

                this->vertices.setData(sourceVertexIndex, srcVertex);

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

        for (int i = 0; i < this->vertices.getCount(); i++)
        {

            LinkVertex currentVertex = this->vertices.get(i);

            int sourceFileId = currentVertex.getFileId();

            if (sourceFileId == newFileId)
            {

                continue;

            }

            treeNode *sourceNode = this->findNodeByFileId(tree->getRoot(), sourceFileId);

            treeNode *sourceFolder = (sourceNode != nullptr) ? sourceNode->getParent() : nullptr;

            DynamicArray<UnresolvedLink> &unresolvedList = currentVertex.getUnresolvedLinks();

            for (int j = 0; j < unresolvedList.getCount(); )
            {

                string targetName = unresolvedList.get(j).getTargetDocumentName();

                treeNode *resolvedNode = this->resolveTargetInTree(targetName, sourceFolder, tree);

                if (resolvedNode != nullptr && !resolvedNode->isFolder())
                {

                    FileNode *resolvedFile = static_cast<FileNode *>(resolvedNode);

                    if (resolvedFile->getFileId() == newFileId)
                    {

                        unresolvedList.removeAt(j);

                        this->vertices.setData(i, currentVertex);

                        DynamicArray<int> cyclePath;

                        if (!this->wouldCreateCycle(sourceFileId, newFileId, cyclePath))
                        {

                            this->addEmbedEdge(sourceFileId, newFileId);

                        }

                        currentVertex = this->vertices.get(i);

                        continue;

                    }

                }

                j++;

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

        for (int i = 0; i < this->vertices.getCount(); i++)
        {

            const LinkVertex &currentVertex = this->vertices.get(i);

            int sourceFileId = currentVertex.getFileId();

            treeNode *sourceNode = this->findNodeByFileId(tree->getRoot(), sourceFileId);

            if (sourceNode == nullptr || sourceNode->isFolder())
            {

                continue;

            }

            string sourceDisplay = (sourceNode->getParent() == currentFolder) ? sourceNode->getName() : tree->absPath(sourceNode);

            const DynamicArray<UnresolvedLink> &unresolvedList = currentVertex.getUnresolvedLinks();

            for (int j = 0; j < unresolvedList.getCount(); j++)
            {

                brokenEmbeds.push(BrokenLinkInfo(sourceFileId, sourceDisplay, unresolvedList.get(j).getTargetDocumentName(), "(embed)"));

            }

        }

        return brokenEmbeds;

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
