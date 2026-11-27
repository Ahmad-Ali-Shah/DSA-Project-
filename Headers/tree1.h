#pragma once

#include "allowedLib.h"
#include "dynamicArray.h"
#include "NthtreeArrayNode.h"
#include "fileNode.h"
#include "explorerNode.h"

class Tree1
{

private:
    treeNode *root;

    treeNode *currentFolder;

    int nextFileId;

    int totalDocuments;

    DynamicArray<std::string> splitPath(std::string path) const
    {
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
            return 1;
        }

        int count = 0;

        ExplorerNode *folder = static_cast<ExplorerNode *>(node);

        DynamicArray<treeNode *> &children = folder->getChildren();

        for (int i = 0; i < children.getCount(); i++)
        {
            count += this->countFilesInSubtree(children[i]);
        }

        return count;
    }

    bool isAncestorOrSame(treeNode *ancestor, treeNode *node) const
    {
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

    // PDF Section 3.2: 1 to 32 characters from letters, digits, ., _, -

    bool isValidName(std::string nodeName) const
    {
        if (nodeName.length() < 1 || nodeName.length() > 32)
        {
            return false;
        }

        for (int i = 0; i < static_cast<int>(nodeName.length()); i++)
        {
            char c = nodeName[i];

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

    // single node creator

    treeNode *createNode(std::string nodeName, std::string nodeType, int tick = 0, treeNode *targetFolder = nullptr)
    {
        if (!this->isValidName(nodeName))
        {
            return nullptr;
        }

        treeNode *parentNode = (targetFolder == nullptr) ? this->currentFolder : targetFolder;

        if (parentNode == nullptr || !parentNode->isFolder())
        {
            return nullptr;
        }

        ExplorerNode *parent = static_cast<ExplorerNode *>(parentNode);

        if (parent->findChild(nodeName) != nullptr)
        {
            return nullptr;
        }

        treeNode *newNode = nullptr;

        if (nodeType == "folder")
        {
            newNode = new ExplorerNode(nodeName, parent);
        }
        else if (nodeType == "file")
        {
            if (this->totalDocuments >= 50)
            {
                return nullptr;
            }

            int fileId = this->nextFileId;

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

    bool insertFolder(std::string folderName, treeNode *targetFolder = nullptr)
    {
        return this->createNode(folderName, "folder", 0, targetFolder) != nullptr;
    }

    bool insertFile(std::string fileName, int tick = 0, treeNode *targetFolder = nullptr)
    {
        return this->createNode(fileName, "file", tick, targetFolder) != nullptr;
    }

    bool deleteNode(std::string nodeName, treeNode *targetFolder = nullptr)
    {
        treeNode *parentNode = (targetFolder == nullptr) ? this->currentFolder : targetFolder;

        if (parentNode == nullptr || !parentNode->isFolder())
        {
            return false;
        }

        ExplorerNode *parent = static_cast<ExplorerNode *>(parentNode);

        treeNode *child = parent->findChild(nodeName);

        if (child == nullptr)
        {
            return false;
        }

        // Prevent dangling currentFolder if deleting an ancestor of currentFolder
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

    treeNode *resolve(std::string path) const
    {
        if (path.empty())
        {
            return nullptr;
        }

        if (path == "/")
        {
            return this->root;
        }

        treeNode *current = nullptr;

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
                continue;
            }
            else if (segment == "..")
            {
                treeNode *parent = current->getParent();

                if (parent == nullptr)
                {
                    current = this->root;
                }
                else
                {
                    current = parent;
                }
            }
            else
            {
                if (!current->isFolder())
                {
                    return nullptr;
                }

                ExplorerNode *folder = static_cast<ExplorerNode *>(current);

                treeNode *child = folder->findChild(segment);

                if (child == nullptr)
                {
                    return nullptr;
                }

                current = child;
            }
        }

        return current;
    }

    std::string absPath(treeNode *node) const
    {
        if (node == nullptr)
        {
            return "";
        }

        if (node->getParent() == nullptr)
        {
            return "/";
        }

        DynamicArray<std::string> parts;

        treeNode *curr = node;

        while (curr != nullptr && curr->getParent() != nullptr)
        {
            parts.push(curr->getName());

            curr = curr->getParent();
        }

        std::string fullPath = "";

        for (int i = parts.getCount() - 1; i >= 0; i--)
        {
            fullPath += "/" + parts[i];
        }

        return fullPath;
    }

    // PDF Section 5.2.2: Breadcrumb (W = 40 characters)

    std::string getBreadcrumb(treeNode *openDoc = nullptr) const
    {
        DynamicArray<std::string> segments;

        segments.push("root");

        DynamicArray<std::string> folderParts;

        treeNode *curr = this->currentFolder;

        while (curr != nullptr && curr->getParent() != nullptr)
        {
            folderParts.push(curr->getName());

            curr = curr->getParent();
        }

        for (int i = folderParts.getCount() - 1; i >= 0; i--)
        {
            segments.push(folderParts[i]);
        }

        if (openDoc != nullptr && openDoc->isFile())
        {
            segments.push(openDoc->getName());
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
            return fullStr; // case 1 fulfilled: return full string directly
        }

        std::string prefix = "root > ... > "; // else truncate it 

        // Rule 3: Start with mandatory last segment
        std::string tail = segments[segments.getCount() - 1];
        std::string candidate = prefix + tail;

        // Rule 2: Single loop prepending earlier segments as long as total length <= 40
        for (int k = segments.getCount() - 2; k >= 1; k--)
        {
            std::string newTail = segments[k] + " > " + tail;

            if (static_cast<int>((prefix + newTail).length()) <= 40)
            {
                tail = newTail;
                candidate = prefix + tail;
            }
            else
            {
                break; // exceeds 40, stop adding
            }
        }

        return candidate;
    }
};
