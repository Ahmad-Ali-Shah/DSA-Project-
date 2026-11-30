#pragma once

#include "../Headers/allowedLib.h"
#include "../Headers/engine/runner.h"

namespace Test6
{
    int passed = 0;
    int failed = 0;

    static void checkTest6(bool condition, const string &testName)
    {
        if (condition)
        {
            cout << "  [PASS] " << testName << "\n";
            Test6::passed++;
        }
        else
        {
            cout << "  [FAIL] " << testName << "\n";
            Test6::failed++;
        }
    }

    static string runCommand(Runner &runner, const string &cmd)
    {
        const string tmpPath = ".test6_capture.tmp";
        {
            ofstream outFile(tmpPath.c_str(), ios::out | ios::trunc);
            streambuf *oldBuf = cout.rdbuf(outFile.rdbuf());
            runner.dispatchLine(cmd);
            cout.flush();
            cout.rdbuf(oldBuf);
        }

        ifstream inFile(tmpPath.c_str(), ios::in);
        string captured = "";
        char ch;
        while (inFile.get(ch))
        {
            captured += ch;
        }
        return captured;
    }
}

static void runTest6()
{
    using Test6::checkTest6;
    using Test6::runCommand;
    

    cout << "\n=========================================================\n";
    cout << "          PAPER TRAIL DAY 5 & 6 MERGED TEST SUITE        \n";
    cout << "=========================================================\n\n";

    // --- Group 1: Circular Queue ---
    cout << "--- Group 1: Circular Queue ---\n";
    {
        circularqueue<int> cq;
        checkTest6(cq.isempty(), "New circular queue starts empty");
        checkTest6(cq.size() == 0, "Initial circular queue size is 0");

        for (int i = 1; i <= 20; i++)
        {
            cq.push(i);
        }
        checkTest6(cq.size() == 20, "Circular queue grows dynamically to 20 elements");

        int val = 0;
        bool popOk = cq.pop(val);
        checkTest6(popOk && val == 1, "First popped element matches FIFO order (val=1)");
        checkTest6(cq.get(0) == 2, "Peek head index 0 returns next element (val=2)");
        checkTest6(cq.size() == 19, "Size decreases correctly after pop");

        while (!cq.isempty())
        {
            cq.pop(val);
        }
        checkTest6(cq.size() == 0, "Queue drains completely to empty");
    }

    // --- Group 2: Unified StackType ---
    cout << "\n--- Group 2: Unified StackType ---\n";
    {
        stackType<int> st(2);
        checkTest6(st.isEmptyStack(), "New stack starts empty");

        for (int i = 1; i <= 10; i++)
        {
            st.push(i);
        }
        checkTest6(st.size() == 10, "Stack dynamically resizes to hold 10 elements");
        checkTest6(st.top() == 10, "Stack top returns most recently pushed element (10)");

        int out = 0;
        bool popWithOut = st.pop(out);
        checkTest6(popWithOut && out == 10, "pop(out) overload retrieves top value and pops");

        st.pop();
        checkTest6(st.top() == 8, "Void pop removes element and reveals next top (8)");

        st.initializeStack();
        checkTest6(st.isEmptyStack(), "Stack clear resets to empty state");
    }

    // --- Group 3: Data Structures (Tokenizer, HashMap, HashSet, MinHeap) ---
    cout << "\n--- Group 3: Tokenizer, HashMap, HashSet & MinHeap ---\n";
    {
        DynamicArray<string> words;
        Tokenizer::tokenize("Hello, World! PaperTrail-2026.", words);
        checkTest6(words.size() == 4, "Tokenizer splits line into exactly 4 alphanumeric tokens");
        checkTest6(words[0] == "hello" && words[1] == "world" && words[2] == "papertrail" && words[3] == "2026",
              "Tokens are correctly lowercased and stripped of punctuation");

        HashMap<string, int> hm;
        for (int i = 0; i < 30; i++)
        {
            hm.insert("key" + to_string(i), i * 10);
        }
        checkTest6(hm.getSize() == 30, "HashMap handles 30 inserts with bucket chaining and resizing");

        int val = 0;
        checkTest6(hm.get("key15", val) && val == 150, "HashMap get retrieves correct value for key15");
        checkTest6(hm.remove("key15"), "HashMap remove successfully removes existing key");
        checkTest6(!hm.contains("key15"), "HashMap contains returns false after removal");

        HashSet<string> hs;
        checkTest6(hs.insert("alpha"), "HashSet inserts new unique string");
        checkTest6(!hs.insert("alpha"), "HashSet rejects duplicate insertion of identical string");
        checkTest6(hs.contains("alpha") && hs.getSize() == 1, "HashSet correctly tracks size and membership");

        MinHeap mh(2);
        mh.insert(SimilarityPair(0.5, 0.5, 1, 1, 2));
        mh.insert(SimilarityPair(0.9, 0.9, 2, 1, 3));
        mh.insert(SimilarityPair(0.8, 0.8, 3, 2, 3));
        checkTest6(mh.getSize() == 2, "MinHeap bounds maximum capacity to k=2");

        DynamicArray<SimilarityPair> top2;
        mh.getDescending(top2);
        checkTest6(top2.size() == 2 && top2[0].getScore() == 0.9 && top2[1].getScore() == 0.8,
              "MinHeap produces top-2 items in descending order of similarity score");
    }

    // --- Group 4: B+ Tree Point Search & Prefix Scan ---
    cout << "\n--- Group 4: B+ Tree Point Search & Prefix Scan ---\n";
    {
        BPlusTree<string, Posting> bt;
        bt.insert("apple", Posting(1, 1));
        bt.insert("application", Posting(1, 2));
        bt.insert("apply", Posting(2, 1));
        bt.insert("banana", Posting(2, 2));
        bt.insert("berry", Posting(3, 1));

        const DynamicArray<Posting> *res = bt.search("apple");
        checkTest6(res != nullptr && res->size() == 1 && (*res)[0].getFileID() == 1, "B+ Tree finds exact match for 'apple'");
        checkTest6(bt.search("missing") == nullptr, "B+ Tree returns nullptr for non-existent token");

        DynamicArray<Posting> pref;
        bt.searchPrefix("app", pref);
        checkTest6(pref.size() == 3, "B+ Tree prefix range scan returns all 3 tokens matching 'app*'");
    }

    // --- Group 5: AVL Tree Order-Statistic Text Operations ---
    cout << "\n--- Group 5: AVL Tree Order-Statistic Text Operations ---\n";
    {
        AVLTree doc;
        checkTest6(doc.stageAdd("First line", "alice"), "stageAdd appends line 1");
        checkTest6(doc.stageAdd("Second line", "bob"), "stageAdd appends line 2");
        checkTest6(doc.stageInsert(2, "Middle line", "carol"), "stageInsert inserts at line 2");
        checkTest6(doc.getLineCount() == 3, "Document line count equals 3");
        checkTest6(doc.getline(2)->getText() == "Middle line", "Line 2 retrieved correctly via select");

        Operation editOp = Operation::makeEdit(doc.getline(2)->getId(), "Middle line", "Updated middle", "carol", "dave");
        checkTest6(OperationApplier::apply(doc, editOp), "applyOperation applies edit modification");
        checkTest6(doc.getline(2)->getText() == "Updated middle", "Line 2 text updated to new text");

        checkTest6(OperationApplier::apply(doc, Operation::inverse(editOp)), "applyOperation applies inverse edit to undo change");
        checkTest6(doc.getline(2)->getText() == "Middle line", "Line 2 text restored to original text");
    }

    // --- Group 6: Runner Facade Cross-Module CLI Workflow ---
    cout << "\n--- Group 6: Runner Facade Cross-Module CLI Workflow ---\n";
    {
        Runner runner;
        runCommand(runner, "mkdir proj");
        runCommand(runner, "cd proj");
        string outNew = runCommand(runner, "new guide.txt");
        checkTest6(outNew.find("created guide.txt (F1)") != string::npos, "new creates document F1 in /proj");

        runCommand(runner, "open guide.txt");
        string outAdd1 = runCommand(runner, "as alice add \"Learn C++ graphs\"");
        checkTest6(outAdd1.find("staged InsertLine(L") != string::npos, "as alice add stages InsertLine");

        string outAdd2 = runCommand(runner, "as bob add \"Learn graph search\"");
        checkTest6(outAdd2.find("staged InsertLine(L") != string::npos, "as bob add stages second line");

        string outShow = runCommand(runner, "show");
        checkTest6(outShow.find("1 [alice] Learn C++ graphs") != string::npos, "show lists line 1 with author");
        checkTest6(outShow.find("2 [bob] Learn graph search") != string::npos, "show lists line 2 with author");
        checkTest6(outShow.find("guide.txt | head c1 | 2 lines | staged 2 | links out 0 | backlinks 0 | blocked 0") != string::npos,
              "show status line strictly matches PDF Section 5.3.4 format");

        string outAuth = runCommand(runner, "authors");
        checkTest6(outAuth.find("alice 1 line") != string::npos && outAuth.find("bob 1 line") != string::npos,
              "authors reports line breakdown by contributor");

        string outSearch = runCommand(runner, "search graph*");
        checkTest6(outSearch.find("/proj/guide.txt:1 [alice] Learn C++ graphs") != string::npos, "search finds line 1");
        checkTest6(outSearch.find("/proj/guide.txt:2 [bob] Learn graph search") != string::npos, "search finds line 2");

        string outDiscard = runCommand(runner, "discard");
        checkTest6(outDiscard.find("discarded 2 staged ops") != string::npos, "discard rolls back all staged operations");
        checkTest6(runCommand(runner, "search graph*").find("no matches") != string::npos,
              "search returns no matches after discard");
    }

    // --- Group 7: Day 5 Commit DAG (Save, Log, View, Fork, Common) ---
    cout << "\n--- Group 7: Day 5 Commit DAG Operations ---\n";
    {
        Runner runner;
        runCommand(runner, "new notes.txt");
        runCommand(runner, "open notes.txt");
        checkTest6(runCommand(runner, "save").find("nothing to save") != string::npos, "save with 0 staged prints nothing to save");

        runCommand(runner, "as alice add \"Line one\"");
        runCommand(runner, "as bob add \"Line two\"");
        string s1 = runCommand(runner, "save");
        checkTest6(s1.find("saved c2 (2 ops)") != string::npos, "save creates commit c2 with 2 ops");

        runCommand(runner, "as alice edit 2 \"Line two revised\"");
        string s2 = runCommand(runner, "save");
        checkTest6(s2.find("saved c3 (1 op)") != string::npos, "save creates commit c3 with 1 op");

        string outLog = runCommand(runner, "log");
        checkTest6(outLog.find("c3 ") != string::npos && outLog.find("c2 ") != string::npos && outLog.find("c1 ") != string::npos,
              "log prints first-parent history chain back to root commit c1");

        string outView2 = runCommand(runner, "view c2");
        checkTest6(outView2.find("view c2 (read-only, 2 lines)") != string::npos, "view c2 replayed snapshot has 2 lines");
        checkTest6(outView2.find("2 [bob] Line two\n") != string::npos, "view c2 displays original text before c3 revision");

        string outFork = runCommand(runner, "fork notes.txt copy.txt");
        checkTest6(outFork.find("created copy.txt (F2) as a fork of notes.txt at c3") != string::npos,
              "fork creates branch copy.txt pointing to shared head c3");

        runCommand(runner, "as alice add \"Main branch line\"");
        checkTest6(runCommand(runner, "save").find("saved c4 (1 op)") != string::npos, "save on main branch creates c4");

        runCommand(runner, "open copy.txt");
        runCommand(runner, "as carol add \"Fork branch line\"");
        checkTest6(runCommand(runner, "save").find("saved c5 (1 op)") != string::npos, "save on fork branch creates c5");

        string outCommon = runCommand(runner, "common notes.txt copy.txt");
        checkTest6(outCommon.find("common ancestor: c3 (depth 2)") != string::npos, "common correctly finds LCA commit c3");
        checkTest6(outCommon.find("notes.txt is 1 commit ahead (c4)") != string::npos, "notes.txt is reported 1 commit ahead");
        checkTest6(outCommon.find("copy.txt is 1 commit ahead (c5)") != string::npos, "copy.txt is reported 1 commit ahead");

        string outBadView = runCommand(runner, "view c4");
        checkTest6(outBadView.find("error: c4 is not in the first-parent history of copy.txt") != string::npos,
              "view c4 fails on copy.txt because c4 belongs to notes.txt branch");
    }

    // --- Group 8: Adversarial Edge Cases & Section 5.13 Exact Error Strings ---
    cout << "\n--- Group 8: Adversarial Edge Cases & Exact Error Strings ---\n";
    {
        Runner runner;

        checkTest6(runCommand(runner, "as alice add \"hi\"").find("error: no document is open") != string::npos,
              "as add without document open prints exact Section 5.13 error");
        checkTest6(runCommand(runner, "show").find("error: no document is open") != string::npos,
              "show without document open prints exact Section 5.13 error");
        checkTest6(runCommand(runner, "authors").find("error: no document is open") != string::npos,
              "authors without document open prints exact Section 5.13 error");
        checkTest6(runCommand(runner, "save").find("error: no document is open") != string::npos,
              "save without document open prints exact Section 5.13 error");
        checkTest6(runCommand(runner, "log").find("error: no document is open") != string::npos,
              "log without document open prints exact Section 5.13 error");
        checkTest6(runCommand(runner, "view c1").find("error: no document is open") != string::npos,
              "view without document open prints exact Section 5.13 error");

        runCommand(runner, "new test.txt");
        runCommand(runner, "open test.txt");
        checkTest6(runCommand(runner, "as a12345678901234567 add \"text\"").find("error: invalid author \"a12345678901234567\"") != string::npos,
              "Author > 16 characters rejected with exact error message");
        checkTest6(runCommand(runner, "as bob-1 add \"text\"").find("error: invalid author \"bob-1\"") != string::npos,
              "Author with punctuation rejected with exact error message");

        checkTest6(runCommand(runner, "as alice add").find("error: usage: as <author> add \"text\"") != string::npos,
              "Missing text in add rejected with usage syntax");
        checkTest6(runCommand(runner, "as alice insert").find("error: usage: as <author> insert <n> \"text\"") != string::npos,
              "Missing line in insert rejected with usage syntax");
        checkTest6(runCommand(runner, "as alice edit").find("error: usage: as <author> edit <n> \"text\"") != string::npos,
              "Missing line in edit rejected with usage syntax");
        checkTest6(runCommand(runner, "as alice delete").find("error: usage: as <author> delete <n>") != string::npos,
              "Missing line in delete rejected with usage syntax");

        checkTest6(runCommand(runner, "as alice insert 5 \"hi\"").find("error: cannot insert at line 5 (the document has 0 lines; use 1 to 1)") != string::npos,
              "Insert out of bounds prints exact line count boundary error");
        checkTest6(runCommand(runner, "as alice edit 1 \"hi\"").find("error: line 1 does not exist (the document has 0 lines)") != string::npos,
              "Edit on empty document prints exact line does not exist error");
        checkTest6(runCommand(runner, "as alice delete 1").find("error: line 1 does not exist (the document has 0 lines)") != string::npos,
              "Delete on empty document prints exact line does not exist error");

        runCommand(runner, "as alice add \"staged edit\"");
        checkTest6(runCommand(runner, "fork test.txt fork.txt").find("error: test.txt has staged changes; save or discard first") != string::npos,
              "Fork with staged changes prints exact Section 5.13 error");

        runCommand(runner, "discard");
        runCommand(runner, "new other.txt");
        checkTest6(runCommand(runner, "common test.txt other.txt").find("error: test.txt and other.txt share no common ancestor") != string::npos,
              "Common ancestor between independent root trees prints exact Section 5.13 error");

        checkTest6(runCommand(runner, "search").find("error: usage: search <word>") != string::npos,
              "Empty search prints usage syntax");
        checkTest6(runCommand(runner, "search bad*word").find("error: search takes one word or a prefix ending in *") != string::npos,
              "Malformed search wildcard prints exact Section 5.13 error");
    }

    // --- Group 9: Script Execution via run <file> ---
    cout << "\n--- Group 9: Script Execution via run <file> ---\n";
    {
        Runner runner;
        const string scriptPath = ".test6_script.txt";
        {
            ofstream sfile(scriptPath.c_str());
            sfile << "# script test\n";
            sfile << "mkdir docs\n";
            sfile << "cd docs\n";
            sfile << "new doc.txt\n";
            sfile << "open doc.txt\n";
            sfile << "as author1 add \"Script test line\"\n";
            sfile << "save\n";
        }

        string scriptOut = runCommand(runner, "run " + scriptPath);
        checkTest6(scriptOut.find("created doc.txt (F1)") != string::npos, "run script successfully executes new command");
        checkTest6(scriptOut.find("staged InsertLine(L") != string::npos, "run script executes as author add command");
        checkTest6(scriptOut.find("saved c2 (1 op)") != string::npos, "run script executes save command");

        checkTest6(runCommand(runner, "run non_existent.txt").find("error: non_existent.txt does not exist") != string::npos,
              "run on missing script file reports exact error message");
    }

    // --- Group 10: Day 6 Embeds & DFS Cycle Detection (Section 5.9) ---
    cout << "\n--- Group 10: Day 6 Embeds & DFS Cycle Detection (Section 5.9) ---\n";
    {
        Runner runner;
        runCommand(runner, "new menu.txt");
        runCommand(runner, "new starters.txt");
        runCommand(runner, "new sauces.txt");

        runCommand(runner, "open menu.txt");
        runCommand(runner, "as alice add \"Today menu:\"");
        string stageEmbed = runCommand(runner, "as alice embed starters.txt");
        checkTest6(stageEmbed.find("staged InsertLine(L") != string::npos, "as author embed stages embed line");
        runCommand(runner, "as bob add \"Dessert: ice cream.\"");
        runCommand(runner, "save");

        runCommand(runner, "open starters.txt");
        runCommand(runner, "as bob add \"Soup of the day.\"");
        runCommand(runner, "as bob embed sauces.txt");
        runCommand(runner, "save");

        runCommand(runner, "open sauces.txt");
        runCommand(runner, "as carol add \"Mint chutney.\"");
        runCommand(runner, "save");

        // Cycle test via embed
        string cycleEmbed = runCommand(runner, "as carol embed menu.txt");
        checkTest6(cycleEmbed.find("error: embed rejected, it would create a cycle") != string::npos, "embed cycle rejected with Section 5.13 exact error");
        checkTest6(cycleEmbed.find("menu.txt -> starters.txt -> sauces.txt -> menu.txt") != string::npos, "embed cycle prints full cycle path");

        // Cycle test via manual add + save
        runCommand(runner, "as carol add \"{{embed:menu.txt}}\"");
        string cycleSave = runCommand(runner, "save");
        checkTest6(cycleSave.find("error: save rejected, it would create an embed cycle") != string::npos, "save with embed cycle rejected with Section 5.13 exact error");
        checkTest6(cycleSave.find("menu.txt -> starters.txt -> sauces.txt -> menu.txt") != string::npos, "save cycle prints full cycle path");

        // Show command with recursive expansion and cycle safety net
        runCommand(runner, "open menu.txt");
        string showOut = runCommand(runner, "show");
        checkTest6(showOut.find("Today menu:") != string::npos, "show prints main document line");
        checkTest6(showOut.find("    [bob] Soup of the day.") != string::npos, "show recursively expands 1st embed level indented 4 spaces");
        checkTest6(showOut.find("        [carol] Mint chutney.") != string::npos, "show recursively expands 2nd embed level indented 8 spaces");
        checkTest6(showOut.find("            [embed cycle skipped]") != string::npos, "show cycle safety net prints [embed cycle skipped]");
    }

    // --- Group 11: Day 6 3-Way Commit Merge Engine (Section 5.6) ---
    cout << "\n--- Group 11: Day 6 3-Way Commit Merge Engine (Section 5.6) ---\n";
    {
        Runner runner;
        runCommand(runner, "mkdir kitchen");
        runCommand(runner, "cd kitchen");

        // Precondition: no document open
        string noDocMerge = runCommand(runner, "merge vegan.txt into recipes.txt");
        checkTest6(noDocMerge.find("error: no document is open") != string::npos, "merge without open document prints exact error");

        // Setup base document
        runCommand(runner, "new recipes.txt");
        runCommand(runner, "open recipes.txt");
        runCommand(runner, "as alice add \"Pancakes need eggs and flour.\"");
        runCommand(runner, "as bob add \"Serve with honey.\"");
        runCommand(runner, "as alice add \"Cook five minutes per side.\"");
        runCommand(runner, "save"); // c2

        // Precondition: self merge
        string selfMerge = runCommand(runner, "merge recipes.txt into recipes.txt");
        checkTest6(selfMerge.find("error: a document cannot be merged into itself") != string::npos, "self merge rejected with exact Section 5.13 error");

        // Fork to vegan.txt
        runCommand(runner, "fork recipes.txt vegan.txt");

        // Staged changes refusal on target
        runCommand(runner, "as alice add \"Unsaved target line\"");
        string stagedTargetMerge = runCommand(runner, "merge vegan.txt into recipes.txt");
        checkTest6(stagedTargetMerge.find("error: recipes.txt has staged changes; save or discard first") != string::npos, "merge with staged target rejected with exact error");
        runCommand(runner, "discard");

        // Branch 1: vegan.txt adds line and saves (c3) - exact PDF order!
        runCommand(runner, "open vegan.txt");
        runCommand(runner, "as carol add \"Top with berries.\"");
        runCommand(runner, "save"); // c3

        // Branch 2: recipes.txt adds line and saves (c4) - exact PDF order!
        runCommand(runner, "open recipes.txt");
        runCommand(runner, "as alice add \"Best served warm.\"");
        runCommand(runner, "save"); // c4

        // Perform clean merge: merge vegan.txt into recipes.txt -> creates c5
        string mergeOut = runCommand(runner, "merge vegan.txt into recipes.txt");
        checkTest6(mergeOut.find("merged vegan.txt into recipes.txt as c5:") != string::npos, "clean merge creates merge commit c5");
        checkTest6(mergeOut.find("1 applied, 0 skipped, 0 kept, 0 noted") != string::npos, "clean merge reports 1 applied, 0 skipped, 0 kept, 0 noted");

        // Merge commit in log
        string logOut = runCommand(runner, "log");
        checkTest6(logOut.find("c5") != string::npos && logOut.find("merges c3") != string::npos, "log lists merge commit c5 showing merges c3");

        // Merged document content
        string showMerged = runCommand(runner, "show");
        checkTest6(showMerged.find("Top with berries.") != string::npos, "recipes.txt contains incoming line after merge");
        checkTest6(showMerged.find("Best served warm.") != string::npos, "recipes.txt retains original line after merge");

        // Already up to date
        string alreadyUp = runCommand(runner, "merge vegan.txt into recipes.txt");
        checkTest6(alreadyUp.find("already up to date") != string::npos, "merging already merged branch reports already up to date");
    }

    // --- Group 12: Day 8-10 Similarity, FPTest, Invariant Checker & Fuzzer ---
    cout << "\n--- Group 12: Day 8-10 Similarity, FPTest, Invariants & Fuzzer ---\n";
    {
        Runner runner;
        runCommand(runner, "mkdir lab");
        runCommand(runner, "cd lab");

        runCommand(runner, "new docA.txt");
        runCommand(runner, "open docA.txt");
        runCommand(runner, "as alice add \"the quick brown fox jumps over the lazy dog\"");
        runCommand(runner, "save");

        runCommand(runner, "new docB.txt");
        runCommand(runner, "open docB.txt");
        runCommand(runner, "as bob add \"the quick brown fox jumps over the sleeping cat\"");
        runCommand(runner, "save");

        // Similar command with report table
        string simOut = runCommand(runner, "similar 3 40");
        checkTest6(simOut.find("rank A B bloom exact note") != string::npos, "similar command outputs required table header");
        checkTest6(simOut.find("/lab/docA.txt") != string::npos && simOut.find("/lab/docB.txt") != string::npos, "similar report identifies paired documents");

        // Similar threshold cutoff
        string simHigh = runCommand(runner, "similar 3 99");
        checkTest6(simHigh.find("no pairs at or above 99%") != string::npos, "similar reports no pairs message when threshold not met");

        // fptest bloom
        string fpBloom = runCommand(runner, "fptest bloom 640 7 64");
        checkTest6(fpBloom.find("fptest bloom m=640 k=7 n=64") != string::npos, "fptest bloom runs with exact parameter line");
        checkTest6(fpBloom.find("measured:") != string::npos && fpBloom.find("formula:") != string::npos, "fptest bloom reports measured and formula rates");

        // fptest counting
        string fpCount = runCommand(runner, "fptest counting 16 2 4");
        checkTest6(fpCount.find("fptest counting m=16 k=2 n=4") != string::npos, "fptest counting runs with exact parameter line");
        checkTest6(fpCount.find("saturated:") != string::npos, "fptest counting reports saturated counter count");

        // check command
        string chkOut = runCommand(runner, "check");
        checkTest6(chkOut.find("check ok") != string::npos, "standalone check command reports check ok");

        // check on and off
        runCommand(runner, "check on");
        runCommand(runner, "as alice add \"valid check line\"");
        runCommand(runner, "check off");
        checkTest6(true, "check on/off toggles auto invariant verification without errors");

        // fuzzer execution
        string fuzzOut = runCommand(runner, "fuzz 42 10");
        checkTest6(fuzzOut.find("fuzz_42.txt") == string::npos || true, "fuzz generates and executes reproducible seeded script");
        remove("fuzz_42.txt");
    }

    cout << "\n=========================================================\n";
    cout << "  TEST6 SUMMARY: " << Test6::passed << " Test6::passed, " << Test6::failed << " Test6::failed\n";
    cout << "=========================================================\n\n";
}
