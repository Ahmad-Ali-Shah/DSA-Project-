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

        ofstream fout(filename.c_str());

        if (!fout.is_open())
        {

            cout << "error: could not open " << filename << " for writing\n";

            return;

        }

        fout << "check on\n";

        fout << "mkdir dir1\n";

        fout << "cd dir1\n";

        fout << "new doc1.txt\n";

        fout << "open doc1.txt\n";

        fout << "as alice add \"Initial fuzzer line for test.\"\n";

        fout << "save\n";

        for (int i = 0; i < commandCount; i++)
        {

            int opCode = this->nextInt(0, 7);

            if (opCode == 0)
            {

                fout << "as alice add \"Random line " << i << "\"\n";

            }
            else if (opCode == 1)
            {

                fout << "save\n";

            }
            else if (opCode == 2)
            {

                fout << "show\n";

            }
            else if (opCode == 3)
            {

                fout << "authors\n";

            }
            else if (opCode == 4)
            {

                fout << "log\n";

            }
            else if (opCode == 5)
            {

                fout << "discard\n";

            }
            else if (opCode == 6)
            {

                fout << "check\n";

            }
            else
            {

                fout << "as bob add \"Another branch entry " << i << "\"\n";

            }

        }

        fout << "check off\n";

        fout.close();

        if (runner != nullptr)
        {

            runner->dispatchLine("run " + filename);

        }

    }

};
