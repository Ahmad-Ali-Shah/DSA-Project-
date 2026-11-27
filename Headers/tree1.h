#pragma once

#include "allowedLib.h"
#include "dynamicArray.h"
#include "NthtreeArrayNode.h"
#include "fileNode.h"
#include "explorerNode.h"



// holding the info of tree


class Tree1
{

private:

    treeNode *root;



    treeNode *currentFolder;



    int nextFileId;



    int totalDocuments;


    DynamicArray<std::string> splitPath(std::string path) const
    {

        // ignore / and store the file names

        // eg


        // /notes/notes.txt
        
        // so segment holds [notes , notes.txt]



        DynamicArray<std::string> segments;


        std::string currentSegment = "";



        for (int i = 0; i < static_cast<int>(path.length()); i++)
        {


            if (path[i] == '/')
            {


                if (!currentSegment.empty())
                {

                    segments.push(currentSegment);

                    currentSegment = "";
                }


            }

            else
            {

                currentSegment += path[i];

            }

        }

        if (!currentSegment.empty())
        {

            segments.push(currentSegment);

        }

        return segments;

    }



    int countFilesInSubtree(treeNode *node) const
    {

        if (node == nullptr)
        {

            return 0;

        }


        if (node->isFile())
        {

            return 1; // file is 1 

        }


        int count = 0;


        ExplorerNode *folder = static_cast<ExplorerNode *>(node);  // else its folder 


        DynamicArray<treeNode *> &children = folder->getChildren();
        

        for (int i = 0; i < children.getCount(); i++)
        {

            count += this->countFilesInSubtree(children[i]);

        }


        return count;
    }

    bool isAncestorOrSame(treeNode *ancestor, treeNode *node) const
    {


        // check weather the file belong to that folder btw


        treeNode *curr = node;


        while (curr != nullptr)
        {

            if (curr == ancestor)
            {

                return true;

            }


            curr = curr->getParent();

        }

        return false;
    }

public:


    Tree1()
    {

        this->root = new ExplorerNode("/");


        this->currentFolder = this->root;


        this->nextFileId = 1;


        this->totalDocuments = 0;


    }

    ~Tree1()
    {

        if (this->root != nullptr)
        {

            delete static_cast<ExplorerNode *>(this->root);

        }


        this->root = nullptr;


        this->currentFolder = nullptr;
        
    }

    //Names (files, folders):
    // 1 to 32 characters from letters, digits, ., _, -.
    //No spaces and no /. 
    //Unique within a folder,case-sensitive.
    //The extension is the text after the last dot (empty if there is none)



    bool isValidName(std::string nodeName) const
    {

        //  1 to 32 characters from letters, digits, ., _, -


        if (nodeName.length() < 1 || nodeName.length() > 32)
        {
            return false;
        }



        for (int i = 0; i < static_cast<int>(nodeName.length()); i++)
        {
            char c = nodeName[i];

            // as mention the alloweed perimeters are letter , number and dots so concider theem bool and check at the end

            bool isLetter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');

            bool isDigit = (c >= '0' && c <= '9');

            bool isAllowedSpecial = (c == '.' || c == '_' || c == '-');

            if (!isLetter && !isDigit && !isAllowedSpecial)
            {
                return false;
            }
        }

        return true;
    }

    // getters

    treeNode *getRoot() const
    {

        return this->root;

    }

    treeNode *getCurrentFolder() const
    {

        return this->currentFolder;

    }

    int getTotalDocuments() const
    {

        return this->totalDocuments;

    }

    int getNextFileId() const
    {

        return this->nextFileId;

    }

    // setters

    void setCurrentFolder(treeNode *folder)
    {

        if (folder != nullptr && folder->isFolder())
        {

            this->currentFolder = folder;

        }

    }

    




    // insertion 


    treeNode *createNode(std::string nodeName, std::string nodeType, int tick = 0, treeNode *targetFolder = nullptr)
    {

        
        // name is valid or not 

        if (!this->isValidName(nodeName))
        {

            return nullptr;

        }


        // current pointing node


        treeNode *parentNode = (targetFolder == nullptr) ? this->currentFolder : targetFolder;


        if (parentNode == nullptr || !parentNode->isFolder()) // if no parent node is there ie its root or its file
        {
            return nullptr;
        }

        ExplorerNode *parent = static_cast<ExplorerNode *>(parentNode);


        if (parent->findChild(nodeName) != nullptr)
        {

            return nullptr; // file exist 

        }

        treeNode *newNode = nullptr;


        if (nodeType == "folder")
        {

            newNode = new ExplorerNode(nodeName, parent);

        }

        else if (nodeType == "file")
        {

            if (this->totalDocuments >= 50) // constraint 1 total number of files be 50
            {

                return nullptr;

            }


            int fileId = this->nextFileId; // unique file id


            this->nextFileId++;


            newNode = new FileNode(nodeName, fileId, parent, tick);



            this->totalDocuments++;


        }

        else
        {

            return nullptr;

        }

        parent->addChild(newNode);


        return newNode;



    }

    // For folder and file 


    bool insertFolder(std::string folderName, treeNode *targetFolder = nullptr)
    {

        return this->createNode(folderName, "folder", 0, targetFolder) != nullptr;

    }

    bool insertFile(std::string fileName, int tick = 0, treeNode *targetFolder = nullptr)
    {

        return this->createNode(fileName, "file", tick, targetFolder) != nullptr;

    }



    // deletion 


    bool deleteNode(std::string nodeName, treeNode *targetFolder = nullptr)
    {

        treeNode *parentNode = (targetFolder == nullptr) ? this->currentFolder : targetFolder;


        // if its a file then file has no child to delete so saffer to delete 


        if (parentNode == nullptr || !parentNode->isFolder())
        {

            return false;

        }


        // parent has the parent node


        ExplorerNode *parent = static_cast<ExplorerNode *>(parentNode);



        treeNode *child = parent->findChild(nodeName);


        if (child == nullptr)
        {

            return false;

        }

        // Prevent dangling currentFolder if deleting an ancestor of currentFolder

        // so for that movee to that folder theen delete 



        if (this->isAncestorOrSame(child, this->currentFolder))

        {
            this->currentFolder = parent;
        }

        int removedDocs = this->countFilesInSubtree(child);


        parent->removeChild(child);


        this->totalDocuments -= removedDocs;


        if (child->isFolder())
        {
            delete static_cast<ExplorerNode *>(child);
        }
        else
        {
            delete static_cast<FileNode *>(child);
        }

        return true;
    }


    treeNode *findNode(std::string nodeName, treeNode *targetFolder = nullptr) const
    {

        treeNode *parentNode = (targetFolder == nullptr) ? this->currentFolder : targetFolder;


        if (parentNode == nullptr || !parentNode->isFolder())
        {

            return nullptr;

        }

        ExplorerNode *parent = static_cast<ExplorerNode *>(parentNode);


        return parent->findChild(nodeName);

    }





    /*
    
    Pre-known rules 
    
     -> absolute path path[0] = '\':
        Start traversal from root 
    
     -> If the path does not start with '/':
        Start traversal from the current folder 

    
     -> If a segment is '..':
        Move one step up to parent .
        If no parent its root.
    
    -> If a segment is '.':
       Remain on the current node 
    
    -> example '/home/game.txt':
       go to root
       Move down to child home.
       Move down to child 'game.txt' 
       inside 'home'.

    
    */


    treeNode *resolve(std::string path) const
    {

       
        // no command 

        if (path.empty())
        {

            return nullptr;

        }

        // just move to root  

        if (path == "/")
        {

            return this->root;

        }


        treeNode *current = nullptr;




        
        // for command start from root


        if (path[0] == '/')
        {

            current = this->root;

        }

        else
        {


            current = this->currentFolder;


        }


        DynamicArray<std::string> segments = this->splitPath(path); 


        for (int i = 0; i < segments.getCount(); i++)
        {
            std::string segment = segments[i];

            if (segment == ".")
            {
                continue; // ignore as mention above 

            }

            else if (segment == "..")
            {


                treeNode *parent = current->getParent(); // move one step up


                if (parent == nullptr)
                {

                    current = this->root; // if parent is null then its root 

                }

                else
                {

                    current = parent;  // else simply move above 

                }

            }


            // move to that folder / file below 

            else
            {
                 
                if (!current->isFolder())
                {

                    return nullptr; // file has no child 


                }

                ExplorerNode *folder = static_cast<ExplorerNode *>(current);


                treeNode *child = folder->findChild(segment); // check weather that child lie in it or not 



                if (child == nullptr)
                {

                    return nullptr; // no child 
                }


                current = child;
            }
        }

        return current;
    }





    //absPath

    // provide you all the files in the current working directory 


    std::string absPath(treeNode *node) const
    {
        if (node == nullptr)
        {

            return ""; // no node 

        }

        if (node->getParent() == nullptr)
        {

            return "/"; // reached root 

        }

        DynamicArray<std::string> parts;

        treeNode *curr = node;


        
        

        while (curr != nullptr && curr->getParent() != nullptr)
        {

            parts.push(curr->getName());// push all the the elements in reverse form 



            curr = curr->getParent();// move up 

        }

        std::string fullPath = ""; // empty string 


        for (int i = parts.getCount() - 1; i >= 0; i--)
        {

            fullPath += "/" + parts[i]; // store the concated string of /reversedfiles 


        }

        return fullPath;
    }

    

    std::string getBreadcrumb(treeNode *openDoc = nullptr) const 
    
    //opened a file with the open command, 
    //openDoc points to that FileNode

    {

        DynamicArray<std::string> segments; // as mention bread crumb always start from root 


        segments.push("root");


        DynamicArray<std::string> folderParts;


        treeNode *curr = this->currentFolder; // current file 


        while (curr != nullptr && curr->getParent() != nullptr)
        {

            folderParts.push(curr->getName()); // push in reversed part 


            curr = curr->getParent();

        }

        for (int i = folderParts.getCount() - 1; i >= 0; i--)
        {

            segments.push(folderParts[i]); // re push in reversed part 

        }

        if (openDoc != nullptr && openDoc->isFile())
        {

            segments.push(openDoc->getName()); //If openDoc is open  appended to the end:

        }

        /*


        applying the provided rules

        1)Rule 1 :

        If the entire 
	
	    breadcrumb string is <=40 characters, 
	
	    display it in full.


        2)Rule 2 (Truncation Window)


        *)If it exceeds 40 characters, 
	 
	    *)shorten it using the prefix:
	 

	    "root > ... > "




        3)Rule 3 (The Last Segment Guarantee)


        The last segment must always be shown, 
	
	    even if "root > ... > " + last segment 
	
	    exceeds 40 characters.



        
        
        
        
        
        */

        std::string fullStr = segments[0]; // first push root 


        for (int i = 1; i < segments.getCount(); i++)
        {

            fullStr += " > " + segments[i]; // make the path string root > home > etc

        }

        if (static_cast<int>(fullStr.length()) <= 40)
        {

            return fullStr; // case 1

        }

        std::string prefix = "root > ... > "; // else truncate it 


        


        std::string tail = segments[segments.getCount() - 1]; // tail element

        std::string candidate = prefix + tail; // return the truncated root 


        //also the last segment must
        //always be shown
        //even if root > ... > + last segment 
        //exceeds 40 characters

 


        // if <40 then display all possibilites 

        // as mention "followed by as many trailing segments as still fit in W characters "


        for (int k = segments.getCount() - 2; k >= 1; k--)
        {

            std::string newTail = segments[k] + " > " + tail;



            if (static_cast<int>((prefix + newTail).length()) <= 40) // if still prefix along with new tail <40
            {
                tail = newTail;
                candidate = prefix + tail;
            }
            else
            {
                break; 
            }
        }

        return candidate;
    }



    // delete helpers 


    int countDocuments(treeNode *node) const
    {
        if (node == nullptr)
        {
            return 0;
        }

        if (!node->isFolder())
        {
            return 1;
        }

        ExplorerNode *folder = static_cast<ExplorerNode *>(node);

        DynamicArray<treeNode *> &children = folder->getChildren();

        int sum = 0;

        for (int i = 0; i < children.getCount(); i++)
        {

            sum += this->countDocuments(children[i]); // recursively check its child btw 

        }

        return sum;
    }


        void reduceTotalDocuments(int count)
    {
        this->totalDocuments -= count;


        if (this->totalDocuments < 0)
        {
            
            this->totalDocuments = 0;
            
        }
    }



    
    // it detaches 

    // the node from tree

    // without clearing its memory 



    treeNode *detachNode(const std::string &name, int &docCountOut, treeNode *searchFolder = nullptr)
    {

        treeNode *folder = (searchFolder != nullptr) ? searchFolder : this->currentFolder;


        if (folder == nullptr || !folder->isFolder())
        {

            return nullptr;

        }


        ExplorerNode *exp = static_cast<ExplorerNode *>(folder);


        DynamicArray<treeNode *> &children = exp->getChildren();


        int targetIndex = -1;


        // simply linear search btw 



        for (int i = 0; i < children.getCount(); i++)
        {
            if (children[i]->getName() == name)
            {

                targetIndex = i;

                break;

            }

        }

        if (targetIndex == -1)
        {

            return nullptr;

        }


        treeNode *target = children[targetIndex];


        docCountOut = this->countDocuments(target);


        children.removeAt(targetIndex);


        target->setParent(nullptr);


        return target;
        
    }


    
};