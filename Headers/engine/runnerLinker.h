#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../dataStructures/hashMap.h"
#include "../dataStructures/hashSet.h"
#include "../dataStructures/tokenizer.h"
#include "../dataStructures/bPlusTree.h"
#include "../dataStructures/minHeap.h"
#include "../document/avl.h"
#include "../document/operation.h"
#include "../document/applyOperation.h"
#include "../commit/commitHistory.h"
#include "../commit/mergeReplay.h"
#include "../engine/similarityEngine.h"
#include "../engine/blocklist.h"
#include "../core/invariantChecker.h"
#include "../core/fuzzer.h"
#include "Interpreter.h"

class RunnerLinker
{

private:

    Interpreter interpreter;

    HashMap<unsigned long long, AVLTree *> documents;

    BPlusTree<string, Posting> searchIndex;

    CommitHistory commitHistory;

    InvariantChecker invariantChecker;

    SimilarityEngine similarityEngine;

    Blocklist blocklist;

    Fuzzer fuzzer;

    DynamicArray<string> splitArguments(const string &line) const
    {

        DynamicArray<string> tokens;

        int index = 0;

        int lineLength = static_cast<int>(line.length());

        while (index < lineLength)
        {

            while (index < lineLength && (line[index] == ' ' || line[index] == '\t' || line[index] == '\r'))
            {

                index++;

            }

            if (index >= lineLength)
            {

                break;

            }

            if (line[index] == '"')
            {

                index++;

                string quoted = "";

                while (index < lineLength && line[index] != '"')
                {

                    if (line[index] == '\\' && index + 1 < lineLength && line[index + 1] == '"')
                    {

                        quoted += '"';

                        index += 2;

                        continue;

                    }

                    quoted += line[index];

                    index++;

                }

                tokens.push(quoted);

                if (index < lineLength && line[index] == '"')
                {

                    index++;

                }

            }
            else
            {

                int start = index;

                while (index < lineLength && line[index] != ' ' && line[index] != '\t' && line[index] != '\r')
                {

                    index++;

                }

                tokens.push(line.substr(start, index - start));

            }

        }

        return tokens;

    }

    bool parsePositiveInteger(const string &stackIndex, int &outputValue) const
    {

        if (stackIndex.empty())
        {

            return false;

        }

        long long parsedValue = 0;

        for (int index = 0; index < static_cast<int>(stackIndex.length()); index++)
        {

            if (stackIndex[index] < '0' || stackIndex[index] > '9')
            {

                return false;

            }

            parsedValue = parsedValue * 10 + (stackIndex[index] - '0');

            if (parsedValue > 1000000)
            {

                return false;

            }

        }

        outputValue = static_cast<int>(parsedValue);

        return true;

    }

    bool parseCommitId(const string &token, int &outputCommitId) const
    {

        if (token.length() < 2 || token[0] != 'c')
        {

            return false;

        }

        return this->parsePositiveInteger(token.substr(1), outputCommitId) && outputCommitId >= 1;

    }

    AVLTree *getOrCreateDocument(unsigned long long fileId)
    {

        AVLTree **existing = this->documents.find(fileId);

        if (existing != nullptr)
        {

            return *existing;

        }

        AVLTree *document = new AVLTree();

        this->documents.insert(fileId, document);

        return document;

    }

    void indexLineTokens(unsigned long long fileId, unsigned long long lineId, const string &text)
    {

        DynamicArray<string> words;

        Tokenizer().tokenize(text, words);

        for (int index = 0; index < words.size(); index++)
        {

            this->searchIndex.insert(words[index], Posting(fileId, lineId));

        }

    }

    void applyIndexOps(unsigned long long fileId, const DynamicArray<Operation> &operations)
    {

        for (int opIndex = 0; opIndex < operations.size(); opIndex++)
        {

            const Operation &operation = operations[opIndex];
            unsigned long long lineId = operation.getLineID();

            if (operation.getType() == InsertLine)
            {

                DynamicArray<string> newWords;
                Tokenizer().tokenize(operation.getNewText(), newWords);
                HashSet<string> distinctNew;

                for (int wordIndex = 0; wordIndex < newWords.size(); wordIndex++)
                {

                    if (!distinctNew.contains(newWords[wordIndex]))
                    {

                        distinctNew.insert(newWords[wordIndex]);
                        this->searchIndex.insert(newWords[wordIndex], Posting(fileId, lineId));

                    }

                }

            }
            else if (operation.getType() == DeleteLine)
            {

                DynamicArray<string> oldWords;
                Tokenizer().tokenize(operation.getOldText(), oldWords);
                HashSet<string> distinctOld;

                for (int wordIndex = 0; wordIndex < oldWords.size(); wordIndex++)
                {

                    if (!distinctOld.contains(oldWords[wordIndex]))
                    {

                        distinctOld.insert(oldWords[wordIndex]);
                        this->searchIndex.removePosting(oldWords[wordIndex], Posting(fileId, lineId));

                    }

                }

            }
            else if (operation.getType() == EditLine)
            {

                DynamicArray<string> oldWords;
                DynamicArray<string> newWords;
                Tokenizer().tokenize(operation.getOldText(), oldWords);
                Tokenizer().tokenize(operation.getNewText(), newWords);

                HashSet<string> oldSet;
                HashSet<string> newSet;

                for (int wordIndex = 0; wordIndex < oldWords.size(); wordIndex++)
                {

                    oldSet.insert(oldWords[wordIndex]);

                }

                for (int wordIndex = 0; wordIndex < newWords.size(); wordIndex++)
                {

                    newSet.insert(newWords[wordIndex]);

                }

                for (int wordIndex = 0; wordIndex < oldWords.size(); wordIndex++)
                {

                    if (!newSet.contains(oldWords[wordIndex]))
                    {

                        this->searchIndex.removePosting(oldWords[wordIndex], Posting(fileId, lineId));

                    }

                }

                for (int wordIndex = 0; wordIndex < newWords.size(); wordIndex++)
                {

                    if (!oldSet.contains(newWords[wordIndex]))
                    {

                        this->searchIndex.insert(newWords[wordIndex], Posting(fileId, lineId));

                    }

                }

            }

        }

    }

    void collectLiveFiles(treeNode *node, DynamicArray<FileNode *> &liveFiles) const
    {

        if (node == nullptr)
        {

            return;

        }

        if (!node->isFolder())
        {

            liveFiles.push(static_cast<FileNode *>(node));

            return;

        }

        ExplorerNode *folder = static_cast<ExplorerNode *>(node);

        const DynamicArray<treeNode *> &children = folder->getChildren();

        for (int index = 0; index < children.getCount(); index++)
        {

            this->collectLiveFiles(children.get(index), liveFiles);

        }

    }

    treeNode *findLiveFileById(treeNode *node, unsigned long long fileId) const
    {

        if (node == nullptr)
        {

            return nullptr;

        }

        if (!node->isFolder())
        {

            FileNode *openFileNode = static_cast<FileNode *>(node);

            return (static_cast<unsigned long long>(openFileNode->getFileId()) == fileId) ? node : nullptr;

        }

        ExplorerNode *folder = static_cast<ExplorerNode *>(node);

        const DynamicArray<treeNode *> &children = folder->getChildren();

        for (int index = 0; index < children.getCount(); index++)
        {

            treeNode *found = this->findLiveFileById(children.get(index), fileId);

            if (found != nullptr)
            {

                return found;

            }

        }

        return nullptr;

    }

    void applyLinkOps(FileNode *openFileNode, const DynamicArray<Operation> &operations)
    {

        if (openFileNode == nullptr)
        {

            return;

        }

        treeNode *sourceFolder = openFileNode->getParent();

        for (int operationIndex = 0; operationIndex < operations.size(); operationIndex++)
        {

            DynamicArray<string> oldLinks;

            DynamicArray<string> newLinks;

            this->interpreter.getLinkGraph().parseWikiLinks(operations[operationIndex].getOldText(), oldLinks);

            this->interpreter.getLinkGraph().parseWikiLinks(operations[operationIndex].getNewText(), newLinks);

            for (int indentIndex = 0; indentIndex < oldLinks.getCount(); indentIndex++)
            {

                this->interpreter.getLinkGraph().removeLink(openFileNode->getFileId(), oldLinks.get(indentIndex), sourceFolder, this->interpreter.getTree());

            }

            for (int indentIndex = 0; indentIndex < newLinks.getCount(); indentIndex++)
            {

                this->interpreter.getLinkGraph().addLink(openFileNode->getFileId(), newLinks.get(indentIndex), sourceFolder, this->interpreter.getTree());

            }

        }

    }

    bool hasUnclosedQuote(const string &line) const
    {

        bool inQuote = false;

        int lineLength = static_cast<int>(line.length());

        for (int index = 0; index < lineLength; index++)
        {

            if (inQuote && line[index] == '\\' && index + 1 < lineLength && line[index + 1] == '"')
            {

                index++;

                continue;

            }

            if (line[index] == '"')
            {

                inQuote = !inQuote;

            }

        }

        return inQuote;

    }

    bool isTextArgumentQuoted(const string &line, int prefixTokenCount) const
    {

        int lineLength = static_cast<int>(line.length());

        int index = 0;

        for (int token = 0; token < prefixTokenCount; token++)
        {

            while (index < lineLength && (line[index] == ' ' || line[index] == '\t'))
            {

                index++;

            }

            if (index >= lineLength)
            {

                return false;

            }

            while (index < lineLength && line[index] != ' ' && line[index] != '\t')
            {

                index++;

            }

        }

        while (index < lineLength && (line[index] == ' ' || line[index] == '\t'))
        {

            index++;

        }

        if (index >= lineLength || line[index] != '"')
        {

            return false;

        }

        index++;

        while (index < lineLength)
        {

            if (line[index] == '\\' && index + 1 < lineLength && line[index + 1] == '"')
            {

                index += 2;

                continue;

            }

            if (line[index] == '"')
            {

                index++;

                while (index < lineLength && (line[index] == ' ' || line[index] == '\t' || line[index] == '\r'))
                {

                    index++;

                }

                return index == lineLength;

            }

            index++;

        }

        return false;

    }

    void syncFileStats(FileNode *openFileNode, AVLTree *document, int saveTick = -1) const
    {

        if (openFileNode == nullptr || document == nullptr)
        {

            return;

        }

        int lineCount = document->getLineCount();

        int sumBytes = 0;

        for (int index = 1; index <= lineCount; index++)
        {

            linenode *currentLineNode = document->getline(index);

            if (currentLineNode != nullptr)
            {

                sumBytes += static_cast<int>(currentLineNode->getText().length());

            }

        }

        openFileNode->updateContentStats(sumBytes, lineCount, saveTick);

    }

    bool findStagedFileInSubtree(treeNode *node, string &stagedNameOut)
    {

        if (node == nullptr)
        {

            return false;

        }

        if (!node->isFolder())
        {

            FileNode *openFileNode = static_cast<FileNode *>(node);

            AVLTree **documentPointer = this->documents.find(static_cast<unsigned long long>(openFileNode->getFileId()));

            if (documentPointer != nullptr && *documentPointer != nullptr && (*documentPointer)->getStagedCount() > 0)
            {

                stagedNameOut = openFileNode->getName();

                return true;

            }

            return false;

        }

        ExplorerNode *folder = static_cast<ExplorerNode *>(node);

        const DynamicArray<treeNode *> &children = folder->getChildren();

        for (int index = 0; index < children.getCount(); index++)
        {

            if (this->findStagedFileInSubtree(children.get(index), stagedNameOut))
            {

                return true;

            }

        }

        return false;

    }

    FileNode *requireOpenDocument() const
    {

        treeNode *opened = this->interpreter.getOpenedFile();

        if (opened == nullptr || opened->isFolder())
        {

            cout << "error: no document is open\n";

            return nullptr;

        }

        return static_cast<FileNode *>(opened);

    }

public:

    RunnerLinker()
    {

    }

    ~RunnerLinker()
    {

        DynamicArray<unsigned long long> keys;

        this->documents.getKeys(keys);

        for (int index = 0; index < keys.size(); index++)
        {

            AVLTree **documentPointer = this->documents.find(keys[index]);

            if (documentPointer != nullptr && *documentPointer != nullptr)
            {

                delete *documentPointer;

            }

        }

        this->documents.clear();

    }

    RunnerLinker(const RunnerLinker &) = delete;

    RunnerLinker &operator=(const RunnerLinker &) = delete;

    Interpreter &getInterpreter()
    {

        return this->interpreter;

    }

    CommitHistory &getCommitHistory()
    {

        return this->commitHistory;

    }

    BPlusTree<string, Posting> &getSearchIndex()
    {

        return this->searchIndex;

    }

    string getPrompt() const
    {

        return this->interpreter.getPrompt();

    }

    bool isBlankOrComment(const string &line) const
    {

        int index = 0;

        int lineLength = static_cast<int>(line.length());

        while (index < lineLength && (line[index] == ' ' || line[index] == '\t' || line[index] == '\r'))
        {

            index++;

        }

        return (index >= lineLength || line[index] == '#');

    }

    string getFirstWord(const string &line) const
    {

        int index = 0;

        int lineLength = static_cast<int>(line.length());

        while (index < lineLength && (line[index] == ' ' || line[index] == '\t' || line[index] == '\r'))
        {

            index++;

        }

        int start = index;

        while (index < lineLength && line[index] != ' ' && line[index] != '\t' && line[index] != '\r')
        {

            index++;

        }

        return line.substr(start, index - start);

    }

    void echoIfEnabled(const string &line) const
    {

        if (this->interpreter.getEchoCommand())
        {

            cout << this->interpreter.getPrompt() << line << "\n";

        }

    }

    void advanceTick()
    {

        this->interpreter.advanceTick();

    }

    bool executeExplorerCommand(const string &line)
    {

        DynamicArray<string> arguments = this->splitArguments(line);

        if (arguments.size() == 2 && arguments[0] == "rm")
        {

            Tree1 *tree = this->interpreter.getTree();

            treeNode *target = tree->findNode(arguments[1], tree->getCurrentFolder());

            string stagedDocName;

            if (target != nullptr && this->findStagedFileInSubtree(target, stagedDocName))
            {

                this->echoIfEnabled(line);

                this->interpreter.advanceTick();

                cout << "error: " << stagedDocName << " has staged changes; save or discard first\n";

                return true;

            }

        }

        bool keepRunning = this->interpreter.executeLine(line);

        if (arguments.size() == 2 && arguments[0] == "new")
        {

            ExplorerNode *currentFolderNode = static_cast<ExplorerNode *>(this->interpreter.getTree()->getCurrentFolder());

            treeNode *node = currentFolderNode->findChild(arguments[1]);

            if (node != nullptr && !node->isFolder())
            {

                FileNode *openFileNode = static_cast<FileNode *>(node);

                this->commitHistory.initializeDocumentRoot(static_cast<unsigned long long>(openFileNode->getFileId()), this->interpreter.getTick());

            }

        }

        return keepRunning;

    }

    void executeLineEditCommand(const string &line)
    {

        this->echoIfEnabled(line);

        FileNode *openFileNode = this->requireOpenDocument();

        if (openFileNode == nullptr)
        {

            return;

        }

        unsigned long long fileId = static_cast<unsigned long long>(openFileNode->getFileId());

        AVLTree *document = this->getOrCreateDocument(fileId);

        DynamicArray<string> arguments = this->splitArguments(line);

        if (arguments.size() < 3)
        {

            cout << "error: usage: as <author> <add|insert|edit|delete> ...\n";

            return;

        }

        string author = arguments[1];

        string action = arguments[2];

        if (author.empty() || author.length() > 16)
        {

            cout << "error: invalid author \"" << author << "\"\n";

            return;

        }

        for (int index = 0; index < static_cast<int>(author.length()); index++)
        {

            char character = author[index];

            bool isValid = (character >= 'a' && character <= 'z') || (character >= 'A' && character <= 'Z') || (character >= '0' && character <= '9');

            if (!isValid)
            {

                cout << "error: invalid author \"" << author << "\"\n";

                return;

            }

        }

        if (this->hasUnclosedQuote(line))
        {

            cout << "error: text must be inside double quotes\n";

            return;

        }

        if (action == "add")
        {

            if (arguments.size() < 4)
            {

                cout << "error: usage: as <author> add \"text\"\n";

                return;

            }

            if (!this->isTextArgumentQuoted(line, 3))
            {

                cout << "error: text must be inside double quotes\n";

                return;

            }

            if (arguments.size() != 4)
            {

                cout << "error: usage: as <author> add \"text\"\n";

                return;

            }

            if (arguments[3].length() > 200)
            {

                cout << "error: line text is longer than 200 characters\n";

                return;

            }

            if (document->getLineCount() >= 5000)
            {

                cout << "error: limit of 5000 lines per document reached\n";

                return;

            }

            if (document->stageAdd(arguments[3], author))
            {

                const Operation &operation = document->getLastStagedOp();


                this->syncFileStats(openFileNode, document);

                cout << "staged " << Operation().toString(operation) << "\n";

                this->blocklist.warnForLine(document->getLineCount(), arguments[3]);

            }
            else
            {

                cout << "error: line could not be added\n";

            }

        }
        else if (action == "insert")
        {

            if (arguments.size() < 5)
            {

                cout << "error: usage: as <author> insert <n> \"text\"\n";

                return;

            }

            if (!this->isTextArgumentQuoted(line, 4))
            {

                cout << "error: text must be inside double quotes\n";

                return;

            }

            if (arguments.size() != 5)
            {

                cout << "error: usage: as <author> insert <n> \"text\"\n";

                return;

            }

            if (arguments[4].length() > 200)
            {

                cout << "error: line text is longer than 200 characters\n";

                return;

            }

            if (document->getLineCount() >= 5000)
            {

                cout << "error: limit of 5000 lines per document reached\n";

                return;

            }

            int linePosition = 0;

            int lineCount = document->getLineCount();

            if (!this->parsePositiveInteger(arguments[3], linePosition) || linePosition < 1 || linePosition > lineCount + 1)
            {

                cout << "error: cannot insert at line " << arguments[3]
                     << " (the document has " << lineCount
                     << " lines; use 1 to " << (lineCount + 1) << ")\n";

                return;

            }

            if (document->stageInsert(linePosition, arguments[4], author))
            {

                const Operation &operation = document->getLastStagedOp();


                this->syncFileStats(openFileNode, document);

                cout << "staged " << Operation().toString(operation) << "\n";

                this->blocklist.warnForLine(linePosition, arguments[4]);

            }
            else
            {

                cout << "error: line could not be inserted\n";

            }

        }
        else if (action == "edit")
        {

            if (arguments.size() < 5)
            {

                cout << "error: usage: as <author> edit <n> \"text\"\n";

                return;

            }

            if (!this->isTextArgumentQuoted(line, 4))
            {

                cout << "error: text must be inside double quotes\n";

                return;

            }

            if (arguments.size() != 5)
            {

                cout << "error: usage: as <author> edit <n> \"text\"\n";

                return;

            }

            if (arguments[4].length() > 200)
            {

                cout << "error: line text is longer than 200 characters\n";

                return;

            }

            int linePosition = 0;

            int lineCount = document->getLineCount();

            if (!this->parsePositiveInteger(arguments[3], linePosition) || linePosition < 1 || linePosition > lineCount)
            {

                cout << "error: line " << arguments[3]
                     << " does not exist (the document has " << lineCount << " lines)\n";

                return;

            }

            if (document->stageEdit(linePosition, arguments[4], author))
            {

                const Operation &operation = document->getLastStagedOp();


                this->syncFileStats(openFileNode, document);

                cout << "staged " << Operation().toString(operation) << "\n";

                this->blocklist.warnForLine(linePosition, arguments[4]);

            }
            else
            {

                cout << "error: line could not be edited\n";

            }

        }
        else if (action == "delete")
        {

            if (arguments.size() != 4)
            {

                cout << "error: usage: as <author> delete <n>\n";

                return;

            }

            int linePosition = 0;

            int lineCount = document->getLineCount();

            if (!this->parsePositiveInteger(arguments[3], linePosition) || linePosition < 1 || linePosition > lineCount)
            {

                cout << "error: line " << arguments[3]
                     << " does not exist (the document has " << lineCount << " lines)\n";

                return;

            }

            if (document->stageDelete(linePosition))
            {

                const Operation &operation = document->getLastStagedOp();

                this->syncFileStats(openFileNode, document);

                cout << "staged " << Operation().toString(operation) << "\n";

            }
            else
            {

                cout << "error: line could not be deleted\n";

            }

        }
        else if (action == "embed")
        {

            if (arguments.size() != 4)
            {

                cout << "error: usage: as <author> embed <name>\n";

                return;

            }

            string targetName = arguments[3];

            treeNode *targetNode = this->interpreter.getTree()->findNode(targetName, this->interpreter.getTree()->getCurrentFolder());

            if (targetNode == nullptr || targetNode->isFolder())
            {

                cout << "error: " << targetName << " does not exist\n";

                return;

            }

            FileNode *targetFileNode = static_cast<FileNode *>(targetNode);

            int targetFileId = targetFileNode->getFileId();

            int currentFileId = openFileNode->getFileId();

            DynamicArray<int> cyclePath;

            if (this->interpreter.getEmbedGraph().wouldCreateCycle(currentFileId, targetFileId, cyclePath))
            {

                cout << "error: embed rejected, it would create a cycle\n";

                cout << this->interpreter.getEmbedGraph().formatCyclePath(cyclePath, this->interpreter.getTree()->getRoot()) << "\n";

                return;

            }

            if (document->getLineCount() >= 5000)
            {

                cout << "error: limit of 5000 lines per document reached\n";

                return;

            }

            string embedLine = "{{embed:" + targetName + "}}";

            if (document->stageAdd(embedLine, author))
            {

                const Operation &operation = document->getLastStagedOp();


                this->syncFileStats(openFileNode, document);

                cout << "staged " << Operation().toString(operation) << "\n";

            }
            else
            {

                cout << "error: line could not be added\n";

            }

        }
        else
        {

            cout << "error: unknown command \"" << action << "\"\n";

        }

    }

    void printDocumentWithEmbeds(unsigned long long fileId, int indentLevel, DynamicArray<int> &expandedStack)
    {

        treeNode *fileNode = this->findLiveFileById(this->interpreter.getTree()->getRoot(), fileId);

        if (fileNode == nullptr || fileNode->isFolder())
        {

            return;

        }

        AVLTree *document = this->getOrCreateDocument(fileId);

        int total = document->getLineCount();

        for (int linePosition = 1; linePosition <= total; linePosition++)
        {

            linenode *currentLineNode = document->getline(linePosition);

            if (currentLineNode == nullptr)
            {

                continue;

            }

            string indentationText = "";

            for (int indentIndex = 0; indentIndex < indentLevel; indentIndex++)
            {

                indentationText += "    ";

            }

            if (indentLevel == 0)
            {

                cout << linePosition << " [" << currentLineNode->getAuthor() << "] " << currentLineNode->getText() << "\n";

            }
            else
            {

                cout << indentationText << "[" << currentLineNode->getAuthor() << "] " << currentLineNode->getText() << "\n";

            }

            DynamicArray<string> embeds;

            EmbedGraph().parseEmbedTokens(currentLineNode->getText(), embeds);

            for (int embedIndex = 0; embedIndex < embeds.getCount(); embedIndex++)
            {

                string targetName = embeds.get(embedIndex);

                treeNode *targetNode = this->interpreter.getTree()->findNode(targetName, fileNode->getParent());

                if (targetNode == nullptr || targetNode->isFolder())
                {

                    continue;

                }

                FileNode *targetFileNode = static_cast<FileNode *>(targetNode);

                int targetId = targetFileNode->getFileId();

                if (indentLevel >= 8)
                {

                    cout << indentationText << "    [embed cycle skipped]\n";

                    continue;

                }

                bool alreadyExpanding = false;

                for (int stackIndex = 0; stackIndex < expandedStack.getCount(); stackIndex++)
                {

                    if (expandedStack.get(stackIndex) == targetId)
                    {

                        alreadyExpanding = true;

                        break;

                    }

                }

                if (alreadyExpanding)
                {

                    cout << indentationText << "    [embed cycle skipped]\n";

                    continue;

                }

                expandedStack.push(targetId);

                this->printDocumentWithEmbeds(static_cast<unsigned long long>(targetId), indentLevel + 1, expandedStack);

                expandedStack.popBack();

            }

        }

    }

    void executeShowCommand(const string &line)
    {

        this->echoIfEnabled(line);

        if (this->splitArguments(line).size() != 1)
        {

            cout << "error: usage: show\n";

            return;

        }

        FileNode *openFileNode = this->requireOpenDocument();

        if (openFileNode == nullptr)
        {

            return;

        }

        unsigned long long fileId = static_cast<unsigned long long>(openFileNode->getFileId());

        AVLTree *document = this->getOrCreateDocument(fileId);

        DynamicArray<int> expandedStack;

        expandedStack.push(openFileNode->getFileId());

        this->printDocumentWithEmbeds(fileId, 0, expandedStack);

        Commit *head = this->commitHistory.initializeDocumentRoot(fileId, this->interpreter.getTick());

        int headCommitId = (head != nullptr) ? head->getCommitId() : 1;

        int lines = document->getLineCount();

        int stagedOperationsCount = document->getStagedCount();

        DynamicArray<string> backlinkList = this->interpreter.getLinkGraph().getBacklinks(openFileNode->getFileId(), this->interpreter.getTree()->getCurrentFolder(), this->interpreter.getTree());

        int backlinksCount = backlinkList.getCount();

        int outgoingLinksCount = 0;

        int vertexIndex = this->interpreter.getLinkGraph().findVertexIndex(openFileNode->getFileId());

        if (vertexIndex >= 0)
        {

            outgoingLinksCount = this->interpreter.getLinkGraph().getVertices().get(vertexIndex).getOutgoingEdges().getCount();

        }

        int blockedLinesCount = this->blocklist.countBlockedLines(document);

        cout << openFileNode->getName() << " | head c" << headCommitId << " | " << lines
             << (lines == 1 ? " line | staged " : " lines | staged ")
             << stagedOperationsCount << " | links out " << outgoingLinksCount
             << " | backlinks " << backlinksCount << " | blocked " << blockedLinesCount << "\n";

    }

    void executeAuthorsCommand(const string &line)
    {

        this->echoIfEnabled(line);

        if (this->splitArguments(line).size() != 1)
        {

            cout << "error: usage: authors\n";

            return;

        }

        FileNode *openFileNode = this->requireOpenDocument();

        if (openFileNode == nullptr)
        {

            return;

        }

        this->getOrCreateDocument(static_cast<unsigned long long>(openFileNode->getFileId()))->authors();

    }

    void executeDiscardCommand(const string &line)
    {

        this->echoIfEnabled(line);

        if (this->splitArguments(line).size() != 1)
        {

            cout << "error: usage: discard\n";

            return;

        }

        FileNode *openFileNode = this->requireOpenDocument();

        if (openFileNode == nullptr)
        {

            return;

        }

        AVLTree *document = this->getOrCreateDocument(static_cast<unsigned long long>(openFileNode->getFileId()));

        document->discard();

        this->syncFileStats(openFileNode, document);

    }

    void executeSaveCommand(const string &line)
    {

        this->echoIfEnabled(line);

        if (this->splitArguments(line).size() != 1)
        {

            cout << "error: usage: save\n";

            return;

        }

        FileNode *openFileNode = this->requireOpenDocument();

        if (openFileNode == nullptr)
        {

            return;

        }

        unsigned long long fileId = static_cast<unsigned long long>(openFileNode->getFileId());

        AVLTree *document = this->getOrCreateDocument(fileId);

        if (document != nullptr && document->getStagedCount() > 0)
        {

            DynamicArray<string> targets;

            for (int linePosition = 1; linePosition <= document->getLineCount(); linePosition++)
            {

                linenode *currentLineNode = document->getline(linePosition);

                if (currentLineNode != nullptr)
                {

                    EmbedGraph().parseEmbedTokens(currentLineNode->getText(), targets);

                }

            }

            for (int targetIndex = 0; targetIndex < targets.getCount(); targetIndex++)
            {

                treeNode *targetNode = this->interpreter.getTree()->findNode(targets.get(targetIndex), this->interpreter.getTree()->getCurrentFolder());

                if (targetNode != nullptr && !targetNode->isFolder())
                {

                    FileNode *targetFileNode = static_cast<FileNode *>(targetNode);

                    int targetId = targetFileNode->getFileId();

                    DynamicArray<int> cyclePath;

                    if (this->interpreter.getEmbedGraph().wouldCreateCycle(openFileNode->getFileId(), targetId, cyclePath))
                    {

                        cout << "error: save rejected, it would create an embed cycle\n";

                        cout << this->interpreter.getEmbedGraph().formatCyclePath(cyclePath, this->interpreter.getTree()->getRoot()) << "\n";

                        return;

                    }

                }

            }

            for (int targetIndex = 0; targetIndex < targets.getCount(); targetIndex++)
            {

                treeNode *targetNode = this->interpreter.getTree()->findNode(targets.get(targetIndex), this->interpreter.getTree()->getCurrentFolder());

                if (targetNode != nullptr && !targetNode->isFolder())
                {

                    FileNode *targetFileNode = static_cast<FileNode *>(targetNode);

                    this->interpreter.getEmbedGraph().addEmbedEdge(openFileNode->getFileId(), targetFileNode->getFileId());

                }
                else
                {

                    this->interpreter.getEmbedGraph().addUnresolvedEmbed(openFileNode->getFileId(), targets.get(targetIndex));

                }

            }

        }

        bool hadStaged = (document != nullptr && document->getStagedCount() > 0);

        this->commitHistory.saveDocument(fileId, document, this->interpreter.getTick());

        if (hadStaged)
        {

            Commit *savedHead = this->commitHistory.getDocumentHead(fileId);

            if (savedHead != nullptr)
            {

                this->applyLinkOps(openFileNode, savedHead->getOperations());

                this->applyIndexOps(fileId, savedHead->getOperations());

            }

            this->syncFileStats(openFileNode, document, this->interpreter.getTick());

        }

    }

    void executeLogCommand(const string &line)
    {

        this->echoIfEnabled(line);

        if (this->splitArguments(line).size() != 1)
        {

            cout << "error: usage: log\n";

            return;

        }

        FileNode *openFileNode = this->requireOpenDocument();

        if (openFileNode == nullptr)
        {

            return;

        }

        this->commitHistory.showCommitLog(static_cast<unsigned long long>(openFileNode->getFileId()), this->interpreter.getTick());

    }

    void executeViewCommand(const string &line)
    {

        this->echoIfEnabled(line);

        DynamicArray<string> arguments = this->splitArguments(line);

        int targetId = 0;

        if (arguments.size() != 2 || !this->parseCommitId(arguments[1], targetId))
        {

            cout << "error: usage: view <commit>\n";

            return;

        }

        FileNode *openFileNode = this->requireOpenDocument();

        if (openFileNode == nullptr)
        {

            return;

        }

        this->commitHistory.viewCommitSnapshot(static_cast<unsigned long long>(openFileNode->getFileId()), openFileNode->getName(), targetId, this->interpreter.getTick());

    }

    void executeForkCommand(const string &line)
    {

        this->echoIfEnabled(line);

        DynamicArray<string> arguments = this->splitArguments(line);

        if (arguments.size() != 3)
        {

            cout << "error: usage: fork <doc> <new-name>\n";

            return;

        }

        Tree1 *tree = this->interpreter.getTree();

        treeNode *sourceNode = tree->resolve(arguments[1]);

        if (sourceNode == nullptr || sourceNode->isFolder())
        {

            cout << "error: " << arguments[1] << " does not exist\n";

            return;

        }

        if (!tree->isValidName(arguments[2]))
        {

            cout << "error: invalid name \"" << arguments[2] << "\"\n";

            return;

        }

        if (tree->getTotalDocuments() >= 50)
        {

            cout << "error: limit of 50 documents reached\n";

            return;

        }

        ExplorerNode *currentFolder = static_cast<ExplorerNode *>(tree->getCurrentFolder());

        if (currentFolder->findChild(arguments[2]) != nullptr)
        {

            cout << "error: " << arguments[2] << " already exists in " << tree->absPath(tree->getCurrentFolder()) << "\n";

            return;

        }

        FileNode *sourceFile = static_cast<FileNode *>(sourceNode);

        unsigned long long sourceFileId = static_cast<unsigned long long>(sourceFile->getFileId());

        AVLTree *sourceDocument = this->getOrCreateDocument(sourceFileId);

        if (sourceDocument->getStagedCount() > 0)
        {

            cout << "error: " << arguments[1] << " has staged changes; save or discard first\n";

            return;

        }

        if (!tree->insertFile(arguments[2], this->interpreter.getTick()))
        {

            cout << "error: could not create fork " << arguments[2] << "\n";

            return;

        }

        FileNode *newFile = static_cast<FileNode *>(currentFolder->findChild(arguments[2]));

        int newFileId = newFile->getFileId();

        AVLTree *forkedDocument = nullptr;

        if (this->commitHistory.forkDocument(sourceFileId, arguments[1], sourceDocument, static_cast<unsigned long long>(newFileId), this->interpreter.getTick(), forkedDocument))
        {

            this->documents.insert(static_cast<unsigned long long>(newFileId), forkedDocument);

            for (int index = 1; index <= forkedDocument->getLineCount(); index++)
            {

                linenode *currentLineNode = forkedDocument->getline(index);

                if (currentLineNode != nullptr)
                {

                    this->indexLineTokens(static_cast<unsigned long long>(newFileId), currentLineNode->getId(), currentLineNode->getText());

                    DynamicArray<string> wikiTargets;
                    this->interpreter.getLinkGraph().parseWikiLinks(currentLineNode->getText(), wikiTargets);

                    for (int targetIndex = 0; targetIndex < wikiTargets.getCount(); targetIndex++)
                    {

                        this->interpreter.getLinkGraph().addLink(newFileId, wikiTargets.get(targetIndex), newFile->getParent(), tree);

                    }

                    DynamicArray<string> embedTargets;
                    this->interpreter.getEmbedGraph().parseEmbedTokens(currentLineNode->getText(), embedTargets);

                    for (int targetIndex = 0; targetIndex < embedTargets.getCount(); targetIndex++)
                    {

                        string embedName = embedTargets.get(targetIndex);
                        treeNode *resolvedEmbed = (!embedName.empty() && embedName[0] == '/')
                            ? tree->resolve(embedName)
                            : tree->findNode(embedName, newFile->getParent());

                        if (resolvedEmbed != nullptr && !resolvedEmbed->isFolder())
                        {

                            FileNode *resolvedEmbedFile = static_cast<FileNode *>(resolvedEmbed);
                            this->interpreter.getEmbedGraph().addEmbedEdge(newFileId, resolvedEmbedFile->getFileId());

                        }
                        else
                        {

                            this->interpreter.getEmbedGraph().addUnresolvedEmbed(newFileId, embedName);

                        }

                    }

                }

            }

            this->syncFileStats(newFile, forkedDocument, this->interpreter.getTick());

            this->interpreter.getLinkGraph().healUnresolvedLinks(newFileId, tree);

            this->interpreter.getEmbedGraph().healUnresolvedEmbeds(newFileId, tree);

            Commit *head = this->commitHistory.getDocumentHead(static_cast<unsigned long long>(newFileId));

            cout << "created " << arguments[2] << " (F" << newFileId << ") as a fork of " << arguments[1] << " at c" << head->getCommitId() << "\n";

        }

    }

    void executeCommonCommand(const string &line)
    {

        this->echoIfEnabled(line);

        DynamicArray<string> arguments = this->splitArguments(line);

        if (arguments.size() != 3)
        {

            cout << "error: usage: common <doc1> <doc2>\n";

            return;

        }

        Tree1 *tree = this->interpreter.getTree();

        treeNode *nodeA = tree->resolve(arguments[1]);

        treeNode *nodeB = tree->resolve(arguments[2]);

        if (nodeA == nullptr || nodeA->isFolder())
        {

            cout << "error: " << arguments[1] << " does not exist\n";

            return;

        }

        if (nodeB == nullptr || nodeB->isFolder())
        {

            cout << "error: " << arguments[2] << " does not exist\n";

            return;

        }

        FileNode *fileA = static_cast<FileNode *>(nodeA);

        FileNode *fileB = static_cast<FileNode *>(nodeB);

        this->commitHistory.findCommonAncestor(
            static_cast<unsigned long long>(fileA->getFileId()), fileA->getName(),
            static_cast<unsigned long long>(fileB->getFileId()), fileB->getName(),
            this->interpreter.getTick()
        );

    }

    string readMergeConflictChoice(istream *inputSource = &cin) const
    {

        if (inputSource == nullptr)
        {

            return "abort";

        }

        string answer;

        while (true)
        {

            if (!getline(*inputSource, answer))
            {

                return "abort";

            }

            int start = 0;

            int end = static_cast<int>(answer.length()) - 1;

            while (start <= end && (answer[start] == ' ' || answer[start] == '\t' || answer[start] == '\r'))
            {

                start++;

            }

            while (end >= start && (answer[end] == ' ' || answer[end] == '\t' || answer[end] == '\r'))
            {

                end--;

            }

            string trimmed = (start <= end) ? answer.substr(start, end - start + 1) : "";

            if (trimmed == "keep" || trimmed == "take" || trimmed == "abort")
            {

                return trimmed;

            }

            cout << "choose keep, take or abort: ";

        }

    }

    void executeMergeCommand(const string &line, istream *inputSource = &cin)
    {

        this->echoIfEnabled(line);

        DynamicArray<string> arguments = this->splitArguments(line);

        if (arguments.size() != 4 || arguments[2] != "into")
        {

            cout << "error: usage: merge <incoming> into <current>\n";

            return;

        }

        FileNode *openFile = this->requireOpenDocument();

        if (openFile == nullptr)
        {

            return;

        }

        if (openFile->getName() != arguments[3])
        {

            cout << "error: " << arguments[3] << " is not open\n";

            return;

        }

        Tree1 *tree = this->interpreter.getTree();

        treeNode *incomingNode = tree->findNode(arguments[1], tree->getCurrentFolder());

        if (incomingNode == nullptr || incomingNode->isFolder())
        {

            cout << "error: " << arguments[1] << " does not exist\n";

            return;

        }

        FileNode *incomingFileNode = static_cast<FileNode *>(incomingNode);

        if (openFile->getFileId() == incomingFileNode->getFileId())
        {

            cout << "error: a document cannot be merged into itself\n";

            return;

        }

        AVLTree *targetDocument = this->getOrCreateDocument(static_cast<unsigned long long>(openFile->getFileId()));

        AVLTree *incomingDocument = this->getOrCreateDocument(static_cast<unsigned long long>(incomingFileNode->getFileId()));

        if (targetDocument != nullptr && targetDocument->getStagedCount() > 0)
        {

            cout << "error: " << openFile->getName() << " has staged changes; save or discard first\n";

            return;

        }

        if (incomingDocument != nullptr && incomingDocument->getStagedCount() > 0)
        {

            cout << "error: " << incomingFileNode->getName() << " has staged changes; save or discard first\n";

            return;

        }

        unsigned long long targetFileId = static_cast<unsigned long long>(openFile->getFileId());

        Commit *headBefore = this->commitHistory.getDocumentHead(targetFileId);

        MergeReplay mergeEngine;

        mergeEngine.execute(
            targetFileId, openFile->getName(), targetDocument,
            static_cast<unsigned long long>(incomingFileNode->getFileId()), incomingFileNode->getName(), incomingDocument,
            this->commitHistory, this->interpreter.getEmbedGraph(), tree->getRoot(),
            tree->getCurrentFolder(), this->interpreter.getTick(), inputSource
        );

        Commit *headAfter = this->commitHistory.getDocumentHead(targetFileId);

        if (headAfter != nullptr && headAfter != headBefore)
        {

            const DynamicArray<Operation> &mergedOps = headAfter->getOperations();

            this->applyLinkOps(openFile, mergedOps);

            this->applyIndexOps(targetFileId, mergedOps);

            for (int opIndex = 0; opIndex < mergedOps.size(); opIndex++)
            {

                const Operation &operation = mergedOps[opIndex];

                if (operation.getType() == InsertLine || operation.getType() == EditLine)
                {

                    linenode *mergedLineNode = targetDocument->findByID(operation.getLineID());

                    if (mergedLineNode != nullptr)
                    {

                        int lineNumber = targetDocument->rank(mergedLineNode);
                        this->blocklist.warnForLine(lineNumber, mergedLineNode->getText());

                    }

                }

            }

            this->syncFileStats(openFile, targetDocument, this->interpreter.getTick());

        }

    }

    void executeSearchCommand(const string &line)
    {

        this->echoIfEnabled(line);

        DynamicArray<string> arguments = this->splitArguments(line);

        if (arguments.size() != 2)
        {

            cout << "error: usage: search <word>\n";

            return;

        }

        string query = arguments[1];

        bool isPrefix = (!query.empty() && query[query.length() - 1] == '*');

        if (isPrefix)
        {

            query = query.substr(0, query.length() - 1);

        }

        if (query.empty())
        {

            cout << "error: search takes one word or a prefix ending in *\n";

            return;

        }

        for (int index = 0; index < static_cast<int>(query.length()); index++)
        {

            char character = query[index];

            if (character >= 'A' && character <= 'Z')
            {

                query[index] = character + 32;

            }
            else if (!((character >= 'a' && character <= 'z') || (character >= '0' && character <= '9')))
            {

                cout << "error: search takes one word or a prefix ending in *\n";

                return;

            }

        }

        DynamicArray<Posting> postings;

        int totalLiveDocs = 0;

        int bloomPassedDocs = 0;

        HashSet<unsigned long long> bloomPassedFileIds;

        Tree1 *tree = this->interpreter.getTree();

        if (isPrefix)
        {

            this->searchIndex.searchPrefix(query, postings);

        }
        else
        {

            DynamicArray<FileNode *> liveFiles;

            this->collectLiveFiles(tree->getRoot(), liveFiles);

            totalLiveDocs = liveFiles.getCount();

            for (int index = 0; index < liveFiles.getCount(); index++)
            {

                unsigned long long liveFileId = static_cast<unsigned long long>(liveFiles.get(index)->getFileId());

                Commit *headCommit = this->commitHistory.getDocumentHead(liveFileId);

                if (headCommit != nullptr && headCommit->getFilter().contains(query))
                {

                    bloomPassedDocs++;

                    bloomPassedFileIds.insert(liveFileId);

                }

            }

            if (bloomPassedDocs > 0)
            {

                const DynamicArray<Posting> *exact = this->searchIndex.search(query);

                if (exact != nullptr)
                {

                    postings = *exact;

                }

            }

        }

        int matchCount = 0;

        HashSet<unsigned long long> matchedDocumentIds;

        for (int index = 0; index < postings.size(); index++)
        {

            Posting linePosition = postings[index];

            if (!isPrefix && !bloomPassedFileIds.contains(linePosition.getFileID()))
            {

                continue;

            }

            treeNode *fileNode = this->findLiveFileById(tree->getRoot(), linePosition.getFileID());

            if (fileNode == nullptr)
            {

                continue;

            }

            AVLTree **documentPointer = this->documents.find(linePosition.getFileID());

            if (documentPointer == nullptr || *documentPointer == nullptr)
            {

                continue;

            }

            linenode *currentLineNode = (*documentPointer)->findByID(linePosition.getLineID());

            if (currentLineNode == nullptr)
            {

                continue;

            }

            cout << tree->absPath(fileNode) << ":" << (*documentPointer)->rank(currentLineNode) << " [" << currentLineNode->getAuthor() << "] " << currentLineNode->getText() << "\n";

            matchCount++;

            matchedDocumentIds.insert(linePosition.getFileID());

        }

        if (matchCount == 0)
        {

            cout << "no matches\n";

        }
        else
        {

            if (isPrefix)
            {

                cout << matchCount << (matchCount == 1 ? " match" : " matches")
                     << " in " << matchedDocumentIds.getSize()
                     << (matchedDocumentIds.getSize() == 1 ? " document (bloom: skipped for prefix queries)\n" : " documents (bloom: skipped for prefix queries)\n");

            }
            else
            {

                cout << matchCount << (matchCount == 1 ? " match" : " matches")
                     << " in " << matchedDocumentIds.getSize()
                     << (matchedDocumentIds.getSize() == 1 ? " document" : " documents")
                     << " (bloom: " << bloomPassedDocs << " of " << totalLiveDocs << " documents passed)\n";

            }

        }

    }

    void printTopKSimilarPairs(const DynamicArray<SimilarityPair> &candidates, int topK, int thresholdPercent)
    {

        MinHeap heap(topK);

        for (int index = 0; index < candidates.size(); index++)
        {

            int bloomPercentage = static_cast<int>(floor(candidates[index].getScore() * 100.0 + 0.5));

            if (bloomPercentage >= thresholdPercent)
            {

                heap.insert(candidates[index]);

            }

        }

        DynamicArray<SimilarityPair> topResults;

        heap.getDescending(topResults);

        if (topResults.size() == 0)
        {

            cout << "no pairs at or above " << thresholdPercent << "%\n";

            return;

        }

        Tree1 *tree = this->interpreter.getTree();

        treeNode *root = (tree != nullptr) ? tree->getRoot() : nullptr;

        cout << "rank A B bloom exact note\n";

        for (int index = 0; index < topResults.size(); index++)
        {

            int idA = topResults[index].getFirstFileID();

            int idB = topResults[index].getSecondFileID();

            treeNode *nodeA = this->findLiveFileById(root, static_cast<unsigned long long>(idA));

            treeNode *nodeB = this->findLiveFileById(root, static_cast<unsigned long long>(idB));

            string nameA = (nodeA != nullptr && tree != nullptr) ? tree->absPath(nodeA) : ("F" + to_string(idA));

            string nameB = (nodeB != nullptr && tree != nullptr) ? tree->absPath(nodeB) : ("F" + to_string(idB));

            int bloomPercentage = static_cast<int>(floor(topResults[index].getScore() * 100.0 + 0.5));

            int exactPercentage = static_cast<int>(floor(topResults[index].getExact() * 100.0 + 0.5));

            cout << (index + 1) << " " << nameA << " " << nameB
                 << " " << bloomPercentage << "% " << exactPercentage << "%";

            Commit *headA = this->commitHistory.getDocumentHead(static_cast<unsigned long long>(idA));

            Commit *headB = this->commitHistory.getDocumentHead(static_cast<unsigned long long>(idB));

            if (headA != nullptr && headB != nullptr)
            {

                int aheadA = 0;

                int aheadB = 0;

                Commit *lowestCommonAncestor = this->commitHistory.getDag().findLowestCommonAncestor(headA, headB, aheadA, aheadB);

                if (lowestCommonAncestor != nullptr)
                {

                    cout << " fork-related (LCA c" << lowestCommonAncestor->getCommitId() << ")";

                }

            }

            cout << "\n";

        }

    }

    void executeSimilarCommand(const string &line)
    {

        this->echoIfEnabled(line);

        DynamicArray<string> arguments = this->splitArguments(line);

        if (arguments.size() < 2 || arguments.size() > 3)
        {

            cout << "error: usage: similar <k> [percent]\n";

            return;

        }

        int topK = 0;

        for (int index = 0; index < static_cast<int>(arguments[1].length()); index++)
        {

            if (arguments[1][index] < '0' || arguments[1][index] > '9')
            {

                cout << "error: usage: similar <k> [percent]\n";

                return;

            }

            topK = topK * 10 + (arguments[1][index] - '0');

        }

        int threshold = 80;

        if (arguments.size() == 3)
        {

            threshold = 0;

            for (int index = 0; index < static_cast<int>(arguments[2].length()); index++)
            {

                if (arguments[2][index] < '0' || arguments[2][index] > '9')
                {

                    cout << "error: usage: similar <k> [percent]\n";

                    return;

                }

                threshold = threshold * 10 + (arguments[2][index] - '0');

            }

        }

        if (topK <= 0 || threshold > 100)
        {

            cout << "error: usage: similar <k> [percent]\n";

            return;

        }

        this->similarityEngine.executeSimilar(
            topK, threshold, this->interpreter.getTree()->getRoot(),
            this->documents, this->commitHistory, this->interpreter.getTick()
        );

    }

    void executeBlockCommand(const string &line)
    {

        this->echoIfEnabled(line);

        DynamicArray<string> arguments = this->splitArguments(line);

        if (arguments.size() != 2)
        {

            cout << "error: usage: block <word>\n";

            return;

        }

        this->blocklist.blockWord(arguments[1]);

    }

    void executeUnblockCommand(const string &line)
    {

        this->echoIfEnabled(line);

        DynamicArray<string> arguments = this->splitArguments(line);

        if (arguments.size() != 2)
        {

            cout << "error: usage: unblock <word>\n";

            return;

        }

        this->blocklist.unblockWord(arguments[1]);

    }

    void executeBlockedCommand(const string &line)
    {

        this->echoIfEnabled(line);

        DynamicArray<string> arguments = this->splitArguments(line);

        if (arguments.size() != 1)
        {

            cout << "error: usage: blocked\n";

            return;

        }

        this->blocklist.printBlockedList();

    }

    void executeFpTestCommand(const string &line)
    {

        this->echoIfEnabled(line);

        DynamicArray<string> arguments = this->splitArguments(line);

        if (arguments.size() != 5)
        {

            cout << "error: usage: fptest <bloom|counting> <m> <k> <n>\n";

            return;

        }

        int filterSize = 0;

        int hashCount = 0;

        int itemCount = 0;

        if (!this->parsePositiveInteger(arguments[2], filterSize) ||
            !this->parsePositiveInteger(arguments[3], hashCount) ||
            !this->parsePositiveInteger(arguments[4], itemCount) ||
            filterSize <= 0 || hashCount <= 0)
        {

            cout << "error: usage: fptest <bloom|counting> <m> <k> <n>\n";

            return;

        }

        if (arguments[1] == "bloom")
        {

            this->similarityEngine.executeFpTestBloom(filterSize, hashCount, itemCount);

        }
        else if (arguments[1] == "counting")
        {

            this->similarityEngine.executeFpTestCounting(filterSize, hashCount, itemCount);

        }
        else
        {

            cout << "error: usage: fptest <bloom|counting> <m> <k> <n>\n";

        }

    }

    void executeCheckCommand(const string &line)
    {

        this->echoIfEnabled(line);

        this->invariantChecker.handleCheckCommand(
            line, this->interpreter.getTree(), this->documents,
            this->commitHistory, this->searchIndex,
            this->interpreter.getEmbedGraph(), this->interpreter.getLinkGraph(),
            this->blocklist
        );

    }

    bool runAutoInvariantCheck()
    {

        return this->invariantChecker.runAfterCommand(
            this->interpreter.getTree(), this->documents,
            this->commitHistory, this->searchIndex,
            this->interpreter.getEmbedGraph(), this->interpreter.getLinkGraph(),
            this->blocklist
        );

    }

    bool executeExitCommand(const string &line)
    {

        this->echoIfEnabled(line);

        DynamicArray<string> arguments = this->splitArguments(line);

        if (arguments.size() != 1)
        {

            cout << "error: usage: exit\n";

            return true;

        }

        this->invariantChecker.printSummaryOnExit();

        return false;

    }

    void printInvariantSummaryOnExit()
    {

        this->invariantChecker.printSummaryOnExit();

    }

    template <typename RunnerType>
    void executeFuzzCommand(const string &line, RunnerType *runner)
    {

        this->echoIfEnabled(line);

        DynamicArray<string> arguments = this->splitArguments(line);

        if (arguments.size() != 3)
        {

            cout << "error: usage: fuzz <seed> <count>\n";

            return;

        }

        int parsedSeed = 0;

        int commandCount = 0;

        if (!this->parsePositiveInteger(arguments[1], parsedSeed) ||
            !this->parsePositiveInteger(arguments[2], commandCount))
        {

            cout << "error: usage: fuzz <seed> <count>\n";

            return;

        }

        this->fuzzer.executeFuzz(static_cast<unsigned int>(parsedSeed), commandCount, runner);

    }

    void executeEmptyBinCommand(const string &line)
    {

        this->echoIfEnabled(line);

        DynamicArray<string> arguments = this->splitArguments(line);

        if (arguments.size() != 1)
        {

            cout << "error: usage: emptybin\n";

            return;

        }

        RecycleBin *bin = this->interpreter.getBin();

        if (bin != nullptr)
        {

            DynamicArray<FileNode *> binnedFiles;

            for (int itemIndex = 0; itemIndex < bin->getCount(); itemIndex++)
            {

                this->collectLiveFiles(bin->getItemAt(itemIndex).getNode(), binnedFiles);

            }

            for (int fileIndex = 0; fileIndex < binnedFiles.getCount(); fileIndex++)
            {

                unsigned long long binnedFileId = static_cast<unsigned long long>(binnedFiles.get(fileIndex)->getFileId());

                this->searchIndex.removeAllForFile(binnedFileId);

                this->commitHistory.releaseDocumentHistory(binnedFileId);

                AVLTree **documentPointer = this->documents.find(binnedFileId);

                if (documentPointer != nullptr)
                {

                    delete *documentPointer;
                    this->documents.remove(binnedFileId);

                }

            }

        }

        this->interpreter.runEmptyBinDirect();

    }

    void executeUnknownCommand(const string &command, const string &line) const
    {

        this->echoIfEnabled(line);

        cout << "error: unknown command \"" << command << "\"\n";

    }

};
