#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"

class Fuzzer
{

private:

    unsigned int state;

    unsigned int nextRandom()
    {

        this->state = (this->state * 1664525ULL + 1013904223ULL) & 0xFFFFFFFFULL;

        return this->state;

    }

    int nextInt(int minVal, int maxVal)
    {

        if (minVal >= maxVal)
        {

            return minVal;

        }

        unsigned int range = static_cast<unsigned int>(maxVal - minVal + 1);

        return minVal + static_cast<int>(this->nextRandom() % range);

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

        outputFile << "check on\n";

        outputFile << "mkdir dir1\n";

        outputFile << "cd dir1\n";

        outputFile << "new doc1.txt\n";

        outputFile << "open doc1.txt\n";

        outputFile << "as alice add \"Initial fuzzer line for test.\"\n";

        outputFile << "save\n";

        for (int commandIndex = 0; commandIndex < commandCount; commandIndex++)
        {

            int opCode = this->nextInt(0, 7);

            if (opCode == 0)
            {

                outputFile << "as alice add \"Random line " << commandIndex << "\"\n";

            }
            else if (opCode == 1)
            {

                outputFile << "save\n";

            }
            else if (opCode == 2)
            {

                outputFile << "show\n";

            }
            else if (opCode == 3)
            {

                outputFile << "authors\n";

            }
            else if (opCode == 4)
            {

                outputFile << "log\n";

            }
            else if (opCode == 5)
            {

                outputFile << "discard\n";

            }
            else if (opCode == 6)
            {

                outputFile << "check\n";

            }
            else
            {

                outputFile << "as bob add \"Another branch entry " << commandIndex << "\"\n";

            }

        }

        outputFile << "check off\n";

        outputFile.close();

        if (runner != nullptr)
        {

            runner->dispatchLine("run " + filename);

        }

    }

};
