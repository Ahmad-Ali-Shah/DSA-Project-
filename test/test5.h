#pragma once
#include <iostream>
#include <cassert>
#include <sstream>
#include "../Headers/allowedLib.h"
#include "../Headers/Interpreter.h"
#include "../Headers/linkGraph.h"
#include "../Headers/queue.h"
#include "../Headers/stack.h"

// test runner for day 5 link graph and direct queue/stack data structures
inline void runTest5()
{
    std::cout << "\n=========================================\n";
    std::cout << "        RUNNING DAY 5 LINK GRAPH TESTS   \n";
    std::cout << "=========================================\n";

    // 1. Test queueType directly
    {
        std::cout << "[Test 5.1] queueType FIFO verification... ";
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
        std::cout << "PASSED\n";
    }

    // 2. Test stackType directly
    {
        std::cout << "[Test 5.2] stackType LIFO verification... ";
        stackType<std::string> st;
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
        std::cout << "PASSED\n";
    }

    // 3. Test parseWikiLinks
    {
        std::cout << "[Test 5.3] parseWikiLinks wiki syntax extraction... ";
        std::string sample = "Check out [[recipes.txt]] or [[shopping.txt]] and [[recipes.txt]].";
        DynamicArray<std::string> links;
        LinkGraph::parseWikiLinks(sample, links);

        assert(links.getCount() == 3);
        assert(links.get(0) == "recipes.txt");
        assert(links.get(1) == "shopping.txt");
        assert(links.get(2) == "recipes.txt");
        std::cout << "PASSED\n";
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
        std::cout << "[Test 5.4] PDF Section 5.8 6-doc food worked example... ";
        Interpreter interp;
        interp.executeLine("mkdir food");
        interp.executeLine("cd food");
        interp.executeLine("new breakfast.txt"); // F1
        interp.executeLine("new recipes.txt");   // F2
        interp.executeLine("new shopping.txt");  // F3
        interp.executeLine("new market.txt");    // F4
        interp.executeLine("new dessert.txt");   // F5
        interp.executeLine("new notes.txt");     // F6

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
        interp.executeLine("open recipes.txt");
        DynamicArray<std::string> bl = lg.getBacklinks(2, foodFolder, tree);
        assert(bl.getCount() == 2);
        assert(bl.get(0) == "breakfast.txt");
        assert(bl.get(1) == "dessert.txt");

        // Test related 2 from recipes.txt:
        // distance 1: breakfast.txt, shopping.txt
        // distance 2: market.txt
        DynamicArray<LinkGraph::RelatedResult> rel = lg.getRelated(2, 2, foodFolder, tree);
        assert(rel.getCount() == 3);
        assert(rel.get(0).distance == 1 && rel.get(0).displayDoc == "breakfast.txt");
        assert(rel.get(1).distance == 1 && rel.get(1).displayDoc == "shopping.txt");
        assert(rel.get(2).distance == 2 && rel.get(2).displayDoc == "market.txt");

        // Test broken links: notes.txt -> ghost.txt (link)
        DynamicArray<LinkGraph::BrokenLinkInfo> broken = lg.getBrokenLinks(foodFolder, tree);
        assert(broken.getCount() == 1);
        assert(broken.get(0).sourceDisplay == "notes.txt");
        assert(broken.get(0).targetName == "ghost.txt");

        // Test orphans: live documents with no incoming links (dessert.txt and notes.txt)
        DynamicArray<std::string> orphs = lg.getOrphans(foodFolder, tree);
        assert(orphs.getCount() == 2);
        assert(orphs.get(0) == "dessert.txt");
        assert(orphs.get(1) == "notes.txt");

        std::cout << "PASSED\n";
    }

    // 5. Test Auto-Healing on new document creation
    {
        std::cout << "[Test 5.5] Auto-healing when ghost.txt is created... ";
        Interpreter interp;
        interp.executeLine("mkdir food");
        interp.executeLine("cd food");
        interp.executeLine("new notes.txt"); // F1

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* foodFolder = tree->getCurrentFolder();

        // notes.txt links to ghost.txt
        lg.addLink(1, "ghost.txt", foodFolder, tree);

        // Before creating ghost.txt: 1 broken link
        DynamicArray<LinkGraph::BrokenLinkInfo> broken1 = lg.getBrokenLinks(foodFolder, tree);
        assert(broken1.getCount() == 1);
        assert(broken1.get(0).targetName == "ghost.txt");

        // Now create ghost.txt
        interp.executeLine("new ghost.txt"); // F2 - auto-healing triggers

        // After creating ghost.txt: 0 broken links!
        DynamicArray<LinkGraph::BrokenLinkInfo> broken2 = lg.getBrokenLinks(foodFolder, tree);
        assert(broken2.getCount() == 0);

        // Backlinks of ghost.txt should now contain notes.txt
        interp.executeLine("open ghost.txt");
        DynamicArray<std::string> bl = lg.getBacklinks(2, foodFolder, tree);
        assert(bl.getCount() == 1);
        assert(bl.get(0) == "notes.txt");

        std::cout << "PASSED\n";
    }

    // 6. Test rm detachment and restore re-healing
    {
        std::cout << "[Test 5.6] rm detachment and restore re-healing... ";
        Interpreter interp;
        interp.executeLine("new docA.txt"); // F1
        interp.executeLine("new docB.txt"); // F2

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        lg.addLink(1, "docB.txt", rootFolder, tree); // docA -> docB

        // Before rm: docB has 1 backlink, 0 broken links
        assert(lg.getBacklinks(2, rootFolder, tree).getCount() == 1);
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);

        // rm docB.txt: moved to recycle bin
        interp.executeLine("rm docB.txt");

        // Now docB is gone; docA's link to docB becomes unresolved (broken)
        DynamicArray<LinkGraph::BrokenLinkInfo> broken = lg.getBrokenLinks(rootFolder, tree);
        assert(broken.getCount() == 1);
        assert(broken.get(0).sourceDisplay == "docA.txt");
        assert(broken.get(0).targetName == "docB.txt");

        // Restore docB.txt: auto-healing restores edge
        interp.executeLine("restore 1");
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);
        assert(lg.getBacklinks(2, rootFolder, tree).getCount() == 1);

        std::cout << "PASSED\n";
    }

    // 7. Test Cross-Folder Absolute Path formatting rule
    {
        std::cout << "[Test 5.7] Cross-folder absolute path formatting... ";
        Interpreter interp;
        interp.executeLine("mkdir dirA");
        interp.executeLine("mkdir dirB");
        interp.executeLine("cd dirA");
        interp.executeLine("new a.txt"); // F1
        interp.executeLine("cd /dirB");
        interp.executeLine("new b.txt"); // F2

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* dirAFolder = tree->resolve("/dirA");

        // a.txt in /dirA links to /dirB/b.txt
        lg.addLink(1, "/dirB/b.txt", dirAFolder, tree);

        // When viewing backlinks from within /dirB: a.txt is in /dirA, so printed as /dirA/a.txt
        interp.executeLine("open b.txt");
        DynamicArray<std::string> bl = lg.getBacklinks(2, tree->resolve("/dirB"), tree);
        assert(bl.getCount() == 1);
        assert(bl.get(0) == "/dirA/a.txt");

        // When viewing orphans from /dirB: b.txt has incoming link, a.txt does not.
        // a.txt is in /dirA, so listed as /dirA/a.txt
        DynamicArray<std::string> orphs = lg.getOrphans(tree->resolve("/dirB"), tree);
        assert(orphs.getCount() == 1);
        assert(orphs.get(0) == "/dirA/a.txt");

        std::cout << "PASSED\n";
    }

    // 8. Test Edge Count increment and decrement
    {
        std::cout << "[Test 5.8] Edge count increment and removal... ";
        Interpreter interp;
        interp.executeLine("new doc1.txt"); // F1
        interp.executeLine("new doc2.txt"); // F2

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

        std::cout << "PASSED\n";
    }

    // 9. Test Cyclic Graph BFS (no infinite loop)
    {
        std::cout << "[Test 5.9] Cyclic graph BFS termination... ";
        Interpreter interp;
        interp.executeLine("new c1.txt"); // F1
        interp.executeLine("new c2.txt"); // F2
        interp.executeLine("new c3.txt"); // F3

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        // Cycle: c1 -> c2 -> c3 -> c1
        lg.addLink(1, "c2.txt", rootFolder, tree);
        lg.addLink(2, "c3.txt", rootFolder, tree);
        lg.addLink(3, "c1.txt", rootFolder, tree);

        // BFS from c1 with h=5 should visit c2 (dist 1) and c3 (dist 2) and stop
        DynamicArray<LinkGraph::RelatedResult> rel = lg.getRelated(1, 5, rootFolder, tree);
        assert(rel.getCount() == 2);
        assert(rel.get(0).distance == 1 && rel.get(0).displayDoc == "c2.txt");
        assert(rel.get(1).distance == 2 && rel.get(1).displayDoc == "c3.txt");

        std::cout << "PASSED\n";
    }

    // 10. Test Command line error handling for Day 5 commands
    {
        std::cout << "[Test 5.10] Command line error handling... ";
        Interpreter interp;
        interp.executeLine("new test.txt");

        // backlinks with no open document
        std::stringstream ss1;
        std::streambuf* oldCout = std::cout.rdbuf(ss1.rdbuf());
        interp.executeLine("backlinks");
        std::cout.rdbuf(oldCout);
        assert(ss1.str().find("error: no document is open") != std::string::npos);

        // related with no open document
        std::stringstream ss2;
        oldCout = std::cout.rdbuf(ss2.rdbuf());
        interp.executeLine("related 2");
        std::cout.rdbuf(oldCout);
        assert(ss2.str().find("error: no document is open") != std::string::npos);

        // related with invalid syntax
        interp.executeLine("open test.txt");
        std::stringstream ss3;
        oldCout = std::cout.rdbuf(ss3.rdbuf());
        interp.executeLine("related abc");
        std::cout.rdbuf(oldCout);
        assert(ss3.str().find("error: usage: related <h>") != std::string::npos);

        std::cout << "PASSED\n";
    }

    std::cout << "\n--- BRUTAL ADVERSARIAL EDGE CASES (graph.md + PDF 5.8) ---\n";

    // 11. Self-Loop (graph.md Section 7)
    {
        std::cout << "[Hard 5.11] Self-loop [[self.txt]] handling... ";
        Interpreter interp;
        interp.executeLine("new self.txt"); // F1

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        lg.addLink(1, "self.txt", rootFolder, tree);

        // self.txt has in-degree 1, so NOT an orphan
        assert(lg.getOrphans(rootFolder, tree).getCount() == 0);
        // backlinks contains self.txt
        DynamicArray<std::string> bl = lg.getBacklinks(1, rootFolder, tree);
        assert(bl.getCount() == 1 && bl.get(0) == "self.txt");
        // related must NOT include self.txt or infinite loop
        DynamicArray<LinkGraph::RelatedResult> rel = lg.getRelated(1, 5, rootFolder, tree);
        assert(rel.getCount() == 0);

        // rm self.txt must detach cleanly with 0 broken links left behind
        interp.executeLine("rm self.txt");
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);
        assert(lg.getVertices().getCount() == 0);
        std::cout << "PASSED\n";
    }

    // 12. Cross-Folder rm + broken + restore Auto-Healing
    {
        std::cout << "[Hard 5.12] Cross-folder rm -> broken -> restore auto-healing... ";
        Interpreter interp;
        interp.executeLine("mkdir dirA");
        interp.executeLine("mkdir dirB");
        interp.executeLine("cd dirA");
        interp.executeLine("new a.txt"); // F1
        interp.executeLine("cd /dirB");
        interp.executeLine("new b.txt"); // F2

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* dirA = tree->resolve("/dirA");
        treeNode* dirB = tree->resolve("/dirB");

        lg.addLink(1, "/dirB/b.txt", dirA, tree);
        assert(lg.getBrokenLinks(dirA, tree).getCount() == 0);

        // rm b.txt from /dirB
        interp.executeLine("rm b.txt");

        // broken must record /dirB/b.txt as unresolved target on a.txt
        DynamicArray<LinkGraph::BrokenLinkInfo> broken = lg.getBrokenLinks(dirA, tree);
        assert(broken.getCount() == 1);
        assert(broken.get(0).sourceDisplay == "a.txt");
        assert(broken.get(0).targetName == "/dirB/b.txt");

        // restore 1 brings /dirB/b.txt back -> MUST auto-heal cross-folder link!
        interp.executeLine("restore 1");
        assert(lg.getBrokenLinks(dirA, tree).getCount() == 0);
        DynamicArray<std::string> bl = lg.getBacklinks(2, dirB, tree);
        assert(bl.getCount() == 1 && bl.get(0) == "/dirA/a.txt");
        std::cout << "PASSED\n";
    }

    // 13. Folder rm (Subtree Deletion) & Folder restore (Subtree Auto-Healing)
    {
        std::cout << "[Hard 5.13] Folder subtree rm detachment & restore healing... ";
        Interpreter interp;
        interp.executeLine("new index.txt"); // F1
        interp.executeLine("mkdir food");
        interp.executeLine("cd food");
        interp.executeLine("new recipes.txt"); // F2
        interp.executeLine("mkdir sub");
        interp.executeLine("cd sub");
        interp.executeLine("new spices.txt"); // F3
        interp.executeLine("cd /");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        lg.addLink(1, "/food/recipes.txt", rootFolder, tree);
        lg.addLink(1, "/food/sub/spices.txt", rootFolder, tree);
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);

        // rm entire folder /food
        interp.executeLine("rm food");

        // Both child files must be detached -> 2 broken links from index.txt
        DynamicArray<LinkGraph::BrokenLinkInfo> broken = lg.getBrokenLinks(rootFolder, tree);
        assert(broken.getCount() == 2);

        // restore 1 brings /food subtree back -> both links MUST heal
        interp.executeLine("restore 1");
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);
        assert(lg.getBacklinks(2, tree->resolve("/food"), tree).getCount() == 1);
        assert(lg.getBacklinks(3, tree->resolve("/food/sub"), tree).getCount() == 1);
        std::cout << "PASSED\n";
    }

    // 14. Relative Subdirectory Link Auto-Healing ([[sub/target.txt]])
    {
        std::cout << "[Hard 5.14] Relative path [[sub/target.txt]] auto-healing... ";
        Interpreter interp;
        interp.executeLine("new index.txt"); // F1
        interp.executeLine("mkdir sub");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        lg.addLink(1, "sub/target.txt", rootFolder, tree);
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 1);

        // Create /sub/target.txt
        interp.executeLine("cd sub");
        interp.executeLine("new target.txt"); // F2

        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);
        DynamicArray<std::string> bl = lg.getBacklinks(2, tree->resolve("/sub"), tree);
        assert(bl.getCount() == 1 && bl.get(0) == "/index.txt");
        std::cout << "PASSED\n";
    }

    // 15. Malformed & Adversarial parseWikiLinks Syntax
    {
        std::cout << "[Hard 5.15] Malformed & adversarial parseWikiLinks... ";
        DynamicArray<std::string> out;

        LinkGraph::parseWikiLinks("", out);
        assert(out.getCount() == 0);

        LinkGraph::parseWikiLinks("[[]]", out);
        assert(out.getCount() == 0);

        LinkGraph::parseWikiLinks("prefix[[]]suffix", out);
        assert(out.getCount() == 0);

        LinkGraph::parseWikiLinks("[[unclosed only", out);
        assert(out.getCount() == 0);

        LinkGraph::parseWikiLinks("unopened]] only", out);
        assert(out.getCount() == 0);

        LinkGraph::parseWikiLinks("[[unclosed [[real.txt]]", out);
        assert(out.getCount() == 1 && out.get(0) == "real.txt");
        out.clear();

        LinkGraph::parseWikiLinks("[[[nested.txt]]]", out);
        assert(out.getCount() == 1 && out.get(0) == "nested.txt");
        out.clear();

        LinkGraph::parseWikiLinks("[[a.txt]][[b.txt]]", out);
        assert(out.getCount() == 2 && out.get(0) == "a.txt" && out.get(1) == "b.txt");
        std::cout << "PASSED\n";
    }

    // 16. Diamond & Multi-Path Shortest Distance BFS (graph.md BFS Property)
    {
        std::cout << "[Hard 5.16] Diamond multi-path shortest-distance BFS... ";
        Interpreter interp;
        interp.executeLine("new S.txt"); // F1
        interp.executeLine("new A.txt"); // F2
        interp.executeLine("new B.txt"); // F3
        interp.executeLine("new C.txt"); // F4
        interp.executeLine("new D.txt"); // F5
        interp.executeLine("new E.txt"); // F6
        interp.executeLine("new F.txt"); // F7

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
        DynamicArray<LinkGraph::RelatedResult> r2 = lg.getRelated(1, 2, r, tree);
        assert(r2.getCount() == 5);
        assert(r2.get(0).distance == 1 && r2.get(0).displayDoc == "A.txt");
        assert(r2.get(1).distance == 1 && r2.get(1).displayDoc == "B.txt");
        assert(r2.get(2).distance == 1 && r2.get(2).displayDoc == "D.txt");
        assert(r2.get(3).distance == 2 && r2.get(3).displayDoc == "C.txt");
        assert(r2.get(4).distance == 2 && r2.get(4).displayDoc == "E.txt");

        // related 3: adds F(3)
        DynamicArray<LinkGraph::RelatedResult> r3 = lg.getRelated(1, 3, r, tree);
        assert(r3.getCount() == 6);
        assert(r3.get(5).distance == 3 && r3.get(5).displayDoc == "F.txt");
        std::cout << "PASSED\n";
    }

    // 17. Disconnected Components & Isolated Vertices (graph.md Slide 7)
    {
        std::cout << "[Hard 5.17] Disconnected components & isolated vertices... ";
        Interpreter interp;
        interp.executeLine("new A.txt"); // F1
        interp.executeLine("new B.txt"); // F2
        interp.executeLine("new C.txt"); // F3
        interp.executeLine("new D.txt"); // F4
        interp.executeLine("new E.txt"); // F5
        interp.executeLine("new G.txt"); // F6 (Isolated)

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
        DynamicArray<LinkGraph::RelatedResult> relA = lg.getRelated(1, 10, r, tree);
        assert(relA.getCount() == 1 && relA.get(0).displayDoc == "B.txt");

        // Orphans in FileID order: C.txt (F3), G.txt (F6)
        DynamicArray<std::string> orphs = lg.getOrphans(r, tree);
        assert(orphs.getCount() == 2);
        assert(orphs.get(0) == "C.txt");
        assert(orphs.get(1) == "G.txt");
        std::cout << "PASSED\n";
    }

    // 18. Directed Handshaking Lemma Invariant (graph.md Section 22)
    {
        std::cout << "[Hard 5.18] Directed Handshaking Lemma invariant... ";
        Interpreter interp;
        for (int i = 1; i <= 8; i++)
        {
            interp.executeLine("new n" + std::to_string(i) + ".txt");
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
        interp.executeLine("rm n6.txt");     // detach vertex in middle of cycle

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
        std::cout << "PASSED\n";
    }

    // 19. Edge Creation Order Preservation (PDF Section 5.8)
    {
        std::cout << "[Hard 5.19] Edge creation order preservation... ";
        Interpreter interp;
        interp.executeLine("new hub.txt"); // F1
        interp.executeLine("new z.txt");   // F2
        interp.executeLine("new a.txt");   // F3
        interp.executeLine("new m.txt");   // F4

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* r = tree->getRoot();

        lg.addLink(2, "hub.txt", r, tree); // z
        lg.addLink(3, "hub.txt", r, tree); // a
        lg.addLink(4, "hub.txt", r, tree); // m
        lg.addLink(2, "hub.txt", r, tree); // z again (count 2, must keep 1st position!)

        DynamicArray<std::string> bl1 = lg.getBacklinks(1, r, tree);
        assert(bl1.getCount() == 3);
        assert(bl1.get(0) == "z.txt" && bl1.get(1) == "a.txt" && bl1.get(2) == "m.txt");

        // Remove a.txt link completely, then re-add -> a.txt moves to end!
        lg.removeLink(3, "hub.txt", r, tree);
        lg.addLink(3, "hub.txt", r, tree);
        DynamicArray<std::string> bl2 = lg.getBacklinks(1, r, tree);
        assert(bl2.getCount() == 3);
        assert(bl2.get(0) == "z.txt" && bl2.get(1) == "m.txt" && bl2.get(2) == "a.txt");
        std::cout << "PASSED\n";
    }

    // 20. Linking to a Folder Name (Must stay unresolved/broken)
    {
        std::cout << "[Hard 5.20] Linking to a folder name treated as broken... ";
        Interpreter interp;
        interp.executeLine("mkdir notes_dir");
        interp.executeLine("new doc.txt"); // F1

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* r = tree->getRoot();

        lg.addLink(1, "notes_dir", r, tree);
        DynamicArray<LinkGraph::BrokenLinkInfo> broken = lg.getBrokenLinks(r, tree);
        assert(broken.getCount() == 1);
        assert(broken.get(0).sourceDisplay == "doc.txt");
        assert(broken.get(0).targetName == "notes_dir");
        std::cout << "PASSED\n";
    }

    // 21. Maximum Scale 50-Document Chain & Star Queue Resize Stress Test
    {
        std::cout << "[Hard 5.21] 50-document max-scale chain + star BFS stress... ";
        Interpreter interp;
        for (int i = 1; i <= 50; i++)
        {
            interp.executeLine("new f" + std::to_string(i) + ".txt");
        }

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* r = tree->getRoot();

        // 49-hop chain: f1 -> f2 -> ... -> f50
        for (int i = 1; i < 50; i++)
        {
            lg.addLink(i, "f" + std::to_string(i + 1) + ".txt", r, tree);
        }

        // related 0 -> empty
        assert(lg.getRelated(1, 0, r, tree).getCount() == 0);

        // related 49 -> all 49 downstream docs at exact distances 1..49
        DynamicArray<LinkGraph::RelatedResult> chainRes = lg.getRelated(1, 49, r, tree);
        assert(chainRes.getCount() == 49);
        for (int i = 0; i < 49; i++)
        {
            assert(chainRes.get(i).distance == i + 1);
            assert(chainRes.get(i).displayDoc == "f" + std::to_string(i + 2) + ".txt");
        }

        // Now add star edges from f50 to all 49 others (forces queueType resize)
        for (int i = 1; i < 50; i++)
        {
            lg.addLink(50, "f" + std::to_string(i) + ".txt", r, tree);
        }
        DynamicArray<LinkGraph::RelatedResult> starRes = lg.getRelated(50, 1, r, tree);
        assert(starRes.getCount() == 49);
        std::cout << "PASSED\n";
    }

    // 22. CLI Overflow & Usage Error Hardening
    {
        std::cout << "[Hard 5.22] CLI overflow & usage errors for Day 5 commands... ";
        Interpreter interp;
        interp.executeLine("new doc.txt");
        interp.executeLine("open doc.txt");

        auto capture = [&](const std::string& cmd) {
            std::stringstream ss;
            std::streambuf* oldCout = std::cout.rdbuf(ss.rdbuf());
            interp.executeLine(cmd);
            std::cout.rdbuf(oldCout);
            return ss.str();
        };

        // Overflowing hop count must NOT trigger UB
        std::string outOverflow = capture("related 999999999999999999999");
        assert(outOverflow.find("error:") == std::string::npos); // clamped safely or valid empty result

        assert(capture("related").find("error: usage: related <h>") != std::string::npos);
        assert(capture("related 1 2").find("error: usage: related <h>") != std::string::npos);
        assert(capture("related -3").find("error: usage: related <h>") != std::string::npos);
        assert(capture("backlinks extra").find("error: usage: backlinks") != std::string::npos);
        assert(capture("broken extra").find("error: usage: broken") != std::string::npos);
        assert(capture("orphans extra").find("error: usage: orphans") != std::string::npos);
        std::cout << "PASSED\n";
    }

    std::cout << "=========================================\n";
    std::cout << "     ALL DAY 5 LINK GRAPH TESTS PASSED   \n";
    std::cout << "=========================================\n\n";
}