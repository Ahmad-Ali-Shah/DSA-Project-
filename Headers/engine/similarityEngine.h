#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../dataStructures/hashSet.h"
#include "../dataStructures/hashMap.h"
#include "../dataStructures/tokenizer.h"
#include "../dataStructures/minHeap.h"
#include "../dataStructures/similarityPair.h"
#include "../dataStructures/bloomFilter.h"
#include "../dataStructures/countingBloomFilter.h"
#include "../document/avl.h"
#include "../explorer/NthtreeArrayNode.h"
#include "../explorer/fileNode.h"
#include "../commit/commitHistory.h"

class SimilarityEngine
{

private:

    static int roundHalfUp(double value)
    {

        return static_cast<int>(floor(value + 0.5));

    }

    static string getNodePath(treeNode *node)
    {

        if (node == nullptr)
        {

            return "";

        }

        if (node->getParent() == nullptr)
        {

            return "/";

        }

        string path = "";

        treeNode *curr = node;

        while (curr != nullptr && curr->getParent() != nullptr)
        {

            path = "/" + curr->getName() + path;

            curr = curr->getParent();

        }

        return path;

    }

    void collectLiveFiles(treeNode *node, DynamicArray<FileNode *> &files) const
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

            this->collectLiveFiles(children[i], files);

        }

    }

    void extractShingles(AVLTree *doc, DynamicArray<string> &shinglesOut) const
    {

        if (doc == nullptr)
        {

            return;

        }

        DynamicArray<string> allTokens;

        for (int p = 1; p <= doc->getLineCount(); p++)
        {

            linenode *ln = doc->getline(p);

            if (ln != nullptr)
            {

                DynamicArray<string> lineTokens;

                Tokenizer::tokenize(ln->getText(), lineTokens);

                for (int t = 0; t < lineTokens.size(); t++)
                {

                    allTokens.push(lineTokens[t]);

                }

            }

        }

        if (allTokens.size() < 3)
        {

            return;

        }

        HashSet<string> seen;

        for (int i = 0; i + 2 < allTokens.size(); i++)
        {

            string shingle = allTokens[i] + " " + allTokens[i + 1] + " " + allTokens[i + 2];

            if (seen.insert(shingle))
            {

                shinglesOut.push(shingle);

            }

        }

    }

public:

    SimilarityEngine()
    {

    }

    void executeSimilar(int topK, int threshold, treeNode *treeRoot,
                        HashMap<unsigned long long, AVLTree *> &documents,
                        CommitHistory &commitHistory, int tick)
    {

        if (topK <= 0)
        {

            return;

        }

        DynamicArray<FileNode *> allFiles;

        this->collectLiveFiles(treeRoot, allFiles);

        // Sort files by FileID ascending
        for (int i = 0; i < allFiles.size() - 1; i++)
        {

            for (int j = 0; j < allFiles.size() - i - 1; j++)
            {

                if (allFiles[j]->getFileId() > allFiles[j + 1]->getFileId())
                {

                    FileNode *temp = allFiles[j];

                    allFiles[j] = allFiles[j + 1];

                    allFiles[j + 1] = temp;

                }

            }

        }

        DynamicArray<FileNode *> eligibleFiles;

        DynamicArray<DynamicArray<string>> fileShingles;

        DynamicArray<BloomFilter *> fileFilters;

        DynamicArray<HashSet<string> *> fileHashSets;

        for (int f = 0; f < allFiles.size(); f++)
        {

            FileNode *fn = allFiles[f];

            AVLTree **docPtr = documents.find(static_cast<unsigned long long>(fn->getFileId()));

            AVLTree *doc = (docPtr != nullptr) ? *docPtr : nullptr;

            DynamicArray<string> shingles;

            this->extractShingles(doc, shingles);

            if (shingles.size() > 0)
            {

                eligibleFiles.push(fn);

                fileShingles.push(shingles);

                int n = shingles.size();

                int m = 10 * n;

                int k = 7;

                BloomFilter *bf = new BloomFilter(m, k);

                HashSet<string> *hs = new HashSet<string>();

                for (int s = 0; s < shingles.size(); s++)
                {

                    bf->insert(shingles[s]);

                    hs->insert(shingles[s]);

                }

                fileFilters.push(bf);

                fileHashSets.push(hs);

            }

        }

        MinHeap heap(topK);

        int visitCounter = 0;

        for (int i = 0; i < eligibleFiles.size(); i++)
        {

            for (int j = i + 1; j < eligibleFiles.size(); j++)
            {

                visitCounter++;

                const DynamicArray<string> &shinglesA = fileShingles[i];

                const DynamicArray<string> &shinglesB = fileShingles[j];

                BloomFilter *bfA = fileFilters[i];

                BloomFilter *bfB = fileFilters[j];

                HashSet<string> *hsA = fileHashSets[i];

                HashSet<string> *hsB = fileHashSets[j];

                int bloomMatchAInB = 0;

                int exactMatchAInB = 0;

                for (int s = 0; s < shinglesA.size(); s++)
                {

                    if (bfB->contains(shinglesA[s]))
                    {

                        bloomMatchAInB++;

                    }

                    if (hsB->contains(shinglesA[s]))
                    {

                        exactMatchAInB++;

                    }

                }

                int bloomMatchBInA = 0;

                int exactMatchBInA = 0;

                for (int s = 0; s < shinglesB.size(); s++)
                {

                    if (bfA->contains(shinglesB[s]))
                    {

                        bloomMatchBInA++;

                    }

                    if (hsA->contains(shinglesB[s]))
                    {

                        exactMatchBInA++;

                    }

                }

                double contBloomA = static_cast<double>(bloomMatchAInB) / static_cast<double>(shinglesA.size());

                double contBloomB = static_cast<double>(bloomMatchBInA) / static_cast<double>(shinglesB.size());

                double bloomScore = (contBloomA > contBloomB) ? contBloomA : contBloomB;

                double contExactA = static_cast<double>(exactMatchAInB) / static_cast<double>(shinglesA.size());

                double contExactB = static_cast<double>(exactMatchBInA) / static_cast<double>(shinglesB.size());

                double exactScore = (contExactA > contExactB) ? contExactA : contExactB;

                if (roundHalfUp(bloomScore * 100.0) >= threshold)
                {

                    SimilarityPair pair(bloomScore, exactScore, visitCounter, eligibleFiles[i]->getFileId(), eligibleFiles[j]->getFileId());

                    heap.insert(pair);

                }

            }

        }

        if (heap.isEmpty())
        {

            cout << "no pairs at or above " << threshold << "%\n";

        }
        else
        {

            DynamicArray<SimilarityPair> topPairs;

            heap.getDescending(topPairs);

            cout << "rank A B bloom exact note\n";

            for (int r = 0; r < topPairs.size(); r++)
            {

                const SimilarityPair &p = topPairs[r];

                FileNode *fileA = nullptr;

                FileNode *fileB = nullptr;

                for (int f = 0; f < allFiles.size(); f++)
                {

                    if (allFiles[f]->getFileId() == p.getFirstFileID())
                    {

                        fileA = allFiles[f];

                    }

                    if (allFiles[f]->getFileId() == p.getSecondFileID())
                    {

                        fileB = allFiles[f];

                    }

                }

                string pathA = (fileA != nullptr) ? getNodePath(fileA) : "";

                string pathB = (fileB != nullptr) ? getNodePath(fileB) : "";

                int bloomPct = roundHalfUp(p.getScore() * 100.0);

                int exactPct = roundHalfUp(p.getExact() * 100.0);

                string note = "";

                if (fileA != nullptr && fileB != nullptr)
                {

                    Commit *headA = commitHistory.initializeDocumentRoot(static_cast<unsigned long long>(fileA->getFileId()), tick);

                    Commit *headB = commitHistory.initializeDocumentRoot(static_cast<unsigned long long>(fileB->getFileId()), tick);

                    int aheadA = 0;

                    int aheadB = 0;

                    Commit *lca = commitHistory.getDag().findLowestCommonAncestor(headA, headB, aheadA, aheadB);

                    if (lca != nullptr)
                    {

                        note = " fork-related (LCA c" + to_string(lca->getCommitId()) + ")";

                    }

                }

                cout << (r + 1) << " " << pathA << " " << pathB << " "
                     << bloomPct << "% " << exactPct << "%" << note << "\n";

            }

        }

        for (int f = 0; f < fileFilters.size(); f++)
        {

            delete fileFilters[f];

            delete fileHashSets[f];

        }

    }

    void executeFpTestBloom(int m, int k, int n)
    {

        BloomFilter bf(m, k);

        for (int i = 0; i < n; i++)
        {

            bf.insert("w" + to_string(i));

        }

        int fpCount = 0;

        int totalQueries = 10000;

        for (int i = 0; i < totalQueries; i++)
        {

            if (bf.contains("x" + to_string(i)))
            {

                fpCount++;

            }

        }

        double measuredRate = (static_cast<double>(fpCount) * 100.0) / static_cast<double>(totalQueries);

        double exponent = -static_cast<double>(k * n) / static_cast<double>(m);

        double p0 = exp(exponent);

        double theoreticalRate = pow(1.0 - p0, static_cast<double>(k)) * 100.0;

        char bufMeasured[32];

        char bufFormula[32];

        snprintf(bufMeasured, sizeof(bufMeasured), "%.1f", measuredRate);

        snprintf(bufFormula, sizeof(bufFormula), "%.1f", theoreticalRate);

        cout << "fptest bloom m=" << m << " k=" << k << " n=" << n << "\n";

        cout << "measured: " << bufMeasured << "% (" << fpCount << " of " << totalQueries << ")\n";

        cout << "formula:  " << bufFormula << "%\n";

    }

    void executeFpTestCounting(int m, int k, int n)
    {

        CountingBloomFilter cbf(m, k);

        for (int i = 0; i < n; i++)
        {

            cbf.insert("w" + to_string(i));

        }

        int fpCount = 0;

        int totalQueries = 10000;

        for (int i = 0; i < totalQueries; i++)
        {

            if (cbf.contains("x" + to_string(i)))
            {

                fpCount++;

            }

        }

        double measuredRate = (static_cast<double>(fpCount) * 100.0) / static_cast<double>(totalQueries);

        double exponent = -static_cast<double>(k * n) / static_cast<double>(m);

        double p0 = exp(exponent);

        double theoreticalRate = pow(1.0 - p0, static_cast<double>(k)) * 100.0;

        char bufMeasured[32];

        char bufFormula[32];

        snprintf(bufMeasured, sizeof(bufMeasured), "%.1f", measuredRate);

        snprintf(bufFormula, sizeof(bufFormula), "%.1f", theoreticalRate);

        cout << "fptest counting m=" << m << " k=" << k << " n=" << n << "\n";

        cout << "measured:   " << bufMeasured << "% (" << fpCount << " of " << totalQueries << ")\n";

        cout << "formula:    " << bufFormula << "%\n";

        cout << "saturated:  " << cbf.getSaturatedCount() << " counters\n";

    }

};
