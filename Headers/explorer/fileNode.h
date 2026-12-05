#pragma once

#include "../allowedLib.h"
#include "NthtreeArrayNode.h"

class FileNode : public treeNode
{

private:


    int fileId;


    bool starred; // for stared files 


    int createdTick; // every time when a file is created or any operation is performed before exit its time frame is record by created tick 


    int lastModifiedTick;


    int lineCount;


    int totalBytes;


public:


    FileNode(string fileName = "", int fileIdentifier = 0, treeNode *parentNode = nullptr, int tick = 0)
    {

        this->name = fileName;


        this->type = "file";


        this->parent = parentNode;


        this->fileId = fileIdentifier;


        this->starred = false;


        this->createdTick = tick;


        this->lastModifiedTick = tick;


        this->lineCount = 0;


        this->totalBytes = 0;



    }



    // destructor 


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


    string getExtension() const
    {

        int dotIndex = -1;

        for (int charIndex = 0; charIndex < static_cast<int>(this->name.length()); charIndex++)
        {

            if (this->name[charIndex] == '.')
            {

                dotIndex = charIndex; // dont add two dots as archive.tar.gz for that example since it has two dots 

            }

        }

        if (dotIndex == -1 || dotIndex == static_cast<int>(this->name.length()) - 1)
        {

            return "";

        }

        return this->name.substr(dotIndex + 1); // return the extension type

    }


    string getDotExtension() const
    {


        string extension = this->getExtension();


        if (extension.empty())
        {


            return "";


        }


        return "." + extension;


    }
    

    // setters

    void setFileId(int fileIdentifier)
    {

        this->fileId = fileIdentifier;

    }

    void setStarred(bool starredValue)
    {

        this->starred = starredValue;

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

    void updateContentStats(int sumLineBytes, int countLines, int saveTick = -1)
    {

        this->lineCount = countLines;

        if (countLines <= 0)
        {

            this->totalBytes = 0;

        }
        else
        {

            this->totalBytes = sumLineBytes + countLines; // Size = Sum of all line bytes + 1 byte per line (newline).

        }

        if (saveTick >= 0)
        {

            this->lastModifiedTick = saveTick;

        }

    }

};
