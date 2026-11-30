#pragma once

#include "../allowedLib.h"
#include "runnerLinker.h"
#include "fileLinker.h"

class Runner
{

private:

    RunnerLinker linker;

    FileLinker fileLinker;

public:

    Runner()
    {

    }

    RunnerLinker &getLinker()
    {

        return this->linker;

    }

    FileLinker &getFileLinker()
    {

        return this->fileLinker;

    }

    bool dispatchLine(const string &line, istream *inputSource = &cin)
    {

        if (this->linker.isBlankOrComment(line))
        {
            return true;
        }

        string cmd = this->linker.getFirstWord(line);

        if (cmd == "pwd" || cmd == "cd" || cmd == "ls" || cmd == "mkdir" ||
            cmd == "new" || cmd == "open" || cmd == "star" || cmd == "unstar" ||
            cmd == "props" || cmd == "rm" || cmd == "bin" || cmd == "restore" ||
            cmd == "emptybin" || cmd == "backlinks" || cmd == "related" ||
            cmd == "broken" || cmd == "orphans")
        {
            return this->linker.executeExplorerCommand(line);
        }
        else if (cmd == "as")
        {
            this->linker.executeLineEditCommand(line);
        }
        else if (cmd == "show")
        {
            this->linker.executeShowCommand(line);
        }
        else if (cmd == "authors")
        {
            this->linker.executeAuthorsCommand(line);
        }
        else if (cmd == "discard")
        {
            this->linker.executeDiscardCommand(line);
        }
        else if (cmd == "save")
        {
            this->linker.executeSaveCommand(line);
        }
        else if (cmd == "log")
        {
            this->linker.executeLogCommand(line);
        }
        else if (cmd == "view")
        {
            this->linker.executeViewCommand(line);
        }
        else if (cmd == "fork")
        {
            this->linker.executeForkCommand(line);
        }
        else if (cmd == "common")
        {
            this->linker.executeCommonCommand(line);
        }
        else if (cmd == "merge")
        {
            this->linker.executeMergeCommand(line, inputSource);
        }
        else if (cmd == "search")
        {
            this->linker.executeSearchCommand(line);
        }
        else if (cmd == "similar")
        {
            this->linker.executeSimilarCommand(line);
        }
        else if (cmd == "fptest")
        {
            this->linker.executeFpTestCommand(line);
        }
        else if (cmd == "check")
        {
            this->linker.executeCheckCommand(line);
        }
        else if (cmd == "fuzz")
        {
            this->linker.executeFuzzCommand(line, this);
        }
        else if (cmd == "run")
        {
            return this->fileLinker.executeRunScript(line, this->linker, this);
        }
        else if (cmd == "exit")
        {
            this->linker.echoIfEnabled(line);
            return false;
        }
        else
        {
            this->linker.executeUnknownCommand(cmd, line);
        }

        return true;

    }

    void run()
    {

        string line;

        while (true)
        {
            cout << this->linker.getPrompt();

            if (!getline(cin, line))
            {
                break;
            }

            if (!this->dispatchLine(line))
            {
                break;
            }
        }

    }

};
