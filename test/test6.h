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
        Tokenizer().tokenize("Hello, World! PaperTrail-2026.", words);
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

        Operation editOp = Operation().makeEdit(doc.getline(2)->getId(), "Middle line", "Updated middle", "carol", "dave");
        checkTest6(OperationApplier().apply(doc, editOp), "applyOperation applies edit modification");
        checkTest6(doc.getline(2)->getText() == "Updated middle", "Line 2 text updated to new text");

        checkTest6(OperationApplier().apply(doc, Operation().inverse(editOp)), "applyOperation applies inverse edit to undo change");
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

        checkTest6(runCommand(runner, "search graph*").find("no matches") != string::npos,
              "search returns no matches before save (Section 3.4 saved-text rule)");

        string outDiscard = runCommand(runner, "discard");
        checkTest6(outDiscard.find("discarded 2 staged ops") != string::npos, "discard rolls back all staged operations");
        runCommand(runner, "as alice add \"Learn C++ graphs\"");
        runCommand(runner, "as bob add \"Learn graph search\"");
        runCommand(runner, "save");
        string outSearch = runCommand(runner, "search graph*");
        checkTest6(outSearch.find("/proj/guide.txt:1 [alice] Learn C++ graphs") != string::npos, "search finds line 1 after save");
        checkTest6(outSearch.find("/proj/guide.txt:2 [bob] Learn graph search") != string::npos, "search finds line 2 after save");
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

    // --- Group 11: Ahmad Day 6-8 Merge Prompt Handling, Save Link Sync & Min-Heap Top-K Printing ---
    cout << "\n--- Group 11: Ahmad Day 6-8 Merge Prompt, Save Link Sync & Min-Heap Top-K ---\n";
    {
        Runner runner;
        runCommand(runner, "mkdir kitchen");
        runCommand(runner, "cd kitchen");

        // Day 6: Merge command validation & prompt guards
        string noDocMerge = runCommand(runner, "merge vegan.txt into recipes.txt");
        checkTest6(noDocMerge.find("error: no document is open") != string::npos, "merge without open document prints exact error");

        runCommand(runner, "new recipes.txt");
        runCommand(runner, "open recipes.txt");
        runCommand(runner, "as alice add \"Pancakes need eggs and flour. See [[breakfast.txt]]\"");
        runCommand(runner, "save");

        string selfMerge = runCommand(runner, "merge recipes.txt into recipes.txt");
        checkTest6(selfMerge.find("error: a document cannot be merged into itself") != string::npos, "self merge rejected with exact Section 5.13 error");

        runCommand(runner, "fork recipes.txt vegan.txt");
        runCommand(runner, "as alice add \"Unsaved target line\"");
        string stagedTargetMerge = runCommand(runner, "merge vegan.txt into recipes.txt");
        checkTest6(stagedTargetMerge.find("error: recipes.txt has staged changes; save or discard first") != string::npos, "merge with staged target rejected with exact error");
        runCommand(runner, "discard");

        // Day 7: Broken links, orphans, and auto-healing on new/rm/restore
        string brokenBefore = runCommand(runner, "broken");
        checkTest6(brokenBefore.find("recipes.txt -> breakfast.txt (link)") != string::npos, "save registers unresolved wiki-link in broken");

        runCommand(runner, "new breakfast.txt");
        string brokenAfter = runCommand(runner, "broken");
        checkTest6(brokenAfter.find("breakfast.txt") == string::npos, "creating target file auto-heals broken link");

        runCommand(runner, "open breakfast.txt");
        string blOut = runCommand(runner, "backlinks");
        checkTest6(blOut.find("recipes.txt") != string::npos, "healed link appears in target backlinks");

        // Day 8: Min-Heap Top-K similarity printing
        DynamicArray<SimilarityPair> candidates;
        candidates.push(SimilarityPair(0.50, 0.40, 1, 1, 3));
        candidates.push(SimilarityPair(0.92, 0.90, 2, 1, 2));
        candidates.push(SimilarityPair(0.71, 0.65, 3, 2, 3));

        const string simTmpPath = ".test6_capture.tmp";
        ofstream simOutFile(simTmpPath);
        streambuf *oldBuf = cout.rdbuf(simOutFile.rdbuf());
        runner.getLinker().printTopKSimilarPairs(candidates, 2, 60);
        cout.rdbuf(oldBuf);
        simOutFile.close();

        ifstream simInFile(simTmpPath);
        string simReport;
        string simLine;
        while (getline(simInFile, simLine))
        {
            simReport += simLine + "\n";
        }
        simInFile.close();
        remove(simTmpPath.c_str());

        checkTest6(simReport.find("rank A B bloom exact note") != string::npos, "printTopKSimilarPairs prints required table header");
        checkTest6(simReport.find("1 /kitchen/recipes.txt /kitchen/vegan.txt 92% 90% fork-related (LCA c2)") != string::npos, "top-1 pair ranked first with exact formatting and LCA note");
        checkTest6(simReport.find("2 /kitchen/vegan.txt /kitchen/breakfast.txt 71% 65%") != string::npos, "top-2 pair ranked second in descending order");
        checkTest6(simReport.find("50%") == string::npos, "pair below threshold filtered out cleanly");
    }

    // --- Group 12: Harsh Adversarial Edge Cases for Ahmad's Days 6-10 ---
    cout << "\n--- Group 12: Harsh Edge Cases for Ahmad's Days 6-10 ---\n";
    {
        Runner runner;
        runCommand(runner, "mkdir harsh");
        runCommand(runner, "cd harsh");

        // 1. Day 6 Harsh: 4-node transitive embed cycle on both embed & save
        runCommand(runner, "new d1.txt");
        runCommand(runner, "new d2.txt");
        runCommand(runner, "new d3.txt");
        runCommand(runner, "new d4.txt");

        runCommand(runner, "open d1.txt");
        runCommand(runner, "as alice embed d2.txt");
        runCommand(runner, "save");

        runCommand(runner, "open d2.txt");
        runCommand(runner, "as alice embed d3.txt");
        runCommand(runner, "save");

        runCommand(runner, "open d3.txt");
        runCommand(runner, "as alice embed d4.txt");
        runCommand(runner, "save");

        runCommand(runner, "open d4.txt");
        string cyc4 = runCommand(runner, "as bob embed d1.txt");
        checkTest6(cyc4.find("error: embed rejected, it would create a cycle") != string::npos, "4-node transitive embed cycle rejected on embed");
        checkTest6(cyc4.find("d1.txt -> d2.txt -> d3.txt -> d4.txt -> d1.txt") != string::npos, "4-node embed cycle prints full 5-step path");

        runCommand(runner, "as bob add \"{{embed:d1.txt}}\"");
        string saveCyc4 = runCommand(runner, "save");
        checkTest6(saveCyc4.find("error: save rejected, it would create an embed cycle") != string::npos, "4-node transitive embed cycle rejected on save");
        runCommand(runner, "discard");

        // 2. Day 6 Harsh: Merge prompt choice reader & guard errors
        const string choiceTmp = ".test6_choice.tmp";
        ofstream choiceOut(choiceTmp);
        choiceOut << "invalid\n  take  \n";
        choiceOut.close();
        ifstream choiceIn(choiceTmp);
        string chosen = runner.getLinker().readMergeConflictChoice(&choiceIn);
        choiceIn.close();
        remove(choiceTmp.c_str());
        checkTest6(chosen == "take", "readMergeConflictChoice retries invalid input and trims 'take'");

        ofstream eofOut(choiceTmp);
        eofOut.close();
        ifstream eofIn(choiceTmp);
        string eofChoice = runner.getLinker().readMergeConflictChoice(&eofIn);
        eofIn.close();
        remove(choiceTmp.c_str());
        checkTest6(eofChoice == "abort", "readMergeConflictChoice returns abort cleanly on script EOF");

        string badMergeUsage = runCommand(runner, "merge d1.txt d4.txt");
        checkTest6(badMergeUsage.find("error: usage: merge <incoming> into <current>") != string::npos, "malformed merge prints exact usage error");

        string wrongOpenMerge = runCommand(runner, "merge d1.txt into d2.txt");
        checkTest6(wrongOpenMerge.find("error: d2.txt is not open") != string::npos, "merge into non-open doc prints exact error");

        string missingIncMerge = runCommand(runner, "merge ghost.txt into d4.txt");
        checkTest6(missingIncMerge.find("error: ghost.txt does not exist") != string::npos, "merge from missing doc prints exact error");

        // 3. Day 7 Harsh: Duplicate link counts (2 -> 1 -> 0), rm -> broken -> restore healing, escaped quotes
        runCommand(runner, "new src.txt");
        runCommand(runner, "new tgt.txt");
        runCommand(runner, "open src.txt");
        runCommand(runner, "as alice add \"Try [[tgt.txt]] or [[tgt.txt]].\"");
        runCommand(runner, "as bob add \"She said \\\"hi\\\" to [single.txt] and [[]] and {curly}\"");
        runCommand(runner, "save");

        string showEscaped = runCommand(runner, "show");
        checkTest6(showEscaped.find("She said \"hi\" to [single.txt]") != string::npos, "escaped quotes stored as literal quotes in line text");

        string brokenMalformed = runCommand(runner, "broken");
        checkTest6(brokenMalformed.find("single.txt") == string::npos && brokenMalformed.find("curly") == string::npos, "malformed single brackets and braces treated as plain text");

        runCommand(runner, "as alice edit 1 \"Try [[tgt.txt]].\"");
        runCommand(runner, "save");
        runCommand(runner, "open tgt.txt");
        string blCount1 = runCommand(runner, "backlinks");
        checkTest6(blCount1.find("src.txt") != string::npos, "decrementing duplicate link 2 -> 1 keeps edge in backlinks");

        runCommand(runner, "open src.txt");
        runCommand(runner, "as alice delete 1");
        runCommand(runner, "save");
        runCommand(runner, "open tgt.txt");
        string blCount0 = runCommand(runner, "backlinks");
        checkTest6(blCount0.find("src.txt") == string::npos, "decrementing link 1 -> 0 removes edge from backlinks");

        runCommand(runner, "open src.txt");
        runCommand(runner, "as alice add \"Link [[tgt.txt]] again\"");
        runCommand(runner, "save");
        runCommand(runner, "rm tgt.txt");
        string brokenAfterRm = runCommand(runner, "broken");
        checkTest6(brokenAfterRm.find("src.txt -> tgt.txt (link)") != string::npos, "rm target turns incoming edge into broken link");

        runCommand(runner, "restore 1");
        string brokenAfterRestore = runCommand(runner, "broken");
        checkTest6(brokenAfterRestore.find("tgt.txt") == string::npos, "restore target heals broken link automatically");

        // 4. Day 8 Harsh: Min-Heap tie-breaking by visit order, rounding halves up, threshold cutoff, usage errors
        DynamicArray<SimilarityPair> tiePairs;
        tiePairs.push(SimilarityPair(0.85, 0.80, 1, 1, 2)); // visit 1
        tiePairs.push(SimilarityPair(0.85, 0.80, 2, 1, 3)); // visit 2 (tie: visit 1 must come first!)
        tiePairs.push(SimilarityPair(0.715, 0.714, 3, 2, 3)); // rounding halves up: 72% and 71%

        const string tieTmp = ".test6_tie.tmp";
        ofstream tieOut(tieTmp);
        streambuf *oldTieBuf = cout.rdbuf(tieOut.rdbuf());
        runner.getLinker().printTopKSimilarPairs(tiePairs, 3, 70);
        cout.rdbuf(oldTieBuf);
        tieOut.close();

        ifstream tieIn(tieTmp);
        string tieReport;
        string tieLine;
        while (getline(tieIn, tieLine))
        {
            tieReport += tieLine + "\n";
        }
        tieIn.close();
        remove(tieTmp.c_str());

        checkTest6(tieReport.find("1 /harsh/d1.txt /harsh/d2.txt 85% 80%") != string::npos, "equal-score tie-break places earlier visitNumber first");
        checkTest6(tieReport.find("2 /harsh/d1.txt /harsh/d3.txt 85% 80%") != string::npos, "equal-score tie-break places later visitNumber second");
        checkTest6(tieReport.find("3 /harsh/d2.txt /harsh/d3.txt 72% 71%") != string::npos, "scores round halves up (71.5% -> 72%, 71.4% -> 71%)");

        string badSim = runCommand(runner, "similar abc");
        checkTest6(badSim.find("error: usage: similar <k> [percent]") != string::npos, "invalid similar argument prints exact usage error");

        string emptySim = runCommand(runner, "similar 3 95");
        checkTest6(emptySim.find("no pairs at or above 95%") != string::npos, "similar with no qualifying pairs prints exact threshold message");

        // 5. Day 10 Harsh: Script runner with comments, blank lines, and error recovery
        const string harshScript = ".test6_harsh_script.txt";
        ofstream hsOut(harshScript);
        hsOut << "# comment line ignored\n\n";
        hsOut << "new script_doc.txt\n";
        hsOut << "badcommand arg1\n";
        hsOut << "open script_doc.txt\n";
        hsOut << "as alice add \"Survived error line\"\n";
        hsOut << "save\n";
        hsOut.close();

        string hsRunOut = runCommand(runner, "run .test6_harsh_script.txt");
        remove(harshScript.c_str());
        checkTest6(hsRunOut.find("error: unknown command \"badcommand\"") != string::npos, "script reports failed command error");
        checkTest6(hsRunOut.find("saved c") != string::npos, "script continues after failed command and saves cleanly");
    }

    // --- Group 13: Extra-Difficult PDF Exact Boundary & Deep Nesting Tests ---
    cout << "\n--- Group 13: Extra-Difficult PDF Exact Boundary & Deep Nesting Tests ---\n";
    {
        Runner runner;

        // 1. Exact PDF Page 8 Breadcrumb W=40 truncation
        runCommand(runner, "mkdir university");
        runCommand(runner, "cd university");
        runCommand(runner, "mkdir assignments");
        runCommand(runner, "cd assignments");
        runCommand(runner, "mkdir project");
        runCommand(runner, "cd project");
        runCommand(runner, "mkdir final");
        runCommand(runner, "cd final");
        runCommand(runner, "new draft.txt");
        runCommand(runner, "open draft.txt");
        string prompt40 = runner.getLinker().getPrompt();
        checkTest6(prompt40 == "root > ... > project > final > draft.txt $ ", "breadcrumb truncates to exact PDF W=40 prompt");

        runCommand(runner, "cd /university");
        runCommand(runner, "new a_long_name_of_exactly_32_chars_");
        runCommand(runner, "open a_long_name_of_exactly_32_chars_");
        string promptLong = runner.getLinker().getPrompt();
        checkTest6(promptLong == "root > ... > a_long_name_of_exactly_32_chars_ $ ", "breadcrumb preserves 32-char final segment even above W=40");

        // 2. Folder subtree rm refused when a nested file has staged changes
        runCommand(runner, "cd /university/assignments/project/final");
        runCommand(runner, "open draft.txt");
        runCommand(runner, "as alice add \"Unsaved nested work\"");
        runCommand(runner, "cd /");
        string rmNestedStaged = runCommand(runner, "rm university");
        checkTest6(rmNestedStaged.find("error: draft.txt has staged changes; save or discard first") != string::npos, "rm folder with staged nested file refused with exact error");
        runCommand(runner, "cd /university/assignments/project/final");
        runCommand(runner, "open draft.txt");
        runCommand(runner, "discard");

        // 3. Exact 200-char boundary, 201-char reject, empty line "", and unclosed quotes on add/insert/edit
        string exactly200(200, 'x');
        string over201(201, 'x');
        string add200 = runCommand(runner, "as alice add \"" + exactly200 + "\"");
        checkTest6(add200.find("staged InsertLine(") != string::npos, "line of exactly 200 characters is accepted");

        string add201 = runCommand(runner, "as alice add \"" + over201 + "\"");
        checkTest6(add201.find("error: line text is longer than 200 characters") != string::npos, "line of 201 characters rejected with exact Section 5.13 error");

        string unclosedAdd = runCommand(runner, "as alice add \"missing end quote");
        checkTest6(unclosedAdd.find("error: text must be inside double quotes") != string::npos, "unclosed quote on add rejected with exact error");

        string unclosedInsert = runCommand(runner, "as alice insert 1 \"missing end quote");
        checkTest6(unclosedInsert.find("error: text must be inside double quotes") != string::npos, "unclosed quote on insert rejected with exact error");

        string unclosedEdit = runCommand(runner, "as alice edit 1 \"missing end quote");
        checkTest6(unclosedEdit.find("error: text must be inside double quotes") != string::npos, "unclosed quote on edit rejected with exact error");

        runCommand(runner, "discard");
        string addEmpty = runCommand(runner, "as alice add \"\"");
        checkTest6(addEmpty.find("staged InsertLine(") != string::npos, "empty line \"\" is allowed");
        runCommand(runner, "save");
        string propsEmpty = runCommand(runner, "props draft.txt");
        checkTest6(propsEmpty.find("lines: 1") != string::npos && propsEmpty.find("size: 1 bytes") != string::npos, "empty line counts as 1 line and 1 byte (newline) in props");

        // 4. Deep 10-doc embed chain (9 hops) hitting exact 8-level nesting cap
        runCommand(runner, "cd /");
        runCommand(runner, "mkdir chain");
        runCommand(runner, "cd chain");
        for (int level = 1; level <= 10; level++)
        {
            runCommand(runner, "new e" + to_string(level) + ".txt");
        }
        for (int level = 1; level <= 9; level++)
        {
            runCommand(runner, "open e" + to_string(level) + ".txt");
            runCommand(runner, "as alice embed e" + to_string(level + 1) + ".txt");
            runCommand(runner, "save");
        }
        runCommand(runner, "open e10.txt");
        runCommand(runner, "as alice add \"Deep leaf text\"");
        runCommand(runner, "save");

        runCommand(runner, "open e1.txt");
        string deepShow = runCommand(runner, "show");
        checkTest6(deepShow.find("[embed cycle skipped]") != string::npos, "9-hop embed chain enforces exact 8-level nesting safety cap");

        // 5. 4-way equal-score MinHeap tie-break + k=1 + k=0 edge cases
        DynamicArray<SimilarityPair> quadTies;
        quadTies.push(SimilarityPair(0.90, 0.90, 1, 1, 2));
        quadTies.push(SimilarityPair(0.90, 0.90, 2, 1, 3));
        quadTies.push(SimilarityPair(0.90, 0.90, 3, 2, 3));
        quadTies.push(SimilarityPair(0.90, 0.90, 4, 2, 4));

        const string quadTmp = ".test6_quad.tmp";
        ofstream quadOut(quadTmp);
        streambuf *oldQuadBuf = cout.rdbuf(quadOut.rdbuf());
        runner.getLinker().printTopKSimilarPairs(quadTies, 1, 80);
        cout.rdbuf(oldQuadBuf);
        quadOut.close();

        ifstream quadIn(quadTmp);
        string quadReport;
        string quadLine;
        while (getline(quadIn, quadLine))
        {
            quadReport += quadLine + "\n";
        }
        quadIn.close();
        remove(quadTmp.c_str());

        checkTest6(quadReport.find("1 ") != string::npos && quadReport.find("2 ") == string::npos, "MinHeap with k=1 prints strictly 1 top pair");
        checkTest6(quadReport.find("draft.txt") != string::npos, "4-way equal-score tie-break selects visitNumber 1");

        // 6. Unresolved (embed) in broken + auto-healing + blocklist + tac
        runCommand(runner, "cd /");
        runCommand(runner, "mkdir finalcheck");
        runCommand(runner, "cd finalcheck");
        runCommand(runner, "new chapter1.txt");
        runCommand(runner, "open chapter1.txt");
        runCommand(runner, "as alice add \"{{embed:diagram.txt}}\"");
        runCommand(runner, "save");
        string brokenEmbed = runCommand(runner, "broken");
        checkTest6(brokenEmbed.find("chapter1.txt -> diagram.txt (embed)") != string::npos, "unresolved embed appears in broken with (embed) tag");

        runCommand(runner, "new diagram.txt");
        string brokenEmbedAfter = runCommand(runner, "broken");
        checkTest6(brokenEmbedAfter.find("diagram.txt") == string::npos, "creating missing embed target heals broken embed");

        runCommand(runner, "block spam");
        string warnOut = runCommand(runner, "as bob add \"Buy SPAM now\"");
        checkTest6(warnOut.find("warning: line 2 contains blocked word \"spam\"") != string::npos, "blocked word triggers warning without stopping edit");

        string showBlocked = runCommand(runner, "show");
        checkTest6(showBlocked.find("blocked 1") != string::npos, "show status line reports live blocked line count");

        string tacOut = runCommand(runner, "tac chapter1.txt");
        checkTest6(tacOut.find("2 [bob] Buy SPAM now") < tacOut.find("1 [alice] {{embed:diagram.txt}}"), "tac prints lines in reverse order");
    }

    cout << "\n=========================================================\n";
    cout << "  TEST6 SUMMARY: " << Test6::passed << " Test6::passed, " << Test6::failed << " Test6::failed\n";
    cout << "=========================================================\n\n";
}
