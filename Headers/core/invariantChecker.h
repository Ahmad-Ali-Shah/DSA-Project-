#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../graph/embedGraph.h"
#include "../graph/linkGraph.h"
#include "../explorer/NthtreeArrayNode.h"
#include "../explorer/fileNode.h"

class InvariantChecker
{

private:

    bool autoCheckEnabled;

    void collectFiles(treeNode *node, DynamicArray<FileNode *> &files) const
    {

        if (node == nullptr)
        {

            return;

        }

        if (!node->isFolder())
        {

            files.push(static_cast<FileNode *>(node));

            return;

        }

        ExplorerNode *folder = static_cast<ExplorerNode *>(node);

        const DynamicArray<treeNode *> &children = folder->getChildren();

        for (int index = 0; index < children.getCount(); index++)
        {

            this->collectFiles(children[index], files);

        }

    }

public:

    InvariantChecker()
    {

        this->autoCheckEnabled = false;

    }

    bool isAutoCheckEnabled() const
    {

        return this->autoCheckEnabled;

    }

    void setAutoCheck(bool enabled)
    {

        this->autoCheckEnabled = enabled;

    }

    bool verifyInvariants(treeNode *treeRoot, EmbedGraph &embedGraph, LinkGraph &linkGraph)
    {

        DynamicArray<FileNode *> files;

        this->collectFiles(treeRoot, files);

        int totalDocs = files.size();

        if (totalDocs > 50)
        {

            cout << "error: invariant failed: document limit exceeded (" << totalDocs << " > 50)\n";

            return false;

        }

        const DynamicArray<LinkVertex> &vertices = embedGraph.getVertices();

        for (int index = 0; index < vertices.getCount(); index++)
        {

            int sourceFileId = vertices.get(index).getFileId();

            const DynamicArray<LinkEdge> &edges = vertices.get(index).getOutgoingEdges();

            for (int edgeIndex = 0; edgeIndex < edges.getCount(); edgeIndex++)
            {

                int targetFileId = edges.get(edgeIndex).getTargetFileId();

                DynamicArray<int> cyclePath;

                if (embedGraph.wouldCreateCycle(sourceFileId, targetFileId, cyclePath))
                {

                    cout << "error: invariant failed: embed graph contains a cycle\n";

                    return false;

                }

            }

        }

        (void)linkGraph;

        return true;

    }

    void handleCheckCommand(const string &line, treeNode *treeRoot, EmbedGraph &embedGraph, LinkGraph &linkGraph)
    {

        int lineLength = static_cast<int>(line.length());

        int index = 5; // past "check"

        while (index < lineLength && (line[index] == ' ' || line[index] == '\t'))
        {

            index++;

        }

        if (index >= lineLength)
        {

            if (this->verifyInvariants(treeRoot, embedGraph, linkGraph))
            {

                cout << "check ok\n";

            }

            return;

        }

        string modeArgument = line.substr(index);

        while (!modeArgument.empty() && (modeArgument[modeArgument.length() - 1] == ' ' || modeArgument[modeArgument.length() - 1] == '\t' || modeArgument[modeArgument.length() - 1] == '\r'))
        {

            modeArgument.pop_back();

        }

        if (modeArgument == "on")
        {

            this->autoCheckEnabled = true;

        }
        else if (modeArgument == "off")
        {

            this->autoCheckEnabled = false;

        }
        else
        {

            cout << "error: usage: check [on|off]\n";

        }

    }

};
