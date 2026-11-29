#pragma once

#include "../allowedLib.h"
#include "runnerLinker.h"
#include "fileLinker.h"

// Top-level Facade / Controller coordinating subsystem linkers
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

    // Dispatches a single command line to the appropriate subsystem linker
    bool dispatchLine(const string &line)
    {
        if (this->linker.isBlankOrComment(line))
        {
            return true;
        }

        string cmd = this->linker.getFirstWord(line);

        // Explorer commands (handled by Interpreter via RunnerLinker)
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
        else if (cmd == "search")
        {
            this->linker.executeSearchCommand(line);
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

    // Main interactive REPL loop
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

// Inline implementation of FileLinker using Runner
inline bool FileLinker::executeRunScript(const string &line, RunnerLinker &linker, Runner *runner)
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
        if (runner != nullptr && !runner->dispatchLine(scriptLine))
        {
            break;
        }
    }
    return true;
}
