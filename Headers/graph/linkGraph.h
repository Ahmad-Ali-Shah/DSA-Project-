#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "linkVertex.h"
#include "bfsItem.h"
#include "relatedResult.h"
#include "brokenLinkInfo.h"
#include "../dataStructures/queue.h"
#include "../dataStructures/stack.h"
#include "../dataStructures/hashSet.h"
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



        for (int index = 0; index < children.getCount(); index++)
        {

            treeNode *subFileFolder = findNodeByFileId(children[index], fileId); // recursive check 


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



    



    // collect all files in order from root to end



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

        for (int index = 0; index < children.getCount(); index++)
        {

            collectAllLiveFiles(children[index], filesOut);

        }

    }



    /*
    
    
    as mentioned


    Names (files, folders):
     1 to 32 characters from 
     ->letters
     -> digits
     -> .
     -> _
     -> -
     
     No spaces
     no /
     
     ->Unique within a folder
     ->case-sensitive.
     
     ->The extension is the text after the last dot
      (empty if there is none).


    
    
    
    
    */

    bool isValidLinkSegment(const string &segment) const
    {

        int segmentLength = static_cast<int>(segment.length());

        if (segmentLength < 1 || segmentLength > 32)
        {

            return false; // 1 to 32 characters  

        }

        


        if (segment == "." || segment == "..")
        {


            return false; //parent folder and folder concept only if exist 


        }


        for (int index = 0; index < segmentLength; index++)
        {

            char character = segment[index];


            bool isLetter = (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z'); // letters 


            bool isDigit = (character >= '0' && character <= '9');// digits 


            bool isAllowedSymbol = (character == '.' || character == '_' || character == '-'); // three symbols 


            if (!isLetter && !isDigit && !isAllowedSymbol)
            {

                return false;// else return false 

            }

        }

        return true;

    }

    bool isValidLinkTarget(const string &target) const
    {

        if (target.empty())
        {

            return false;

        }

        if (target[0] != '/')
        {

            return this->isValidLinkSegment(target);

        }


        int targetLength = static_cast<int>(target.length());


        if (targetLength == 1 || target[targetLength - 1] == '/')
        {

            return false;


        }


        int segmentStart = 1;


        for (int index = 1; index <= targetLength; index++)
        {

            if (index == targetLength || target[index] == '/')
            {

                string segment = target.substr(segmentStart, index - segmentStart); // get the relevent file.extension format


                if (!this->isValidLinkSegment(segment))
                {

                    return false;

                }

                segmentStart = index + 1;

            }

        }

        return true;

    }

    bool hasPotentialWikiLink(const string &line) const
    {

        int length = static_cast<int>(line.length());

        if (length < 5)
        {

            return false;

        }


        if (line.find("[[") == string::npos || line.find("]]") == string::npos)  // normal way to check if the relevent string lies inside if so return indeex else no position aka nopos
        {

            return false;

        }

        return true;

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




    // allowed public methods

    int findVertexIndex(int fileId) const
    {

        for (int index = 0; index < this->vertices.getCount(); index++)
        {

            if (this->vertices.get(index).getFileId() == fileId)
            {

                return index;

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

        if (!this->hasPotentialWikiLink(line))
        {

            return; // if there be either no [[  or ]] then return 

        }



        int length = static_cast<int>(line.length());


        int index = 0;


        while (index + 3 < length)
        {

           


            if (line[index] == '[' && line[index + 1] == '[')
            {


                while (index + 2 < length && line[index + 2] == '[') 
                {

                    index++;

                }


                int start = index + 2;


                int closeIndex = -1;


                int nestedOpenIndex = -1;


                for (int innerIndex = start; innerIndex + 1 < length; innerIndex++)
                {

                    if (line[innerIndex] == '[' && line[innerIndex + 1] == '[')
                    {

                        // for extracting the text


                        
                        // eeg [[oopp[[l.txt]]]]

                        nestedOpenIndex = innerIndex;
                        

                        break;


                    }



                    if (line[innerIndex] == ']' && line[innerIndex + 1] == ']')
                    {


                        // the exact starting ] bracket


                        closeIndex = innerIndex;


                        break;


                    }


                }


                if (nestedOpenIndex != -1)
                {

                    index = nestedOpenIndex; // jump to that link 


                    continue;


                }


                if (closeIndex != -1)
                {


                    if (closeIndex > start) // else empty bracket 
                    {


                        string target = line.substr(start, closeIndex - start); 



                        if (this->isValidLinkTarget(target))
                        {

                            linksOut.push(target); // push if valid



                        }

                    }


                    index = closeIndex + 2; // move to the next link 


                    continue;

                }

            }

            index++;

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


            LinkVertex sourceVertex = this->vertices.get(sourceVertexIdx);


            sourceVertex.addOrUpdateOutgoingEdge(targetFileId, 1);


            this->vertices.setData(sourceVertexIdx, sourceVertex); // update the source vertix
            


            LinkVertex targetVertex = this->vertices.get(targetVertexIdx);


            targetVertex.addOrUpdateIncomingEdge(sourceFileId, 1);


            this->vertices.setData(targetVertexIdx, targetVertex); // updatee the sink one


        }

        else
        {

            // not there make a new vertix and update links and push it to one not created 

            LinkVertex sourceVertex = this->vertices.get(sourceVertexIdx);

            sourceVertex.addOrUpdateUnresolvedLink(targetName, 1);

            this->vertices.setData(sourceVertexIdx, sourceVertex);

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



            LinkVertex sourceVertex = this->vertices.get(sourceVertexIdx);



            // find outgoing edge from the source vertix to the target one


            int outgoingEdgeIndex = sourceVertex.findOutgoingEdgeIndex(targetFileId);



            if (outgoingEdgeIndex != -1) //out going edge exists
            {


                LinkEdge edge = sourceVertex.getOutgoingEdges().get(outgoingEdgeIndex);



                if (edge.getLinkCount() <= 1)
                {

                    sourceVertex.removeOutgoingEdge(targetFileId); // last outgoing arrow

                }
                else
                {

                    edge.setLinkCount(edge.getLinkCount() - 1);  // update count

                    sourceVertex.getOutgoingEdges().setData(outgoingEdgeIndex, edge); // push the update value

                }

                this->vertices.setData(sourceVertexIdx, sourceVertex); //  update final result

            }

            if (targetVertexIdx != -1)
            {

                // same concept for the incoming now incoming comes to target from source hence we shall check it

                LinkVertex targetVertex = this->vertices.get(targetVertexIdx);

                int incomingEdgeIndex = targetVertex.findIncomingEdgeIndex(sourceFileId);

                if (incomingEdgeIndex != -1)
                {

                    LinkEdge edge = targetVertex.getIncomingEdges().get(incomingEdgeIndex);

                    if (edge.getLinkCount() <= 1)
                    {

                        targetVertex.removeIncomingEdge(sourceFileId);

                    }
                    else
                    {

                        edge.setLinkCount(edge.getLinkCount() - 1);

                        targetVertex.getIncomingEdges().setData(incomingEdgeIndex, edge);

                    }

                    this->vertices.setData(targetVertexIdx, targetVertex);

                }

            }

        }

        else
        {

            // for folder

            LinkVertex sourceVertex = this->vertices.get(sourceVertexIdx);

            int unresolvedLinkIndex = sourceVertex.findUnresolvedLinkIndex(targetName);

            if (unresolvedLinkIndex != -1) //  if there is an un resolved aka [[abc]] yet its not made
            {

                UnresolvedLink unresolvedEntry = sourceVertex.getUnresolvedLinks().get(unresolvedLinkIndex); // else take the un resolved link and apply same as done above

                if (unresolvedEntry.getLinkCount() <= 1)
                {

                    sourceVertex.removeUnresolvedLink(targetName);

                }
                else
                {

                    unresolvedEntry.setLinkCount(unresolvedEntry.getLinkCount() - 1);

                    sourceVertex.getUnresolvedLinks().setData(unresolvedLinkIndex, unresolvedEntry);

                }

                this->vertices.setData(sourceVertexIdx, sourceVertex);

            }

        }

    }

    /*

    run whenever a document is moved to the
    recycle bin

    as mentioned

    "

    A document moved to the bin is removed from the graph:
    its edges disappear from its neighbours' lists
    and links that pointed at it become unresolved.

    "

    */

    void detachDocument(int fileId, const string &docName, const string &docAbsPath = "", treeNode *detachedFolder = nullptr, Tree1 *tree = nullptr)
    {

        // Find the Document in the Graph

        int vertexIndex = this->findVertexIndex(fileId);

        if (vertexIndex == -1)
        {

            return;

        }

        LinkVertex currentVertex = this->vertices.get(vertexIndex);

        // Clean Up Its Outgoing Links

        for (int index = 0; index < currentVertex.getOutgoingEdges().getCount(); index++)
        {

            LinkEdge outEdge = currentVertex.getOutgoingEdges().get(index);

            int targetFileId = outEdge.getTargetFileId();

            if (targetFileId == fileId)
            {

                continue;

            }

            int targetVIdx = this->findVertexIndex(targetFileId);

            if (targetVIdx != -1)
            {

                LinkVertex targetVertex = this->vertices.get(targetVIdx);// get

                targetVertex.removeIncomingEdge(fileId);// delete

                this->vertices.setData(targetVIdx, targetVertex); // update

            }

        }

        //Convert Its Incoming Links into Unresolved  Link

        // since that file is removed btw

        for (int index = 0; index < currentVertex.getIncomingEdges().getCount(); index++)
        {

            LinkEdge inEdge = currentVertex.getIncomingEdges().get(index);

            int sourceFileId = inEdge.getTargetFileId();

            if (sourceFileId == fileId)
            {

                continue;

            }

            int count = inEdge.getLinkCount();

            int sourceVIdx = this->findVertexIndex(sourceFileId);

            if (sourceVIdx != -1)
            {

                LinkVertex sourceVertex = this->vertices.get(sourceVIdx);

                sourceVertex.removeOutgoingEdge(fileId);

                string unresolvedTarget = docName;

                if (tree != nullptr && detachedFolder != nullptr && !docAbsPath.empty())
                {

                    treeNode *sourceNode = findNodeByFileId(tree->getRoot(), sourceFileId);

                    if (sourceNode != nullptr && sourceNode->getParent() != detachedFolder)
                    {

                        unresolvedTarget = docAbsPath;

                    }

                }

                sourceVertex.addOrUpdateUnresolvedLink(unresolvedTarget, count);

                this->vertices.setData(sourceVIdx, sourceVertex);

            }

        }

        this->vertices.removeAt(vertexIndex);

    }

    /*

    when rm some folder

    suppose that folder

    has files and subfolders inside it

    you can't just detach one file

    you have to detach every single document inside that folder

    and its subfolders from the link graph

    */

    void detachSubtree(treeNode *node, Tree1 *tree)
    {

        // base case 1 no folder is there or file

        if (node == nullptr || tree == nullptr)
        {

            return;

        }

        // file

        if (!node->isFolder())
        {

            FileNode *fileNode = static_cast<FileNode *>(node); // take file

            string absP = tree->absPath(node);// its path from root

            this->detachDocument(fileNode->getFileId(), node->getName(), absP, node->getParent(), tree);// detach that node

            return;

        }

        // for folder

        ExplorerNode *folderNode = static_cast<ExplorerNode *>(node);

        DynamicArray<treeNode *> &children = folderNode->getChildren();

        for (int index = 0; index < children.getCount(); index++)
        {

            this->detachSubtree(children[index], tree); // detach the sub childern

        }

    }



    /*

    As mentioned

    "
    
    Whenever a document is

    ->created
    ->forked
    ->restored

    the unresolved lists of all documents (at most 50)

    are scanned and matching entries become edges.

    Healing:

    new ghost.txt

    in the same folder makes

    notes.txt -> ghost.txt

    resolve:

    broken prints nothing and backlinks in ghost.txt prints notes.txt

    so it just updates the link there


    "

    */





    void healUnresolvedLinks(int newFileId, Tree1 *tree)
    {


        if (tree == nullptr)
        {

            return;

        }


        for (int index = 0; index < this->vertices.getCount(); index++)
        {



            LinkVertex currentVertex = this->vertices.get(index); 



            int sourceFileId = currentVertex.getFileId();




            if (sourceFileId == newFileId)
            {

                continue;

            }



            treeNode *sourceNode = findNodeByFileId(tree->getRoot(), sourceFileId);



            treeNode *sourceFolder = (sourceNode != nullptr) ? sourceNode->getParent() : nullptr;




            DynamicArray<UnresolvedLink> &unresolvedList = currentVertex.getUnresolvedLinks();// all un resolved list



            // map to every one and check weather any link is un resolved or not




            for (int innerIndex = 0; innerIndex < unresolvedList.getCount(); )
            {

                UnresolvedLink unresolvedEntry = unresolvedList.get(innerIndex);


                string targetName = unresolvedEntry.getTargetDocumentName();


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

                    int count = unresolvedEntry.getLinkCount();


                    unresolvedList.removeAt(innerIndex); //  remove the edge from the un resolved 


                    currentVertex.addOrUpdateOutgoingEdge(newFileId, count); // add the nodes



                    // update both link s

                    int targetVertexIdx = this->getOrCreateVertexIndex(newFileId);



                    LinkVertex targetVertex = this->vertices.get(targetVertexIdx);



                    targetVertex.addOrUpdateIncomingEdge(sourceFileId, count);


                    this->vertices.setData(targetVertexIdx, targetVertex);


                }
                else
                {

                    innerIndex++;

                }

            }

            this->vertices.setData(index, currentVertex);

        }

    }


    // simply a redo function that restores all the links back 


    void healSubtree(treeNode *node, Tree1 *tree)
    {


        if (node == nullptr || tree == nullptr)
        {

            return;

        }

        if (!node->isFolder())
        {

            FileNode *fileNode = static_cast<FileNode *>(node);
            

            this->healUnresolvedLinks(fileNode->getFileId(), tree);

            return;

        }



        ExplorerNode *folderNode = static_cast<ExplorerNode *>(node);  //  if folder is restored restore all of its sub child


        DynamicArray<treeNode *> &children = folderNode->getChildren();


        for (int index = 0; index < children.getCount(); index++)
        {

            this->healSubtree(children[index], tree);

        }

        
    }



    // all incoming links 

    DynamicArray<string> getBacklinks(int currentFileId, treeNode *currentFolder, Tree1 *tree) const
    {


        DynamicArray<string> result;



        int vertixIdx = this->findVertexIndex(currentFileId);




        if (vertixIdx == -1)
        {


            return result;


        }



        const LinkVertex &currentVertex = this->vertices.get(vertixIdx);




        const DynamicArray<LinkEdge> &inEdges = currentVertex.getIncomingEdges();



        // display all the in links 


        for (int index = 0; index < inEdges.getCount(); index++)
        {


            int sourceId = inEdges.get(index).getTargetFileId();



            treeNode *sourceNode = findNodeByFileId(tree->getRoot(), sourceId); 




            if (sourceNode != nullptr)
            {


                result.push(formatDocDisplay(sourceNode, currentFolder, tree));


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


        // applying bfs to search all elements 




        
        queueType<BfsItem> queue;


        HashSet<int> visited; 



        visited.insert(startFileId); 



        queue.addQueue(BfsItem(startFileId, 0)); // push the starting one since starting address is 0 so yeeah that's why  



        while (!queue.isEmptyQueue())
        {



            BfsItem current = queue.front();// get front 


            queue.deleteQueue();// delete thatt element 




            if (current.getDistance() >= maxHops)
            {

                continue; // ignore the specific region 

            }


            int vertixIdx = this->findVertexIndex(current.getFileId());



            if (vertixIdx == -1)
            {

                continue;

            }



            const LinkVertex &currentVertex = this->vertices.get(vertixIdx); // get the starter vertix 



            const DynamicArray<LinkEdge> &outEdges = currentVertex.getOutgoingEdges(); // get all of its outgoing edges 



            for (int index = 0; index < outEdges.getCount(); index++)
            {



                int targetFileId = outEdges.get(index).getTargetFileId(); 



                if (!visited.contains(targetFileId)) // o(constant) its better then the previous array method 
                {


                    visited.insert(targetFileId);



                    int nextDist = current.getDistance() + 1;



                    treeNode *targetNode = findNodeByFileId(tree->getRoot(), targetFileId);



                    if (targetNode != nullptr)
                    {


                        string docDisplay = formatDocDisplay(targetNode, currentFolder, tree);


                        results.push(RelatedResult(nextDist, docDisplay));// traverse through folder 


                    }


                    queue.addQueue(BfsItem(targetFileId, nextDist));// traverse through file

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


        // apply bubble sort and arrange in asceending order 

        for (int index = 0; index < liveFiles.getCount() - 1; index++)
        {



            for (int innerIndex = 0; innerIndex < liveFiles.getCount() - index - 1; innerIndex++)
            {



                if (liveFiles.get(innerIndex)->getFileId() > liveFiles.get(innerIndex + 1)->getFileId())
                {


                    FileNode *temp = liveFiles.get(innerIndex);


                    liveFiles.setData(innerIndex, liveFiles.get(innerIndex + 1));


                    liveFiles.setData(innerIndex + 1, temp);


                }

            }

        }



        for (int index = 0; index < liveFiles.getCount(); index++)
        {

            FileNode *fileNode = liveFiles.get(index);


            int currentFileId = fileNode->getFileId();


            int vertixIdx = this->findVertexIndex(currentFileId);



            if (vertixIdx != -1) // file is there 
            {

                const LinkVertex &currentVertex = this->vertices.get(vertixIdx);


                const DynamicArray<UnresolvedLink> &unresolvedEntry = currentVertex.getUnresolvedLinks();


                string sourceDisplay = formatDocDisplay(fileNode, currentFolder, tree);


                for (int innerIndex = 0; innerIndex < unresolvedEntry.getCount(); innerIndex++)
                {

                    broken.push(BrokenLinkInfo(currentFileId, sourceDisplay, unresolvedEntry.get(innerIndex).getTargetDocumentName(), "(link)")); // save all the broken info in order 

                }

            }

        }

        return broken;

    }

    // as mentioned 
    
    //An orphan is a live document with no INCOMING [[links]]

    
    DynamicArray<string> getOrphans(treeNode *currentFolder, Tree1 *tree) const
    {

        DynamicArray<string> orphans;


        DynamicArray<FileNode *> liveFiles;


        collectAllLiveFiles(tree->getRoot(), liveFiles);



        // sort the files 

        for (int index = 0; index < liveFiles.getCount() - 1; index++)
        {

            for (int innerIndex = 0; innerIndex < liveFiles.getCount() - index - 1; innerIndex++)
            {

                if (liveFiles.get(innerIndex)->getFileId() > liveFiles.get(innerIndex + 1)->getFileId())
                {

                    FileNode *temp = liveFiles.get(innerIndex);

                    liveFiles.setData(innerIndex, liveFiles.get(innerIndex + 1));

                    liveFiles.setData(innerIndex + 1, temp);

                }

            }

        }


        // check then index wise 

        for (int index = 0; index < liveFiles.getCount(); index++)
        {

            FileNode *fileNode = liveFiles.get(index);


            int currentFileId = fileNode->getFileId();


            int vertixIdx = this->findVertexIndex(currentFileId);



            bool hasIncoming = false;


            if (vertixIdx != -1)
            {

                const LinkVertex &currentVertex = this->vertices.get(vertixIdx);


                if (currentVertex.getIncomingEdges().getCount() > 0)
                {

                    hasIncoming = true;

                }

            }

            if (!hasIncoming)
            {

                orphans.push(formatDocDisplay(fileNode, currentFolder, tree));

            }

        }

        return orphans; //meaning those having no edges they are the isolated ones in other form or way 

    }

};
