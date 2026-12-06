#pragma once
#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../explorer/NthtreeArrayNode.h"
#include "../explorer/fileNode.h"
#include "../explorer/explorerNode.h"
#include "../explorer/tree1.h"
#include "../explorer/recycleBin.h"
#include "../graph/linkGraph.h"
#include "../graph/embedGraph.h"

class Interpreter
{

private:

    Tree1 *cmdTree;

    treeNode *openedFile;

    int tick;

    bool isEchoCommand; // for automated tasks

    RecycleBin *bin;

    LinkGraph linkGraph;

    EmbedGraph embedGraph;

    // helpers

    /*

    index am treating following as white spaces

    1) \n -> new line ( normally ignored by get line but for the safety measure index added that check )
    2) " "-> real spaces
    3) \r -> moving to the start of the line aka left indexing
    4) \t -> for tab spaces of round about 4-8 spaces

    AND WHITE SPACES ARE IGNORED DURING THE TOKKENIZATION

    */

    DynamicArray<string> tokenize(const string &line) const
    {

        DynamicArray<string> tokens;

        string currentToken = "";

        for (int index = 0; index < static_cast<int>(line.length()); index++)
        {

            char currentCharacter = line[index];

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

    bool isBlankLine(const string &line) const
    {

        for (int index = 0; index < static_cast<int>(line.length()); index++)
        {

            if (line[index] != ' ' && line[index] != '\t' && line[index] != '\r' && line[index] != '\n')
            {

                return false;

            }

        }

        return true;

    }

    bool isCommentLine(const string &line) const
    {

        for (int index = 0; index < static_cast<int>(line.length()); index++)
        {

            if (line[index] == ' ' || line[index] == '\t' || line[index] == '\r' || line[index] == '\n')
            {

                continue;

            }

            return line[index] == '#';

        }

        return false;

    }

    //command handlers (Internal implementation details - hidden from outside)

    void handlePwd(const DynamicArray<string> &tokens)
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

            cout << "error: usage: pwd\n";

            return;

        }

        cout << this->cmdTree->absPath(this->cmdTree->getCurrentFolder()) << "\n";

        // absolute path is like pwd aka path working directory

    }

    void handleCd(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            cout << "error: usage: cd <path>\n";

            return;

        }

        string path = tokens[1];

        // for ..

        if (this->cmdTree->getCurrentFolder() == this->cmdTree->getRoot() && path == "..")
        {

            cout << "error: already at the root\n"; // you can't move further up from root

            return;

        }

        treeNode *target = this->cmdTree->resolve(path);

        if (target == nullptr)
        {

            cout << "error: " << path << " does not exist\n";

            return;

        }

        if (!target->isFolder())
        {

            cout << "error: " << target->getName() << " is not a folder\n";

            return;

        }

        //  cd closes the current document

        this->cmdTree->setCurrentFolder(target);
        this->openedFile = nullptr;

    }

    // create one folder

    void handleMkdir(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            cout << "error: usage: mkdir <name>\n";

            return;

        }

        string name = tokens[1]; // for 0 its mkdir and for 1 its simply name

        if (!this->cmdTree->isValidName(name))
        {

            cout << "error: invalid name \"" << name << "\"\n";

            return;

        }

        if (this->cmdTree->findNode(name) != nullptr)
        {

            cout << "error: " << name << " already exists in " << this->cmdTree->absPath(this->cmdTree->getCurrentFolder()) << "\n";

            return;

        }

        this->cmdTree->insertFolder(name); // simply insert if file name is correct and not existed only

    }

    // add file

    void handleNew(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            cout << "error: usage: new <name>\n";

            return;

        }

        string name = tokens[1];

        if (!this->cmdTree->isValidName(name))
        {

            cout << "error: invalid name \"" << name << "\"\n";

            return;

        }

        if (this->cmdTree->getTotalDocuments() >= 50)
        {

            cout << "error: limit of 50 documents reached\n";

            return;

        }

        if (this->cmdTree->findNode(name) != nullptr)
        {

            cout << "error: " << name << " already exists in "<< this->cmdTree->absPath(this->cmdTree->getCurrentFolder()) << "\n";

            return;

        }

        int fileId = this->cmdTree->getNextFileId();

        this->cmdTree->insertFile(name, this->tick);

        // heal any unresolved links pointing to this newly created file
        this->linkGraph.healUnresolvedLinks(fileId, this->cmdTree);
        this->embedGraph.healUnresolvedEmbeds(fileId, this->cmdTree);

        cout << "created " << name << " (F" << fileId << ")\n";

    }

    // opens file in directory

    void handleOpen(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            cout << "error: usage: open <name>\n";

            return;

        }

        string name = tokens[1];

        treeNode *target = this->cmdTree->resolve(name);

        if (target == nullptr)
        {

            cout << "error: " << name << " does not exist\n";

            return;

        }

        if (target->isFolder())
        {

            cout << "error: " << target->getName() << " is a folder, not a document\n";

            return;

        }

        this->openedFile = target;

    }

    // props<name>

    void handleProps(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            //props with missing or extra arguments

            cout << "error: usage: props <name>\n";

            return;

        }

        string name = tokens[1];

        treeNode *target = this->cmdTree->resolve(name);

        if (target == nullptr)
        {

            cout << "error: " << name << " does not exist\n";

            return;

        }

        if (target->isFolder())
        {

            // Only files have properties as folder have no size

            cout << "error: only files have properties\n";

            return;

        }

        FileNode *file = static_cast<FileNode *>(target);

        string extension = file->getExtension();

        cout << "name: " << file->getName() << "\n";

        cout << "extension: " << (extension.empty() ? "" : "." + extension) << "\n";

        cout << "lines: " << file->getLineCount() << "\n";

        cout << "size: " << file->getSize() << " bytes\n";

        cout << "last modified: t=" << file->getLastModifiedTick() << "\n";

        cout << "starred: " << (file->isStarred() ? "yes" : "no") << "\n";

    }

    // star<name> for listing

    void handleStar(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            // Wrong arguments

            cout << "error: usage: star <name>\n";

            return;

        }

        string name = tokens[1];

        treeNode *target = this->cmdTree->resolve(name);

        if (target == nullptr)
        {

            cout << "error: " << name << " does not exist\n";

            return;

        }

        if (target->isFolder())
        {

            cout << "error: only files can be starred\n";

            return;

        }

        FileNode *file = static_cast<FileNode *>(target);

        if (file->isStarred())
        {

            cout << "error: " << name << " is already starred\n";

            return;

        }

        file->setStarred(true);

    }

    //unstar <name>

    void handleUnstar(const DynamicArray<string> &tokens)
    {

        // same as star just do false

        if (tokens.getCount() != 2)
        {

            cout << "error: usage: unstar <name>\n";

            return;

        }

        string name = tokens[1];

        treeNode *target = this->cmdTree->resolve(name);

        if (target == nullptr)
        {

            cout << "error: " << name << " does not exist\n";

            return;

        }

        if (target->isFolder())
        {

            cout << "error: only files can be starred\n";

            return;

        }

        FileNode *file = static_cast<FileNode *>(target);

        if (!file->isStarred())
        {

            cout << "error: " << name << " is not starred\n";

            return;

        }

        file->setStarred(false);

    }

    //  ls [name|modified|size|ext] [asc|desc]

    // here we have 3 counts

    // 1) ls

    // 2) [name|modified|size|ext]

    // 3) [asc|desc]

    void handleLs(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() > 3)
        {

            //if  greater then 3

            // if 1 then ls  sortKey = "name" and sortDir = "asc"

            // if 2 then ls src sortKey = "size" and sortDir = "asc"

            // if 3 then ls src and des non default values

            cout << "error: usage: ls [name|modified|size|ext] [asc|desc]\n";

            return;

        }

        string sortKey = "name";

        string sortDir = "asc";

        if (tokens.getCount() >= 2)
        {

            // all are there

            sortKey = tokens[1];

            if (sortKey != "name" && sortKey != "modified" && sortKey != "size" && sortKey != "ext")
            {

                // all 4 merge sort cases that are not mentioned if

                cout << "error: usage: ls [name|modified|size|ext] [asc|desc]\n";

                return;

            }

        }

        if (tokens.getCount() == 3)
        {

            // it has extension

            sortDir = tokens[2];

            if (sortDir != "asc" && sortDir != "desc")
            {

                cout << "error: usage: ls [name|modified|size|ext] [asc|desc]\n";

                return;

            }

        }

        bool asc = (sortDir == "asc");

        treeNode *currentFolderNode = this->cmdTree->getCurrentFolder();

        if (currentFolderNode == nullptr || !currentFolderNode->isFolder())
        {

            return;

        }

        ExplorerNode *folder = static_cast<ExplorerNode *>(currentFolderNode);

        DynamicArray<treeNode *> &children = folder->getChildren();

        DynamicArray<string> starredFiles;

        DynamicArray<int> starredSizes;

        DynamicArray<string> folderNames;

        DynamicArray<string> unstarredFiles;

        DynamicArray<int> unstarredSizes;

        for (int index = 0; index < children.getCount(); index++)
        {

            treeNode *childNode = children[index];

            // push the folder to the folder names array 1

            if (childNode->isFolder())
            {

                folderNames.push(childNode->getName());

            }

            else
            {

                // push the file in either starrted or unstarred one

                FileNode *fileNode = static_cast<FileNode *>(childNode);

                int metricValue = (sortKey == "size") ? fileNode->getSize() : fileNode->getLastModifiedTick();

                if (fileNode->isStarred())
                {

                    starredFiles.push(fileNode->getName());

                    starredSizes.push(metricValue);

                }

                else
                {

                    unstarredFiles.push(fileNode->getName());

                    unstarredSizes.push(metricValue);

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

        for (int index = 0; index < starredFiles.getCount(); index++)
        {

            treeNode *node = folder->findChild(starredFiles[index]);

            if (node != nullptr && !node->isFolder())
            {

                FileNode *currentFileNode = static_cast<FileNode *>(node);

                if (currentFileNode->getLineCount() > 0 || currentFileNode->getSize() > 0)
                {

                    cout << "* " << currentFileNode->getName() << " " << currentFileNode->getLineCount() << " lines " << currentFileNode->getSize() << " B t=" << currentFileNode->getLastModifiedTick() << "\n";

                }

                else
                {

                    cout << "* " << currentFileNode->getName() << "\n";

                }

            }

        }

         // then comes folder

        for (int index = 0; index < folderNames.getCount(); index++)
        {

            cout << folderNames[index] << "/\n";

        }

        // then finally comes un starred files

        for (int index = 0; index < unstarredFiles.getCount(); index++)
        {

            treeNode *node = folder->findChild(unstarredFiles[index]);

            if (node != nullptr && !node->isFolder())
            {

                FileNode *currentFileNode = static_cast<FileNode *>(node);

                if (currentFileNode->getLineCount() > 0 || currentFileNode->getSize() > 0)
                {

                    cout << currentFileNode->getName() << " " << currentFileNode->getLineCount() << " lines " << currentFileNode->getSize() << " B t=" << currentFileNode->getLastModifiedTick() << "\n";

                }

                else
                {

                    cout << currentFileNode->getName() << "\n";

                }

            }

        }

    }

    // rm <name>

    void handleRm(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            cout << "error: usage: rm <name>\n";

            return;

        }

        string name = tokens[1];

        treeNode *currentFolderNode = this->cmdTree->getCurrentFolder();

        if (currentFolderNode == nullptr || !currentFolderNode->isFolder())
        {

            return;

        }

        treeNode *target = this->cmdTree->findNode(name);

        if (target == nullptr)
        {

            cout << "error: " << name << " does not exist\n";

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

        // detach from link graph before moving to bin (handles both single files and folder subtrees)
        this->linkGraph.detachSubtree(target, this->cmdTree);

        treeNode *detached = this->cmdTree->detachNode(name, docCount, currentFolderNode);

        if (detached == nullptr)
        {

            cout << "error: " << name << " does not exist\n";

            return;

        }

        string originalPath = this->cmdTree->absPath(currentFolderNode);

        int binId = this->bin->addItem(detached, currentFolderNode, originalPath, docCount);

        string displayName = name;

        if (detached->isFolder())
        {

            displayName += "/";

        }

        cout << "moved " << displayName << " to the recycle bin as item " << binId << "\n";

    }

    bool isDescendant(treeNode *ancestor, treeNode *node) const
    {

        if (ancestor == nullptr || node == nullptr)
        {

            return false;

        }

        treeNode *ancestorCursor = node->getParent();

        while (ancestorCursor != nullptr)
        {

            if (ancestorCursor == ancestor)
            {

                return true;

            }

            ancestorCursor = ancestorCursor->getParent();

        }

        return false;

    }

    // bin

    void handleBin(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() != 1)
        {

            cout << "error: usage: bin\n";

            return;

        }

        if (this->bin->getCount() == 0)
        {

            cout << "the bin is empty\n";

            return;

        }

        for (int index = 0; index < this->bin->getCount(); index++)
        {

            const BinItem &item = this->bin->getItemAt(index);

            string nameDisplay = item.getNode()->getName();

            if (item.getNode()->isFolder())
            {

                nameDisplay += "/";

                string docWord = (item.getFilesCount() == 1) ? "document" : "documents";

                cout << item.getAssignedBinId() << " " << nameDisplay << " from " << item.getOriginalPath()  << " (" << item.getFilesCount() << " " << docWord << ")\n";

            }
            else
            {

                cout << item.getAssignedBinId() << " " << nameDisplay << " from " << item.getOriginalPath() << "\n";

            }

        }

    }

    //restore

    void handleRestore(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            cout << "error: usage: restore <n>\n";

            return;

        }

        string idString = tokens[1];

        int binId = 0;

        for (int index = 0; index < static_cast<int>(idString.length()); index++)
        {

            if (idString[index] < '0' || idString[index] > '9')
            {

                cout << "error: the bin has no item " << idString << "\n";

                return;

            }

            if (binId > 100000000)
            {

                cout << "error: the bin has no item " << idString << "\n"; // caught during tesiting overflow error

                return;

            }

            binId = binId * 10 + (idString[index] - '0'); // convert to integer simply

        }

        if (binId <= 0)
        {

            cout << "error: the bin has no item " << idString << "\n";

            return;

        }

        int foundIndex = this->bin->findIndex(binId);

        if (foundIndex == -1)
        {

            cout << "error: the bin has no item " << binId << "\n";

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

        string originalNodeName = item.getNode()->getName();

        string finalName = originalNodeName;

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

        this->cmdTree->registerSubtreePaths(item.getNode());

        // heal unresolved links for restored files or folder subtrees
        this->linkGraph.healSubtree(item.getNode(), this->cmdTree);

        // confirmation message

        string fullRestoredPath = this->cmdTree->absPath(destExp); // pwd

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

            cout << "restored " << fullRestoredPath << "\n";

        }

        else if (!folderAvailable && !wasTaken) // both are deleted
        {

            cout << "restored " << fullRestoredPath << " (its folder " << item.getOriginalPath() << " is not available)\n";

        }

        else if (!folderAvailable && wasTaken)// folder is deleted
        {

            cout << "restored " << fullRestoredPath << " (its folder is not available; " << originalNodeName << " was taken)\n";

        }

        else // folder is there but some was placed there
        {

            cout << "restored " << fullRestoredPath << " (" << originalNodeName << " was taken)\n";

        }

    }

    string buildRestoredName(const string &original, bool isFolder) const
    {

        if (isFolder)
        {

            return original + "_restored";

        }

        int dotIndex = -1;

        for (int index = 0; index < static_cast<int>(original.length()); index++)
        {

            if (original[index] == '.')
            {

                dotIndex = index;

            }

        }

        if (dotIndex <= 0 || dotIndex == static_cast<int>(original.length()) - 1)
        {

            return original + "_restored"; // ignore the dot

        }

        string base = original.substr(0, dotIndex); // substr reeturn that part of string

        string extension = original.substr(dotIndex); // dot index to \n

        return base + "_restored" + extension;// txt_restored.o kind of way

    }

    //emptybin

    void handleEmptyBin(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() != 1)
        {

            cout << "error: usage: emptybin\n";

            return;

        }

        int docsFreed = 0;

        int itemsCount = this->bin->getCount();

        for (int index = 0; index < itemsCount; index++)
        {

            docsFreed += this->cmdTree->countDocuments(this->bin->getItemAt(index).getNode());

        }

        this->bin->emptyBin();

        this->cmdTree->reduceTotalDocuments(docsFreed);

        string itemWord = (itemsCount == 1) ? "item" : "items";

        string docWord = (docsFreed == 1) ? "document" : "documents";

        cout << "emptied the bin: " << itemsCount << " " << itemWord << " deleted permanently, "<< docsFreed << " " << docWord << " freed\n";

    }

    // link graph command handlers

    void handleBacklinks(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() != 1)
        {

            cout << "error: usage: backlinks\n";
            return;

        }

        if (this->openedFile == nullptr || this->openedFile->isFolder())
        {

            cout << "error: no document is open\n";
            return;

        }

        FileNode *fileNode = static_cast<FileNode *>(this->openedFile);
        DynamicArray<string> backlinkEntries = this->linkGraph.getBacklinks(fileNode->getFileId(), this->cmdTree->getCurrentFolder(), this->cmdTree);
        for (int index = 0; index < backlinkEntries.getCount(); index++)
        {

            cout << backlinkEntries.get(index) << "\n";

        }

    }

    void handleRelated(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            cout << "error: usage: related <h>\n";
            return;

        }

        if (this->openedFile == nullptr || this->openedFile->isFolder())
        {

            cout << "error: no document is open\n";
            return;

        }

        string hopsText = tokens[1];
        int maxHops = 0;
        for (int index = 0; index < static_cast<int>(hopsText.length()); index++)
        {

            if (hopsText[index] < '0' || hopsText[index] > '9')
            {

                cout << "error: usage: related <h>\n";
                return;

            }
            if (maxHops < 1000000)
            {

                maxHops = maxHops * 10 + (hopsText[index] - '0');

            }

        }

        FileNode *fileNode = static_cast<FileNode *>(this->openedFile);
        DynamicArray<RelatedResult> relatedEntries = this->linkGraph.getRelated(fileNode->getFileId(), maxHops, this->cmdTree->getCurrentFolder(), this->cmdTree);
        for (int index = 0; index < relatedEntries.getCount(); index++)
        {

            cout << relatedEntries.get(index).getDistance() << " " << relatedEntries.get(index).getDisplayDoc() << "\n";

        }

    }

    void handleBroken(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() != 1)
        {

            cout << "error: usage: broken\n";
            return;

        }

        DynamicArray<BrokenLinkInfo> broken = this->linkGraph.getBrokenLinks(this->cmdTree->getCurrentFolder(), this->cmdTree);
        DynamicArray<BrokenLinkInfo> brokenEmbeds = this->embedGraph.getBrokenEmbeds(this->cmdTree->getCurrentFolder(), this->cmdTree);

        for (int index = 0; index < brokenEmbeds.getCount(); index++)
        {

            broken.push(brokenEmbeds.get(index));

        }

        for (int index = 1; index < broken.getCount(); index++)
        {

            BrokenLinkInfo key = broken.get(index);
            int innerIndex = index - 1;
            while (innerIndex >= 0 && broken.get(innerIndex).getSourceFileId() > key.getSourceFileId())
            {

                broken.setData(innerIndex + 1, broken.get(innerIndex));
                innerIndex--;

            }
            broken.setData(innerIndex + 1, key);

        }

        for (int index = 0; index < broken.getCount(); index++)
        {

            cout << broken.get(index).getSourceDisplay() << " -> " << broken.get(index).getTargetName() << " " << broken.get(index).getTypeStr() << "\n";

        }

    }

    void handleOrphans(const DynamicArray<string> &tokens)
    {

        if (tokens.getCount() != 1)
        {

            cout << "error: usage: orphans\n";
            return;

        }

        DynamicArray<string> orphanDocuments = this->linkGraph.getOrphans(this->cmdTree->getCurrentFolder(), this->cmdTree);
        for (int index = 0; index < orphanDocuments.getCount(); index++)
        {

            cout << orphanDocuments.get(index) << "\n";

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

    EmbedGraph &getEmbedGraph()
    {

        return this->embedGraph;

    }

    const EmbedGraph &getEmbedGraph() const
    {

        return this->embedGraph;

    }

    treeNode *getOpenedFile() const
    {

        return this->openedFile;

    }

    void runEmptyBinDirect()
    {

        DynamicArray<string> tokens;
        tokens.push("emptybin");
        this->handleEmptyBin(tokens);

    }

    int getTick() const
    {

        return this->tick;

    }

    void advanceTick()
    {

        this->tick++;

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

    string getPrompt() const
    {

        return this->cmdTree->getBreadcrumb(this->openedFile) + " $ ";

    }

    bool executeLine(const string &line)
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

            cout << this->getPrompt() << line << "\n";

        }

        // tokenization

        DynamicArray<string> tokens = this->tokenize(line);

        if (tokens.getCount() == 0)
        {

            return true;

        }

        string triggerCommand = tokens[0];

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

            cout << "error: unknown command \"" << triggerCommand << "\"\n";

        }

        return true;

    }

};
