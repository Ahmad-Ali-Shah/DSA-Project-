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
#include "../explorer/explorerNode.h"
#include "../explorer/fileNode.h"
#include "../commit/commitHistory.h"

class SimilarityEngine
{

private:

    int roundHalfUp(double value) const
    {

        return roundHalfUpValue(value);

    }

    string getNodePath(treeNode *node) const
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

        treeNode *currentNode = node;

        while (currentNode != nullptr && currentNode->getParent() != nullptr)
        {

            path = "/" + currentNode->getName() + path;

            currentNode = currentNode->getParent();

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

        for (int index = 0; index < children.getCount(); index++)
        {

            this->collectLiveFiles(children[index], files);

        }

    }

    void extractShingles(AVLTree *document, DynamicArray<string> &shinglesOut) const
    {

        if (document == nullptr)
        {

            return;

        }

        DynamicArray<string> allTokens;

        for (int linePosition = 1; linePosition <= document->getLineCount(); linePosition++)
        {

            linenode *lineNode = document->getline(linePosition);

            if (lineNode != nullptr)
            {

                DynamicArray<string> lineTokens;

                Tokenizer().tokenize(lineNode->getText(), lineTokens);

                for (int tokenIndex = 0; tokenIndex < lineTokens.size(); tokenIndex++)
                {

                    allTokens.push(lineTokens[tokenIndex]);

                }

            }

        }

        if (allTokens.size() < 3)
        {

            return;

        }

        HashSet<string> seen;

        for (int index = 0; index + 2 < allTokens.size(); index++)
        {

            string shingle = allTokens[index] + " " + allTokens[index + 1] + " " + allTokens[index + 2];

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
        for (int index = 0; index < allFiles.size() - 1; index++)
        {

            for (int secondIndex = 0; secondIndex < allFiles.size() - index - 1; secondIndex++)
            {

                if (allFiles[secondIndex]->getFileId() > allFiles[secondIndex + 1]->getFileId())
                {

                    FileNode *temp = allFiles[secondIndex];

                    allFiles[secondIndex] = allFiles[secondIndex + 1];

                    allFiles[secondIndex + 1] = temp;

                }

            }

        }

        DynamicArray<FileNode *> eligibleFiles;

        DynamicArray<DynamicArray<string>> fileShingles;

        DynamicArray<BloomFilter *> fileFilters;

        DynamicArray<HashSet<string> *> fileHashSets;

        for (int fileIndex = 0; fileIndex < allFiles.size(); fileIndex++)
        {

            FileNode *fileNode = allFiles[fileIndex];

            AVLTree **documentPointer = documents.find(static_cast<unsigned long long>(fileNode->getFileId()));

            AVLTree *document = (documentPointer != nullptr) ? *documentPointer : nullptr;

            DynamicArray<string> shingles;

            this->extractShingles(document, shingles);

            if (shingles.size() > 0)
            {

                eligibleFiles.push(fileNode);

                fileShingles.push(shingles);

                int shingleCount = shingles.size();

                int bitCount = 10 * shingleCount;

                int hashCount = 7;

                BloomFilter *bloomFilter = new BloomFilter(bitCount, hashCount);

                HashSet<string> *hashSet = new HashSet<string>();

                for (int shingleIndex = 0; shingleIndex < shingles.size(); shingleIndex++)
                {

                    bloomFilter->insert(shingles[shingleIndex]);

                    hashSet->insert(shingles[shingleIndex]);

                }

                fileFilters.push(bloomFilter);

                fileHashSets.push(hashSet);

            }

        }

        MinHeap heap(topK);

        int visitCounter = 0;

        for (int index = 0; index < eligibleFiles.size(); index++)
        {

            for (int secondIndex = index + 1; secondIndex < eligibleFiles.size(); secondIndex++)
            {

                visitCounter++;

                const DynamicArray<string> &shinglesA = fileShingles[index];

                const DynamicArray<string> &shinglesB = fileShingles[secondIndex];

                BloomFilter *firstBloomFilter = fileFilters[index];

                BloomFilter *secondBloomFilter = fileFilters[secondIndex];

                HashSet<string> *firstHashSet = fileHashSets[index];

                HashSet<string> *secondHashSet = fileHashSets[secondIndex];

                int bloomMatchAInB = 0;

                int exactMatchAInB = 0;

                for (int shingleIndex = 0; shingleIndex < shinglesA.size(); shingleIndex++)
                {

                    if (secondBloomFilter->contains(shinglesA[shingleIndex]))
                    {

                        bloomMatchAInB++;

                    }

                    if (secondHashSet->contains(shinglesA[shingleIndex]))
                    {

                        exactMatchAInB++;

                    }

                }

                int bloomMatchBInA = 0;

                int exactMatchBInA = 0;

                for (int shingleIndex = 0; shingleIndex < shinglesB.size(); shingleIndex++)
                {

                    if (firstBloomFilter->contains(shinglesB[shingleIndex]))
                    {

                        bloomMatchBInA++;

                    }

                    if (firstHashSet->contains(shinglesB[shingleIndex]))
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

                    SimilarityPair pair(bloomScore, exactScore, visitCounter, eligibleFiles[index]->getFileId(), eligibleFiles[secondIndex]->getFileId());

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

            for (int rankIndex = 0; rankIndex < topPairs.size(); rankIndex++)
            {

                const SimilarityPair &linePosition = topPairs[rankIndex];

                FileNode *fileA = nullptr;

                FileNode *fileB = nullptr;

                for (int fileIndex = 0; fileIndex < allFiles.size(); fileIndex++)
                {

                    if (allFiles[fileIndex]->getFileId() == linePosition.getFirstFileID())
                    {

                        fileA = allFiles[fileIndex];

                    }

                    if (allFiles[fileIndex]->getFileId() == linePosition.getSecondFileID())
                    {

                        fileB = allFiles[fileIndex];

                    }

                }

                string pathA = (fileA != nullptr) ? getNodePath(fileA) : "";

                string pathB = (fileB != nullptr) ? getNodePath(fileB) : "";

                int bloomPercentage = roundHalfUp(linePosition.getScore() * 100.0);

                int exactPercentage = roundHalfUp(linePosition.getExact() * 100.0);

                string note = "";

                if (fileA != nullptr && fileB != nullptr)
                {

                    Commit *headA = commitHistory.initializeDocumentRoot(static_cast<unsigned long long>(fileA->getFileId()), tick);

                    Commit *headB = commitHistory.initializeDocumentRoot(static_cast<unsigned long long>(fileB->getFileId()), tick);

                    int aheadA = 0;

                    int aheadB = 0;

                    Commit *lowestCommonAncestor = commitHistory.getDag().findLowestCommonAncestor(headA, headB, aheadA, aheadB);

                    if (lowestCommonAncestor != nullptr)
                    {

                        note = " fork-related (LCA c" + to_string(lowestCommonAncestor->getCommitId()) + ")";

                    }

                }

                cout << (rankIndex + 1) << " " << pathA << " " << pathB << " "
                     << bloomPercentage << "% " << exactPercentage << "%" << note << "\n";

            }

        }

        for (int fileIndex = 0; fileIndex < fileFilters.size(); fileIndex++)
        {

            delete fileFilters[fileIndex];

            delete fileHashSets[fileIndex];

        }

    }

    void executeFpTestBloom(int bitCount, int hashCount, int shingleCount)
    {

        BloomFilter bloomFilter(bitCount, hashCount);

        for (int index = 0; index < shingleCount; index++)
        {

            bloomFilter.insert("w" + to_string(index));

        }

        int falsePositiveCount = 0;

        int totalQueries = 10000;

        for (int index = 0; index < totalQueries; index++)
        {

            if (bloomFilter.contains("x" + to_string(index)))
            {

                falsePositiveCount++;

            }

        }

        double measuredRate = (static_cast<double>(falsePositiveCount) * 100.0) / static_cast<double>(totalQueries);

        double exponent = -static_cast<double>(hashCount * shingleCount) / static_cast<double>(bitCount);

        double zeroBitProbability = exp(exponent);

        double theoreticalRate = pow(1.0 - zeroBitProbability, static_cast<double>(hashCount)) * 100.0;

        char measuredBuffer[32];

        char formulaBuffer[32];

        snprintf(measuredBuffer, sizeof(measuredBuffer), "%.2f", measuredRate);

        snprintf(formulaBuffer, sizeof(formulaBuffer), "%.2f", theoreticalRate);

        cout << "fptest bloom m=" << bitCount << " k=" << hashCount << " n=" << shingleCount << "\n";

        cout << "formula : " << formulaBuffer << "% (1 - e^(-kn/m))^k\n";

        cout << "measured : " << measuredBuffer << "% (" << falsePositiveCount << " of " << totalQueries << " queries answered \"probably present\")\n";

    }

    void executeFpTestCounting(int bitCount, int hashCount, int shingleCount)
    {

        CountingBloomFilter countingBloomFilter(bitCount, hashCount);

        for (int index = 0; index < shingleCount; index++)
        {

            countingBloomFilter.insert("w" + to_string(index));

        }

        int falsePositiveCount = 0;

        int totalQueries = 10000;

        for (int index = 0; index < totalQueries; index++)
        {

            if (countingBloomFilter.contains("x" + to_string(index)))
            {

                falsePositiveCount++;

            }

        }

        double measuredRate = (static_cast<double>(falsePositiveCount) * 100.0) / static_cast<double>(totalQueries);

        double exponent = -static_cast<double>(hashCount * shingleCount) / static_cast<double>(bitCount);

        double zeroBitProbability = exp(exponent);

        double theoreticalRate = pow(1.0 - zeroBitProbability, static_cast<double>(hashCount)) * 100.0;

        char measuredBuffer[32];

        char formulaBuffer[32];

        snprintf(measuredBuffer, sizeof(measuredBuffer), "%.2f", measuredRate);

        snprintf(formulaBuffer, sizeof(formulaBuffer), "%.2f", theoreticalRate);

        cout << "fptest counting m=" << bitCount << " k=" << hashCount << " n=" << shingleCount << "\n";

        cout << "formula : " << formulaBuffer << "% (1 - e^(-kn/m))^k\n";

        cout << "measured : " << measuredBuffer << "% (" << falsePositiveCount << " of " << totalQueries << " queries answered \"probably present\")\n";

        cout << "saturated : " << countingBloomFilter.getSaturatedCount() << " counters\n";

    }

};
