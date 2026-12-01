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

    Fuzzer fuzzer;

    DynamicArray<string> splitArgs(const string &line) const
    {

        DynamicArray<string> tokens;
        int i = 0;
        int len = static_cast<int>(line.length());

        while (i < len)
        {
            while (i < len && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r'))
            {
                i++;
            }
            if (i >= len)
            {
                break;
            }

            if (line[i] == '"')
            {
                i++;
                string quoted = "";
                while (i < len && line[i] != '"')
                {
                    if (line[i] == '\\' && i + 1 < len && line[i + 1] == '"')
                    {
                        quoted += '"';
                        i += 2;
                        continue;
                    }
                    quoted += line[i];
                    i++;
                }
                tokens.push(quoted);
                if (i < len && line[i] == '"')
                {
                    i++;
                }
            }
            else
            {
                int start = i;
                while (i < len && line[i] != ' ' && line[i] != '\t' && line[i] != '\r')
                {
                    i++;
                }
                tokens.push(line.substr(start, i - start));
            }
        }
        return tokens;

    }

    bool parsePositiveInt(const string &s, int &outVal) const
    {

        if (s.empty())
        {
            return false;
        }

        long long val = 0;
        for (int i = 0; i < static_cast<int>(s.length()); i++)
        {
            if (s[i] < '0' || s[i] > '9')
            {
                return false;
            }
            val = val * 10 + (s[i] - '0');
            if (val > 1000000)
            {
                return false;
            }
        }
        outVal = static_cast<int>(val);
        return true;

    }

    bool parseCommitId(const string &token, int &outId) const
    {

        if (token.length() < 2 || token[0] != 'c')
        {
            return false;
        }
        return this->parsePositiveInt(token.substr(1), outId) && outId >= 1;

    }

    AVLTree *getOrCreateDocument(unsigned long long fileId)
    {

        AVLTree **existing = this->documents.find(fileId);
        if (existing != nullptr)
        {
            return *existing;
        }

        AVLTree *doc = new AVLTree();
        this->documents.insert(fileId, doc);
        return doc;

    }

    void indexLineTokens(unsigned long long fileId, unsigned long long lineId, const string &text)
    {

        DynamicArray<string> words;
        Tokenizer::tokenize(text, words);
        for (int i = 0; i < words.size(); i++)
        {
            this->searchIndex.insert(words[i], Posting(fileId, lineId));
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
            FileNode *fn = static_cast<FileNode *>(node);
            return (static_cast<unsigned long long>(fn->getFileId()) == fileId) ? node : nullptr;
        }

        ExplorerNode *folder = static_cast<ExplorerNode *>(node);
        const DynamicArray<treeNode *> &children = folder->getChildren();
        for (int i = 0; i < children.getCount(); i++)
        {
            treeNode *found = this->findLiveFileById(children.get(i), fileId);
            if (found != nullptr)
            {
                return found;
            }
        }
        return nullptr;

    }

    void applyLinkOps(FileNode *fn, const DynamicArray<Operation> &ops)
    {

        if (fn == nullptr)
        {
            return;
        }

        treeNode *sourceFolder = fn->getParent();
        for (int opIdx = 0; opIdx < ops.size(); opIdx++)
        {
            DynamicArray<string> oldLinks;
            DynamicArray<string> newLinks;
            this->interpreter.getLinkGraph().parseWikiLinks(ops[opIdx].getOldText(), oldLinks);
            this->interpreter.getLinkGraph().parseWikiLinks(ops[opIdx].getNewText(), newLinks);

            for (int k = 0; k < oldLinks.getCount(); k++)
            {
                this->interpreter.getLinkGraph().removeLink(fn->getFileId(), oldLinks.get(k), sourceFolder, this->interpreter.getTree());
            }

            for (int k = 0; k < newLinks.getCount(); k++)
            {
                this->interpreter.getLinkGraph().addLink(fn->getFileId(), newLinks.get(k), sourceFolder, this->interpreter.getTree());
            }
        }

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
        for (int i = 0; i < keys.size(); i++)
        {
            AVLTree **docPtr = this->documents.find(keys[i]);
            if (docPtr != nullptr && *docPtr != nullptr)
            {
                delete *docPtr;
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

        int i = 0;
        int len = static_cast<int>(line.length());
        while (i < len && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r'))
        {
            i++;
        }
        return (i >= len || line[i] == '#');

    }

    string getFirstWord(const string &line) const
    {

        int i = 0;
        int len = static_cast<int>(line.length());
        while (i < len && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r'))
        {
            i++;
        }
        int start = i;
        while (i < len && line[i] != ' ' && line[i] != '\t' && line[i] != '\r')
        {
            i++;
        }
        return line.substr(start, i - start);

    }

    void echoIfEnabled(const string &line) const
    {

        if (this->interpreter.getEchoCommand())
        {
            cout << this->interpreter.getPrompt() << line << "\n";
        }

    }

    bool executeExplorerCommand(const string &line)
    {

        bool keepRunning = this->interpreter.executeLine(line);
        DynamicArray<string> args = this->splitArgs(line);

        if (args.size() == 2 && args[0] == "new")
        {
            ExplorerNode *curr = static_cast<ExplorerNode *>(this->interpreter.getTree()->getCurrentFolder());
            treeNode *node = curr->findChild(args[1]);
            if (node != nullptr && !node->isFolder())
            {
                FileNode *fn = static_cast<FileNode *>(node);
                this->commitHistory.initializeDocumentRoot(static_cast<unsigned long long>(fn->getFileId()), this->interpreter.getTick());
            }
        }
        return keepRunning;

    }

    void executeLineEditCommand(const string &line)
    {

        this->echoIfEnabled(line);
        FileNode *fn = this->requireOpenDocument();
        if (fn == nullptr)
        {
            return;
        }

        unsigned long long fileId = static_cast<unsigned long long>(fn->getFileId());
        AVLTree *doc = this->getOrCreateDocument(fileId);
        DynamicArray<string> args = this->splitArgs(line);

        if (args.size() < 3)
        {
            cout << "error: usage: as <author> <add|insert|edit|delete> ...\n";
            return;
        }

        string author = args[1];
        string action = args[2];

        if (author.empty() || author.length() > 16)
        {
            cout << "error: invalid author \"" << author << "\"\n";
            return;
        }

        for (int i = 0; i < static_cast<int>(author.length()); i++)
        {
            char c = author[i];
            bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
            if (!ok)
            {
                cout << "error: invalid author \"" << author << "\"\n";
                return;
            }
        }

        if (action == "add")
        {
            if (args.size() != 4)
            {
                cout << "error: usage: as <author> add \"text\"\n";
                return;
            }

            if (doc->stageAdd(args[3], author))
            {
                const Operation &op = doc->getLastStagedOp();
                this->indexLineTokens(fileId, op.getLineID(), args[3]);
                cout << "staged " << Operation::toString(op) << "\n";
            }
            else
            {
                cout << "error: line could not be added\n";
            }
        }
        else if (action == "insert")
        {
            if (args.size() != 5)
            {
                cout << "error: usage: as <author> insert <n> \"text\"\n";
                return;
            }

            int pos = 0;
            int lineCount = doc->getLineCount();
            if (!this->parsePositiveInt(args[3], pos) || pos < 1 || pos > lineCount + 1)
            {
                cout << "error: cannot insert at line " << args[3]
                     << " (the document has " << lineCount
                     << " lines; use 1 to " << (lineCount + 1) << ")\n";
                return;
            }

            if (doc->stageInsert(pos, args[4], author))
            {
                const Operation &op = doc->getLastStagedOp();
                this->indexLineTokens(fileId, op.getLineID(), args[4]);
                cout << "staged " << Operation::toString(op) << "\n";
            }
            else
            {
                cout << "error: line could not be inserted\n";
            }
        }
        else if (action == "edit")
        {
            if (args.size() != 5)
            {
                cout << "error: usage: as <author> edit <n> \"text\"\n";
                return;
            }

            int pos = 0;
            int lineCount = doc->getLineCount();
            if (!this->parsePositiveInt(args[3], pos) || pos < 1 || pos > lineCount)
            {
                cout << "error: line " << args[3]
                     << " does not exist (the document has " << lineCount << " lines)\n";
                return;
            }

            if (doc->stageEdit(pos, args[4], author))
            {
                const Operation &op = doc->getLastStagedOp();
                this->indexLineTokens(fileId, op.getLineID(), args[4]);
                cout << "staged " << Operation::toString(op) << "\n";
            }
            else
            {
                cout << "error: line could not be edited\n";
            }
        }
        else if (action == "delete")
        {
            if (args.size() != 4)
            {
                cout << "error: usage: as <author> delete <n>\n";
                return;
            }

            int pos = 0;
            int lineCount = doc->getLineCount();
            if (!this->parsePositiveInt(args[3], pos) || pos < 1 || pos > lineCount)
            {
                cout << "error: line " << args[3]
                     << " does not exist (the document has " << lineCount << " lines)\n";
                return;
            }

            if (doc->stageDelete(pos))
            {
                const Operation &op = doc->getLastStagedOp();
                cout << "staged " << Operation::toString(op) << "\n";
            }
            else
            {
                cout << "error: line could not be deleted\n";
            }
        }
        else if (action == "embed")
        {
            if (args.size() != 4)
            {
                cout << "error: usage: as <author> embed <name>\n";
                return;
            }

            string targetName = args[3];
            treeNode *targetNode = this->interpreter.getTree()->findNode(targetName, this->interpreter.getTree()->getCurrentFolder());
            if (targetNode == nullptr || targetNode->isFolder())
            {
                cout << "error: " << targetName << " does not exist\n";
                return;
            }

            FileNode *targetFn = static_cast<FileNode *>(targetNode);
            int targetFileId = targetFn->getFileId();
            int currentFileId = fn->getFileId();

            DynamicArray<int> cyclePath;
            if (this->interpreter.getEmbedGraph().wouldCreateCycle(currentFileId, targetFileId, cyclePath))
            {
                cout << "error: embed rejected, it would create a cycle\n";
                cout << this->interpreter.getEmbedGraph().formatCyclePath(cyclePath, this->interpreter.getTree()->getRoot()) << "\n";
                return;
            }

            string embedLine = "{{embed:" + targetName + "}}";
            if (doc->stageAdd(embedLine, author))
            {
                const Operation &op = doc->getLastStagedOp();
                this->indexLineTokens(fileId, op.getLineID(), embedLine);
                cout << "staged " << Operation::toString(op) << "\n";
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

        AVLTree *doc = this->getOrCreateDocument(fileId);
        int total = doc->getLineCount();

        for (int p = 1; p <= total; p++)
        {
            linenode *ln = doc->getline(p);
            if (ln == nullptr)
            {
                continue;
            }

            string indentStr = "";
            for (int k = 0; k < indentLevel; k++)
            {
                indentStr += "    ";
            }

            if (indentLevel == 0)
            {
                cout << p << " [" << ln->getAuthor() << "] " << ln->getText() << "\n";
            }
            else
            {
                cout << indentStr << "[" << ln->getAuthor() << "] " << ln->getText() << "\n";
            }

            DynamicArray<string> embeds;
            EmbedGraph::parseEmbedTokens(ln->getText(), embeds);

            for (int e = 0; e < embeds.getCount(); e++)
            {
                string targetName = embeds.get(e);
                treeNode *targetNode = this->interpreter.getTree()->findNode(targetName, fileNode->getParent());
                if (targetNode == nullptr || targetNode->isFolder())
                {
                    continue;
                }

                FileNode *targetFn = static_cast<FileNode *>(targetNode);
                int targetId = targetFn->getFileId();

                if (indentLevel >= 8)
                {
                    cout << indentStr << "    [embed cycle skipped]\n";
                    continue;
                }

                bool alreadyExpanding = false;
                for (int s = 0; s < expandedStack.getCount(); s++)
                {
                    if (expandedStack.get(s) == targetId)
                    {
                        alreadyExpanding = true;
                        break;
                    }
                }

                if (alreadyExpanding)
                {
                    cout << indentStr << "    [embed cycle skipped]\n";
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
        if (this->splitArgs(line).size() != 1)
        {
            cout << "error: usage: show\n";
            return;
        }

        FileNode *fn = this->requireOpenDocument();
        if (fn == nullptr)
        {
            return;
        }

        unsigned long long fileId = static_cast<unsigned long long>(fn->getFileId());
        AVLTree *doc = this->getOrCreateDocument(fileId);
        DynamicArray<int> expandedStack;
        expandedStack.push(fn->getFileId());
        this->printDocumentWithEmbeds(fileId, 0, expandedStack);

        Commit *head = this->commitHistory.initializeDocumentRoot(fileId, this->interpreter.getTick());
        int headCid = (head != nullptr) ? head->getCommitId() : 1;
        int lines = doc->getLineCount();
        int stagedCount = doc->getStagedCount();

        DynamicArray<string> bl = this->interpreter.getLinkGraph().getBacklinks(fn->getFileId(), this->interpreter.getTree()->getCurrentFolder(), this->interpreter.getTree());
        int backlinksCount = bl.getCount();
        int outLinksCount = 0;

        int vIdx = this->interpreter.getLinkGraph().findVertexIndex(fn->getFileId());
        if (vIdx >= 0)
        {
            outLinksCount = this->interpreter.getLinkGraph().getVertices().get(vIdx).getOutgoingEdges().getCount();
        }

        cout << fn->getName() << " | head c" << headCid << " | " << lines
             << (lines == 1 ? " line | staged " : " lines | staged ")
             << stagedCount << " | links out " << outLinksCount
             << " | backlinks " << backlinksCount << " | blocked 0\n";

    }

    void executeAuthorsCommand(const string &line)
    {

        this->echoIfEnabled(line);
        if (this->splitArgs(line).size() != 1)
        {
            cout << "error: usage: authors\n";
            return;
        }

        FileNode *fn = this->requireOpenDocument();
        if (fn == nullptr)
        {
            return;
        }

        this->getOrCreateDocument(static_cast<unsigned long long>(fn->getFileId()))->authors();

    }

    void executeDiscardCommand(const string &line)
    {

        this->echoIfEnabled(line);
        if (this->splitArgs(line).size() != 1)
        {
            cout << "error: usage: discard\n";
            return;
        }

        FileNode *fn = this->requireOpenDocument();
        if (fn == nullptr)
        {
            return;
        }

        this->getOrCreateDocument(static_cast<unsigned long long>(fn->getFileId()))->discard();

    }

    void executeSaveCommand(const string &line)
    {

        this->echoIfEnabled(line);
        if (this->splitArgs(line).size() != 1)
        {
            cout << "error: usage: save\n";
            return;
        }

        FileNode *fn = this->requireOpenDocument();
        if (fn == nullptr)
        {
            return;
        }

        unsigned long long fileId = static_cast<unsigned long long>(fn->getFileId());
        AVLTree *doc = this->getOrCreateDocument(fileId);

        if (doc != nullptr && doc->getStagedCount() > 0)
        {
            DynamicArray<string> targets;
            for (int p = 1; p <= doc->getLineCount(); p++)
            {
                linenode *ln = doc->getline(p);
                if (ln != nullptr)
                {
                    EmbedGraph::parseEmbedTokens(ln->getText(), targets);
                }
            }

            for (int t = 0; t < targets.getCount(); t++)
            {
                treeNode *targetNode = this->interpreter.getTree()->findNode(targets.get(t), this->interpreter.getTree()->getCurrentFolder());
                if (targetNode != nullptr && !targetNode->isFolder())
                {
                    FileNode *targetFn = static_cast<FileNode *>(targetNode);
                    int targetId = targetFn->getFileId();
                    DynamicArray<int> cyclePath;
                    if (this->interpreter.getEmbedGraph().wouldCreateCycle(fn->getFileId(), targetId, cyclePath))
                    {
                        cout << "error: save rejected, it would create an embed cycle\n";
                        cout << this->interpreter.getEmbedGraph().formatCyclePath(cyclePath, this->interpreter.getTree()->getRoot()) << "\n";
                        return;
                    }
                }
            }

            for (int t = 0; t < targets.getCount(); t++)
            {
                treeNode *targetNode = this->interpreter.getTree()->findNode(targets.get(t), this->interpreter.getTree()->getCurrentFolder());
                if (targetNode != nullptr && !targetNode->isFolder())
                {
                    FileNode *targetFn = static_cast<FileNode *>(targetNode);
                    this->interpreter.getEmbedGraph().addEmbedEdge(fn->getFileId(), targetFn->getFileId());
                }
            }
        }

        bool hadStaged = (doc != nullptr && doc->getStagedCount() > 0);
        this->commitHistory.saveDocument(fileId, doc, this->interpreter.getTick());

        if (hadStaged)
        {
            Commit *savedHead = this->commitHistory.getDocumentHead(fileId);
            if (savedHead != nullptr)
            {
                this->applyLinkOps(fn, savedHead->getOperations());
            }
        }

    }

    void executeLogCommand(const string &line)
    {

        this->echoIfEnabled(line);
        if (this->splitArgs(line).size() != 1)
        {
            cout << "error: usage: log\n";
            return;
        }

        FileNode *fn = this->requireOpenDocument();
        if (fn == nullptr)
        {
            return;
        }

        this->commitHistory.showCommitLog(static_cast<unsigned long long>(fn->getFileId()), this->interpreter.getTick());

    }

    void executeViewCommand(const string &line)
    {

        this->echoIfEnabled(line);
        DynamicArray<string> args = this->splitArgs(line);
        int targetId = 0;

        if (args.size() != 2 || !this->parseCommitId(args[1], targetId))
        {
            cout << "error: usage: view <commit>\n";
            return;
        }

        FileNode *fn = this->requireOpenDocument();
        if (fn == nullptr)
        {
            return;
        }

        this->commitHistory.viewCommitSnapshot(static_cast<unsigned long long>(fn->getFileId()), fn->getName(), targetId, this->interpreter.getTick());

    }

    void executeForkCommand(const string &line)
    {

        this->echoIfEnabled(line);
        DynamicArray<string> args = this->splitArgs(line);

        if (args.size() != 3)
        {
            cout << "error: usage: fork <doc> <new-name>\n";
            return;
        }

        Tree1 *tree = this->interpreter.getTree();
        treeNode *srcNode = tree->resolve(args[1]);

        if (srcNode == nullptr || srcNode->isFolder())
        {
            cout << "error: " << args[1] << " does not exist\n";
            return;
        }

        if (!tree->isValidName(args[2]))
        {
            cout << "error: invalid name \"" << args[2] << "\"\n";
            return;
        }

        if (tree->getTotalDocuments() >= 50)
        {
            cout << "error: limit of 50 documents reached\n";
            return;
        }

        ExplorerNode *currFolder = static_cast<ExplorerNode *>(tree->getCurrentFolder());
        if (currFolder->findChild(args[2]) != nullptr)
        {
            cout << "error: " << args[2] << " already exists in " << tree->absPath(tree->getCurrentFolder()) << "\n";
            return;
        }

        FileNode *srcFile = static_cast<FileNode *>(srcNode);
        unsigned long long srcId = static_cast<unsigned long long>(srcFile->getFileId());
        AVLTree *srcDoc = this->getOrCreateDocument(srcId);

        if (srcDoc->getStagedCount() > 0)
        {
            cout << "error: " << args[1] << " has staged changes; save or discard first\n";
            return;
        }

        if (!tree->insertFile(args[2], this->interpreter.getTick()))
        {
            cout << "error: could not create fork " << args[2] << "\n";
            return;
        }

        FileNode *newFile = static_cast<FileNode *>(currFolder->findChild(args[2]));
        int newFileId = newFile->getFileId();
        AVLTree *forkDoc = nullptr;

        if (this->commitHistory.forkDocument(srcId, args[1], srcDoc, static_cast<unsigned long long>(newFileId), this->interpreter.getTick(), forkDoc))
        {
            this->documents.insert(static_cast<unsigned long long>(newFileId), forkDoc);
            for (int i = 1; i <= forkDoc->getLineCount(); i++)
            {
                linenode *ln = forkDoc->getline(i);
                if (ln != nullptr)
                {
                    this->indexLineTokens(static_cast<unsigned long long>(newFileId), ln->getId(), ln->getText());
                }
            }
            Commit *head = this->commitHistory.getDocumentHead(static_cast<unsigned long long>(newFileId));
            cout << "created " << args[2] << " (F" << newFileId << ") as a fork of " << args[1] << " at c" << head->getCommitId() << "\n";
        }

    }

    void executeCommonCommand(const string &line)
    {

        this->echoIfEnabled(line);
        DynamicArray<string> args = this->splitArgs(line);

        if (args.size() != 3)
        {
            cout << "error: usage: common <doc1> <doc2>\n";
            return;
        }

        Tree1 *tree = this->interpreter.getTree();
        treeNode *nodeA = tree->resolve(args[1]);
        treeNode *nodeB = tree->resolve(args[2]);

        if (nodeA == nullptr || nodeA->isFolder())
        {
            cout << "error: " << args[1] << " does not exist\n";
            return;
        }

        if (nodeB == nullptr || nodeB->isFolder())
        {
            cout << "error: " << args[2] << " does not exist\n";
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

    void executeMergeCommand(const string &line, istream *inputSource = &cin)
    {

        this->echoIfEnabled(line);
        DynamicArray<string> args = this->splitArgs(line);

        if (args.size() != 4 || args[2] != "into")
        {
            cout << "error: usage: merge <incoming> into <current>\n";
            return;
        }

        FileNode *openFile = this->requireOpenDocument();
        if (openFile == nullptr)
        {
            return;
        }

        if (openFile->getName() != args[3])
        {
            cout << "error: " << args[3] << " is not open\n";
            return;
        }

        Tree1 *tree = this->interpreter.getTree();
        treeNode *nodeInc = tree->findNode(args[1], tree->getCurrentFolder());
        if (nodeInc == nullptr || nodeInc->isFolder())
        {
            cout << "error: " << args[1] << " does not exist\n";
            return;
        }

        FileNode *fileInc = static_cast<FileNode *>(nodeInc);
        AVLTree *targetDoc = this->getOrCreateDocument(static_cast<unsigned long long>(openFile->getFileId()));
        AVLTree *incDoc = this->getOrCreateDocument(static_cast<unsigned long long>(fileInc->getFileId()));

        unsigned long long targetFileId = static_cast<unsigned long long>(openFile->getFileId());
        Commit *headBefore = this->commitHistory.getDocumentHead(targetFileId);

        MergeReplay mergeEngine;
        mergeEngine.execute(
            targetFileId, openFile->getName(), targetDoc,
            static_cast<unsigned long long>(fileInc->getFileId()), fileInc->getName(), incDoc,
            this->commitHistory, this->interpreter.getEmbedGraph(), tree->getRoot(),
            tree->getCurrentFolder(), this->interpreter.getTick(), inputSource
        );

        Commit *headAfter = this->commitHistory.getDocumentHead(targetFileId);
        if (headAfter != nullptr && headAfter != headBefore)
        {
            this->applyLinkOps(openFile, headAfter->getOperations());
        }

    }

    void executeSearchCommand(const string &line)
    {

        this->echoIfEnabled(line);
        DynamicArray<string> args = this->splitArgs(line);

        if (args.size() != 2)
        {
            cout << "error: usage: search <word>\n";
            return;
        }

        string query = args[1];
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

        for (int i = 0; i < static_cast<int>(query.length()); i++)
        {
            char c = query[i];
            if (c >= 'A' && c <= 'Z')
            {
                query[i] = c + 32;
            }
            else if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')))
            {
                cout << "error: search takes one word or a prefix ending in *\n";
                return;
            }
        }

        DynamicArray<Posting> postings;
        if (isPrefix)
        {
            this->searchIndex.searchPrefix(query, postings);
        }
        else
        {
            const DynamicArray<Posting> *exact = this->searchIndex.search(query);
            if (exact != nullptr)
            {
                postings = *exact;
            }
        }

        int matchCount = 0;
        HashSet<unsigned long long> matchedDocs;
        Tree1 *tree = this->interpreter.getTree();

        for (int i = 0; i < postings.size(); i++)
        {
            Posting p = postings[i];
            treeNode *fileNode = this->findLiveFileById(tree->getRoot(), p.getFileID());
            if (fileNode == nullptr)
            {
                continue;
            }

            AVLTree **docPtr = this->documents.find(p.getFileID());
            if (docPtr == nullptr || *docPtr == nullptr)
            {
                continue;
            }

            linenode *ln = (*docPtr)->findByID(p.getLineID());
            if (ln == nullptr)
            {
                continue;
            }

            cout << tree->absPath(fileNode) << ":" << (*docPtr)->rank(ln) << " [" << ln->getAuthor() << "] " << ln->getText() << "\n";
            matchCount++;
            matchedDocs.insert(p.getFileID());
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
                     << " in " << matchedDocs.getSize()
                     << (matchedDocs.getSize() == 1 ? " document (bloom: skipped for prefix queries)\n" : " documents (bloom: skipped for prefix queries)\n");
            }
            else
            {
                cout << matchCount << (matchCount == 1 ? " match" : " matches")
                     << " in " << matchedDocs.getSize()
                     << (matchedDocs.getSize() == 1 ? " document\n" : " documents\n");
            }
        }

    }

    InvariantChecker &getInvariantChecker()
    {

        return this->invariantChecker;

    }

    const InvariantChecker &getInvariantChecker() const
    {

        return this->invariantChecker;

    }

    void executeSimilarCommand(const string &line)
    {

        this->echoIfEnabled(line);
        DynamicArray<string> args = this->splitArgs(line);

        if (args.size() < 2 || args.size() > 3)
        {
            cout << "error: usage: similar <k> [percent]\n";
            return;
        }

        int topK = 0;
        for (int i = 0; i < static_cast<int>(args[1].length()); i++)
        {
            if (args[1][i] < '0' || args[1][i] > '9')
            {
                cout << "error: usage: similar <k> [percent]\n";
                return;
            }
            topK = topK * 10 + (args[1][i] - '0');
        }

        int threshold = 80;
        if (args.size() == 3)
        {
            threshold = 0;
            for (int i = 0; i < static_cast<int>(args[2].length()); i++)
            {
                if (args[2][i] < '0' || args[2][i] > '9')
                {
                    cout << "error: usage: similar <k> [percent]\n";
                    return;
                }
                threshold = threshold * 10 + (args[2][i] - '0');
            }
        }

        this->similarityEngine.executeSimilar(
            topK, threshold, this->interpreter.getTree()->getRoot(),
            this->documents, this->commitHistory, this->interpreter.getTick()
        );

    }

    void executeFpTestCommand(const string &line)
    {

        this->echoIfEnabled(line);
        DynamicArray<string> args = this->splitArgs(line);

        if (args.size() != 5)
        {
            cout << "error: usage: fptest <bloom|counting> <m> <k> <n>\n";
            return;
        }

        int m = stoi(args[2]);
        int k = stoi(args[3]);
        int n = stoi(args[4]);

        if (args[1] == "bloom")
        {
            this->similarityEngine.executeFpTestBloom(m, k, n);
        }
        else if (args[1] == "counting")
        {
            this->similarityEngine.executeFpTestCounting(m, k, n);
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
            line, this->interpreter.getTree()->getRoot(),
            this->interpreter.getEmbedGraph(), this->interpreter.getLinkGraph()
        );

    }

    template <typename RunnerType>
    void executeFuzzCommand(const string &line, RunnerType *runner)
    {

        this->echoIfEnabled(line);
        DynamicArray<string> args = this->splitArgs(line);

        if (args.size() != 3)
        {
            cout << "error: usage: fuzz <seed> <count>\n";
            return;
        }

        unsigned int seed = static_cast<unsigned int>(stoul(args[1]));
        int count = stoi(args[2]);

        this->fuzzer.executeFuzz(seed, count, runner);

    }

    void executeUnknownCommand(const string &cmd, const string &line) const
    {

        this->echoIfEnabled(line);
        cout << "error: unknown command \"" << cmd << "\"\n";

    }

};
