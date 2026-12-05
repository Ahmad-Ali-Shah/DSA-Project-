#pragma once

#include "../allowedLib.h"
#include "runnerLinker.h"

class FileLinker
{

private:

    bool parseFilename(const string &line, string &outputFilename) const
    {

        int cursorIndex = 0;

        int lineLength = static_cast<int>(line.length());

        while (cursorIndex < lineLength && (line[cursorIndex] == ' ' || line[cursorIndex] == '\t'))
        {

            cursorIndex++;

        }

        while (cursorIndex < lineLength && line[cursorIndex] != ' ' && line[cursorIndex] != '\t')
        {

            cursorIndex++;

        }

        while (cursorIndex < lineLength && (line[cursorIndex] == ' ' || line[cursorIndex] == '\t'))
        {

            cursorIndex++;

        }

        if (cursorIndex >= lineLength)
        {

            return false;

        }

        int start = cursorIndex;

        while (cursorIndex < lineLength && line[cursorIndex] != ' ' && line[cursorIndex] != '\t' && line[cursorIndex] != '\r')
        {

            cursorIndex++;

        }

        outputFilename = line.substr(start, cursorIndex - start);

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
