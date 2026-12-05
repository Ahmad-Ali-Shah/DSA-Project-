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
        outputFile << "mkdir " << folderName << "\n";
        outputFile << "cd " << folderName << "\n";
        outputFile << "new " << helperDoc << "\n";
        outputFile << "open " << helperDoc << "\n";
        outputFile << "as alice add \"Shared reference helper line\"\n";
        outputFile << "save\n";
        outputFile << "new " << baseDoc << "\n";
        outputFile << "open " << baseDoc << "\n";
        outputFile << "as alice add \"Initial fuzz baseline content\"\n";
        outputFile << "as alice embed " << helperDoc << "\n";
        outputFile << "save\n";
        outputFile << "fork " << baseDoc << " " << forkDoc << "\n";

        int nextBinId = 1;
        bool blockWordActive = false;
        int tempDocCounter = 1;

        for (int commandIndex = 0; commandIndex < commandCount; commandIndex++)
        {

            int action = this->nextInt(0, 9);

            if (action == 0)
            {

                outputFile << "open " << baseDoc << "\n";
                outputFile << "as alice add \"Alpha note " << commandIndex << " linking [[" << helperDoc << "]]\"\n";
                outputFile << "save\n";

            }
            else if (action == 1)
            {

                outputFile << "open " << baseDoc << "\n";
                outputFile << "as bob edit 1 \"Edited baseline " << commandIndex << "\"\n";
                outputFile << "save\n";

            }
            else if (action == 2)
            {

                // Fork-conflict merge exercising keep or take deterministically
                outputFile << "open " << baseDoc << "\n";
                outputFile << "as alice edit 1 \"Base conflict version " << commandIndex << "\"\n";
                outputFile << "save\n";
                outputFile << "open " << forkDoc << "\n";
                outputFile << "as bob edit 1 \"Fork conflict version " << commandIndex << "\"\n";
                outputFile << "save\n";
                outputFile << "open " << baseDoc << "\n";
                outputFile << "merge " << forkDoc << " into " << baseDoc << "\n";

                if (this->nextInt(0, 1) == 0)
                {

                    outputFile << "keep\n";

                }
                else
                {

                    outputFile << "take\n";

                }

            }
            else if (action == 3)
            {

                // Recycle bin cycle (new -> rm -> bin -> restore -> rm -> emptybin)
                string tempName = "tmp_" + to_string(tempDocCounter++) + ".txt";
                outputFile << "new " << tempName << "\n";
                outputFile << "open " << tempName << "\n";
                outputFile << "as carol add \"Temporary document " << commandIndex << "\"\n";
                outputFile << "save\n";
                outputFile << "open " << baseDoc << "\n";
                outputFile << "rm " << tempName << "\n";
                outputFile << "bin\n";
                outputFile << "restore " << nextBinId++ << "\n";

            }
            else if (action == 4)
            {

                // Blocklist toggle and warning check
                if (!blockWordActive)
                {

                    outputFile << "block forbidden\n";
                    outputFile << "blocked\n";
                    blockWordActive = true;

                }
                else
                {

                    outputFile << "open " << baseDoc << "\n";
                    outputFile << "as alice add \"Line with forbidden token " << commandIndex << "\"\n";
                    outputFile << "save\n";
                    outputFile << "unblock forbidden\n";
                    blockWordActive = false;

                }

            }
            else if (action == 5)
            {

                outputFile << "search alpha\n";
                outputFile << "search bas*\n";

            }
            else if (action == 6)
            {

                outputFile << "open " << baseDoc << "\n";
                outputFile << "show\n";
                outputFile << "authors\n";

            }
            else if (action == 7)
            {

                outputFile << "open " << baseDoc << "\n";
                outputFile << "as bob add \"Scratch staged line " << commandIndex << "\"\n";
                outputFile << "discard\n";

            }
            else if (action == 8)
            {

                outputFile << "open " << helperDoc << "\n";
                outputFile << "backlinks\n";
                outputFile << "open " << baseDoc << "\n";
                outputFile << "related 2\n";

            }
            else
            {

                outputFile << "common " << baseDoc << " " << forkDoc << "\n";
                outputFile << "similar 3 10\n";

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
