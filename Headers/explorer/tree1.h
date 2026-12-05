#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../dataStructures/hashMap.h"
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

    HashMap<string, treeNode *> pathTable;

    DynamicArray<string> splitPath(string path) const
    {

        // ignore / and store the file names

        // eg

        // /notes/notes.txt

        // so segment holds [notes , notes.txt]

        DynamicArray<string> segments;

        string currentSegment = "";

        for (int index = 0; index < static_cast<int>(path.length()); index++)
        {

            if (path[index] == '/')
            {

                if (!currentSegment.empty())
                {

                    segments.push(currentSegment);

                    currentSegment = "";

                }

            }

            else
            {

                currentSegment += path[index];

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

        for (int index = 0; index < children.getCount(); index++)
        {

            count += this->countFilesInSubtree(children[index]);

        }

        return count;

    }

    bool isAncestorOrSame(treeNode *ancestor, treeNode *node) const
    {

        // check weather the file belong to that folder btw

        treeNode *currentNode = node;

        while (currentNode != nullptr)
        {

            if (currentNode == ancestor)
            {

                return true;

            }

            currentNode = currentNode->getParent();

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

        this->pathTable.insert("/", this->root);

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

    bool isValidName(string nodeName) const
    {

        //  1 to 32 characters from letters, digits, ., _, -

        if (nodeName.length() < 1 || nodeName.length() > 32)
        {

            return false;

        }

        for (int index = 0; index < static_cast<int>(nodeName.length()); index++)
        {

            char character = nodeName[index];

            // as mention the alloweed perimeters are letter , number and dots so concider theem bool and check at the end

            bool isLetter = (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z');

            bool isDigit = (character >= '0' && character <= '9');

            bool isAllowedSpecial = (character == '.' || character == '_' || character == '-');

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

    treeNode *createNode(string nodeName, string nodeType, int tick = 0, treeNode *targetFolder = nullptr)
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

        this->pathTable.insert(this->absPath(newNode), newNode);

        return newNode;

    }

    // For folder and file

    bool insertFolder(string folderName, treeNode *targetFolder = nullptr)
    {

        return this->createNode(folderName, "folder", 0, targetFolder) != nullptr;

    }

    bool insertFile(string fileName, int tick = 0, treeNode *targetFolder = nullptr)
    {

        return this->createNode(fileName, "file", tick, targetFolder) != nullptr;

    }

    // deletion

    bool deleteNode(string nodeName, treeNode *targetFolder = nullptr)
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

    treeNode *findNode(string nodeName, treeNode *targetFolder = nullptr) const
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

    treeNode *resolve(string path) const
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

        // O(1) expected path table lookup for canonical absolute paths
        if (path[0] == '/' && path.find("..") == string::npos && path.find("//") == string::npos)
        {

            string canonicalPath = path;

            while (canonicalPath.length() > 1 && canonicalPath[canonicalPath.length() - 1] == '/')
            {

                canonicalPath.pop_back();

            }

            treeNode *const *cachedNode = this->pathTable.find(canonicalPath);

            if (cachedNode != nullptr)
            {

                return *cachedNode;

            }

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

        DynamicArray<string> segments = this->splitPath(path);

        for (int index = 0; index < segments.getCount(); index++)
        {

            string segment = segments[index];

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

    string absPath(treeNode *node) const
    {

        if (node == nullptr)
        {

            return ""; // no node

        }

        if (node->getParent() == nullptr)
        {

            return "/"; // reached root

        }

        DynamicArray<string> parts;

        treeNode *currentNode = node;

        while (currentNode != nullptr && currentNode->getParent() != nullptr)
        {

            parts.push(currentNode->getName());// push all the the elements in reverse form

            currentNode = currentNode->getParent();// move up

        }

        string fullPath = ""; // empty string

        for (int index = parts.getCount() - 1; index >= 0; index--)
        {

            fullPath += "/" + parts[index]; // store the concated string of /reversedfiles

        }

        return fullPath;

    }

    string getBreadcrumb(treeNode *openDoc = nullptr) const

    //opened a file with the open command,
    //openDoc points to that FileNode

    {

        DynamicArray<string> segments; // as mention bread crumb always start from root

        segments.push("root");

        DynamicArray<string> folderParts;

        treeNode *currentNode = this->currentFolder; // current file

        while (currentNode != nullptr && currentNode->getParent() != nullptr)
        {

            folderParts.push(currentNode->getName()); // push in reversed part

            currentNode = currentNode->getParent();

        }

        for (int index = folderParts.getCount() - 1; index >= 0; index--)
        {

            segments.push(folderParts[index]); // re push in reversed part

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

        string fullBreadcrumb = segments[0]; // first push root

        for (int index = 1; index < segments.getCount(); index++)
        {

            fullBreadcrumb += " > " + segments[index]; // make the path string root > home > etc

        }

        if (static_cast<int>(fullBreadcrumb.length()) <= 40)
        {

            return fullBreadcrumb; // case 1

        }

        string prefix = "root > ... > "; // else truncate it

        string tail = segments[segments.getCount() - 1]; // tail element

        string candidate = prefix + tail; // return the truncated root

        //also the last segment must
        //always be shown
        //even if root > ... > + last segment
        //exceeds 40 characters

        // if <40 then display all possibilites

        // as mention "followed by as many trailing segments as still fit in W characters "

        for (int segmentIndex = segments.getCount() - 2; segmentIndex >= 1; segmentIndex--)
        {

            string newTail = segments[segmentIndex] + " > " + tail;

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

        for (int index = 0; index < children.getCount(); index++)
        {

            sum += this->countDocuments(children[index]); // recursively check its child btw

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

    treeNode *detachNode(const string &name, int &docCountOut, treeNode *searchFolder = nullptr)
    {

        treeNode *folder = (searchFolder != nullptr) ? searchFolder : this->currentFolder;

        if (folder == nullptr || !folder->isFolder())
        {

            return nullptr;

        }

        ExplorerNode *explorerFolder = static_cast<ExplorerNode *>(folder);

        DynamicArray<treeNode *> &children = explorerFolder->getChildren();

        int targetIndex = -1;

        // simply linear search btw

        for (int index = 0; index < children.getCount(); index++)
        {

            if (children[index]->getName() == name)
            {

                targetIndex = index;

                break;

            }

        }

        if (targetIndex == -1)
        {

            return nullptr;

        }

        treeNode *target = children[targetIndex];

        docCountOut = this->countDocuments(target);

        this->unregisterSubtreePaths(target);

        children.removeAt(targetIndex);

        target->setParent(nullptr);

        return target;

    }

    void registerSubtreePaths(treeNode *node)
    {

        if (node == nullptr)
        {

            return;

        }

        this->pathTable.insert(this->absPath(node), node);

        if (node->isFolder())
        {

            ExplorerNode *folder = static_cast<ExplorerNode *>(node);
            const DynamicArray<treeNode *> &children = folder->getChildren();

            for (int index = 0; index < children.getCount(); index++)
            {

                this->registerSubtreePaths(children[index]);

            }

        }

    }

    void unregisterSubtreePaths(treeNode *node)
    {

        if (node == nullptr)
        {

            return;

        }

        this->pathTable.remove(this->absPath(node));

        if (node->isFolder())
        {

            ExplorerNode *folder = static_cast<ExplorerNode *>(node);
            const DynamicArray<treeNode *> &children = folder->getChildren();

            for (int index = 0; index < children.getCount(); index++)
            {

                this->unregisterSubtreePaths(children[index]);

            }

        }

    }

    const HashMap<string, treeNode *> &getPathTable() const
    {

        return this->pathTable;

    }

};
