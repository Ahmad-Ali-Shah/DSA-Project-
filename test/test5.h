#pragma once

// Queue, Stack And Link Graph Test
// Component: Ring Queue, Stack, Link Graph and BFS

#include <iostream>
#include <cassert>
#include <sstream>
#include "../Headers/allowedLib.h"
#include "../Headers/engine/Interpreter.h"
#include "../Headers/graph/linkGraph.h"
#include "../Headers/dataStructures/queue.h"
#include "../Headers/dataStructures/stack.h"
#include "../Headers/dataStructures/circularqueue.h"
#include "../Headers/dataStructures/hashMap.h"
#include "../Headers/dataStructures/hashSet.h"
#include "../Headers/dataStructures/minHeap.h"


static void silentExec(Interpreter &interp, const string &cmd)
{
    ofstream sink(".test5_sink.tmp", ios::out | ios::trunc);
    streambuf *oldBuf = cout.rdbuf(sink.rdbuf());
    interp.executeLine(cmd);
    cout.flush();
    cout.rdbuf(oldBuf);
}

static void runTest5()
{
    cout << "\n=========================================\n";
    cout << "        RUNNING DAY 5 LINK GRAPH TESTS   \n";
    cout << "=========================================\n";


    {
        cout << "[Test 5.1] queueType FIFO verification...\n";
        queueType<int> q;
        assert(q.isEmptyQueue());
        assert(q.size() == 0);

        q.addQueue(10);
        q.addQueue(20);
        q.addQueue(30);
        cout << "    Pushed: [10, 20, 30] (size=" << q.size() << ")\n";

        assert(!q.isEmptyQueue());
        assert(q.size() == 3);
        assert(q.front() == 10);
        assert(q.back() == 30);

        int f1 = q.front(); q.deleteQueue();
        int f2 = q.front(); q.deleteQueue();
        int f3 = q.front(); q.deleteQueue();
        cout << "    Popped (FIFO): [" << f1 << ", " << f2 << ", " << f3 << "] (size=" << q.size() << ")\n";
        assert(f1 == 10 && f2 == 20 && f3 == 30);
        assert(q.isEmptyQueue());
        cout << "  [PASS] queueType FIFO\n";
    }


    {
        cout << "[Test 5.2] stackType LIFO verification...\n";
        stackType<string> st;
        assert(st.isEmptyStack());
        assert(st.size() == 0);

        st.push("first");
        st.push("second");
        st.push("third");
        cout << "    Pushed: [first, second, third] (size=" << st.size() << ")\n";

        assert(!st.isEmptyStack());
        assert(st.size() == 3);
        assert(st.top() == "third");

        string s1 = st.top(); st.pop();
        string s2 = st.top(); st.pop();
        string s3 = st.top(); st.pop();
        cout << "    Popped (LIFO): [" << s1 << ", " << s2 << ", " << s3 << "] (size=" << st.size() << ")\n";
        assert(s1 == "third" && s2 == "second" && s3 == "first");
        assert(st.isEmptyStack());
        cout << "  [PASS] stackType LIFO\n";
    }


    {
        cout << "[Test 5.2b] Ring Queue (circularqueue) wrap & double...\n";
        circularqueue<string> rq;
        rq.push("op0"); rq.push("op1"); rq.push("op2"); rq.push("op3");
        string dropped;
        rq.pop(dropped);
        rq.push("op4");
        cout << "    Before double (size=" << rq.size() << "): [" << rq.get(0) << ", " << rq.get(1) << ", " << rq.get(2) << ", " << rq.get(3) << "]\n";
        rq.push("op5");
        cout << "    After double  (size=" << rq.size() << "): [" << rq.get(0) << ", " << rq.get(1) << ", " << rq.get(2) << ", " << rq.get(3) << ", " << rq.get(4) << "]\n";
        assert(rq.size() == 5 && rq.get(0) == "op1" && rq.get(4) == "op5");
        cout << "  [PASS] circularqueue wrap, get(i) and double\n";
    }


    {
        cout << "[Test 5.2c] HashMap rehash (>0.75) & HashSet...\n";
        HashMap<unsigned long long, int> hm;
        for (unsigned long long id = 1; id <= 6; id++) hm.insert(id, static_cast<int>(id * 10));
        cout << "    Before 7th insert: size=" << hm.getSize() << ", buckets=" << hm.getBucketCount() << " (load=0.75)\n";
        assert(hm.getBucketCount() == 8);
        hm.insert(7, 70);
        cout << "    After 7th insert : size=" << hm.getSize() << ", buckets=" << hm.getBucketCount() << " (rehashed 8 -> 16)\n";
        assert(hm.getBucketCount() == 16);
        int val = 0;
        assert(hm.get(7, val) && val == 70);

        HashSet<string> hs;
        hs.insert("alpha"); hs.insert("beta"); hs.insert("alpha");
        cout << "    HashSet after inserting [alpha, beta, alpha]: size=" << hs.getSize() << "\n";
        assert(hs.getSize() == 2 && hs.contains("alpha") && hs.contains("beta"));
        cout << "  [PASS] HashMap rehash & HashSet\n";
    }


    {
        cout << "[Test 5.2d] Bounded MinHeap top-k (k=3)...\n";
        MinHeap mh(3);
        double scores[] = {0.10, 0.71, 0.05, 0.40, 0.92};
        cout << "    Input scores: [0.10, 0.71, 0.05, 0.40, 0.92]\n";
        for (int i = 0; i < 5; i++)
        {
            mh.insert(SimilarityPair(scores[i], scores[i], i + 1, i + 1, i + 2));
        }
        DynamicArray<SimilarityPair> topK;
        mh.getDescending(topK);
        cout << "    Top-3 kept  : [" << topK[0].getScore() << ", " << topK[1].getScore() << ", " << topK[2].getScore() << "]\n";
        assert(topK.size() == 3 && topK[0].getScore() == 0.92 && topK[1].getScore() == 0.71 && topK[2].getScore() == 0.40);
        cout << "  [PASS] Bounded MinHeap top-3\n";
    }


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


    {
        cout << "[Test 5.4] PDF Section 5.8 6-doc food worked example... ";
        Interpreter interp;
        silentExec(interp, "mkdir food");
        silentExec(interp, "cd food");
        silentExec(interp, "new breakfast.txt");
        silentExec(interp, "new recipes.txt");
        silentExec(interp, "new shopping.txt");
        silentExec(interp, "new market.txt");
        silentExec(interp, "new dessert.txt");
        silentExec(interp, "new notes.txt");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* foodFolder = tree->getCurrentFolder();


        lg.addLink(1, "recipes.txt", foodFolder, tree);
        lg.addLink(2, "breakfast.txt", foodFolder, tree);
        lg.addLink(2, "shopping.txt", foodFolder, tree);
        lg.addLink(3, "market.txt", foodFolder, tree);
        lg.addLink(5, "recipes.txt", foodFolder, tree);
        lg.addLink(6, "ghost.txt", foodFolder, tree);


        silentExec(interp, "open recipes.txt");
        DynamicArray<string> bl = lg.getBacklinks(2, foodFolder, tree);
        assert(bl.getCount() == 2);
        assert(bl.get(0) == "breakfast.txt");
        assert(bl.get(1) == "dessert.txt");


        DynamicArray<RelatedResult> rel = lg.getRelated(2, 2, foodFolder, tree);
        assert(rel.getCount() == 3);
        assert(rel.get(0).getDistance() == 1 && rel.get(0).getDisplayDoc() == "breakfast.txt");
        assert(rel.get(1).getDistance() == 1 && rel.get(1).getDisplayDoc() == "shopping.txt");
        assert(rel.get(2).getDistance() == 2 && rel.get(2).getDisplayDoc() == "market.txt");


        DynamicArray<BrokenLinkInfo> broken = lg.getBrokenLinks(foodFolder, tree);
        assert(broken.getCount() == 1);
        assert(broken.get(0).getSourceDisplay() == "notes.txt");
        assert(broken.get(0).getTargetName() == "ghost.txt");


        DynamicArray<string> orphs = lg.getOrphans(foodFolder, tree);
        assert(orphs.getCount() == 2);
        assert(orphs.get(0) == "dessert.txt");
        assert(orphs.get(1) == "notes.txt");

        cout << "PASSED\n";
    }


    {
        cout << "[Test 5.5] Auto-healing when ghost.txt is created... ";
        Interpreter interp;
        silentExec(interp, "mkdir food");
        silentExec(interp, "cd food");
        silentExec(interp, "new notes.txt");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* foodFolder = tree->getCurrentFolder();


        lg.addLink(1, "ghost.txt", foodFolder, tree);


        DynamicArray<BrokenLinkInfo> broken1 = lg.getBrokenLinks(foodFolder, tree);
        assert(broken1.getCount() == 1);
        assert(broken1.get(0).getTargetName() == "ghost.txt");


        silentExec(interp, "new ghost.txt");


        DynamicArray<BrokenLinkInfo> broken2 = lg.getBrokenLinks(foodFolder, tree);
        assert(broken2.getCount() == 0);


        silentExec(interp, "open ghost.txt");
        DynamicArray<string> bl = lg.getBacklinks(2, foodFolder, tree);
        assert(bl.getCount() == 1);
        assert(bl.get(0) == "notes.txt");

        cout << "PASSED\n";
    }


    {
        cout << "[Test 5.6] rm detachment and restore re-healing... ";
        Interpreter interp;
        silentExec(interp, "new docA.txt");
        silentExec(interp, "new docB.txt");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        lg.addLink(1, "docB.txt", rootFolder, tree);


        assert(lg.getBacklinks(2, rootFolder, tree).getCount() == 1);
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);


        silentExec(interp, "rm docB.txt");


        DynamicArray<BrokenLinkInfo> broken = lg.getBrokenLinks(rootFolder, tree);
        assert(broken.getCount() == 1);
        assert(broken.get(0).getSourceDisplay() == "docA.txt");
        assert(broken.get(0).getTargetName() == "docB.txt");


        silentExec(interp, "restore 1");
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);
        assert(lg.getBacklinks(2, rootFolder, tree).getCount() == 1);

        cout << "PASSED\n";
    }


    {
        cout << "[Test 5.7] Cross-folder absolute path formatting... ";
        Interpreter interp;
        silentExec(interp, "mkdir dirA");
        silentExec(interp, "mkdir dirB");
        silentExec(interp, "cd dirA");
        silentExec(interp, "new a.txt");
        silentExec(interp, "cd /dirB");
        silentExec(interp, "new b.txt");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* dirAFolder = tree->resolve("/dirA");


        lg.addLink(1, "/dirB/b.txt", dirAFolder, tree);


        silentExec(interp, "open b.txt");
        DynamicArray<string> bl = lg.getBacklinks(2, tree->resolve("/dirB"), tree);
        assert(bl.getCount() == 1);
        assert(bl.get(0) == "/dirA/a.txt");


        DynamicArray<string> orphs = lg.getOrphans(tree->resolve("/dirB"), tree);
        assert(orphs.getCount() == 1);
        assert(orphs.get(0) == "/dirA/a.txt");

        cout << "PASSED\n";
    }


    {
        cout << "[Test 5.8] Edge count increment and removal... ";
        Interpreter interp;
        silentExec(interp, "new doc1.txt");
        silentExec(interp, "new doc2.txt");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();


        lg.addLink(1, "doc2.txt", rootFolder, tree);
        lg.addLink(1, "doc2.txt", rootFolder, tree);

        int v1Idx = lg.findVertexIndex(1);
        assert(v1Idx != -1);
        assert(lg.getVertices().get(v1Idx).getOutgoingEdges().getCount() == 1);
        assert(lg.getVertices().get(v1Idx).getOutgoingEdges().get(0).getLinkCount() == 2);


        lg.removeLink(1, "doc2.txt", rootFolder, tree);
        assert(lg.getVertices().get(v1Idx).getOutgoingEdges().get(0).getLinkCount() == 1);


        lg.removeLink(1, "doc2.txt", rootFolder, tree);
        assert(lg.getVertices().get(v1Idx).getOutgoingEdges().getCount() == 0);
        assert(lg.getBacklinks(2, rootFolder, tree).getCount() == 0);

        cout << "PASSED\n";
    }


    {
        cout << "[Test 5.9] Cyclic graph BFS termination... ";
        Interpreter interp;
        silentExec(interp, "new c1.txt");
        silentExec(interp, "new c2.txt");
        silentExec(interp, "new c3.txt");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();


        lg.addLink(1, "c2.txt", rootFolder, tree);
        lg.addLink(2, "c3.txt", rootFolder, tree);
        lg.addLink(3, "c1.txt", rootFolder, tree);


        DynamicArray<RelatedResult> rel = lg.getRelated(1, 5, rootFolder, tree);
        assert(rel.getCount() == 2);
        assert(rel.get(0).getDistance() == 1 && rel.get(0).getDisplayDoc() == "c2.txt");
        assert(rel.get(1).getDistance() == 2 && rel.get(1).getDisplayDoc() == "c3.txt");

        cout << "PASSED\n";
    }


    {
        cout << "[Test 5.10] Command line error handling... ";
        Interpreter interp;
        silentExec(interp, "new test.txt");


        stringstream ss1;
        streambuf* oldCout = cout.rdbuf(ss1.rdbuf());
        interp.executeLine("backlinks");
        cout.rdbuf(oldCout);
        assert(ss1.str().find("error: no document is open") != string::npos);


        stringstream ss2;
        oldCout = cout.rdbuf(ss2.rdbuf());
        interp.executeLine("related 2");
        cout.rdbuf(oldCout);
        assert(ss2.str().find("error: no document is open") != string::npos);


        silentExec(interp, "open test.txt");
        stringstream ss3;
        oldCout = cout.rdbuf(ss3.rdbuf());
        interp.executeLine("related abc");
        cout.rdbuf(oldCout);
        assert(ss3.str().find("error: usage: related <h>") != string::npos);

        cout << "PASSED\n";
    }

    cout << "\n--- BRUTAL ADVERSARIAL EDGE CASES (graph.md + PDF 5.8) ---\n";


    {
        cout << "[Hard 5.11] Self-loop [[self.txt]] handling... ";
        Interpreter interp;
        silentExec(interp, "new self.txt");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        lg.addLink(1, "self.txt", rootFolder, tree);


        assert(lg.getOrphans(rootFolder, tree).getCount() == 0);

        DynamicArray<string> bl = lg.getBacklinks(1, rootFolder, tree);
        assert(bl.getCount() == 1 && bl.get(0) == "self.txt");

        DynamicArray<RelatedResult> rel = lg.getRelated(1, 5, rootFolder, tree);
        assert(rel.getCount() == 0);


        silentExec(interp, "rm self.txt");
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);
        assert(lg.getVertices().getCount() == 0);
        cout << "PASSED\n";
    }


    {
        cout << "[Hard 5.12] Cross-folder rm -> broken -> restore auto-healing... ";
        Interpreter interp;
        silentExec(interp, "mkdir dirA");
        silentExec(interp, "mkdir dirB");
        silentExec(interp, "cd dirA");
        silentExec(interp, "new a.txt");
        silentExec(interp, "cd /dirB");
        silentExec(interp, "new b.txt");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* dirA = tree->resolve("/dirA");
        treeNode* dirB = tree->resolve("/dirB");

        lg.addLink(1, "/dirB/b.txt", dirA, tree);
        assert(lg.getBrokenLinks(dirA, tree).getCount() == 0);


        silentExec(interp, "rm b.txt");


        DynamicArray<BrokenLinkInfo> broken = lg.getBrokenLinks(dirA, tree);
        assert(broken.getCount() == 1);
        assert(broken.get(0).getSourceDisplay() == "a.txt");
        assert(broken.get(0).getTargetName() == "/dirB/b.txt");


        silentExec(interp, "restore 1");
        assert(lg.getBrokenLinks(dirA, tree).getCount() == 0);
        DynamicArray<string> bl = lg.getBacklinks(2, dirB, tree);
        assert(bl.getCount() == 1 && bl.get(0) == "/dirA/a.txt");
        cout << "PASSED\n";
    }


    {
        cout << "[Hard 5.13] Folder subtree rm detachment & restore healing... ";
        Interpreter interp;
        silentExec(interp, "new index.txt");
        silentExec(interp, "mkdir food");
        silentExec(interp, "cd food");
        silentExec(interp, "new recipes.txt");
        silentExec(interp, "mkdir sub");
        silentExec(interp, "cd sub");
        silentExec(interp, "new spices.txt");
        silentExec(interp, "cd /");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        lg.addLink(1, "/food/recipes.txt", rootFolder, tree);
        lg.addLink(1, "/food/sub/spices.txt", rootFolder, tree);
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);


        silentExec(interp, "rm food");


        DynamicArray<BrokenLinkInfo> broken = lg.getBrokenLinks(rootFolder, tree);
        assert(broken.getCount() == 2);


        silentExec(interp, "restore 1");
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);
        assert(lg.getBacklinks(2, tree->resolve("/food"), tree).getCount() == 1);
        assert(lg.getBacklinks(3, tree->resolve("/food/sub"), tree).getCount() == 1);
        cout << "PASSED\n";
    }


    {
        cout << "[Hard 5.14] Relative path [[sub/target.txt]] auto-healing... ";
        Interpreter interp;
        silentExec(interp, "new index.txt");
        silentExec(interp, "mkdir sub");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* rootFolder = tree->getRoot();

        lg.addLink(1, "sub/target.txt", rootFolder, tree);
        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 1);


        silentExec(interp, "cd sub");
        silentExec(interp, "new target.txt");

        assert(lg.getBrokenLinks(rootFolder, tree).getCount() == 0);
        DynamicArray<string> bl = lg.getBacklinks(2, tree->resolve("/sub"), tree);
        assert(bl.getCount() == 1 && bl.get(0) == "/index.txt");
        cout << "PASSED\n";
    }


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


    {
        cout << "[Hard 5.16] Diamond multi-path shortest-distance BFS... ";
        Interpreter interp;
        silentExec(interp, "new S.txt");
        silentExec(interp, "new A.txt");
        silentExec(interp, "new B.txt");
        silentExec(interp, "new C.txt");
        silentExec(interp, "new D.txt");
        silentExec(interp, "new E.txt");
        silentExec(interp, "new F.txt");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* r = tree->getRoot();


        lg.addLink(1, "A.txt", r, tree);
        lg.addLink(1, "B.txt", r, tree);
        lg.addLink(1, "D.txt", r, tree);

        lg.addLink(2, "C.txt", r, tree);
        lg.addLink(3, "C.txt", r, tree);

        lg.addLink(5, "E.txt", r, tree);
        lg.addLink(6, "C.txt", r, tree);

        lg.addLink(4, "F.txt", r, tree);


        DynamicArray<RelatedResult> r2 = lg.getRelated(1, 2, r, tree);
        assert(r2.getCount() == 5);
        assert(r2.get(0).getDistance() == 1 && r2.get(0).getDisplayDoc() == "A.txt");
        assert(r2.get(1).getDistance() == 1 && r2.get(1).getDisplayDoc() == "B.txt");
        assert(r2.get(2).getDistance() == 1 && r2.get(2).getDisplayDoc() == "D.txt");
        assert(r2.get(3).getDistance() == 2 && r2.get(3).getDisplayDoc() == "C.txt");
        assert(r2.get(4).getDistance() == 2 && r2.get(4).getDisplayDoc() == "E.txt");


        DynamicArray<RelatedResult> r3 = lg.getRelated(1, 3, r, tree);
        assert(r3.getCount() == 6);
        assert(r3.get(5).getDistance() == 3 && r3.get(5).getDisplayDoc() == "F.txt");
        cout << "PASSED\n";
    }


    {
        cout << "[Hard 5.17] Disconnected components & isolated vertices... ";
        Interpreter interp;
        silentExec(interp, "new A.txt");
        silentExec(interp, "new B.txt");
        silentExec(interp, "new C.txt");
        silentExec(interp, "new D.txt");
        silentExec(interp, "new E.txt");
        silentExec(interp, "new G.txt");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* r = tree->getRoot();


        lg.addLink(1, "B.txt", r, tree);
        lg.addLink(2, "A.txt", r, tree);

        lg.addLink(3, "D.txt", r, tree);
        lg.addLink(4, "E.txt", r, tree);


        DynamicArray<RelatedResult> relA = lg.getRelated(1, 10, r, tree);
        assert(relA.getCount() == 1 && relA.get(0).getDisplayDoc() == "B.txt");


        DynamicArray<string> orphs = lg.getOrphans(r, tree);
        assert(orphs.getCount() == 2);
        assert(orphs.get(0) == "C.txt");
        assert(orphs.get(1) == "G.txt");
        cout << "PASSED\n";
    }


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
        lg.addLink(1, "n2.txt", r, tree);
        lg.addLink(1, "n3.txt", r, tree);
        lg.addLink(2, "n4.txt", r, tree);
        lg.addLink(4, "n1.txt", r, tree);
        lg.addLink(5, "n6.txt", r, tree);
        lg.addLink(6, "n7.txt", r, tree);
        lg.addLink(7, "n5.txt", r, tree);
        lg.removeLink(1, "n2.txt", r, tree);
        silentExec(interp, "rm n6.txt");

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


    {
        cout << "[Hard 5.19] Edge creation order preservation... ";
        Interpreter interp;
        silentExec(interp, "new hub.txt");
        silentExec(interp, "new z.txt");
        silentExec(interp, "new a.txt");
        silentExec(interp, "new m.txt");

        LinkGraph& lg = interp.getLinkGraph();
        Tree1* tree = interp.getTree();
        treeNode* r = tree->getRoot();

        lg.addLink(2, "hub.txt", r, tree);
        lg.addLink(3, "hub.txt", r, tree);
        lg.addLink(4, "hub.txt", r, tree);
        lg.addLink(2, "hub.txt", r, tree);

        DynamicArray<string> bl1 = lg.getBacklinks(1, r, tree);
        assert(bl1.getCount() == 3);
        assert(bl1.get(0) == "z.txt" && bl1.get(1) == "a.txt" && bl1.get(2) == "m.txt");


        lg.removeLink(3, "hub.txt", r, tree);
        lg.addLink(3, "hub.txt", r, tree);
        DynamicArray<string> bl2 = lg.getBacklinks(1, r, tree);
        assert(bl2.getCount() == 3);
        assert(bl2.get(0) == "z.txt" && bl2.get(1) == "m.txt" && bl2.get(2) == "a.txt");
        cout << "PASSED\n";
    }


    {
        cout << "[Hard 5.20] Linking to a folder name treated as broken... ";
        Interpreter interp;
        silentExec(interp, "mkdir notes_dir");
        silentExec(interp, "new doc.txt");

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


        for (int i = 1; i < 50; i++)
        {
            lg.addLink(i, "f" + to_string(i + 1) + ".txt", r, tree);
        }


        assert(lg.getRelated(1, 0, r, tree).getCount() == 0);


        DynamicArray<RelatedResult> chainRes = lg.getRelated(1, 49, r, tree);
        assert(chainRes.getCount() == 49);
        for (int i = 0; i < 49; i++)
        {
            assert(chainRes.get(i).getDistance() == i + 1);
            assert(chainRes.get(i).getDisplayDoc() == "f" + to_string(i + 2) + ".txt");
        }


        for (int i = 1; i < 50; i++)
        {
            lg.addLink(50, "f" + to_string(i) + ".txt", r, tree);
        }
        DynamicArray<RelatedResult> starRes = lg.getRelated(50, 1, r, tree);
        assert(starRes.getCount() == 49);
        cout << "PASSED\n";
    }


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


        string outOverflow = capture("related 999999999999999999999");
        assert(outOverflow.find("error:") == string::npos);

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
