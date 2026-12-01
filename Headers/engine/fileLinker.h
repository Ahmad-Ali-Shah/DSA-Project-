#pragma once

#include "../allowedLib.h"
#include "runnerLinker.h"

class FileLinker
{

private:

    bool parseFilename(const string &line, string &outFilename) const
    {

        int i = 0;

        int len = static_cast<int>(line.length());

        while (i < len && (line[i] == ' ' || line[i] == '\t'))
        {

            i++;

        }

        while (i < len && line[i] != ' ' && line[i] != '\t')
        {

            i++;

        }

        while (i < len && (line[i] == ' ' || line[i] == '\t'))
        {

            i++;

        }

        if (i >= len)
        {

            return false;

        }

        int start = i;

        while (i < len && line[i] != ' ' && line[i] != '\t' && line[i] != '\r')
        {

            i++;

        }

        outFilename = line.substr(start, i - start);

        return !outFilename.empty();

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

        ifstream fin(filename.c_str());

        if (!fin.is_open())
        {

            cout << "error: " << filename << " does not exist\n";
            return true;

        }

        string scriptLine;

        while (getline(fin, scriptLine))
        {

            if (linker.isBlankOrComment(scriptLine))
            {

                continue;

            }

            cout << linker.getPrompt() << scriptLine << "\n";

            if (runner != nullptr && !runner->dispatchLine(scriptLine, &fin))
            {

                break;

            }

        }

        return true;

    }

};
