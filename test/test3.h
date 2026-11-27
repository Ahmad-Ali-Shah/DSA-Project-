#pragma once

#include "../Headers/allowedLib.h"
#include "../Headers/Interpreter.h"

namespace Test3
{
    int passed = 0;
    int failed = 0;

    void check(bool condition, const std::string &testName)
    {
        if (condition)
        {
            std::cout << "  [PASS] " << testName << "\n";
            passed++;
        }
        else
        {
            std::cout << "  [FAIL] " << testName << "\n";
            failed++;
        }
    }

    // Capture std::cout output of executeLine using only <iostream> + <fstream> (no <sstream>)
    std::string runCmd(Interpreter &interp, const std::string &line, bool *runningOut = nullptr)
    {
        const std::string tmpPath = ".test3_capture.tmp";

        {
            std::ofstream outFile(tmpPath.c_str(), std::ios::out | std::ios::trunc);
            std::streambuf *oldBuf = std::cout.rdbuf(outFile.rdbuf());
            bool res = interp.executeLine(line);
            std::cout.flush();
            std::cout.rdbuf(oldBuf);
            if (runningOut != nullptr)
            {
                *runningOut = res;
            }
        }

        std::ifstream inFile(tmpPath.c_str(), std::ios::in);
        std::string captured = "";
        std::string row = "";
        char ch;
        while (inFile.get(ch))
        {
            captured += ch;
        }
        return captured;
    }
}

void runTest3()
{
    Test3::passed = 0;
    Test3::failed = 0;

    std::cout << "\n=========================================================\n";
    std::cout << "     PAPER TRAIL DAY 3 - INTERPRETER & CLI TEST SUITE    \n";
    std::cout << "=========================================================\n";

    // =========================================================================
    // GROUP 1: INITIAL SESSION STATE
    // =========================================================================
    std::cout << "\n--- Group 1: Initial Interpreter State ---\n";
    {
        Interpreter interp;
        Test3::check(interp.getTree() != nullptr, "Interpreter initializes Tree1");
        Test3::check(interp.getOpenedFile() == nullptr, "No document open initially");
        Test3::check(interp.getTick() == 0, "Initial tick starts at 0");
        Test3::check(interp.getEchoCommand() == false, "Echo mode defaults to false");
        Test3::check(interp.getPrompt() == "root $ ", "Initial prompt is 'root $ '");
        Test3::check(Test3::runCmd(interp, "pwd") == "/\n", "Initial pwd prints '/'");
        Test3::check(interp.getTick() == 1, "Tick advanced to 1 after pwd");
    }

    // =========================================================================
    // GROUP 2: BLANK LINES, COMMENTS, CRLF/TABS & TICK DISCIPLINE (Sec 3.3 & 4)
    // =========================================================================
    std::cout << "\n--- Group 2: Blank Lines, Comments, Whitespace & Ticks ---\n";
    {
        Interpreter interp;

        Test3::check(Test3::runCmd(interp, "") == "", "Empty string produces no output");
        Test3::check(Test3::runCmd(interp, "     ") == "", "Spaces-only line produces no output");
        Test3::check(Test3::runCmd(interp, "\t\t  \t") == "", "Tabs+spaces line produces no output");
        Test3::check(Test3::runCmd(interp, "\r\n") == "", "CRLF blank line produces no output");
        Test3::check(Test3::runCmd(interp, " \t \r\n ") == "", "Mixed whitespace line produces no output");
        Test3::check(interp.getTick() == 0, "Blank lines NEVER advance tick (still 0)");

        Test3::check(Test3::runCmd(interp, "# comment at start") == "", "Hash comment ignored");
        Test3::check(Test3::runCmd(interp, "   # indented comment") == "", "Space-indented comment ignored");
        Test3::check(Test3::runCmd(interp, "\t\r# tab+cr comment") == "", "Tab+CR indented comment ignored");
        Test3::check(Test3::runCmd(interp, "# mkdir ghostFolder") == "", "Commented command not executed");
        Test3::check(interp.getTick() == 0, "Comment lines NEVER advance tick (still 0)");
        Test3::check(interp.getTree()->findNode("ghostFolder") == nullptr, "Commented mkdir did not create folder");

        // Failed command MUST advance tick (Sec 3.3)
        Test3::check(Test3::runCmd(interp, "frobnicate") == "error: unknown command \"frobnicate\"\n",
                     "Unknown command matches PDF Section 5.13 wording");
        Test3::check(interp.getTick() == 1, "Failed command STILL advances tick to 1");

        // Lowercase enforcement (Sec 4: Commands are lowercase)
        Test3::check(Test3::runCmd(interp, "PWD") == "error: unknown command \"PWD\"\n",
                     "Uppercase PWD rejected as unknown command");
        Test3::check(Test3::runCmd(interp, "MKDIR test") == "error: unknown command \"MKDIR\"\n",
                     "Uppercase MKDIR rejected as unknown command");
        Test3::check(interp.getTick() == 3, "Tick advanced to 3 after two more failed commands");

        // Extra spaces, tabs, and Windows \r around valid commands
        Test3::check(Test3::runCmd(interp, "   \t mkdir   \t  university  \r") == "",
                     "Command with extra tabs/spaces/CR executes cleanly");
        Test3::check(interp.getTree()->findNode("university") != nullptr, "Folder 'university' created despite weird spacing");
        Test3::check(Test3::runCmd(interp, "\tcd\tuniversity\r\n") == "", "cd with tabs and CRLF succeeds");
        Test3::check(Test3::runCmd(interp, "  pwd  \r") == "/university\n", "pwd confirms navigation after CRLF cd");
    }

    // =========================================================================
    // GROUP 3: EXACT PDF SECTION 5.2 & 5.13 ERROR TRANSCRIPTS
    // =========================================================================
    std::cout << "\n--- Group 3: Exact PDF Section 5.2 & 5.13 Errors ---\n";
    {
        Interpreter interp;

        // Usage errors (missing & extra args)
        Test3::check(Test3::runCmd(interp, "pwd extra") == "error: usage: pwd\n", "pwd extra -> usage error");
        Test3::check(Test3::runCmd(interp, "ls extra") == "error: usage: ls [name|modified|size|ext] [asc|desc]\n", "ls extra -> usage error");
        Test3::check(Test3::runCmd(interp, "cd") == "error: usage: cd <path>\n", "cd missing arg -> usage error");
        Test3::check(Test3::runCmd(interp, "cd a b") == "error: usage: cd <path>\n", "cd extra arg -> usage error");
        Test3::check(Test3::runCmd(interp, "mkdir") == "error: usage: mkdir <name>\n", "mkdir missing arg -> usage error");
        Test3::check(Test3::runCmd(interp, "mkdir a b") == "error: usage: mkdir <name>\n", "mkdir extra arg -> usage error");
        Test3::check(Test3::runCmd(interp, "new") == "error: usage: new <name>\n", "new missing arg -> usage error");
        Test3::check(Test3::runCmd(interp, "new a b") == "error: usage: new <name>\n", "new extra arg -> usage error");
        Test3::check(Test3::runCmd(interp, "open") == "error: usage: open <name>\n", "open missing arg -> usage error");
        Test3::check(Test3::runCmd(interp, "open a b") == "error: usage: open <name>\n", "open extra arg -> usage error");

        // cd .. at root
        Test3::check(Test3::runCmd(interp, "cd ..") == "error: already at the root\n",
                     "cd .. at root prints exact error 'already at the root'");

        // Setup exact PDF Page 8 transcript
        Test3::runCmd(interp, "mkdir university");
        Test3::runCmd(interp, "cd university");
        Test3::runCmd(interp, "mkdir assignments");
        Test3::check(Test3::runCmd(interp, "new notes.txt") == "created notes.txt (F1)\n",
                     "new notes.txt prints 'created notes.txt (F1)'");
        Test3::check(interp.getOpenedFile() == nullptr, "new does NOT automatically open the document");

        // Exact Page 8 typical failures
        Test3::check(Test3::runCmd(interp, "new notes@home.txt") == "error: invalid name \"notes@home.txt\"\n",
                     "PDF transcript: new notes@home.txt");
        Test3::check(Test3::runCmd(interp, "cd missing") == "error: missing does not exist\n",
                     "PDF transcript: cd missing");
        Test3::check(Test3::runCmd(interp, "cd notes.txt") == "error: notes.txt is not a folder\n",
                     "PDF transcript: cd notes.txt");
        Test3::check(Test3::runCmd(interp, "open assignments") == "error: assignments is a folder, not a document\n",
                     "PDF transcript: open assignments");
        Test3::check(Test3::runCmd(interp, "open ghost.txt") == "error: ghost.txt does not exist\n",
                     "open non-existent file prints does not exist");
        Test3::check(Test3::runCmd(interp, "open /") == "error: / is a folder, not a document\n",
                     "open root '/' rejected as folder");

        // Duplicates & cross-type collisions
        Test3::check(Test3::runCmd(interp, "new notes.txt") == "error: notes.txt already exists in /university\n",
                     "Duplicate file prints exact Section 5.13 path error");
        Test3::check(Test3::runCmd(interp, "mkdir notes.txt") == "error: notes.txt already exists in /university\n",
                     "Folder with same name as existing file rejected");
        Test3::check(Test3::runCmd(interp, "new assignments") == "error: assignments already exists in /university\n",
                     "File with same name as existing folder rejected");

        // Invalid names on mkdir & new (33 chars, slash, special chars)
        std::string tooLong = "abcdefghijklmnopqrstuvwxyz0123456"; // 33 chars
        Test3::check(Test3::runCmd(interp, "mkdir " + tooLong) == "error: invalid name \"" + tooLong + "\"\n",
                     "mkdir rejects 33-char name");
        Test3::check(Test3::runCmd(interp, "new bad/slash.txt") == "error: invalid name \"bad/slash.txt\"\n",
                     "new rejects name containing '/'");

        // Case sensitivity allowed
        Test3::check(Test3::runCmd(interp, "new Notes.txt") == "created Notes.txt (F2)\n",
                     "Case-sensitive Notes.txt co-exists with notes.txt and gets F2");
        Test3::check(Test3::runCmd(interp, "mkdir Assignments") == "",
                     "Case-sensitive Assignments co-exists with assignments");

        // Failed commands did NOT advance FileID
        Test3::check(interp.getTree()->getNextFileId() == 3, "nextFileId is 3 (failed new commands did not burn IDs)");

        // cd / then cd ..
        Test3::check(Test3::runCmd(interp, "cd /") == "", "cd / returns to root");
        Test3::check(interp.getPrompt() == "root $ ", "Prompt back to 'root $ '");
        Test3::check(Test3::runCmd(interp, "cd ..") == "error: already at the root\n",
                     "cd .. after cd / prints 'error: already at the root'");
    }

    // =========================================================================
    // GROUP 4: NAVIGATION (cd / open), DOCUMENT CLOSING & COMPLEX PATHS
    // =========================================================================
    std::cout << "\n--- Group 4: Complex Paths, open & cd Closing Semantics ---\n";
    {
        Interpreter interp;
        Test3::runCmd(interp, "mkdir uni");
        Test3::runCmd(interp, "cd uni");
        Test3::runCmd(interp, "mkdir a");
        Test3::runCmd(interp, "mkdir b");
        Test3::runCmd(interp, "new root_note.txt"); // F1 in /uni
        Test3::runCmd(interp, "cd a");
        Test3::runCmd(interp, "new hw1.txt"); // F2 in /uni/a

        // Open relative file
        Test3::check(Test3::runCmd(interp, "open hw1.txt") == "", "open hw1.txt succeeds silently");
        Test3::check(interp.getOpenedFile() != nullptr && interp.getOpenedFile()->getName() == "hw1.txt",
                     "openedFile is hw1.txt");
        Test3::check(interp.getPrompt() == "root > uni > a > hw1.txt $ ",
                     "Prompt includes open document: 'root > uni > a > hw1.txt $ '");

        // Open via parent relative path ../root_note.txt
        Test3::check(Test3::runCmd(interp, "open ../root_note.txt") == "", "open ../root_note.txt succeeds");
        Test3::check(interp.getOpenedFile()->getName() == "root_note.txt", "Switched open document to root_note.txt");

        // Open via absolute path /uni/a/hw1.txt
        Test3::check(Test3::runCmd(interp, "open /uni/a/hw1.txt") == "", "open /uni/a/hw1.txt succeeds");
        Test3::check(interp.getOpenedFile()->getName() == "hw1.txt", "Switched back to hw1.txt via absolute path");

        // cd closes open document (Sec 5.4)
        Test3::check(Test3::runCmd(interp, "cd ../b") == "", "cd ../b climbs and crosses to sibling folder b");
        Test3::check(interp.getOpenedFile() == nullptr, "cd automatically closes openedFile (nullptr)");
        Test3::check(Test3::runCmd(interp, "pwd") == "/uni/b\n", "pwd confirms /uni/b");
        Test3::check(interp.getPrompt() == "root > uni > b $ ", "Prompt no longer shows closed file");

        // Failed cd MUST NOT close openedFile! (Sec 5.13: a failed command changes nothing)
        Test3::runCmd(interp, "open ../a/hw1.txt");
        Test3::check(interp.getOpenedFile() != nullptr, "hw1.txt is open before failed cd");
        Test3::check(Test3::runCmd(interp, "cd nonexistent") == "error: nonexistent does not exist\n",
                     "Failed cd prints error");
        Test3::check(interp.getOpenedFile() != nullptr && interp.getOpenedFile()->getName() == "hw1.txt",
                     "Failed cd did NOT close openedFile (changed nothing)");

        // cd through file as folder fails cleanly
        Test3::check(Test3::runCmd(interp, "cd /uni/a/hw1.txt/sub") == "error: /uni/a/hw1.txt/sub does not exist\n",
                     "Traversing through file fails cleanly");
        Test3::check(Test3::runCmd(interp, "cd ../root_note.txt") == "error: root_note.txt is not a folder\n",
                     "cd to relative file path prints '<name> is not a folder'");

        // cd with multiple slashes and .
        Test3::check(Test3::runCmd(interp, "cd ///uni//./a/") == "", "cd with redundant slashes and '.' succeeds");
        Test3::check(Test3::runCmd(interp, "pwd") == "/uni/a\n", "pwd is /uni/a");
        Test3::check(interp.getOpenedFile() == nullptr, "Valid cd closed openedFile");

        // cd ../.. from /uni/a lands at root
        Test3::check(Test3::runCmd(interp, "cd ../..") == "", "cd ../.. climbs 2 levels to root");
        Test3::check(Test3::runCmd(interp, "pwd") == "/\n", "pwd is '/'");
    }

    // =========================================================================
    // GROUP 5: BASIC ls OUTPUT & CREATION ORDER
    // =========================================================================
    std::cout << "\n--- Group 5: Basic ls Listing & Creation Order ---\n";
    {
        Interpreter interp;
        Test3::check(Test3::runCmd(interp, "ls") == "", "ls in empty root prints nothing");

        Test3::runCmd(interp, "new zeta.txt");
        Test3::runCmd(interp, "mkdir beta");
        Test3::runCmd(interp, "new alpha.md");
        Test3::runCmd(interp, "mkdir Alpha");

        // In Day 4, default ls uses 3-tier order: folders A-Z, then unstarred files A-Z
        std::string expectedLs = "Alpha/\nbeta/\nalpha.md\nzeta.txt\n";
        Test3::check(Test3::runCmd(interp, "ls") == expectedLs,
                     "Default ls prints folders A-Z with '/' then files A-Z");

        Test3::runCmd(interp, "cd beta");
        Test3::check(Test3::runCmd(interp, "ls") == "", "ls in empty subfolder prints nothing");
    }

    // =========================================================================
    // GROUP 6: 50-DOCUMENT GLOBAL LIMIT THROUGH CLI
    // =========================================================================
    std::cout << "\n--- Group 6: 50-Document Global Limit Enforcement ---\n";
    {
        Interpreter interp;
        Test3::runCmd(interp, "mkdir folder1");
        Test3::runCmd(interp, "mkdir folder2");

        // Create 25 docs in folder1
        Test3::runCmd(interp, "cd folder1");
        for (int i = 1; i <= 25; i++)
        {
            std::string cmd = "new f" + std::to_string(i) + ".txt";
            std::string out = Test3::runCmd(interp, cmd);
            if (i == 1)
            {
                Test3::check(out == "created f1.txt (F1)\n", "1st doc created as F1");
            }
        }

        // Create 25 docs in folder2 (total = 50)
        Test3::runCmd(interp, "cd /folder2");
        for (int i = 26; i <= 50; i++)
        {
            std::string cmd = "new f" + std::to_string(i) + ".txt";
            std::string out = Test3::runCmd(interp, cmd);
            if (i == 50)
            {
                Test3::check(out == "created f50.txt (F50)\n", "50th doc created as F50");
            }
        }

        Test3::check(interp.getTree()->getTotalDocuments() == 50, "Total documents across tree is exactly 50");

        // 51st document MUST be rejected
        Test3::check(Test3::runCmd(interp, "new overflow.txt") == "error: limit of 50 documents reached\n",
                     "51st document rejected with exact Section 5.13 message");
        Test3::check(interp.getTree()->getTotalDocuments() == 50, "Document count remains 50");
        Test3::check(interp.getTree()->getNextFileId() == 51, "FileID did not advance on 51st rejection");
        Test3::check(interp.getTree()->findNode("overflow.txt") == nullptr, "overflow.txt was not inserted");

        // Folders are NOT capped at 50
        Test3::check(Test3::runCmd(interp, "mkdir folder3") == "",
                     "mkdir still succeeds when 50 documents exist");
        Test3::check(interp.getTree()->findNode("folder3") != nullptr, "folder3 created while at 50-doc limit");

        // Invalid name still caught before limit error
        Test3::check(Test3::runCmd(interp, "new bad@file.txt") == "error: invalid name \"bad@file.txt\"\n",
                     "Invalid name check runs before 50-doc limit");
    }

    // =========================================================================
    // GROUP 7: BREADCRUMB W=40 LIVE PROMPT (PDF Section 5.2.2 Verbatim)
    // =========================================================================
    std::cout << "\n--- Group 7: Breadcrumb W=40 Live Prompt Integration ---\n";
    {
        Interpreter interp;
        Test3::runCmd(interp, "mkdir university");
        Test3::runCmd(interp, "cd university");
        Test3::runCmd(interp, "mkdir assignments");
        Test3::runCmd(interp, "cd assignments");
        Test3::runCmd(interp, "mkdir project");
        Test3::runCmd(interp, "cd project");
        Test3::runCmd(interp, "mkdir final");
        Test3::runCmd(interp, "cd final");
        Test3::runCmd(interp, "new draft.txt");
        Test3::runCmd(interp, "open draft.txt");

        // PDF Page 8 exact example:
        // full path (61 chars): root > university > assignments > project > final > draft.txt
        // shown (40 chars):     root > ... > project > final > draft.txt
        Test3::check(interp.getPrompt() == "root > ... > project > final > draft.txt $ ",
                     "Live prompt matches PDF Section 5.2.2 40-char truncation verbatim");

        // PDF Page 8 exact 32-char last segment guarantee:
        Test3::runCmd(interp, "cd /university");
        Test3::runCmd(interp, "new a_long_name_of_exactly_32_chars_");
        Test3::runCmd(interp, "open a_long_name_of_exactly_32_chars_");
        Test3::check(interp.getPrompt() == "root > ... > a_long_name_of_exactly_32_chars_ $ ",
                     "Live prompt matches PDF Section 5.2.2 last-segment guarantee verbatim");
    }

    // =========================================================================
    // GROUP 8: SCRIPT ECHO MODE (PDF Page 6 food.txt) & EXIT COMMAND
    // =========================================================================
    std::cout << "\n--- Group 8: Script Echo Mode & Exit Command ---\n";
    {
        Interpreter interp;
        interp.setEchoCommand(true);
        Test3::check(interp.getEchoCommand() == true, "Echo mode enabled");

        bool running = true;
        Test3::check(Test3::runCmd(interp, "# build a tiny document", &running) == "",
                     "Script comment not echoed");
        Test3::check(running == true, "Comment keeps script running");

        Test3::check(Test3::runCmd(interp, "mkdir food", &running) == "root $ mkdir food\n",
                     "PDF food.txt line 1 echoed verbatim");
        Test3::check(Test3::runCmd(interp, "cd food", &running) == "root $ cd food\n",
                     "PDF food.txt line 2 echoed verbatim");
        Test3::check(Test3::runCmd(interp, "new menu.txt", &running) == "root > food $ new menu.txt\ncreated menu.txt (F1)\n",
                     "PDF food.txt line 3 echoed + confirmation verbatim");
        Test3::check(Test3::runCmd(interp, "open menu.txt", &running) == "root > food $ open menu.txt\n",
                     "PDF food.txt line 4 echoed verbatim");
        Test3::check(Test3::runCmd(interp, "pwd", &running) == "root > food > menu.txt $ pwd\n/food\n",
                     "Prompt reflects open menu.txt in script mode");

        // Failed command in script mode echoes, reports error, and CONTINUES (running == true)
        Test3::check(Test3::runCmd(interp, "cd nowhere", &running) ==
                     "root > food > menu.txt $ cd nowhere\nerror: nowhere does not exist\n",
                     "Failed script command echoes prompt + error");
        Test3::check(running == true, "Failed script command does NOT abort script");

        // exit returns false
        Test3::check(Test3::runCmd(interp, "exit", &running) == "root > food > menu.txt $ exit\n",
                     "exit command echoed in script mode");
        Test3::check(running == false, "executeLine('exit') returns false to terminate loop");
    }

    // =========================================================================
    // GROUP 9: CROSS-DAY INTEGRATION (Day 1 DynamicArray + stableSort + Day 2 Tree + Day 3 CLI)
    // =========================================================================
    std::cout << "\n--- Group 9: Day 1 + Day 2 + Day 3 Full Integration ---\n";
    {
        Interpreter interp;
        Test3::runCmd(interp, "mkdir workspace");
        Test3::runCmd(interp, "cd workspace");
        Test3::runCmd(interp, "new notes.txt");
        Test3::runCmd(interp, "new draft.txt");
        Test3::runCmd(interp, "new data.csv");
        Test3::runCmd(interp, "new todo.md");

        // Pull children names into Day 1 DynamicArray and run Day 1 stableSort by ext asc (PDF Page 7 example!)
        ExplorerNode *ws = static_cast<ExplorerNode *>(interp.getTree()->getCurrentFolder());
        DynamicArray<treeNode *> &kids = ws->getChildren();
        DynamicArray<std::string> names;
        for (int i = 0; i < kids.getCount(); i++)
        {
            names.push(kids[i]->getName());
        }
        names.stableSort(names, "ext", true);

        Test3::check(names.getCount() == 4, "Collected 4 files from CLI-built folder");
        Test3::check(names[0] == "data.csv", "PDF Page 7 ext sort [0]: data.csv");
        Test3::check(names[1] == "todo.md", "PDF Page 7 ext sort [1]: todo.md");
        Test3::check(names[2] == "notes.txt", "PDF Page 7 ext sort [2]: notes.txt (stable tie!)");
        Test3::check(names[3] == "draft.txt", "PDF Page 7 ext sort [3]: draft.txt (stable tie!)");
    }

    std::cout << "\nTEST3 RESULT: " << Test3::passed << " passed, " << Test3::failed << " failed\n";
}
