#pragma once

// Recycle Bin And Sort Test
// Component: Props, Stars, Stable ls Sort and Recycle Bin

#include "../Headers/allowedLib.h"
#include "../Headers/engine/Interpreter.h"

namespace Test4
{
    static void check(bool condition, const string &desc)
    {
        static int total = 0;
        static int passed = 0;
        total++;
        if (condition)
        {
            passed++;
            cout << "  [PASS] " << desc << "\n";
        }
        else
        {
            cout << "  [FAIL] " << desc << "\n";
        }
    }

    static string runCmd(Interpreter &interp, const string &cmd)
    {
        streambuf *oldOut = cout.rdbuf();
        ofstream captureFile(".test4_capture.tmp");
        cout.rdbuf(captureFile.rdbuf());

        interp.executeLine(cmd);

        captureFile.close();
        cout.rdbuf(oldOut);

        ifstream inFile(".test4_capture.tmp");
        string result = "";
        string line;
        while (getline(inFile, line))
        {
            result += line + "\n";
        }
        inFile.close();
        return result;
    }
}

static void runTest4()
{
    cout << "\n=========================================================\n";
    cout << "          PAPER TRAIL DAY 4 - TEST SUITE                 \n";
    cout << "=========================================================\n";


    cout << "\n--- Group 1: props <name> ---\n";
    {
        Interpreter interp;
        interp.executeLine("mkdir docs");
        interp.executeLine("new notes.txt");


        Test4::check(Test4::runCmd(interp, "props") == "error: usage: props <name>\n",
                     "props missing argument error");
        Test4::check(Test4::runCmd(interp, "props notes.txt extra") == "error: usage: props <name>\n",
                     "props extra argument error");
        Test4::check(Test4::runCmd(interp, "props ghost.txt") == "error: ghost.txt does not exist\n",
                     "props non-existent file error");
        Test4::check(Test4::runCmd(interp, "props docs") == "error: only files have properties\n",
                     "props on folder error");


        string expectedEmpty =
            "name: notes.txt\n"
            "extension: .txt\n"
            "lines: 0\n"
            "size: 0 bytes\n"
            "last modified: t=2\n"
            "starred: no\n";
        Test4::check(Test4::runCmd(interp, "props notes.txt") == expectedEmpty,
                     "props empty document properties");


        FileNode *fn = static_cast<FileNode *>(interp.getTree()->findNode("notes.txt"));
        fn->updateContentStats(9 + 9 + 15, 3, 9);
        fn->setStarred(true);
        Test4::check(fn->getSize() == 36, "Size rule: 33 line bytes + 3 newline bytes = 36 bytes");

        string expectedPopulated =
            "name: notes.txt\n"
            "extension: .txt\n"
            "lines: 3\n"
            "size: 36 bytes\n"
            "last modified: t=9\n"
            "starred: yes\n";
        Test4::check(Test4::runCmd(interp, "props notes.txt") == expectedPopulated,
                     "props populated document matching Section 5.2.3 verbatim");


        interp.executeLine("new README");
        FileNode *fn2 = static_cast<FileNode *>(interp.getTree()->findNode("README"));
        Test4::check(fn2->getDotExtension() == "", "File without extension has empty dotExtension");

        string expectedNoExt =
            "name: README\n"
            "extension: \n"
            "lines: 0\n"
            "size: 0 bytes\n"
            "last modified: t=9\n"
            "starred: no\n";
        Test4::check(Test4::runCmd(interp, "props README") == expectedNoExt,
                     "props file with no extension");


        interp.executeLine("new dotfile.");
        FileNode *fn3 = static_cast<FileNode *>(interp.getTree()->findNode("dotfile."));
        Test4::check(fn3->getDotExtension() == "", "File ending with dot has empty dotExtension");
    }


    cout << "\n--- Group 2: star and unstar ---\n";
    {
        Interpreter interp;
        interp.executeLine("mkdir folder1");
        interp.executeLine("new file1.txt");


        Test4::check(Test4::runCmd(interp, "star") == "error: usage: star <name>\n",
                     "star missing arg error");
        Test4::check(Test4::runCmd(interp, "star file1.txt extra") == "error: usage: star <name>\n",
                     "star extra arg error");
        Test4::check(Test4::runCmd(interp, "star ghost.txt") == "error: ghost.txt does not exist\n",
                     "star non-existent file error");
        Test4::check(Test4::runCmd(interp, "star folder1") == "error: only files can be starred\n",
                     "star folder error");


        Test4::check(Test4::runCmd(interp, "unstar") == "error: usage: unstar <name>\n",
                     "unstar missing arg error");
        Test4::check(Test4::runCmd(interp, "unstar file1.txt extra") == "error: usage: unstar <name>\n",
                     "unstar extra arg error");
        Test4::check(Test4::runCmd(interp, "unstar ghost.txt") == "error: ghost.txt does not exist\n",
                     "unstar non-existent file error");
        Test4::check(Test4::runCmd(interp, "unstar folder1") == "error: only files can be starred\n",
                     "unstar folder error");
        Test4::check(Test4::runCmd(interp, "unstar file1.txt") == "error: file1.txt is not starred\n",
                     "unstar not-starred file error");


        Test4::check(Test4::runCmd(interp, "star file1.txt") == "",
                     "star succeeds silently");
        FileNode *f1 = static_cast<FileNode *>(interp.getTree()->findNode("file1.txt"));
        Test4::check(f1->isStarred() == true, "file1.txt is now starred");


        Test4::check(Test4::runCmd(interp, "star file1.txt") == "error: file1.txt is already starred\n",
                     "star already-starred file error");


        Test4::check(Test4::runCmd(interp, "unstar file1.txt") == "",
                     "unstar succeeds silently");
        Test4::check(f1->isStarred() == false, "file1.txt is now unstarred");
        Test4::check(Test4::runCmd(interp, "unstar file1.txt") == "error: file1.txt is not starred\n",
                     "unstar again returns error");
    }


    cout << "\n--- Group 3: 3-Tier ls Sorting ---\n";
    {
        Interpreter interp;
        interp.executeLine("new notes.txt");
        interp.executeLine("new report.md");
        interp.executeLine("new data.csv");
        interp.executeLine("new todo.txt");
        interp.executeLine("new ideas.txt");
        interp.executeLine("mkdir archive");
        interp.executeLine("mkdir backup");

        FileNode *notes = static_cast<FileNode *>(interp.getTree()->findNode("notes.txt"));
        notes->setLineCount(3);
        notes->setTotalBytes(36);
        notes->setLastModifiedTick(9);
        notes->setStarred(true);

        FileNode *report = static_cast<FileNode *>(interp.getTree()->findNode("report.md"));
        report->setLineCount(8);
        report->setTotalBytes(210);
        report->setLastModifiedTick(15);

        FileNode *data = static_cast<FileNode *>(interp.getTree()->findNode("data.csv"));
        data->setLineCount(5);
        data->setTotalBytes(75);
        data->setLastModifiedTick(3);

        FileNode *todo = static_cast<FileNode *>(interp.getTree()->findNode("todo.txt"));
        todo->setLineCount(4);
        todo->setTotalBytes(61);
        todo->setLastModifiedTick(12);

        FileNode *ideas = static_cast<FileNode *>(interp.getTree()->findNode("ideas.txt"));
        ideas->setLineCount(3);
        ideas->setTotalBytes(48);
        ideas->setLastModifiedTick(11);


        string expectedDefault =
            "* notes.txt 3 lines 36 B t=9\n"
            "archive/\n"
            "backup/\n"
            "data.csv 5 lines 75 B t=3\n"
            "ideas.txt 3 lines 48 B t=11\n"
            "report.md 8 lines 210 B t=15\n"
            "todo.txt 4 lines 61 B t=12\n";
        Test4::check(Test4::runCmd(interp, "ls") == expectedDefault,
                     "Section 5.2.4 default ls matches verbatim");


        string expectedSizeDesc =
            "* notes.txt 3 lines 36 B t=9\n"
            "archive/\n"
            "backup/\n"
            "report.md 8 lines 210 B t=15\n"
            "data.csv 5 lines 75 B t=3\n"
            "todo.txt 4 lines 61 B t=12\n"
            "ideas.txt 3 lines 48 B t=11\n";
        Test4::check(Test4::runCmd(interp, "ls size desc") == expectedSizeDesc,
                     "Section 5.2.4 ls size desc matches verbatim");


        string expectedModDesc =
            "* notes.txt 3 lines 36 B t=9\n"
            "archive/\n"
            "backup/\n"
            "report.md 8 lines 210 B t=15\n"
            "todo.txt 4 lines 61 B t=12\n"
            "ideas.txt 3 lines 48 B t=11\n"
            "data.csv 5 lines 75 B t=3\n";
        Test4::check(Test4::runCmd(interp, "ls modified desc") == expectedModDesc,
                     "Section 5.2.4 ls modified desc matches verbatim");


        string expectedExtAsc =
            "* notes.txt 3 lines 36 B t=9\n"
            "archive/\n"
            "backup/\n"
            "data.csv 5 lines 75 B t=3\n"
            "report.md 8 lines 210 B t=15\n"
            "todo.txt 4 lines 61 B t=12\n"
            "ideas.txt 3 lines 48 B t=11\n";
        Test4::check(Test4::runCmd(interp, "ls ext asc") == expectedExtAsc,
                     "Section 5.2.4 ls ext asc matches verbatim");


        Test4::check(Test4::runCmd(interp, "ls badkey") == "error: usage: ls [name|modified|size|ext] [asc|desc]\n",
                     "ls bad key error");
        Test4::check(Test4::runCmd(interp, "ls name sideways") == "error: usage: ls [name|modified|size|ext] [asc|desc]\n",
                     "ls bad direction error");
        Test4::check(Test4::runCmd(interp, "ls name asc extra") == "error: usage: ls [name|modified|size|ext] [asc|desc]\n",
                     "ls extra args error");
    }


    cout << "\n--- Group 4: Recycle Bin (rm, bin, restore, emptybin) ---\n";
    {
        Interpreter interp;


        Test4::check(Test4::runCmd(interp, "bin") == "the bin is empty\n",
                     "Empty bin message");


        interp.executeLine("new fileA.txt");
        interp.executeLine("new fileB.txt");
        interp.executeLine("mkdir sub");
        interp.executeLine("cd sub");
        interp.executeLine("new deep.txt");


        Test4::check(Test4::runCmd(interp, "rm") == "error: usage: rm <name>\n",
                     "rm missing argument error");
        Test4::check(Test4::runCmd(interp, "rm fileA.txt extra") == "error: usage: rm <name>\n",
                     "rm extra argument error");
        Test4::check(Test4::runCmd(interp, "rm ghost") == "error: ghost does not exist\n",
                     "rm non-existent item error");


        interp.executeLine("open deep.txt");
        Test4::check(interp.getOpenedFile() != nullptr, "deep.txt is open in current folder sub");
        Test4::check(Test4::runCmd(interp, "rm deep.txt") == "moved deep.txt to the recycle bin as item 1\n",
                     "rm moves deep.txt to bin and outputs item 1");
        Test4::check(interp.getOpenedFile() == nullptr, "rm closed open document");


        interp.executeLine("cd ..");


        interp.executeLine("open fileA.txt");
        Test4::check(interp.getOpenedFile() != nullptr, "fileA.txt is open in root");
        Test4::check(Test4::runCmd(interp, "rm fileA.txt") == "moved fileA.txt to the recycle bin as item 2\n",
                     "rm moves fileA.txt to bin and outputs item 2");
        Test4::check(interp.getOpenedFile() == nullptr, "rm closed fileA.txt");


        Test4::check(Test4::runCmd(interp, "rm sub") == "moved sub/ to the recycle bin as item 3\n",
                     "rm moves folder sub to bin and outputs item 3");


        string expectedBin =
            "1 deep.txt from /sub\n"
            "2 fileA.txt from /\n"
            "3 sub/ from / (0 documents)\n";
        Test4::check(Test4::runCmd(interp, "bin") == expectedBin,
                     "bin lists items with IDs and paths");


        Test4::check(interp.getTree()->getTotalDocuments() == 3,
                     "Items in recycle bin still count towards totalDocuments");


        Test4::check(Test4::runCmd(interp, "restore") == "error: usage: restore <n>\n",
                     "restore missing arg error");
        Test4::check(Test4::runCmd(interp, "restore 99") == "error: the bin has no item 99\n",
                     "restore missing item error");
        Test4::check(Test4::runCmd(interp, "restore abc") == "error: the bin has no item abc\n",
                     "restore invalid id error");


        Test4::check(Test4::runCmd(interp, "restore 2") == "restored /fileA.txt\n",
                     "restore item 2 succeeds");
        Test4::check(interp.getTree()->findNode("fileA.txt") != nullptr,
                     "fileA.txt is back in root folder");


        interp.executeLine("rm fileA.txt");
        interp.executeLine("new fileA.txt");
        Test4::check(Test4::runCmd(interp, "restore 4") == "restored /fileA_restored.txt (fileA.txt was taken)\n",
                     "restore collision appends _restored before extension");
        Test4::check(interp.getTree()->findNode("fileA_restored.txt") != nullptr,
                     "fileA_restored.txt exists in root");


        Test4::check(Test4::runCmd(interp, "emptybin extra") == "error: usage: emptybin\n",
                     "emptybin extra arg error");


        Test4::check(interp.getTree()->getTotalDocuments() == 4, "Total docs is 4 before emptybin");
        Test4::check(Test4::runCmd(interp, "emptybin") == "emptied the bin: 2 items deleted permanently, 1 document freed\n",
                     "emptybin succeeds with exact Section 5.2.5 output");
        Test4::check(Test4::runCmd(interp, "bin") == "the bin is empty\n", "bin is now empty");

        Test4::check(interp.getTree()->getTotalDocuments() == 3, "Total docs is 3 after emptybin");
    }


    cout << "\n--- Group 5: Brutal & Hard Edge Cases ---\n";
    {

        Interpreter interp;
        interp.executeLine("mkdir university");
        interp.executeLine("cd university");
        interp.executeLine("mkdir assignments");
        interp.executeLine("cd assignments");
        interp.executeLine("new draft.txt");

        Test4::check(Test4::runCmd(interp, "rm draft.txt") ==
                         "moved draft.txt to the recycle bin as item 1\n",
                     "Hard 1a: PDF Page 9 rm draft.txt");
        interp.executeLine("cd ..");
        Test4::check(Test4::runCmd(interp, "rm assignments") ==
                         "moved assignments/ to the recycle bin as item 2\n",
                     "Hard 1b: PDF Page 9 rm assignments/");
        Test4::check(Test4::runCmd(interp, "bin") ==
                         "1 draft.txt from /university/assignments\n"
                         "2 assignments/ from /university (0 documents)\n",
                     "Hard 1c: PDF Page 9 bin output verbatim");


        interp.executeLine("cd /");
        interp.executeLine("new draft.txt");
        Test4::check(Test4::runCmd(interp, "restore 1") ==
                         "restored /draft_restored.txt (its folder is not available; draft.txt was taken)\n",
                     "Hard 1d: PDF Page 10 Fallback 1 + Fallback 2 combined verbatim");


        interp.executeLine("new draft_restored_restored.txt");
        interp.executeLine("rm draft.txt");
        interp.executeLine("new draft.txt");
        Test4::check(Test4::runCmd(interp, "restore 3") ==
                         "restored /draft_restored_restored_restored.txt (draft.txt was taken)\n",
                     "Hard 2: Triple collision chain appends _restored 3 times before .txt");


        interp.executeLine("new archive.tar.gz");
        interp.executeLine("rm archive.tar.gz");
        interp.executeLine("new archive.tar.gz");
        Test4::check(Test4::runCmd(interp, "restore 4") ==
                         "restored /archive.tar_restored.gz (archive.tar.gz was taken)\n",
                     "Hard 3a: Multi-dot file inserts _restored before last dot");

        interp.executeLine("new README");
        interp.executeLine("rm README");
        interp.executeLine("new README");
        Test4::check(Test4::runCmd(interp, "restore 5") ==
                         "restored /README_restored (README was taken)\n",
                     "Hard 3b: No-extension file appends _restored");

        interp.executeLine("new .gitignore");
        interp.executeLine("rm .gitignore");
        interp.executeLine("new .gitignore");
        Test4::check(Test4::runCmd(interp, "restore 6") ==
                         "restored /.gitignore_restored (.gitignore was taken)\n",
                     "Hard 3c: Leading dotfile appends _restored");

        interp.executeLine("mkdir v1.0");
        interp.executeLine("rm v1.0");
        interp.executeLine("mkdir v1.0");
        Test4::check(Test4::runCmd(interp, "restore 7") ==
                         "restored /v1.0_restored (v1.0 was taken)\n",
                     "Hard 3d: Folder with dot in name appends _restored at end");
    }

    {

        Interpreter interp;
        interp.executeLine("mkdir box");
        interp.executeLine("cd box");
        interp.executeLine("new secret.txt");
        interp.executeLine("rm secret.txt");
        interp.executeLine("cd /");
        interp.executeLine("rm box");
        interp.executeLine("new box");

        Test4::check(Test4::runCmd(interp, "restore 1") ==
                         "restored /secret.txt (its folder /box is not available)\n",
                     "Hard 4: Parent replaced by FILE of same name safely falls back to /");


        interp.executeLine("mkdir a");
        interp.executeLine("cd a");
        interp.executeLine("mkdir b");
        interp.executeLine("cd b");
        interp.executeLine("mkdir c");
        interp.executeLine("cd c");
        interp.executeLine("new deep.txt");
        interp.executeLine("cd /");
        interp.executeLine("open /a/b/c/deep.txt");
        Test4::check(interp.getOpenedFile() != nullptr,
                     "Hard 5a: Deep file /a/b/c/deep.txt is open while cwd is /");
        Test4::check(Test4::runCmd(interp, "rm a") ==
                         "moved a/ to the recycle bin as item 3\n",
                     "Hard 5b: rm ancestor folder a/ succeeds");
        Test4::check(interp.getOpenedFile() == nullptr,
                     "Hard 5c: Removing ancestor folder closed deeply nested openedFile");
        Test4::check(Test4::runCmd(interp, "bin").find("3 a/ from / (1 document)\n") != string::npos,
                     "Hard 5d: Singular '(1 document)' printed for folder with 1 file");


        Test4::check(Test4::runCmd(interp, "restore 3") == "restored /a\n",
                     "Hard 6a: Restore deep subtree /a");
        Test4::check(Test4::runCmd(interp, "cd /a/b/c") == "",
                     "Hard 6b: Can cd into restored deep subtree /a/b/c");
        Test4::check(interp.getTree()->findNode("deep.txt") != nullptr,
                     "Hard 6c: deep.txt survived detach + restore intact");
    }

    {

        Interpreter interp;
        for (int i = 1; i <= 50; i++)
        {
            interp.executeLine("new doc" + to_string(i) + ".txt");
        }
        Test4::check(interp.getTree()->getTotalDocuments() == 50,
                     "Hard 7a: 50 documents created");
        Test4::check(Test4::runCmd(interp, "new doc51.txt") ==
                         "error: limit of 50 documents reached\n",
                     "Hard 7b: 51st document rejected before rm");


        Test4::check(Test4::runCmd(interp, "rm doc1.txt") ==
                         "moved doc1.txt to the recycle bin as item 1\n",
                     "Hard 7c: rm doc1.txt -> item 1");
        Test4::check(Test4::runCmd(interp, "rm doc2.txt") ==
                         "moved doc2.txt to the recycle bin as item 2\n",
                     "Hard 7d: rm doc2.txt -> item 2");


        Test4::check(Test4::runCmd(interp, "new doc51.txt") ==
                         "error: limit of 50 documents reached\n",
                     "Hard 7e: Binned docs STILL count toward 50-document limit");
        Test4::check(interp.getTree()->findNode("doc1.txt") == nullptr,
                     "Hard 7f: Binned doc1.txt invisible in tree");


        Test4::check(Test4::runCmd(interp, "emptybin") ==
                         "emptied the bin: 2 items deleted permanently, 2 documents freed\n",
                     "Hard 7g: emptybin frees 2 items and 2 documents");
        Test4::check(interp.getTree()->getTotalDocuments() == 48,
                     "Hard 7h: totalDocuments dropped from 50 to 48");
        Test4::check(Test4::runCmd(interp, "new doc51.txt") == "created doc51.txt (F51)\n",
                     "Hard 7i: new doc51.txt succeeds after emptybin");


        Test4::check(Test4::runCmd(interp, "rm doc3.txt") ==
                         "moved doc3.txt to the recycle bin as item 3\n",
                     "Hard 7j: Monotonic Bin ID continues at 3 after emptybin (never reused)");


        Test4::check(Test4::runCmd(interp, "restore 0") == "error: the bin has no item 0\n",
                     "Hard 8a: restore 0 rejected");
        Test4::check(Test4::runCmd(interp, "restore -5") == "error: the bin has no item -5\n",
                     "Hard 8b: restore -5 rejected");
        Test4::check(Test4::runCmd(interp, "restore 99999999999999999999") ==
                         "error: the bin has no item 99999999999999999999\n",
                     "Hard 8c: restore huge integer overflow string rejected safely");
        Test4::check(Test4::runCmd(interp, "restore 3") == "restored /doc3.txt\n",
                     "Hard 8d: restore 3 succeeds once");
        Test4::check(Test4::runCmd(interp, "restore 3") == "error: the bin has no item 3\n",
                     "Hard 8e: double restore 3 fails");


        Test4::check(Test4::runCmd(interp, "emptybin") ==
                         "emptied the bin: 0 items deleted permanently, 0 documents freed\n",
                     "Hard 9: emptybin on already empty bin prints 0 items, 0 documents");
    }

    {

        Interpreter interp;
        interp.executeLine("new a.txt");
        interp.executeLine("new b.txt");
        interp.executeLine("new c.txt");
        interp.executeLine("mkdir zeta");
        interp.executeLine("mkdir alpha");

        FileNode *fa = static_cast<FileNode *>(interp.getTree()->findNode("a.txt"));
        fa->setLineCount(1);
        fa->setTotalBytes(10);
        fa->setLastModifiedTick(5);
        fa->setStarred(true);

        FileNode *fb = static_cast<FileNode *>(interp.getTree()->findNode("b.txt"));
        fb->setLineCount(5);
        fb->setTotalBytes(500);
        fb->setLastModifiedTick(2);
        fb->setStarred(true);

        FileNode *fc = static_cast<FileNode *>(interp.getTree()->findNode("c.txt"));
        fc->setLineCount(2);
        fc->setTotalBytes(20);
        fc->setLastModifiedTick(9);

        string expectedMultiStar =
            "* b.txt 5 lines 500 B t=2\n"
            "* a.txt 1 lines 10 B t=5\n"
            "alpha/\n"
            "zeta/\n"
            "c.txt 2 lines 20 B t=9\n";
        Test4::check(Test4::runCmd(interp, "ls size desc") == expectedMultiStar,
                     "Hard 10: Multiple starred files sort by size desc while folders remain A-Z");
    }

    cout << "\nTEST4 COMPLETE\n";
}
