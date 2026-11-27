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

    std::cout << "=========================================\n";
    std::cout << "     ALL DAY 5 LINK GRAPH TESTS PASSED   \n";
    std::cout << "=========================================\n\n";
}