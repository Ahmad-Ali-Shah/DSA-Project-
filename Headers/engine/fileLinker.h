#pragma once

#include "../allowedLib.h"
#include "runnerLinker.h"

class FileLinker
{

private:

    bool parseFilename(const string &line, string &outputFilename) const
    {

        int i = 0;

        int lineLength = static_cast<int>(line.length());

        while (i < lineLength && (line[i] == ' ' || line[i] == '\t'))
        {

            i++;

        }

        while (i < lineLength && line[i] != ' ' && line[i] != '\t')
        {

            i++;

        }

        while (i < lineLength && (line[i] == ' ' || line[i] == '\t'))
        {

            i++;

        }

        if (i >= lineLength)
        {

            return false;

        }

        int start = i;

        while (i < lineLength && line[i] != ' ' && line[i] != '\t' && line[i] != '\r')
        {

            i++;

        }

        outputFilename = line.substr(start, i - start);

        return !outputFilename.empty();

    }

public:

    FileLinker()
    {

    }

    template <typename RunnerType>
    bool executeRunScript(const string &line, RunnerLinker &linker, RunnerType *runner)
    {

        linker.echoIfEnabled(line);

        string filename = "";

        if (!this->parseFilename(line, filename))
        {

            cout << "error: usage: run <file>\n";
            return true;

        }

        ifstream inputFile(filename.c_str());

        if (!inputFile.is_open())
        {

            cout << "error: " << filename << " does not exist\n";
            return true;

        }

        string scriptLine;

        while (getline(inputFile, scriptLine))
        {

            if (linker.isBlankOrComment(scriptLine))
            {

                continue;

            }

            cout << linker.getPrompt() << scriptLine << "\n";

            if (runner != nullptr && !runner->dispatchLine(scriptLine, &inputFile))
            {

                break;

            }

        }

        return true;

    }

};
