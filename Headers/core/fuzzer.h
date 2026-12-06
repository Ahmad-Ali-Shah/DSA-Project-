#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"

class Fuzzer
{

private:

    unsigned int state;

    unsigned int nextRandom()
    {

        this->state = static_cast<unsigned int>((static_cast<unsigned long long>(this->state) * 1103515245ULL + 12345ULL) % 2147483648ULL);
        return this->state;

    }

    int nextInt(int minimumValue, int maximumValue)
    {

        if (minimumValue >= maximumValue)
        {

            return minimumValue;

        }

        unsigned int range = static_cast<unsigned int>(maximumValue - minimumValue + 1);
        return minimumValue + static_cast<int>(this->nextRandom() % range);

    }

    void emitCommand(ofstream &outputFile, const string &commandLine, int &emittedCount)
    {

        outputFile << commandLine << "\n";
        emittedCount++;

    }

public:

    Fuzzer(unsigned int seed = 42)
    {

        this->state = seed;

    }

    template <typename RunnerType>
    void executeFuzz(unsigned int seed, int commandCount, RunnerType *runner)
    {

        this->state = seed;

        string filename = "fuzz_" + to_string(seed) + ".txt";
        ofstream outputFile(filename.c_str());

        if (!outputFile.is_open())
        {

            cout << "error: could not open " << filename << " for writing\n";
            return;

        }

        string folderName = "fuzzdir_" + to_string(seed);
        string baseDoc = "base.txt";
        string helperDoc = "helper.txt";
        string forkDoc = "branch.txt";

        outputFile << "check on\n";

        int emitted = 0;

        if (commandCount < 12)
        {

            while (emitted < commandCount)
            {

                int pick = this->nextInt(0, 2);

                if (pick == 0)
                {

                    this->emitCommand(outputFile, "pwd", emitted);

                }
                else if (pick == 1)
                {

                    this->emitCommand(outputFile, "ls", emitted);

                }
                else
                {

                    this->emitCommand(outputFile, "bin", emitted);

                }

            }

            outputFile << "check off\n";
            outputFile.close();

            if (runner != nullptr)
            {

                cout << "fuzz " << seed << ": " << commandCount << " commands run, written to " << filename << "\n";
                runner->dispatchLine("run " + filename);

            }

            return;

        }

        this->emitCommand(outputFile, "mkdir " + folderName, emitted);
        this->emitCommand(outputFile, "cd " + folderName, emitted);
        this->emitCommand(outputFile, "new " + helperDoc, emitted);
        this->emitCommand(outputFile, "open " + helperDoc, emitted);
        this->emitCommand(outputFile, "as author1 add \"Shared reference helper line\"", emitted);
        this->emitCommand(outputFile, "save", emitted);
        this->emitCommand(outputFile, "new " + baseDoc, emitted);
        this->emitCommand(outputFile, "open " + baseDoc, emitted);
        this->emitCommand(outputFile, "as author1 add \"Initial fuzz baseline content\"", emitted);
        this->emitCommand(outputFile, "as author1 embed " + helperDoc, emitted);
        this->emitCommand(outputFile, "save", emitted);
        this->emitCommand(outputFile, "fork " + baseDoc + " " + forkDoc, emitted);

        int nextBinId = 1;
        bool blockWordActive = false;
        bool baseStarred = false;
        int tempDocCounter = 1;
        int baseLineCount = 2;
        int stepIndex = 0;

        while (emitted < commandCount)
        {

            int remaining = commandCount - emitted;
            int action = this->nextInt(0, 10);
            stepIndex++;

            if (action == 0 && remaining >= 3)
            {

                this->emitCommand(outputFile, "open " + baseDoc, emitted);

                if (baseLineCount >= 20)
                {

                    this->emitCommand(outputFile, "as author2 delete 3", emitted);
                    this->emitCommand(outputFile, "save", emitted);
                    baseLineCount--;

                }
                else
                {

                    this->emitCommand(outputFile, "as author1 add \"Alpha note " + to_string(stepIndex) + " linking [[" + helperDoc + "]]\"", emitted);
                    this->emitCommand(outputFile, "save", emitted);
                    baseLineCount++;

                }

            }
            else if (action == 1 && remaining >= 3)
            {

                this->emitCommand(outputFile, "open " + baseDoc, emitted);
                this->emitCommand(outputFile, "as author2 edit 1 \"Edited baseline " + to_string(stepIndex) + "\"", emitted);
                this->emitCommand(outputFile, "save", emitted);

            }
            else if (action == 2 && remaining >= 8)
            {

                // Fork-conflict merge exercising keep or take deterministically (answer line does not count as a command)
                this->emitCommand(outputFile, "open " + baseDoc, emitted);
                this->emitCommand(outputFile, "as author1 edit 1 \"Base conflict version " + to_string(stepIndex) + "\"", emitted);
                this->emitCommand(outputFile, "save", emitted);
                this->emitCommand(outputFile, "open " + forkDoc, emitted);
                this->emitCommand(outputFile, "as author2 edit 1 \"Fork conflict version " + to_string(stepIndex) + "\"", emitted);
                this->emitCommand(outputFile, "save", emitted);
                this->emitCommand(outputFile, "open " + baseDoc, emitted);
                this->emitCommand(outputFile, "merge " + forkDoc + " into " + baseDoc, emitted);

                if (this->nextInt(0, 1) == 0)
                {

                    outputFile << "keep\n";

                }
                else
                {

                    outputFile << "take\n";

                }

            }
            else if (action == 3 && remaining >= 10)
            {

                // Full recycle bin cycle ending with emptybin so 50-doc cap is never exceeded
                string tempName = "tmp_" + to_string(tempDocCounter++) + ".txt";
                this->emitCommand(outputFile, "new " + tempName, emitted);
                this->emitCommand(outputFile, "open " + tempName, emitted);
                this->emitCommand(outputFile, "as author3 add \"Temporary document " + to_string(stepIndex) + "\"", emitted);
                this->emitCommand(outputFile, "save", emitted);
                this->emitCommand(outputFile, "open " + baseDoc, emitted);
                this->emitCommand(outputFile, "rm " + tempName, emitted);
                this->emitCommand(outputFile, "bin", emitted);
                this->emitCommand(outputFile, "restore " + to_string(nextBinId++), emitted);
                this->emitCommand(outputFile, "rm " + tempName, emitted);
                nextBinId++;
                this->emitCommand(outputFile, "emptybin", emitted);

            }
            else if (action == 4 && ((!blockWordActive && remaining >= 2) || (blockWordActive && remaining >= 4)))
            {

                if (!blockWordActive)
                {

                    this->emitCommand(outputFile, "block forbidden", emitted);
                    this->emitCommand(outputFile, "blocked", emitted);
                    blockWordActive = true;

                }
                else
                {

                    this->emitCommand(outputFile, "open " + baseDoc, emitted);
                    this->emitCommand(outputFile, "as author1 edit 1 \"Line with forbidden token " + to_string(stepIndex) + "\"", emitted);
                    this->emitCommand(outputFile, "save", emitted);
                    this->emitCommand(outputFile, "unblock forbidden", emitted);
                    blockWordActive = false;

                }

            }
            else if (action == 5 && remaining >= 2)
            {

                this->emitCommand(outputFile, "search alpha", emitted);
                this->emitCommand(outputFile, "search bas*", emitted);

            }
            else if (action == 6 && remaining >= 3)
            {

                this->emitCommand(outputFile, "open " + baseDoc, emitted);
                this->emitCommand(outputFile, "show", emitted);
                this->emitCommand(outputFile, "authors", emitted);

            }
            else if (action == 7 && remaining >= 3)
            {

                this->emitCommand(outputFile, "open " + baseDoc, emitted);
                this->emitCommand(outputFile, "as author2 insert 1 \"Scratch staged insert " + to_string(stepIndex) + "\"", emitted);
                this->emitCommand(outputFile, "discard", emitted);

            }
            else if (action == 8 && remaining >= 4)
            {

                this->emitCommand(outputFile, "open " + helperDoc, emitted);
                this->emitCommand(outputFile, "backlinks", emitted);
                this->emitCommand(outputFile, "open " + baseDoc, emitted);
                this->emitCommand(outputFile, "related 2", emitted);

            }
            else if (action == 9 && remaining >= 2)
            {

                this->emitCommand(outputFile, "common " + baseDoc + " " + forkDoc, emitted);
                this->emitCommand(outputFile, "similar 3 10", emitted);

            }
            else if (action == 10 && remaining >= 1)
            {

                if (!baseStarred)
                {

                    this->emitCommand(outputFile, "star " + baseDoc, emitted);
                    baseStarred = true;

                }
                else
                {

                    this->emitCommand(outputFile, "unstar " + baseDoc, emitted);
                    baseStarred = false;

                }

            }
            else
            {

                int single = this->nextInt(0, 5);

                if (single == 0)
                {

                    this->emitCommand(outputFile, "ls", emitted);

                }
                else if (single == 1)
                {

                    this->emitCommand(outputFile, "pwd", emitted);

                }
                else if (single == 2)
                {

                    this->emitCommand(outputFile, "broken", emitted);

                }
                else if (single == 3)
                {

                    this->emitCommand(outputFile, "orphans", emitted);

                }
                else if (single == 4)
                {

                    this->emitCommand(outputFile, "props " + baseDoc, emitted);

                }
                else
                {

                    this->emitCommand(outputFile, "search bas*", emitted);

                }

            }

        }

        outputFile << "check off\n";
        outputFile.close();

        if (runner != nullptr)
        {

            cout << "fuzz " << seed << ": " << commandCount << " commands run, written to " << filename << "\n";
            runner->dispatchLine("run " + filename);

        }

    }

};
