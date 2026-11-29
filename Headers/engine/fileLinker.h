#pragma once

#include "../allowedLib.h"
#include "runnerLinker.h"

class Runner;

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

    bool executeRunScript(const string &line, RunnerLinker &linker, Runner *runner);
};
