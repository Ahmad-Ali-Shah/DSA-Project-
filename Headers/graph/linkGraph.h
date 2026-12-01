#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "linkVertex.h"
#include "bfsItem.h"
#include "relatedResult.h"
#include "brokenLinkInfo.h"
#include "../dataStructures/queue.h"
#include "../dataStructures/stack.h"
#include "../explorer/tree1.h"



/*



link graph is nothing but 



full Adjacency List graph


storing all LinkVertex nodes.





*/



class LinkGraph
{

private:



    DynamicArray<LinkVertex> vertices; 

    


    




    // return docx from file path 



    treeNode *resolveTargetInTree(const string &target, treeNode *sourceFolder, Tree1 *tree) const
    {


        if (tree == nullptr)
        {

            return nullptr;

        }


        // root element there so relative path is formed



        if (!target.empty() && target[0] == '/')
        {


            treeNode *node = tree->resolve(target);


            if (node != nullptr && !node->isFolder())
            {


                return node; // if not a folder but a file then return that file 


            }

            return nullptr; // else return nullptr 


        }

        // absolute path


        treeNode *node = tree->findNode(target, sourceFolder);



        // file is there 
        if (node != nullptr && !node->isFolder())
        {

            return node; 

        }


        // else found file 

        if (sourceFolder != nullptr)
        {

            // if folder then find its path and apply 2 cases


            //1 root  = root + target


            // 2 not a root = rootbackpath + / + target

            string folderPath = tree->absPath(sourceFolder);



            string fullPath = (folderPath == "/") ? ("/" + target) : (folderPath + "/" + target);

            node = tree->resolve(fullPath); // now find out file accordinly 



            if (node != nullptr && !node->isFolder())
            {

                return node;

            }

        }

        return nullptr;

    }








    

    treeNode *findNodeByFileId(treeNode *node, int fileId) const
    {

        if (node == nullptr)
        {

            return nullptr;

        }

        if (!node->isFolder()) // for file 
        {


            FileNode *fileNode = static_cast<FileNode *>(node);

            if (fileNode->getFileId() == fileId)
            {

                return node;

            }

            return nullptr;

        }


        // for folder 

        ExplorerNode *foldernode = static_cast<ExplorerNode *>(node);

        DynamicArray<treeNode *> &children = foldernode->getChildren();

        for (int i = 0; i < children.getCount(); i++)
        {

            treeNode *subFileFolder = findNodeByFileId(children[i], fileId);


            if (subFileFolder != nullptr)
            {

                return subFileFolder;

            }

        }

        return nullptr;

    }



    // just provide the directory string 



    string formatDocDisplay(treeNode *targetNode, treeNode *currentFolder, Tree1 *tree) const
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


    // SIMPLY INSERT THE FILES ACCORDINLY


    void collectAllLiveFiles(treeNode *node, DynamicArray<FileNode *> &filesOut) const
    {

        if (node == nullptr)
        {

            return; // base case if no more file left 

        }

        if (!node->isFolder())
        {

            filesOut.push(static_cast<FileNode *>(node));  // push every file IN THE RELEVENT DIRECTORY 

            return;

        }


        // for the folder make the folder 

        ExplorerNode *folderNode = static_cast<ExplorerNode *>(node);

        DynamicArray<treeNode *> &children = folderNode->getChildren();

        for (int i = 0; i < children.getCount(); i++)
        {

            collectAllLiveFiles(children[i], filesOut);

        }

    }



public:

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

        if (index != -1) // if given vertix is there 
        {

            return index; // just get

        }

        // else get and create



        LinkVertex newVertex(fileId);



        this->vertices.push(newVertex);



        return this->vertices.getCount() - 1;



    }



    /*
    
    
    Normally in obsedian in order to link the files 

    we shall use [[]]

    these are basically wiki links 


    now in order to read that prase wiki links are there 


    

    so that function do nothing but extract a.txt from 


    [[a.txt]]
    
    
    
    
    
    */

    void parseWikiLinks(const string &line, DynamicArray<string> &linksOut)
    {



        int length = static_cast<int>(line.length());




        int i = 0;





        while (i + 3 < length)
        {


            // ignore the starter



            if (line[i] == '[' && line[i + 1] == '[')
            {



              
                while (i + 2 < length && line[i + 2] == '[') // ignore the nested brackets 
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

                        // for extracting the text



                        nestedOpenIndex = j;

                        break;

                    }



                    if (line[j] == ']' && line[j + 1] == ']')
                    {

                        // the exact starting ] bracket 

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

                        string target = line.substr(start, closeIndex - start); // extract the exact text for the line



                        linksOut.push(target);// push that target



                    }


                    i = closeIndex + 2;


                    continue;


                }


            }


            i++;


        }


    }


    // for edge


    void addLink(int sourceFileId, const string &targetName, treeNode *sourceFolder, Tree1 *tree)
    {


        int sourceVertexIdx = this->getOrCreateVertexIndex(sourceFileId);


        treeNode *targetNode = resolveTargetInTree(targetName, sourceFolder, tree);


        if (targetNode != nullptr && !targetNode->isFolder())
        {



            // target file 


            FileNode *targetFile = static_cast<FileNode *>(targetNode);


            int targetFileId = targetFile->getFileId();





            // target vertix 



            int targetVertexIdx = this->getOrCreateVertexIndex(targetFileId);

            


            // source vertix 


            LinkVertex sourceVert = this->vertices.get(sourceVertexIdx);



            sourceVert.addOrUpdateOutgoingEdge(targetFileId, 1);



            this->vertices.setData(sourceVertexIdx, sourceVert); // update the source vertix 



            LinkVertex targetVert = this->vertices.get(targetVertexIdx);



            targetVert.addOrUpdateIncomingEdge(sourceFileId, 1);



            this->vertices.setData(targetVertexIdx, targetVert); // updatee the sink one 




        }


        else
        {



            // not there make a new vertix and update links and push it 



            LinkVertex sourceVert = this->vertices.get(sourceVertexIdx);



            sourceVert.addOrUpdateUnresolvedLink(targetName, 1);



            this->vertices.setData(sourceVertexIdx, sourceVert);

            


        }

    }




    void removeLink(int sourceFileId, const string &targetName, treeNode *sourceFolder, Tree1 *tree)
    {


        int sourceVertexIdx = this->findVertexIndex(sourceFileId);


        if (sourceVertexIdx == -1) // if vertix does not exist 
        {

            return;

        }



        treeNode *targetNode = resolveTargetInTree(targetName, sourceFolder, tree); // find exect folder or file 



        if (targetNode != nullptr && !targetNode->isFolder()) // if target vertix exists + its a file 
        {


            /*

            it removes 
            
            the outgoing arrow 
            
            on the source file
            
            and the incoming 
            
            arrow on the target file.

            
            */



            // make the target file 


            FileNode *targetFile = static_cast<FileNode *>(targetNode);


            int targetFileId = targetFile->getFileId();


            int targetVertexIdx = this->findVertexIndex(targetFileId);



            // get the source vertix


            LinkVertex sourceVert = this->vertices.get(sourceVertexIdx); 




            // find outgoing edge from the source vertix to the target one


            int outIdx = sourceVert.findOutgoingEdgeIndex(targetFileId);


            if (outIdx != -1) //out going edge exists 
            {



                LinkEdge edge = sourceVert.getOutgoingEdges().get(outIdx);


                if (edge.getLinkCount() <= 1)
                {

                    sourceVert.removeOutgoingEdge(targetFileId); // last outgoing arrow 

                }
                else
                {

                    edge.setLinkCount(edge.getLinkCount() - 1);  // update count 

                    sourceVert.getOutgoingEdges().setData(outIdx, edge); // push the update value

                }

                this->vertices.setData(sourceVertexIdx, sourceVert); //  update final result 

            }

            if (targetVertexIdx != -1)
            {

                // same concept for the incoming now incoming comes to target from source hence we shall check it 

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

            // for folder 


            LinkVertex sourceVert = this->vertices.get(sourceVertexIdx);



            int unresIdx = sourceVert.findUnresolvedLinkIndex(targetName);



            if (unresIdx != -1) //  if there is an un resolved aka [[abc]] yet its not made 
            {

                UnresolvedLink unres = sourceVert.getUnresolvedLinks().get(unresIdx); // else take the un resolved link and apply same as done above 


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

    void detachDocument(int fileId, const string &docName, const string &docAbsPath = "", treeNode *detachedFolder = nullptr, Tree1 *tree = nullptr)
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

                string unresolvedTarget = docName;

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

            string absP = tree->absPath(node);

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

    void healUnresolvedLinks(int newFileId, Tree1 *tree)
    {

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

                string targetName = unres.getTargetDocumentName();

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

            this->healUnresolvedLinks(fn->getFileId(), tree);

            return;

        }

        ExplorerNode *en = static_cast<ExplorerNode *>(node);

        DynamicArray<treeNode *> &children = en->getChildren();

        for (int i = 0; i < children.getCount(); i++)
        {

            this->healSubtree(children[i], tree);

        }

    }

    DynamicArray<string> getBacklinks(int currentFileId, treeNode *currentFolder, Tree1 *tree) const
    {

        DynamicArray<string> result;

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

            if (current.getDistance() >= maxHops)
            {

                continue;

            }

            int vIdx = this->findVertexIndex(current.getFileId());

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

                    int nextDist = current.getDistance() + 1;

                    treeNode *targetNode = findNodeByFileId(tree->getRoot(), targetFileId);

                    if (targetNode != nullptr)
                    {

                        string docDisplay = formatDocDisplay(targetNode, currentFolder, tree);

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

                string srcDisplay = formatDocDisplay(fn, currentFolder, tree);

                for (int j = 0; j < unres.getCount(); j++)
                {

                    broken.push(BrokenLinkInfo(fId, srcDisplay, unres.get(j).getTargetDocumentName(), "(link)"));

                }

            }

        }

        return broken;

    }

    DynamicArray<string> getOrphans(treeNode *currentFolder, Tree1 *tree) const
    {

        DynamicArray<string> orphans;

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
