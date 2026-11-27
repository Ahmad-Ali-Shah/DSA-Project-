#pragma once
#include "allowedLib.h"
#include "dynamicArray.h"
#include "NthtreeArrayNode.h"
#include "fileNode.h"
#include "explorerNode.h"
#include "tree1.h"
#include "recycleBin.h"
#include "linkGraph.h"




class Interpreter
{

private:

    Tree1 *cmdTree;

    treeNode *openedFile;

    int tick; 

    bool isEchoCommand; // for automated tasks 

    RecycleBin *bin; 

    LinkGraph linkGraph; 



    
    // helpers 



    /*

    i am treating following as white spaces


    1) \n -> new line ( normally ignored by get line but for the safety measure i added that check )
    2) " "-> real spaces 
    3) \r -> moving to the start of the line aka left indexing 
    4) \t -> for tab spaces of round about 4-8 spaces  
    
    
    AND WHITE SPACES ARE IGNORED DURING THE TOKKENIZATION 

    
    */

    
    
    DynamicArray<std::string> tokenize(const std::string &line) const
    {
        DynamicArray<std::string> tokens;

        std::string currentToken = "";

        for (int i = 0; i < static_cast<int>(line.length()); i++)
        {
            char currentCharacter = line[i];

            if (currentCharacter == ' ' || currentCharacter == '\t' || currentCharacter == '\r' || currentCharacter == '\n') // ignores space, new line and file reading left over like \r and \t 
            {
                if (!currentToken.empty())
                {

                    tokens.push(currentToken); // push the non spaced tokken 

                    currentToken = "";

                }

            }


            else
            {

                currentToken += currentCharacter; 

            }

        }


        // left over tooken is pushed again 

        if (!currentToken.empty())
        {

            tokens.push(currentToken);

        }


        return tokens;

    }

    


    bool isBlankLine(const std::string &line) const
    {

        for (int i = 0; i < static_cast<int>(line.length()); i++)
        {

            if (line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n')
            {

                return false;

            }

        }

        return true;
    }



   


    bool isCommentLine(const std::string &line) const
    {
        for (int i = 0; i < static_cast<int>(line.length()); i++)
        {

            
            if (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n')
            {

                continue;

            }


            
            return line[i] == '#';

        }
        

        return false;

    }


    //command handlers (Internal implementation details - hidden from outside)


    void handlePwd(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 1)
        {

            /*

            exact provided format

            A command with missing or extra arguments prints 
            error: usage: and its syntax
             for example:
            
               error: usage: new <name>


               where new is command name and <name> is 
               arugment or the file we are working at


               since wee have only one word for pwd so it be 1 

            
            
            
            */



            std::cout << "error: usage: pwd\n";

            return;


        }

        std::cout << this->cmdTree->absPath(this->cmdTree->getCurrentFolder()) << "\n";

        // absolute path is like pwd aka path working directory 


    }




    void handleCd(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            std::cout << "error: usage: cd <path>\n";

            return;

        }


        std::string path = tokens[1];

        
        // for .. 


        if (this->cmdTree->getCurrentFolder() == this->cmdTree->getRoot() && path == "..")
        {

            std::cout << "error: already at the root\n"; // you can't move further up from root 

            return;

        }


        treeNode *target = this->cmdTree->resolve(path);

        if (target == nullptr)
        {

            std::cout << "error: " << path << " does not exist\n";

            return;

        }

        if (!target->isFolder())
        {

            std::cout << "error: " << target->getName() << " is not a folder\n";

            return;
        }

        //  cd closes the current document

        this->cmdTree->setCurrentFolder(target);
        this->openedFile = nullptr;
    }


    // create one folder 

    void handleMkdir(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            std::cout << "error: usage: mkdir <name>\n";

            return;

        }

        std::string name = tokens[1]; // for 0 its mkdir and for 1 its simply name


        if (!this->cmdTree->isValidName(name))
        {

            std::cout << "error: invalid name \"" << name << "\"\n";

            return;

        }

        if (this->cmdTree->findNode(name) != nullptr)
        {


            std::cout << "error: " << name << " already exists in " << this->cmdTree->absPath(this->cmdTree->getCurrentFolder()) << "\n";


            return;


        }

        this->cmdTree->insertFolder(name); // simply insert if file name is correct and not existed only 


    }

    // add file 

    void handleNew(const DynamicArray<std::string> &tokens)
    {


        if (tokens.getCount() != 2)
        {

            std::cout << "error: usage: new <name>\n";


            return;


        }


        std::string name = tokens[1];


        if (!this->cmdTree->isValidName(name))
        {

            std::cout << "error: invalid name \"" << name << "\"\n";


            return;


        }

        if (this->cmdTree->getTotalDocuments() >= 50)
        {

            std::cout << "error: limit of 50 documents reached\n";

            return;


        }

        if (this->cmdTree->findNode(name) != nullptr)
        {

            std::cout << "error: " << name << " already exists in "<< this->cmdTree->absPath(this->cmdTree->getCurrentFolder()) << "\n";


            return;

        }

        int fileId = this->cmdTree->getNextFileId();


        this->cmdTree->insertFile(name, this->tick);

        // heal any unresolved links pointing to this newly created file
        this->linkGraph.healUnresolvedLinks(fileId, name, this->cmdTree->getCurrentFolder(), this->cmdTree);


        std::cout << "created " << name << " (F" << fileId << ")\n";

    }


    // opens file in directory


    void handleOpen(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            std::cout << "error: usage: open <name>\n";


            return;


        }


        std::string name = tokens[1];


        treeNode *target = this->cmdTree->resolve(name);


        if (target == nullptr)
        {

            std::cout << "error: " << name << " does not exist\n";


            return;


        }

        if (target->isFolder())
        {

            std::cout << "error: " << target->getName() << " is a folder, not a document\n";


            return;


        }

        

        this->openedFile = target;


    }


    // props<name>




    void handleProps(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            //props with missing or extra arguments 


            std::cout << "error: usage: props <name>\n";

            return;

        }


        std::string name = tokens[1];



        treeNode *target = this->cmdTree->resolve(name);


        if (target == nullptr)
        {

            std::cout << "error: " << name << " does not exist\n";

            return;

        }

        if (target->isFolder())
        {

            // Only files have properties as folder have no size  

            std::cout << "error: only files have properties\n";

            return;

        }

        FileNode *file = static_cast<FileNode *>(target);

        std::string ext = file->getExtension();
        

        std::cout << "name: " << file->getName() << "\n";

        std::cout << "extension: " << (ext.empty() ? "" : "." + ext) << "\n";

        std::cout << "lines: " << file->getLineCount() << "\n";

        std::cout << "size: " << file->getSize() << " bytes\n";

        std::cout << "last modified: t=" << file->getLastModifiedTick() << "\n";

        std::cout << "starred: " << (file->isStarred() ? "yes" : "no") << "\n";

    }


    // star<name> for listing 



    void handleStar(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 2)
        {
            // Wrong arguments


            std::cout << "error: usage: star <name>\n";

            return;

        }


        std::string name = tokens[1];


        treeNode *target = this->cmdTree->resolve(name);

        if (target == nullptr)
        {


            std::cout << "error: " << name << " does not exist\n";


            return;

        }

        if (target->isFolder())
        {


            std::cout << "error: only files can be starred\n";

            return;
            

        }

        FileNode *file = static_cast<FileNode *>(target);

        if (file->isStarred())
        {

            std::cout << "error: " << name << " is already starred\n";

            return;

        }

        file->setStarred(true);

    }


    //unstar <name> 


    void handleUnstar(const DynamicArray<std::string> &tokens)
    {

        // same as star just do false

        if (tokens.getCount() != 2)
        {

            std::cout << "error: usage: unstar <name>\n";

            return;

        }

        std::string name = tokens[1];


        treeNode *target = this->cmdTree->resolve(name);


        if (target == nullptr)
        {

            std::cout << "error: " << name << " does not exist\n";

            return;

        }

        if (target->isFolder())
        {

            std::cout << "error: only files can be starred\n";

            return;

        }

        FileNode *file = static_cast<FileNode *>(target);

        if (!file->isStarred())
        {

            std::cout << "error: " << name << " is not starred\n";

            return;

        }

        file->setStarred(false);

    }


    //  ls [name|modified|size|ext] [asc|desc] 

    // here we have 3 counts 

    // 1) ls

    // 2) [name|modified|size|ext]

    // 3) [asc|desc] 



    void handleLs(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() > 3)
        {

            //if  greater then 3 


            // if 1 then ls  sortKey = "name" and sortDir = "asc"

            // if 2 then ls src sortKey = "size" and sortDir = "asc"


            // if 3 then ls src and des non default values 
            
            


            std::cout << "error: usage: ls [name|modified|size|ext] [asc|desc]\n";

            return;

        }

        std::string sortKey = "name";

        std::string sortDir = "asc";

        if (tokens.getCount() >= 2)
        {

            // all are there 


            sortKey = tokens[1];

            if (sortKey != "name" && sortKey != "modified" && sortKey != "size" && sortKey != "ext")
            {

                // all 4 merge sort cases that are not mentioned if 

                std::cout << "error: usage: ls [name|modified|size|ext] [asc|desc]\n";

                return;

            }


        }



        if (tokens.getCount() == 3)
        {


            // it has extension 


            sortDir = tokens[2];

            if (sortDir != "asc" && sortDir != "desc")
            {

                std::cout << "error: usage: ls [name|modified|size|ext] [asc|desc]\n";

                return;

            }

        }



        bool asc = (sortDir == "asc");


        treeNode *curr = this->cmdTree->getCurrentFolder();

        if (curr == nullptr || !curr->isFolder())
        {

            return;

        }


        ExplorerNode *folder = static_cast<ExplorerNode *>(curr);


        DynamicArray<treeNode *> &children = folder->getChildren();


        DynamicArray<std::string> starredFiles;


        DynamicArray<int> starredSizes;


        DynamicArray<std::string> folderNames;


        DynamicArray<std::string> unstarredFiles;


        DynamicArray<int> unstarredSizes;


        for (int i = 0; i < children.getCount(); i++)
        {

            treeNode *ch = children[i];


            // push the folder to the folder names array 1 

            if (ch->isFolder())
            {

                folderNames.push(ch->getName());

            }




            else
            {

                // push the file in either starrted or unstarred one


                FileNode *fn = static_cast<FileNode *>(ch);

                int metricVal = (sortKey == "size") ? fn->getSize() : fn->getLastModifiedTick();

                if (fn->isStarred())
                {

                    starredFiles.push(fn->getName());

                    starredSizes.push(metricVal);

                }

                else
                {

                    unstarredFiles.push(fn->getName());

                    unstarredSizes.push(metricVal);

                }

            }

        }


        // as mentioned FOLDERS ARE ALWAYS SORTED IN ASCENDING ORDER 


        
        if (folderNames.getCount() > 1)
        {

            folderNames.stableSort(folderNames, "name", true);


        }



        // sort both stared and un stared ones using DynamicArray's overloaded stableSort

        if (starredFiles.getCount() > 1)
        {

            starredFiles.stableSort(starredFiles, starredSizes, sortKey, asc);

        }

        if (unstarredFiles.getCount() > 1)
        {

            unstarredFiles.stableSort(unstarredFiles, unstarredSizes, sortKey, asc);

        }


        

        // first starred files comes 




        for (int i = 0; i < starredFiles.getCount(); i++)
        {

            treeNode *node = folder->findChild(starredFiles[i]);

            if (node != nullptr && !node->isFolder())
            {

                FileNode *f = static_cast<FileNode *>(node);

                if (f->getLineCount() > 0 || f->getSize() > 0)
                {

                    std::cout << "* " << f->getName() << " " << f->getLineCount() << " lines " << f->getSize() << " B t=" << f->getLastModifiedTick() << "\n";

                }

                else
                {

                    std::cout << "* " << f->getName() << "\n";

                }


            }

        }



         // then comes folder 


        for (int i = 0; i < folderNames.getCount(); i++)
        {

            std::cout << folderNames[i] << "/\n";

        }



        // then finally comes un starred files 

        for (int i = 0; i < unstarredFiles.getCount(); i++)
        {

            treeNode *node = folder->findChild(unstarredFiles[i]);

            if (node != nullptr && !node->isFolder())
            {

                FileNode *f = static_cast<FileNode *>(node);

                if (f->getLineCount() > 0 || f->getSize() > 0)
                {

                    std::cout << f->getName() << " " << f->getLineCount() << " lines " << f->getSize() << " B t=" << f->getLastModifiedTick() << "\n";

                }

                else
                {

                    std::cout << f->getName() << "\n";

                }

            }

        }

    }


    // rm <name> 


    void handleRm(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            std::cout << "error: usage: rm <name>\n";

            return;

        }

        std::string name = tokens[1];

        treeNode *curr = this->cmdTree->getCurrentFolder();

        if (curr == nullptr || !curr->isFolder())
        {

            return;

        }

        treeNode *target = this->cmdTree->findNode(name);

        if (target == nullptr)
        {

            std::cout << "error: " << name << " does not exist\n";

            return;

        }

        // dangling point issue resolution

        if (this->openedFile != nullptr)
        {

            if (this->openedFile == target || this->isDescendant(target, this->openedFile))
            {

                this->openedFile = nullptr;

            }

        }

        int docCount = 0;

        // detach from link graph before moving to bin
        if (!target->isFolder())
        {
            FileNode *fn = static_cast<FileNode *>(target);
            std::string absP = this->cmdTree->absPath(target);
            this->linkGraph.detachDocument(fn->getFileId(), target->getName(), absP);
        }

        treeNode *detached = this->cmdTree->detachNode(name, docCount, curr);

        if (detached == nullptr)
        {

            std::cout << "error: " << name << " does not exist\n";

            return;

        }

        std::string originalPath = this->cmdTree->absPath(curr);

        int binId = this->bin->addItem(detached, curr, originalPath, docCount);

        std::string displayName = name;

        if (detached->isFolder())
        {

            displayName += "/";

        }

        std::cout << "moved " << displayName << " to the recycle bin as item " << binId << "\n";

    }


    bool isDescendant(treeNode *ancestor, treeNode *node) const
    {

        if (ancestor == nullptr || node == nullptr)
        {

            return false;

        }

        treeNode *p = node->getParent();

        while (p != nullptr)
        {

            if (p == ancestor)
            {

                return true;

            }

            p = p->getParent();

        }

        return false;

    }


    // bin


    void handleBin(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 1)
        {

            std::cout << "error: usage: bin\n";

            return;

        }

        if (this->bin->getCount() == 0)
        {

            std::cout << "the bin is empty\n";

            return;

        }

        for (int i = 0; i < this->bin->getCount(); i++)
        {

            const BinItem &item = this->bin->getItemAt(i);

            std::string nameDisplay = item.getNode()->getName();

            if (item.getNode()->isFolder())
            {

                nameDisplay += "/";

                std::string docWord = (item.getFilesCount() == 1) ? "document" : "documents";

                std::cout << item.getAssignedBinId() << " " << nameDisplay << " from " << item.getOriginalPath()  << " (" << item.getFilesCount() << " " << docWord << ")\n";

            }
            else
            {

                std::cout << item.getAssignedBinId() << " " << nameDisplay << " from " << item.getOriginalPath() << "\n";

            }

        }

    }


    //restore 


    void handleRestore(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            std::cout << "error: usage: restore <n>\n";

            return;

        }

        std::string idString = tokens[1];

        int binId = 0;

        for (int i = 0; i < static_cast<int>(idString.length()); i++)
        {

            if (idString[i] < '0' || idString[i] > '9')
            {

                std::cout << "error: the bin has no item " << idString << "\n";

                return;

            }

            if (binId > 100000000)
            {

                std::cout << "error: the bin has no item " << idString << "\n"; // caught during tesiting overflow error 

                return;

            }

            binId = binId * 10 + (idString[i] - '0'); // convert to integer simply 

        }


        if (binId <= 0)
        {

            std::cout << "error: the bin has no item " << idString << "\n";

            return;

        }

        int idx = this->bin->findIndex(binId);


        if (idx == -1)
        {

            std::cout << "error: the bin has no item " << binId << "\n";

            return;

        }



          /*
        
        as mentioned

        restore <n> 

        1) re-attaches the item to its original parent
        
        2) if that folder is not available 
        
        ->it goes to / root
        
        3) if the name is taken 
        
        _restored is inserted before the extension (repeated until unique).
        
        4) If /draft.txt had already existed
        
        item 1 would have come back as /draft_restored.txt.


        
        
        */


        BinItem item = this->bin->takeItem(binId);


        
        treeNode *destFolder = nullptr;

        bool folderAvailable = true;


        

        treeNode *byPath = this->cmdTree->resolve(item.getOriginalPath());


        if (byPath != nullptr && byPath->isFolder())
        {


            destFolder = byPath;// re-attaches the item to its original parent

        }

        else
        {

            destFolder = this->cmdTree->getRoot();// it goes to / root

            folderAvailable = false;

           

        }

        
        ExplorerNode *destExp = static_cast<ExplorerNode *>(destFolder);


      


        std::string originalNodeName = item.getNode()->getName();


        std::string finalName = originalNodeName;
        

        bool wasTaken = false;

        while (destExp->findChild(finalName) != nullptr)


        // _restored is inserted before the extension .

        {

            wasTaken = true;

            finalName = this->buildRestoredName(finalName, item.getNode()->isFolder());

        }


        item.getNode()->setName(finalName);

        destExp->addChild(item.getNode());

        item.getNode()->setParent(destExp);

        // heal unresolved links for restored files
        if (!item.getNode()->isFolder())
        {
            FileNode *fn = static_cast<FileNode *>(item.getNode());
            this->linkGraph.healUnresolvedLinks(fn->getFileId(), finalName, destExp, this->cmdTree);
        }


        // confirmation message 


        std::string fullRestoredPath = this->cmdTree->absPath(destExp); // pwd 


        if (fullRestoredPath == "/") // 1st directory after root 
        {

            fullRestoredPath = "/" + finalName; 

        }

        else
        {

            // pre root + / + final_restored.extension format


            fullRestoredPath = fullRestoredPath + "/" + finalName;

        }

        if (folderAvailable && !wasTaken) // folder is there but file is deleted 
        {

            std::cout << "restored " << fullRestoredPath << "\n";

        }

        else if (!folderAvailable && !wasTaken) // both are deleted 
        {

            std::cout << "restored " << fullRestoredPath << " (its folder " << item.getOriginalPath() << " is not available)\n";

        }

        else if (!folderAvailable && wasTaken)// folder is deleted 
        {

            std::cout << "restored " << fullRestoredPath << " (its folder is not available; " << originalNodeName << " was taken)\n";

        }

        else // folder is there but some was placed there 
        {

            std::cout << "restored " << fullRestoredPath << " (" << originalNodeName << " was taken)\n";

        }

    }


    std::string buildRestoredName(const std::string &original, bool isFolder) const
    {

        if (isFolder)
        {

            return original + "_restored";

        }

        int dotIndex = -1;

        for (int i = 0; i < static_cast<int>(original.length()); i++)
        {

            if (original[i] == '.')
            {

                dotIndex = i;

            }

        }

        if (dotIndex <= 0 || dotIndex == static_cast<int>(original.length()) - 1)
        {

            return original + "_restored"; // ignore the dot 

        }

        std::string base = original.substr(0, dotIndex); // substr reeturn that part of string 

        std::string ext = original.substr(dotIndex); // dot index to \n 

        return base + "_restored" + ext;// txt_restored.o kind of way 

    }


    //emptybin 


    void handleEmptyBin(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 1)
        {

            std::cout << "error: usage: emptybin\n";

            return;

        }

        int docsFreed = 0;

        int itemsCount = this->bin->getCount();

        for (int i = 0; i < itemsCount; i++)
        {

            docsFreed += this->cmdTree->countDocuments(this->bin->getItemAt(i).getNode());

        }

        this->bin->emptyBin();

        this->cmdTree->reduceTotalDocuments(docsFreed);

        std::string itemWord = (itemsCount == 1) ? "item" : "items";

        std::string docWord = (docsFreed == 1) ? "document" : "documents";

        std::cout << "emptied the bin: " << itemsCount << " " << itemWord << " deleted permanently, "<< docsFreed << " " << docWord << " freed\n";

    }


    // day 5 link graph handlers

    void handleBacklinks(const DynamicArray<std::string> &tokens)
    {
        if (tokens.getCount() != 1)
        {
            std::cout << "error: usage: backlinks\n";
            return;
        }

        if (this->openedFile == nullptr || this->openedFile->isFolder())
        {
            std::cout << "error: no document is open\n";
            return;
        }

        FileNode *fn = static_cast<FileNode *>(this->openedFile);
        DynamicArray<std::string> bl = this->linkGraph.getBacklinks(fn->getFileId(), this->cmdTree->getCurrentFolder(), this->cmdTree);
        for (int i = 0; i < bl.getCount(); i++)
        {
            std::cout << bl.get(i) << "\n";
        }
    }

    void handleRelated(const DynamicArray<std::string> &tokens)
    {
        if (tokens.getCount() != 2)
        {
            std::cout << "error: usage: related <h>\n";
            return;
        }

        if (this->openedFile == nullptr || this->openedFile->isFolder())
        {
            std::cout << "error: no document is open\n";
            return;
        }

        std::string hStr = tokens[1];
        int maxHops = 0;
        for (int i = 0; i < static_cast<int>(hStr.length()); i++)
        {
            if (hStr[i] < '0' || hStr[i] > '9')
            {
                std::cout << "error: usage: related <h>\n";
                return;
            }
            maxHops = maxHops * 10 + (hStr[i] - '0');
        }

        FileNode *fn = static_cast<FileNode *>(this->openedFile);
        DynamicArray<LinkGraph::RelatedResult> rel = this->linkGraph.getRelated(fn->getFileId(), maxHops, this->cmdTree->getCurrentFolder(), this->cmdTree);
        for (int i = 0; i < rel.getCount(); i++)
        {
            std::cout << rel.get(i).distance << " " << rel.get(i).displayDoc << "\n";
        }
    }

    void handleBroken(const DynamicArray<std::string> &tokens)
    {
        if (tokens.getCount() != 1)
        {
            std::cout << "error: usage: broken\n";
            return;
        }

        DynamicArray<LinkGraph::BrokenLinkInfo> broken = this->linkGraph.getBrokenLinks(this->cmdTree->getCurrentFolder(), this->cmdTree);
        for (int i = 0; i < broken.getCount(); i++)
        {
            std::cout << broken.get(i).sourceDisplay << " -> " << broken.get(i).targetName << " " << broken.get(i).typeStr << "\n";
        }
    }

    void handleOrphans(const DynamicArray<std::string> &tokens)
    {
        if (tokens.getCount() != 1)
        {
            std::cout << "error: usage: orphans\n";
            return;
        }

        DynamicArray<std::string> orphs = this->linkGraph.getOrphans(this->cmdTree->getCurrentFolder(), this->cmdTree);
        for (int i = 0; i < orphs.getCount(); i++)
        {
            std::cout << orphs.get(i) << "\n";
        }
    }


public:

    Interpreter()
    {

        this->cmdTree = new Tree1();


        this->openedFile = nullptr;
        

        this->tick = 0;


        this->isEchoCommand = false;


        this->bin = new RecycleBin();

    }


    ~Interpreter()
    {

        if (this->cmdTree != nullptr)
        {

            delete this->cmdTree;


            this->cmdTree = nullptr;

            
        }
        

        this->openedFile = nullptr;


        if (this->bin != nullptr)
        {

            delete this->bin;


            this->bin = nullptr;

        }

    }

    // Getters 


    Tree1 *getTree() const
    {

        return this->cmdTree;

    }

    LinkGraph &getLinkGraph()
    {
        return this->linkGraph;
    }

    const LinkGraph &getLinkGraph() const
    {
        return this->linkGraph;
    }


    treeNode *getOpenedFile() const
    {

        return this->openedFile;

    }

    int getTick() const
    {

        return this->tick;

    }


    bool getEchoCommand() const
    {

        return this->isEchoCommand;

    }

    RecycleBin *getBin() const
    {

        return this->bin;

    }

    // Setters


    void setEchoCommand(bool echo)
    {
        this->isEchoCommand = echo;
    }

    // Breadcrumb + " $ " as per documentation eg root $

    std::string getPrompt() const
    {

        return this->cmdTree->getBreadcrumb(this->openedFile) + " $ ";

    }

    


    bool executeLine(const std::string &line)
    {

        // skip white space


        if (this->isBlankLine(line) || this->isCommentLine(line))
        {

            return true;

        }

        // update ticks 

        this->tick++;

        

        // for the echo command 

        if (this->isEchoCommand)
        {

            std::cout << this->getPrompt() << line << "\n";

        }

       
        // tokenization

        DynamicArray<std::string> tokens = this->tokenize(line);

        if (tokens.getCount() == 0)
        {

            return true;

        }


        std::string triggerCommand = tokens[0];

        // calling 


        if (triggerCommand == "pwd")
        {

            this->handlePwd(tokens);

        }

        else if (triggerCommand == "cd")
        {

            this->handleCd(tokens);

        }


        else if (triggerCommand == "mkdir")
        {

            this->handleMkdir(tokens);

        }

        else if (triggerCommand == "new")
        {

            this->handleNew(tokens);

        }

        else if (triggerCommand == "open")
        {

            this->handleOpen(tokens);

        }

        else if (triggerCommand == "props")
        {

            this->handleProps(tokens);

        }

        else if (triggerCommand == "star")
        {

            this->handleStar(tokens);

        }

        else if (triggerCommand == "unstar")
        {

            this->handleUnstar(tokens);

        }

        else if (triggerCommand == "ls")
        {

            this->handleLs(tokens);

        }

        else if (triggerCommand == "rm")
        {

            this->handleRm(tokens);

        }

        else if (triggerCommand == "bin")
        {

            this->handleBin(tokens);

        }

        else if (triggerCommand == "restore")
        {

            this->handleRestore(tokens);

        }

        else if (triggerCommand == "emptybin")
        {

            this->handleEmptyBin(tokens);

        }

        else if (triggerCommand == "backlinks")
        {

            this->handleBacklinks(tokens);

        }

        else if (triggerCommand == "related")
        {

            this->handleRelated(tokens);

        }

        else if (triggerCommand == "broken")
        {

            this->handleBroken(tokens);

        }

        else if (triggerCommand == "orphans")
        {

            this->handleOrphans(tokens);

        }

        else if (triggerCommand == "exit")
        {

            return false; 

        }

        else
        {

            std::cout << "error: unknown command \"" << triggerCommand << "\"\n";
            
        }

        return true;
    }
};
