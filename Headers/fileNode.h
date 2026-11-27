#pragma once

#include "allowedLib.h"
#include "NthtreeArrayNode.h"

class FileNode : public treeNode
{

private:

    int fileId;


    bool starred;


    int createdTick;


    int lastModifiedTick;


    int lineCount;


    int totalBytes;


public:

    FileNode(std::string fileName = "", int id = 0, treeNode *parentNode = nullptr, int tick = 0)
    {

        this->name = fileName;


        this->type = "file";


        this->parent = parentNode;


        this->fileId = id;


        this->starred = false;


        this->createdTick = tick;


        this->lastModifiedTick = tick;


        this->lineCount = 0;


        this->totalBytes = 0;

    }


    ~FileNode()
    {

    }

    // getters

    int getFileId() const
    {

        return this->fileId;

    }

    bool isStarred() const
    {

        return this->starred;

    }

    int getCreatedTick() const
    {

        return this->createdTick;

    }


    int getLastModifiedTick() const
    {

        return this->lastModifiedTick;

    }

    int getLineCount() const
    {

        return this->lineCount;

    }

    int getSize() const
    {

        return this->totalBytes;

    }

    std::string getExtension() const
    {

        int dotIndex = -1;


        for (int i = 0; i < static_cast<int>(this->name.length()); i++) 
        {

            if (this->name[i] == '.')
            {

                dotIndex = i;

            }

        }

        if (dotIndex == -1 || dotIndex == static_cast<int>(this->name.length()) - 1)
        {

            return "";

        }


        return this->name.substr(dotIndex + 1); // return the extension type

    }

    std::string getDotExtension() const
    {

        std::string ext = this->getExtension();

        if (ext.empty())
        {

            return "";

        }

        return "." + ext;

    }

    // setters

    void setFileId(int id)
    {

        this->fileId = id;

    }

    void setStarred(bool val)
    {

        this->starred = val;

    }

    void setCreatedTick(int tick)
    {

        this->createdTick = tick;

    }

    void setLastModifiedTick(int tick)
    {

        this->lastModifiedTick = tick;
        
    }

    void setLineCount(int lines)
    {

        this->lineCount = lines;

    }

    void setTotalBytes(int bytes)
    {

        this->totalBytes = bytes;

    }

    // Size calculation rule (Section 5.2.3):
    // Size = Sum of all line bytes + 1 byte per line (newline).
    // Empty document with 0 lines has size 0 bytes.
    void updateContentStats(int sumLineBytes, int countLines, int saveTick = -1)
    {

        this->lineCount = countLines;

        if (countLines <= 0)
        {

            this->totalBytes = 0;

        }
        else
        {

            this->totalBytes = sumLineBytes + countLines; // +1 byte per line for newline

        }

        if (saveTick >= 0)
        {

            this->lastModifiedTick = saveTick;

        }

    }
};
