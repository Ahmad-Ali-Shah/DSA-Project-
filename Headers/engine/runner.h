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

        string command = this->linker.getFirstWord(line);

        if (command == "pwd" || command == "cd" || command == "ls" || command == "mkdir" ||
            command == "new" || command == "open" || command == "star" || command == "unstar" ||
            command == "props" || command == "rm" || command == "bin" || command == "restore" ||
            command == "backlinks" || command == "related" ||
            command == "broken" || command == "orphans")
        {

            bool explorerOk = this->linker.executeExplorerCommand(line);

            if (explorerOk && !this->linker.runAutoInvariantCheck())
            {

                return false;

            }

            return explorerOk;

        }

        if (command != "run" && command != "exit")
        {

            this->linker.advanceTick();

        }

        if (command == "as")
        {

            this->linker.executeLineEditCommand(line);

        }
        else if (command == "show")
        {

            this->linker.executeShowCommand(line);

        }
        else if (command == "authors")
        {

            this->linker.executeAuthorsCommand(line);

        }
        else if (command == "tac")
        {

            this->linker.executeTacCommand(line);

        }
        else if (command == "discard")
        {

            this->linker.executeDiscardCommand(line);

        }
        else if (command == "save")
        {

            this->linker.executeSaveCommand(line);

        }
        else if (command == "log")
        {

            this->linker.executeLogCommand(line);

        }
        else if (command == "view")
        {

            this->linker.executeViewCommand(line);

        }
        else if (command == "fork")
        {

            this->linker.executeForkCommand(line);

        }
        else if (command == "common")
        {

            this->linker.executeCommonCommand(line);

        }
        else if (command == "merge")
        {

            this->linker.executeMergeCommand(line, inputSource);

        }
        else if (command == "search")
        {

            this->linker.executeSearchCommand(line);

        }
        else if (command == "similar")
        {

            this->linker.executeSimilarCommand(line);

        }
        else if (command == "block")
        {

            this->linker.executeBlockCommand(line);

        }
        else if (command == "unblock")
        {

            this->linker.executeUnblockCommand(line);

        }
        else if (command == "blocked")
        {

            this->linker.executeBlockedCommand(line);

        }
        else if (command == "fptest")
        {

            this->linker.executeFpTestCommand(line);

        }
        else if (command == "emptybin")
        {

            this->linker.executeEmptyBinCommand(line);

        }
        else if (command == "check")
        {

            this->linker.executeCheckCommand(line);

        }
        else if (command == "fuzz")
        {

            this->linker.executeFuzzCommand(line, this);

        }
        else if (command == "run")
        {

            return this->fileLinker.executeRunScript(line, this->linker, this);

        }
        else if (command == "exit")
        {

            this->linker.echoIfEnabled(line);

            return false;

        }
        else
        {

            this->linker.executeUnknownCommand(command, line);

        }

        if (command != "check" && command != "fuzz" && command != "run" && command != "exit")
        {

            if (!this->linker.runAutoInvariantCheck())
            {

                return false;

            }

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
