#pragma once
#include <iostream>
#include <cassert>
#include <sstream>
#include "../Headers/allowedLib.h"
#include "../Headers/engine/Interpreter.h"
#include "../Headers/graph/linkGraph.h"
#include "../Headers/dataStructures/queue.h"
#include "../Headers/dataStructures/stack.h"

// test runner for day 5 link graph and direct queue/stack data structures

inline void silentExec(Interpreter &interp, const string &cmd)
{
    ofstream sink(".test5_sink.tmp", ios::out | ios::trunc);
    streambuf *oldBuf = cout.rdbuf(sink.rdbuf());
    interp.executeLine(cmd);
    cout.flush();
    cout.rdbuf(oldBuf);
}

inline void runTest5()
{
    cout << "\n=========================================\n";
    cout << "        RUNNING DAY 5 LINK GRAPH TESTS   \n";
    cout << "=========================================\n";

    // 1. Test queueType directly
    {
        cout << "[Test 5.1] queueType FIFO verification... ";
        queueType<int> q;
        assert(q.isEmptyQueue());
        assert(q.size() == 0);

        q.addQueue(10);
        q.addQueue(20);
        q.addQueue(30);

        assert(!q.isEmptyQueue());
        assert(q.size() == 3);
        assert(q.front() == 10);
        assert(q.back() == 30);

        q.deleteQueue();
        assert(q.front() == 20);
        q.deleteQueue();
        assert(q.front() == 30);
        q.deleteQueue();
        assert(q.isEmptyQueue());
        cout << "PASSED\n";
    }

    // 2. Test stackType directly
    {
        cout << "[Test 5.2] stackType LIFO verification... ";
        stackType<string> st;
        assert(st.isEmptyStack());
        assert(st.size() == 0);

        st.push("first");
        st.push("second");
        st.push("third");

        assert(!st.isEmptyStack());
        assert(st.size() == 3);
        assert(st.top() == "third");

        st.pop();
        assert(st.top() == "second");
        st.pop();
        assert(st.top() == "first");
        st.pop();
        assert(st.isEmptyStack());
        cout << "PASSED\n";
    }

    // 3. Test parseWikiLinks
    {
        cout << "[Test 5.3] parseWikiLinks wiki syntax extraction... ";
        LinkGraph lg;
        string sample = "Check out [[recipes.txt]] or [[shopping.txt]] and [[recipes.txt]].";
        DynamicArray<string> links;
        lg.parseWikiLinks(sample, links);

        assert(links.getCount() == 3);
        assert(links.get(0) == "recipes.txt");
        assert(links.get(1) == "shopping.txt");
        assert(links.get(2) == "recipes.txt");
        cout << "PASSED\n";
    }

    // 4. Test PDF Section 5.8 Worked Example
    // Six documents in one folder (food):
    // breakfast.txt links to recipes.txt
    // recipes.txt links to breakfast.txt, shopping.txt
    // shopping.txt links to market.txt
    // market.txt (no links)
    // dessert.txt links to recipes.txt
    // notes.txt links to ghost.txt (does not exist)
    {
        cout << "[Test 5.4] PDF Section 5.8 6-doc food worked example... ";
        Interpreter interp;
        silentExec(interp, "mkdir food");
        silentExec(interp, "cd food");
        silentExec(interp, "new breakfast.txt"); // F1
        silentExec(interp, "new recipes.txt");   // F2
        silentExec(interp, "new shopping.txt");  // F3
        silentExec(interp, "new market.txt");    // F4
        silentExec(interp, "new dessert.txt");   // F5
        silentExec(interp, "new notes.txt");     // F6

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* foodFolder = tree->getCurrentFolder();

        // Wire links
        lg.addLink(1, "recipes.txt", foodFolder, tree); // breakfast -> recipes
        lg.addLink(2, "breakfast.txt", foodFolder, tree); // recipes -> breakfast
        lg.addLink(2, "shopping.txt", foodFolder, tree);  // recipes -> shopping
        lg.addLink(3, "market.txt", foodFolder, tree);    // shopping -> market
        lg.addLink(5, "recipes.txt", foodFolder, tree);   // dessert -> recipes
        lg.addLink(6, "ghost.txt", foodFolder, tree);     // notes -> ghost (unresolved)

        // Test backlinks in recipes.txt (should be breakfast.txt and dessert.txt in creation order)
        silentExec(interp, "open recipes.txt");
        DynamicArray<string> bl = lg.getBacklinks(2, foodFolder, tree);
        assert(bl.getCount() == 2);
        assert(bl.get(0) == "breakfast.txt");
        assert(bl.get(1) == "dessert.txt");

        // Test related 2 from recipes.txt:
        // distance 1: breakfast.txt, shopping.txt
        // distance 2: market.txt
        DynamicArray<RelatedResult> rel = lg.getRelated(2, 2, foodFolder, tree);
        assert(rel.getCount() == 3);
        assert(rel.get(0).getDistance() == 1 && rel.get(0).getDisplayDoc() == "breakfast.txt");
        assert(rel.get(1).getDistance() == 1 && rel.get(1).getDisplayDoc() == "shopping.txt");
        assert(rel.get(2).getDistance() == 2 && rel.get(2).getDisplayDoc() == "market.txt");

        // Test broken links: notes.txt -> ghost.txt (link)
        DynamicArray<BrokenLinkInfo> broken = lg.getBrokenLinks(foodFolder, tree);
        assert(broken.getCount() == 1);
        assert(broken.get(0).getSourceDisplay() == "notes.txt");
        assert(broken.get(0).getTargetName() == "ghost.txt");

        // Test orphans: live documents with no incoming links (dessert.txt and notes.txt)
        DynamicArray<string> orphs = lg.getOrphans(foodFolder, tree);
        assert(orphs.getCount() == 2);
        assert(orphs.get(0) == "dessert.txt");
        assert(orphs.get(1) == "notes.txt");

        cout << "PASSED\n";
    }

    // 5. Test Auto-Healing on new document creation
    {
        cout << "[Test 5.5] Auto-healing when ghost.txt is created... ";
        Interpreter interp;
        silentExec(interp, "mkdir food");
        silentExec(interp, "cd food");
        silentExec(interp, "new notes.txt"); // F1

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* foodFolder = tree->getCurrentFolder();

        // notes.txt links to ghost.txt
        lg.addLink(1, "ghost.txt", foodFolder, tree);

        // Before creating ghost.txt: 1 broken link
        DynamicArray<BrokenLinkInfo> broken1 = lg.getBrokenLinks(foodFolder, tree);
        assert(broken1.getCount() == 1);
        assert(broken1.get(0).getTargetName() == "ghost.txt");

        // Now create ghost.txt
        silentExec(interp, "new ghost.txt"); // F2 - auto-healing triggers

        // After creating ghost.txt: 0 broken links!
        DynamicArray<BrokenLinkInfo> broken2 = lg.getBrokenLinks(foodFolder, tree);
        assert(broken2.getCount() == 0);

        // Backlinks of ghost.txt should now contain notes.txt
        silentExec(interp, "open ghost.txt");
        DynamicArray<string> bl = lg.getBacklinks(2, foodFolder, tree);
        assert(bl.getCount() == 1);
        assert(bl.get(0) == "notes.txt");

        cout << "PASSED\n";
    }

    // 6. Test rm detachment and restore re-healing
    {
        cout << "[Test 5.6] rm detachment and restore re-healing... ";
        Interpreter interp;
        silentExec(interp, "new docA.txt"); // F1
        silentExec(interp, "new docB.txt"); // F2

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        lg.addLink(1, "docB.txt", rootFolder, tree); // docA -> docB

        // Before rm: docB has 1 backlink, 0 broken links
        assert(lg.getBacklinks(2, rootFolder, tree).getCount() == 1);
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);

        // rm docB.txt: moved to recycle bin
        silentExec(interp, "rm docB.txt");

        // Now docB is gone; docA's link to docB becomes unresolved (broken)
        DynamicArray<BrokenLinkInfo> broken = lg.getBrokenLinks(rootFolder, tree);
        assert(broken.getCount() == 1);
        assert(broken.get(0).getSourceDisplay() == "docA.txt");
        assert(broken.get(0).getTargetName() == "docB.txt");

        // Restore docB.txt: auto-healing restores edge
        silentExec(interp, "restore 1");
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);
        assert(lg.getBacklinks(2, rootFolder, tree).getCount() == 1);

        cout << "PASSED\n";
    }

    // 7. Test Cross-Folder Absolute Path formatting rule
    {
        cout << "[Test 5.7] Cross-folder absolute path formatting... ";
        Interpreter interp;
        silentExec(interp, "mkdir dirA");
        silentExec(interp, "mkdir dirB");
        silentExec(interp, "cd dirA");
        silentExec(interp, "new a.txt"); // F1
        silentExec(interp, "cd /dirB");
        silentExec(interp, "new b.txt"); // F2

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* dirAFolder = tree->resolve("/dirA");

        // a.txt in /dirA links to /dirB/b.txt
        lg.addLink(1, "/dirB/b.txt", dirAFolder, tree);

        // When viewing backlinks from within /dirB: a.txt is in /dirA, so printed as /dirA/a.txt
        silentExec(interp, "open b.txt");
        DynamicArray<string> bl = lg.getBacklinks(2, tree->resolve("/dirB"), tree);
        assert(bl.getCount() == 1);
        assert(bl.get(0) == "/dirA/a.txt");

        // When viewing orphans from /dirB: b.txt has incoming link, a.txt does not.
        // a.txt is in /dirA, so listed as /dirA/a.txt
        DynamicArray<string> orphs = lg.getOrphans(tree->resolve("/dirB"), tree);
        assert(orphs.getCount() == 1);
        assert(orphs.get(0) == "/dirA/a.txt");

        cout << "PASSED\n";
    }

    // 8. Test Edge Count increment and decrement
    {
        cout << "[Test 5.8] Edge count increment and removal... ";
        Interpreter interp;
        silentExec(interp, "new doc1.txt"); // F1
        silentExec(interp, "new doc2.txt"); // F2

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        // Add 2 links from doc1 to doc2
        lg.addLink(1, "doc2.txt", rootFolder, tree);
        lg.addLink(1, "doc2.txt", rootFolder, tree);

        int v1Idx = lg.findVertexIndex(1);
        assert(v1Idx != -1);
        assert(lg.getVertices().get(v1Idx).getOutgoingEdges().getCount() == 1);
        assert(lg.getVertices().get(v1Idx).getOutgoingEdges().get(0).getLinkCount() == 2);

        // Remove 1 link: count becomes 1, edge still exists
        lg.removeLink(1, "doc2.txt", rootFolder, tree);
        assert(lg.getVertices().get(v1Idx).getOutgoingEdges().get(0).getLinkCount() == 1);

        // Remove 2nd link: count reaches 0, edge removed
        lg.removeLink(1, "doc2.txt", rootFolder, tree);
        assert(lg.getVertices().get(v1Idx).getOutgoingEdges().getCount() == 0);
        assert(lg.getBacklinks(2, rootFolder, tree).getCount() == 0);

        cout << "PASSED\n";
    }

    // 9. Test Cyclic Graph BFS (no infinite loop)
    {
        cout << "[Test 5.9] Cyclic graph BFS termination... ";
        Interpreter interp;
        silentExec(interp, "new c1.txt"); // F1
        silentExec(interp, "new c2.txt"); // F2
        silentExec(interp, "new c3.txt"); // F3

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        // Cycle: c1 -> c2 -> c3 -> c1
        lg.addLink(1, "c2.txt", rootFolder, tree);
        lg.addLink(2, "c3.txt", rootFolder, tree);
        lg.addLink(3, "c1.txt", rootFolder, tree);

        // BFS from c1 with h=5 should visit c2 (dist 1) and c3 (dist 2) and stop
        DynamicArray<RelatedResult> rel = lg.getRelated(1, 5, rootFolder, tree);
        assert(rel.getCount() == 2);
        assert(rel.get(0).getDistance() == 1 && rel.get(0).getDisplayDoc() == "c2.txt");
        assert(rel.get(1).getDistance() == 2 && rel.get(1).getDisplayDoc() == "c3.txt");

        cout << "PASSED\n";
    }

    // 10. Test Command line error handling for Day 5 commands
    {
        cout << "[Test 5.10] Command line error handling... ";
        Interpreter interp;
        silentExec(interp, "new test.txt");

        // backlinks with no open document
        stringstream ss1;
        streambuf* oldCout = cout.rdbuf(ss1.rdbuf());
        interp.executeLine("backlinks");
        cout.rdbuf(oldCout);
        assert(ss1.str().find("error: no document is open") != string::npos);

        // related with no open document
        stringstream ss2;
        oldCout = cout.rdbuf(ss2.rdbuf());
        interp.executeLine("related 2");
        cout.rdbuf(oldCout);
        assert(ss2.str().find("error: no document is open") != string::npos);

        // related with invalid syntax
        silentExec(interp, "open test.txt");
        stringstream ss3;
        oldCout = cout.rdbuf(ss3.rdbuf());
        interp.executeLine("related abc");
        cout.rdbuf(oldCout);
        assert(ss3.str().find("error: usage: related <h>") != string::npos);

        cout << "PASSED\n";
    }

    cout << "\n--- BRUTAL ADVERSARIAL EDGE CASES (graph.md + PDF 5.8) ---\n";

    // 11. Self-Loop (graph.md Section 7)
    {
        cout << "[Hard 5.11] Self-loop [[self.txt]] handling... ";
        Interpreter interp;
        silentExec(interp, "new self.txt"); // F1

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        lg.addLink(1, "self.txt", rootFolder, tree);

        // self.txt has in-degree 1, so NOT an orphan
        assert(lg.getOrphans(rootFolder, tree).getCount() == 0);
        // backlinks contains self.txt
        DynamicArray<string> bl = lg.getBacklinks(1, rootFolder, tree);
        assert(bl.getCount() == 1 && bl.get(0) == "self.txt");
        // related must NOT include self.txt or infinite loop
        DynamicArray<RelatedResult> rel = lg.getRelated(1, 5, rootFolder, tree);
        assert(rel.getCount() == 0);

        // rm self.txt must detach cleanly with 0 broken links left behind
        silentExec(interp, "rm self.txt");
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);
        assert(lg.getVertices().getCount() == 0);
        cout << "PASSED\n";
    }

    // 12. Cross-Folder rm + broken + restore Auto-Healing
    {
        cout << "[Hard 5.12] Cross-folder rm -> broken -> restore auto-healing... ";
        Interpreter interp;
        silentExec(interp, "mkdir dirA");
        silentExec(interp, "mkdir dirB");
        silentExec(interp, "cd dirA");
        silentExec(interp, "new a.txt"); // F1
        silentExec(interp, "cd /dirB");
        silentExec(interp, "new b.txt"); // F2

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* dirA = tree->resolve("/dirA");
        treeNode* dirB = tree->resolve("/dirB");

        lg.addLink(1, "/dirB/b.txt", dirA, tree);
        assert(lg.getBrokenLinks(dirA, tree).getCount() == 0);

        // rm b.txt from /dirB
        silentExec(interp, "rm b.txt");

        // broken must record /dirB/b.txt as unresolved target on a.txt
        DynamicArray<BrokenLinkInfo> broken = lg.getBrokenLinks(dirA, tree);
        assert(broken.getCount() == 1);
        assert(broken.get(0).getSourceDisplay() == "a.txt");
        assert(broken.get(0).getTargetName() == "/dirB/b.txt");

        // restore 1 brings /dirB/b.txt back -> MUST auto-heal cross-folder link!
        silentExec(interp, "restore 1");
        assert(lg.getBrokenLinks(dirA, tree).getCount() == 0);
        DynamicArray<string> bl = lg.getBacklinks(2, dirB, tree);
        assert(bl.getCount() == 1 && bl.get(0) == "/dirA/a.txt");
        cout << "PASSED\n";
    }

    // 13. Folder rm (Subtree Deletion) & Folder restore (Subtree Auto-Healing)
    {
        cout << "[Hard 5.13] Folder subtree rm detachment & restore healing... ";
        Interpreter interp;
        silentExec(interp, "new index.txt"); // F1
        silentExec(interp, "mkdir food");
        silentExec(interp, "cd food");
        silentExec(interp, "new recipes.txt"); // F2
        silentExec(interp, "mkdir sub");
        silentExec(interp, "cd sub");
        silentExec(interp, "new spices.txt"); // F3
        silentExec(interp, "cd /");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        lg.addLink(1, "/food/recipes.txt", rootFolder, tree);
        lg.addLink(1, "/food/sub/spices.txt", rootFolder, tree);
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);

        // rm entire folder /food
        silentExec(interp, "rm food");

        // Both child files must be detached -> 2 broken links from index.txt
        DynamicArray<BrokenLinkInfo> broken = lg.getBrokenLinks(rootFolder, tree);
        assert(broken.getCount() == 2);

        // restore 1 brings /food subtree back -> both links MUST heal
        silentExec(interp, "restore 1");
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);
        assert(lg.getBacklinks(2, tree->resolve("/food"), tree).getCount() == 1);
        assert(lg.getBacklinks(3, tree->resolve("/food/sub"), tree).getCount() == 1);
        cout << "PASSED\n";
    }

    // 14. Relative Subdirectory Link Auto-Healing ([[sub/target.txt]])
    {
        cout << "[Hard 5.14] Relative path [[sub/target.txt]] auto-healing... ";
        Interpreter interp;
        silentExec(interp, "new index.txt"); // F1
        silentExec(interp, "mkdir sub");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        lg.addLink(1, "sub/target.txt", rootFolder, tree);
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 1);

        // Create /sub/target.txt
        silentExec(interp, "cd sub");
        silentExec(interp, "new target.txt"); // F2

        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);
        DynamicArray<string> bl = lg.getBacklinks(2, tree->resolve("/sub"), tree);
        assert(bl.getCount() == 1 && bl.get(0) == "/index.txt");
        cout << "PASSED\n";
    }

    // 15. Malformed & Adversarial parseWikiLinks Syntax
    {
        cout << "[Hard 5.15] Malformed & adversarial parseWikiLinks... ";
        LinkGraph lg;
        DynamicArray<string> out;

        lg.parseWikiLinks("", out);
        assert(out.getCount() == 0);

        lg.parseWikiLinks("[[]]", out);
        assert(out.getCount() == 0);

        lg.parseWikiLinks("prefix[[]]suffix", out);
        assert(out.getCount() == 0);

        lg.parseWikiLinks("[[unclosed only", out);
        assert(out.getCount() == 0);

        lg.parseWikiLinks("unopened]] only", out);
        assert(out.getCount() == 0);

        lg.parseWikiLinks("[[unclosed [[real.txt]]", out);
        assert(out.getCount() == 1 && out.get(0) == "real.txt");
        out.clear();

        lg.parseWikiLinks("[[[nested.txt]]]", out);
        assert(out.getCount() == 1 && out.get(0) == "nested.txt");
        out.clear();

        lg.parseWikiLinks("[[a.txt]][[b.txt]]", out);
        assert(out.getCount() == 2 && out.get(0) == "a.txt" && out.get(1) == "b.txt");
        cout << "PASSED\n";
    }

    // 16. Diamond & Multi-Path Shortest Distance BFS (graph.md BFS Property)
    {
        cout << "[Hard 5.16] Diamond multi-path shortest-distance BFS... ";
        Interpreter interp;
        silentExec(interp, "new S.txt"); // F1
        silentExec(interp, "new A.txt"); // F2
        silentExec(interp, "new B.txt"); // F3
        silentExec(interp, "new C.txt"); // F4
        silentExec(interp, "new D.txt"); // F5
        silentExec(interp, "new E.txt"); // F6
        silentExec(interp, "new F.txt"); // F7

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* r = tree->getRoot();

        // S -> A, B, D (dist 1)
        lg.addLink(1, "A.txt", r, tree);
        lg.addLink(1, "B.txt", r, tree);
        lg.addLink(1, "D.txt", r, tree);
        // A -> C, B -> C (dist 2, diamond convergence)
        lg.addLink(2, "C.txt", r, tree);
        lg.addLink(3, "C.txt", r, tree);
        // D -> E -> C (dist 2 for E, longer path dist 3 to C)
        lg.addLink(5, "E.txt", r, tree);
        lg.addLink(6, "C.txt", r, tree);
        // C -> F (dist 3)
        lg.addLink(4, "F.txt", r, tree);

        // related 2: A(1), B(1), D(1), C(2), E(2) -> 5 docs, NO F, NO duplicate C
        DynamicArray<RelatedResult> r2 = lg.getRelated(1, 2, r, tree);
        assert(r2.getCount() == 5);
        assert(r2.get(0).getDistance() == 1 && r2.get(0).getDisplayDoc() == "A.txt");
        assert(r2.get(1).getDistance() == 1 && r2.get(1).getDisplayDoc() == "B.txt");
        assert(r2.get(2).getDistance() == 1 && r2.get(2).getDisplayDoc() == "D.txt");
        assert(r2.get(3).getDistance() == 2 && r2.get(3).getDisplayDoc() == "C.txt");
        assert(r2.get(4).getDistance() == 2 && r2.get(4).getDisplayDoc() == "E.txt");

        // related 3: adds F(3)
        DynamicArray<RelatedResult> r3 = lg.getRelated(1, 3, r, tree);
        assert(r3.getCount() == 6);
        assert(r3.get(5).getDistance() == 3 && r3.get(5).getDisplayDoc() == "F.txt");
        cout << "PASSED\n";
    }

    // 17. Disconnected Components & Isolated Vertices (graph.md Slide 7)
    {
        cout << "[Hard 5.17] Disconnected components & isolated vertices... ";
        Interpreter interp;
        silentExec(interp, "new A.txt"); // F1
        silentExec(interp, "new B.txt"); // F2
        silentExec(interp, "new C.txt"); // F3
        silentExec(interp, "new D.txt"); // F4
        silentExec(interp, "new E.txt"); // F5
        silentExec(interp, "new G.txt"); // F6 (Isolated)

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* r = tree->getRoot();

        // Comp 1: A <-> B
        lg.addLink(1, "B.txt", r, tree);
        lg.addLink(2, "A.txt", r, tree);
        // Comp 2: C -> D -> E
        lg.addLink(3, "D.txt", r, tree);
        lg.addLink(4, "E.txt", r, tree);

        // BFS from A cannot reach C, D, E, G
        DynamicArray<RelatedResult> relA = lg.getRelated(1, 10, r, tree);
        assert(relA.getCount() == 1 && relA.get(0).getDisplayDoc() == "B.txt");

        // Orphans in FileID order: C.txt (F3), G.txt (F6)
        DynamicArray<string> orphs = lg.getOrphans(r, tree);
        assert(orphs.getCount() == 2);
        assert(orphs.get(0) == "C.txt");
        assert(orphs.get(1) == "G.txt");
        cout << "PASSED\n";
    }

    // 18. Directed Handshaking Lemma Invariant (graph.md Section 22)
    {
        cout << "[Hard 5.18] Directed Handshaking Lemma invariant... ";
        Interpreter interp;
        for (int i = 1; i <= 8; i++)
        {
            silentExec(interp, "new n" + to_string(i) + ".txt");
        }

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* r = tree->getRoot();

        lg.addLink(1, "n2.txt", r, tree);
        lg.addLink(1, "n2.txt", r, tree); // weight 2
        lg.addLink(1, "n3.txt", r, tree);
        lg.addLink(2, "n4.txt", r, tree);
        lg.addLink(4, "n1.txt", r, tree);
        lg.addLink(5, "n6.txt", r, tree);
        lg.addLink(6, "n7.txt", r, tree);
        lg.addLink(7, "n5.txt", r, tree);
        lg.removeLink(1, "n2.txt", r, tree); // weight 2 -> 1
        silentExec(interp, "rm n6.txt");     // detach vertex in middle of cycle

        int sumOutEdges = 0, sumInEdges = 0;
        int sumOutWeights = 0, sumInWeights = 0;
        for (int i = 0; i < lg.getVertices().getCount(); i++)
        {
            const LinkVertex& v = lg.getVertices().get(i);
            sumOutEdges += v.getOutgoingEdges().getCount();
            sumInEdges += v.getIncomingEdges().getCount();
            for (int j = 0; j < v.getOutgoingEdges().getCount(); j++)
                sumOutWeights += v.getOutgoingEdges().get(j).getLinkCount();
            for (int j = 0; j < v.getIncomingEdges().getCount(); j++)
                sumInWeights += v.getIncomingEdges().get(j).getLinkCount();
        }
        assert(sumOutEdges == sumInEdges);
        assert(sumOutWeights == sumInWeights);
        cout << "PASSED\n";
    }

    // 19. Edge Creation Order Preservation (PDF Section 5.8)
    {
        cout << "[Hard 5.19] Edge creation order preservation... ";
        Interpreter interp;
        silentExec(interp, "new hub.txt"); // F1
        silentExec(interp, "new z.txt");   // F2
        silentExec(interp, "new a.txt");   // F3
        silentExec(interp, "new m.txt");   // F4

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* r = tree->getRoot();

        lg.addLink(2, "hub.txt", r, tree); // z
        lg.addLink(3, "hub.txt", r, tree); // a
        lg.addLink(4, "hub.txt", r, tree); // m
        lg.addLink(2, "hub.txt", r, tree); // z again (count 2, must keep 1st position!)

        DynamicArray<string> bl1 = lg.getBacklinks(1, r, tree);
        assert(bl1.getCount() == 3);
        assert(bl1.get(0) == "z.txt" && bl1.get(1) == "a.txt" && bl1.get(2) == "m.txt");

        // Remove a.txt link completely, then re-add -> a.txt moves to end!
        lg.removeLink(3, "hub.txt", r, tree);
        lg.addLink(3, "hub.txt", r, tree);
        DynamicArray<string> bl2 = lg.getBacklinks(1, r, tree);
        assert(bl2.getCount() == 3);
        assert(bl2.get(0) == "z.txt" && bl2.get(1) == "m.txt" && bl2.get(2) == "a.txt");
        cout << "PASSED\n";
    }

    // 20. Linking to a Folder Name (Must stay unresolved/broken)
    {
        cout << "[Hard 5.20] Linking to a folder name treated as broken... ";
        Interpreter interp;
        silentExec(interp, "mkdir notes_dir");
        silentExec(interp, "new doc.txt"); // F1

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* r = tree->getRoot();

        lg.addLink(1, "notes_dir", r, tree);
        DynamicArray<BrokenLinkInfo> broken = lg.getBrokenLinks(r, tree);
        assert(broken.getCount() == 1);
        assert(broken.get(0).getSourceDisplay() == "doc.txt");
        assert(broken.get(0).getTargetName() == "notes_dir");
        cout << "PASSED\n";
    }

    // 21. Maximum Scale 50-Document Chain & Star Queue Resize Stress Test
    {
        cout << "[Hard 5.21] 50-document max-scale chain + star BFS stress... ";
        Interpreter interp;
        for (int i = 1; i <= 50; i++)
        {
            silentExec(interp, "new f" + to_string(i) + ".txt");
        }

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* r = tree->getRoot();

        // 49-hop chain: f1 -> f2 -> ... -> f50
        for (int i = 1; i < 50; i++)
        {
            lg.addLink(i, "f" + to_string(i + 1) + ".txt", r, tree);
        }

        // related 0 -> empty
        assert(lg.getRelated(1, 0, r, tree).getCount() == 0);

        // related 49 -> all 49 downstream docs at exact distances 1..49
        DynamicArray<RelatedResult> chainRes = lg.getRelated(1, 49, r, tree);
        assert(chainRes.getCount() == 49);
        for (int i = 0; i < 49; i++)
        {
            assert(chainRes.get(i).getDistance() == i + 1);
            assert(chainRes.get(i).getDisplayDoc() == "f" + to_string(i + 2) + ".txt");
        }

        // Now add star edges from f50 to all 49 others (forces queueType resize)
        for (int i = 1; i < 50; i++)
        {
            lg.addLink(50, "f" + to_string(i) + ".txt", r, tree);
        }
        DynamicArray<RelatedResult> starRes = lg.getRelated(50, 1, r, tree);
        assert(starRes.getCount() == 49);
        cout << "PASSED\n";
    }

    // 22. CLI Overflow & Usage Error Hardening
    {
        cout << "[Hard 5.22] CLI overflow & usage errors for Day 5 commands... ";
        Interpreter interp;
        silentExec(interp, "new doc.txt");
        silentExec(interp, "open doc.txt");

        auto capture = [&](const string& cmd) {
            stringstream ss;
            streambuf* oldCout = cout.rdbuf(ss.rdbuf());
            interp.executeLine(cmd);
            cout.rdbuf(oldCout);
            return ss.str();
        };

        // Overflowing hop count must NOT trigger UB
        string outOverflow = capture("related 999999999999999999999");
        assert(outOverflow.find("error:") == string::npos); // clamped safely or valid empty result

        assert(capture("related").find("error: usage: related <h>") != string::npos);
        assert(capture("related 1 2").find("error: usage: related <h>") != string::npos);
        assert(capture("related -3").find("error: usage: related <h>") != string::npos);
        assert(capture("backlinks extra").find("error: usage: backlinks") != string::npos);
        assert(capture("broken extra").find("error: usage: broken") != string::npos);
        assert(capture("orphans extra").find("error: usage: orphans") != string::npos);
        cout << "PASSED\n";
    }

    cout << "=========================================\n";
    cout << "     ALL DAY 5 LINK GRAPH TESTS PASSED   \n";
    cout << "=========================================\n\n";
}