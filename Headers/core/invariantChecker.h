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

        for (int i = 0; i < children.getCount(); i++)
        {

            this->collectFiles(children[i], files);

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

        for (int i = 0; i < vertices.getCount(); i++)
        {

            int u = vertices.get(i).getFileId();

            const DynamicArray<LinkEdge> &edges = vertices.get(i).getOutgoingEdges();

            for (int j = 0; j < edges.getCount(); j++)
            {

                int v = edges.get(j).getTargetFileId();

                DynamicArray<int> cyclePath;

                if (embedGraph.wouldCreateCycle(u, v, cyclePath))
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

        int len = static_cast<int>(line.length());

        int i = 5; // past "check"

        while (i < len && (line[i] == ' ' || line[i] == '\t'))
        {

            i++;

        }

        if (i >= len)
        {

            if (this->verifyInvariants(treeRoot, embedGraph, linkGraph))
            {

                cout << "check ok\n";

            }

            return;

        }

        string arg = line.substr(i);

        while (!arg.empty() && (arg[arg.length() - 1] == ' ' || arg[arg.length() - 1] == '\t' || arg[arg.length() - 1] == '\r'))
        {

            arg.pop_back();

        }

        if (arg == "on")
        {

            this->autoCheckEnabled = true;

        }
        else if (arg == "off")
        {

            this->autoCheckEnabled = false;

        }
        else
        {

            cout << "error: usage: check [on|off]\n";

        }

    }

};
