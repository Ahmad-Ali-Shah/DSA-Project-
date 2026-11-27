#pragma once

#include "../Headers/allowedLib.h"
#include "../Headers/dynamicArray.h"
#include "../Headers/NthtreeArrayNode.h"
#include "../Headers/fileNode.h"
#include "../Headers/explorerNode.h"
#include "../Headers/tree1.h"

inline void assertTest2(bool condition, const std::string &testName, int &p, int &f)
{
    if (condition)
    {
        std::cout << "  [PASS] " << testName << "\n";
        p++;
    }
    else
    {
        std::cout << "  [FAIL] " << testName << "\n";
        f++;
    }
}

inline void runTest2()
{
    int passed = 0;
    int failed = 0;

    std::cout << "\n=========================================================\n";
    std::cout << "          PAPER TRAIL DAY 2 - TEST SUITE                 \n";
    std::cout << "=========================================================\n\n";

    Tree1 tree;

    // --- Group 1: Initial Tree State ---
    std::cout << "--- Group 1: Initial Tree State ---\n";
    assertTest2(tree.getRoot() != nullptr, "Root node exists", passed, failed);
    assertTest2(tree.getRoot()->getName() == "/", "Root name is '/'", passed, failed);
    assertTest2(tree.getRoot()->getType() == "folder", "Root type is 'folder'", passed, failed);
    assertTest2(tree.getRoot()->isFolder() == true, "Root isFolder() is true", passed, failed);
    assertTest2(tree.getRoot()->isFile() == false, "Root isFile() is false", passed, failed);
    assertTest2(tree.getRoot()->getParent() == nullptr, "Root parent is nullptr", passed, failed);
    assertTest2(tree.getCurrentFolder() == tree.getRoot(), "currentFolder defaults to root", passed, failed);
    assertTest2(tree.getTotalDocuments() == 0, "totalDocuments starts at 0", passed, failed);
    assertTest2(tree.getNextFileId() == 1, "nextFileId starts at 1", passed, failed);
    assertTest2(tree.getBreadcrumb() == "root", "Initial breadcrumb is 'root'", passed, failed);

    // --- Group 2: Name Validation (Section 3.2 Rules) ---
    std::cout << "\n--- Group 2: Name Validation (Section 3.2 Rules) ---\n";
    assertTest2(tree.isValidName("a"), "Single char letter valid", passed, failed);
    assertTest2(tree.isValidName("1"), "Single char digit valid", passed, failed);
    assertTest2(tree.isValidName("."), "Single dot valid by char rule", passed, failed);
    assertTest2(tree.isValidName("_"), "Single underscore valid", passed, failed);
    assertTest2(tree.isValidName("-"), "Single hyphen valid", passed, failed);
    assertTest2(tree.isValidName("My-Folder_1.2"), "Mixed allowed characters valid", passed, failed);
    assertTest2(tree.isValidName("12345678901234567890123456789012"), "Exactly 32 characters valid", passed, failed);

    assertTest2(!tree.isValidName(""), "Empty name rejected", passed, failed);
    assertTest2(!tree.isValidName("123456789012345678901234567890123"), "33 characters rejected", passed, failed);
    assertTest2(!tree.isValidName("notes with space"), "Name with space rejected", passed, failed);
    assertTest2(!tree.isValidName("leading space"), "Leading space rejected", passed, failed);
    assertTest2(!tree.isValidName("trailing space "), "Trailing space rejected", passed, failed);
    assertTest2(!tree.isValidName("dir/file"), "Name with forward slash rejected", passed, failed);
    assertTest2(!tree.isValidName("dir\\file"), "Name with backslash rejected", passed, failed);
    assertTest2(!tree.isValidName("notes@home.txt"), "Name with '@' rejected", passed, failed);
    assertTest2(!tree.isValidName("file$name"), "Name with '$' rejected", passed, failed);
    assertTest2(!tree.isValidName("file!"), "Name with '!' rejected", passed, failed);
    assertTest2(!tree.isValidName("file#name"), "Name with '#' rejected", passed, failed);
    assertTest2(!tree.isValidName("file%name"), "Name with '%' rejected", passed, failed);
    assertTest2(!tree.isValidName("file*name"), "Name with '*' rejected", passed, failed);

    // --- Group 3: Folder & File Insertion Edge Cases ---
    std::cout << "\n--- Group 3: Folder & File Insertion Edge Cases ---\n";
    assertTest2(!tree.insertFolder("bad name with spaces"), "insertFolder with invalid name rejected", passed, failed);
    assertTest2(!tree.insertFile("bad@file.txt"), "insertFile with invalid name rejected", passed, failed);
    assertTest2(!tree.insertFolder(""), "insertFolder with empty name rejected", passed, failed);
    assertTest2(!tree.insertFile(""), "insertFile with empty name rejected", passed, failed);

    assertTest2(tree.insertFolder("university"), "insertFolder 'university' at root succeeded", passed, failed);
    treeNode *uni = tree.findNode("university");
    assertTest2(uni != nullptr, "Find 'university' succeeded", passed, failed);
    assertTest2(uni->getParent() == tree.getRoot(), "'university' parent correctly set to root", passed, failed);

    assertTest2(!tree.insertFolder("university"), "Duplicate folder 'university' in root rejected", passed, failed);

    assertTest2(tree.insertFolder("University"), "'University' (capital U) co-exists with 'university'", passed, failed);
    treeNode *uniUpper = tree.findNode("University");
    assertTest2(uniUpper != nullptr && uniUpper != uni, "'University' and 'university' are distinct nodes", passed, failed);

    assertTest2(tree.insertFolder("assignments", uni), "insertFolder 'assignments' inside 'university' succeeded", passed, failed);
    treeNode *assign = tree.findNode("assignments", uni);
    assertTest2(assign != nullptr, "'assignments' found inside 'university'", passed, failed);
    assertTest2(assign->getParent() == uni, "'assignments' parent correctly set to 'university'", passed, failed);

    assertTest2(tree.insertFile("notes.txt", 10, uni), "insertFile 'notes.txt' inside 'university' succeeded", passed, failed);
    treeNode *notes = tree.findNode("notes.txt", uni);
    assertTest2(notes != nullptr, "'notes.txt' found", passed, failed);
    assertTest2(notes->isFile(), "'notes.txt' isFile() is true", passed, failed);
    assertTest2(!notes->isFolder(), "'notes.txt' isFolder() is false", passed, failed);

    FileNode *notesFile = static_cast<FileNode *>(notes);
    assertTest2(notesFile->getFileId() == 1, "'notes.txt' has FileID = 1 (F1)", passed, failed);
    assertTest2(notesFile->getCreatedTick() == 10, "'notes.txt' createdTick = 10", passed, failed);
    assertTest2(notesFile->getLastModifiedTick() == 10, "'notes.txt' lastModifiedTick = 10", passed, failed);
    assertTest2(notesFile->getExtension() == "txt", "Extension is 'txt'", passed, failed);

    assertTest2(!tree.insertFolder("subfolder", notes), "insertFolder inside FileNode rejected", passed, failed);
    assertTest2(!tree.insertFile("subfile.txt", 11, notes), "insertFile inside FileNode rejected", passed, failed);

    assertTest2(!tree.insertFile("notes.txt", 12, uni), "Duplicate file 'notes.txt' in same folder rejected", passed, failed);

    assertTest2(tree.insertFile("Notes.txt", 13, uni), "'Notes.txt' co-exists with 'notes.txt'", passed, failed);
    FileNode *notesUpperFile = static_cast<FileNode *>(tree.findNode("Notes.txt", uni));
    assertTest2(notesUpperFile != nullptr && notesUpperFile->getFileId() == 2, "'Notes.txt' gets next FileID = 2 (F2)", passed, failed);

    assertTest2(tree.insertFile("hw.txt", 14, assign), "insertFile 'hw.txt' inside 'assignments' succeeded", passed, failed);
    FileNode *hwFile = static_cast<FileNode *>(tree.findNode("hw.txt", assign));
    assertTest2(hwFile != nullptr && hwFile->getFileId() == 3, "'hw.txt' gets FileID = 3 (F3)", passed, failed);

    // --- Group 4: File Extension Parsing Edge Cases ---
    std::cout << "\n--- Group 4: File Extension Parsing Edge Cases ---\n";
    tree.insertFile("archive.tar.gz", 15, assign);
    FileNode *tarFile = static_cast<FileNode *>(tree.findNode("archive.tar.gz", assign));
    assertTest2(tarFile->getExtension() == "gz", "'archive.tar.gz' -> extension is 'gz'", passed, failed);

    tree.insertFile("README", 16, assign);
    FileNode *readmeFile = static_cast<FileNode *>(tree.findNode("README", assign));
    assertTest2(readmeFile->getExtension() == "", "'README' (no dot) -> extension is empty \"\"", passed, failed);

    tree.insertFile("trailing.", 17, assign);
    FileNode *trailingDotFile = static_cast<FileNode *>(tree.findNode("trailing.", assign));
    assertTest2(trailingDotFile->getExtension() == "", "'trailing.' (dot at end) -> extension is empty \"\"", passed, failed);

    tree.insertFile(".gitignore", 18, assign);
    FileNode *gitFile = static_cast<FileNode *>(tree.findNode(".gitignore", assign));
    assertTest2(gitFile->getExtension() == "gitignore", "'.gitignore' -> extension is 'gitignore'", passed, failed);

    // --- Group 5: Creation Order Preservation ---
    std::cout << "\n--- Group 5: Creation Order Preservation ---\n";
    ExplorerNode *assignExp = static_cast<ExplorerNode *>(assign);
    DynamicArray<treeNode *> &assignKids = assignExp->getChildren();
    assertTest2(assignKids.getCount() == 5, "'assignments' has exactly 5 children", passed, failed);
    assertTest2(assignKids[0]->getName() == "hw.txt", "Child 0 is 'hw.txt'", passed, failed);
    assertTest2(assignKids[1]->getName() == "archive.tar.gz", "Child 1 is 'archive.tar.gz'", passed, failed);
    assertTest2(assignKids[2]->getName() == "README", "Child 2 is 'README'", passed, failed);
    assertTest2(assignKids[3]->getName() == "trailing.", "Child 3 is 'trailing.'", passed, failed);
    assertTest2(assignKids[4]->getName() == ".gitignore", "Child 4 is '.gitignore'", passed, failed);

    // --- Group 6: 50-Document Limit Enforcement ---
    std::cout << "\n--- Group 6: 50-Document Limit Enforcement ---\n";
    assertTest2(tree.getTotalDocuments() == 7, "Currently exactly 7 documents in tree", passed, failed);

    for (int i = 8; i <= 50; i++)
    {
        std::string fname = "test_doc_" + std::to_string(i) + ".txt";
        tree.insertFile(fname, 20, assign);
    }
    assertTest2(tree.getTotalDocuments() == 50, "Total documents reaches exactly 50", passed, failed);
    assertTest2(!tree.insertFile("overflow.txt", 21, assign), "51st document creation REJECTED by 50-document limit", passed, failed);
    assertTest2(tree.getTotalDocuments() == 50, "Total documents remains 50 after rejection", passed, failed);

    // --- Group 7: Path Resolution (resolve) Edge Cases ---
    std::cout << "\n--- Group 7: Path Resolution (resolve) Edge Cases ---\n";
    assertTest2(tree.resolve("/") == tree.getRoot(), "resolve('/') gives root", passed, failed);
    assertTest2(tree.resolve("///") == tree.getRoot(), "resolve('///') (multiple slashes) gives root", passed, failed);
    assertTest2(tree.resolve("") == nullptr, "resolve('') empty path returns nullptr", passed, failed);
    assertTest2(tree.resolve("/university") == uni, "resolve('/university') gives uni", passed, failed);
    assertTest2(tree.resolve("/university/") == uni, "resolve('/university/') with trailing slash gives uni", passed, failed);
    assertTest2(tree.resolve("/university//assignments") == assign, "resolve with double slash gives assign", passed, failed);
    assertTest2(tree.resolve("/university/assignments/hw.txt") == hwFile, "resolve absolute full path to hw.txt", passed, failed);

    tree.setCurrentFolder(tree.getRoot());
    assertTest2(tree.resolve("university") == uni, "relative 'university' from root", passed, failed);
    assertTest2(tree.resolve("university/assignments") == assign, "relative multi-level from root", passed, failed);

    tree.setCurrentFolder(assign);
    assertTest2(tree.getCurrentFolder() == assign, "currentFolder changed to 'assignments'", passed, failed);
    assertTest2(tree.resolve("hw.txt") == hwFile, "resolve('hw.txt') from inside 'assignments'", passed, failed);
    assertTest2(tree.resolve(".") == assign, "resolve('.') stays in currentFolder", passed, failed);
    assertTest2(tree.resolve("./hw.txt") == hwFile, "resolve('./hw.txt') resolves child", passed, failed);
    assertTest2(tree.resolve("..") == uni, "resolve('..') climbs to 'university'", passed, failed);
    assertTest2(tree.resolve("../notes.txt") == notes, "resolve('../notes.txt') reaches sibling in parent", passed, failed);
    assertTest2(tree.resolve("../../university/assignments/hw.txt") == hwFile, "resolve deep climb-and-descend works", passed, failed);
    assertTest2(tree.resolve("../../../../../..") == tree.getRoot(), "Multiple '..' past root stays at root safely", passed, failed);

    assertTest2(tree.resolve("non_existent_file") == nullptr, "resolve non-existent returns nullptr", passed, failed);
    assertTest2(tree.resolve("/university/non_existent_folder/file.txt") == nullptr, "resolve through missing dir returns nullptr", passed, failed);
    assertTest2(tree.resolve("/university/notes.txt/child") == nullptr, "resolve treating file as folder returns nullptr", passed, failed);

    // --- Group 8: Canonical Absolute Path (absPath) ---
    std::cout << "\n--- Group 8: Canonical Absolute Path (absPath) ---\n";
    assertTest2(tree.absPath(nullptr) == "", "absPath(nullptr) returns empty string", passed, failed);
    assertTest2(tree.absPath(tree.getRoot()) == "/", "absPath of root is '/'", passed, failed);
    assertTest2(tree.absPath(uni) == "/university", "absPath of 'university' is '/university'", passed, failed);
    assertTest2(tree.absPath(assign) == "/university/assignments", "absPath of 'assignments' is '/university/assignments'", passed, failed);
    assertTest2(tree.absPath(hwFile) == "/university/assignments/hw.txt", "absPath of 'hw.txt' is correct", passed, failed);

    // --- Group 9: Breadcrumb W=40 Window & Truncation ---
    std::cout << "\n--- Group 9: Breadcrumb W=40 Window & Truncation ---\n";
    tree.setCurrentFolder(tree.getRoot());
    assertTest2(tree.getBreadcrumb() == "root", "Root prompt breadcrumb is 'root'", passed, failed);

    tree.setCurrentFolder(uni);
    assertTest2(tree.getBreadcrumb() == "root > university", "Short path: 'root > university'", passed, failed);

    tree.deleteNode("test_doc_50.txt", assign);
    tree.deleteNode("test_doc_49.txt", assign);

    tree.insertFolder("project", assign);
    treeNode *proj = tree.findNode("project", assign);
    tree.insertFolder("final", proj);
    treeNode *finalDir = tree.findNode("final", proj);
    bool draftOk = tree.insertFile("draft.txt", 30, finalDir);
    assertTest2(draftOk, "insertFile 'draft.txt' into finalDir succeeded", passed, failed);
    FileNode *draftFile = static_cast<FileNode *>(tree.findNode("draft.txt", finalDir));

    tree.setCurrentFolder(finalDir);
    std::string bc = tree.getBreadcrumb(draftFile);
    assertTest2(bc == "root > ... > project > final > draft.txt", "Breadcrumb matches Section 5.2.2 example verbatim", passed, failed);
    assertTest2(bc.length() == 40, "Truncated breadcrumb length is exactly 40 chars", passed, failed);

    bool longDocOk = tree.insertFile("a_long_name_of_exactly_32_chars_", 31, finalDir);
    assertTest2(longDocOk, "insertFile 32-char file succeeded", passed, failed);
    FileNode *longDoc = static_cast<FileNode *>(tree.findNode("a_long_name_of_exactly_32_chars_", finalDir));
    std::string longBc = tree.getBreadcrumb(longDoc);
    assertTest2(longBc == "root > ... > a_long_name_of_exactly_32_chars_", "Breadcrumb always keeps at least the last segment", passed, failed);

    // --- Group 10: Deletion Edge Cases & Memory Safety ---
    std::cout << "\n--- Group 10: Deletion Edge Cases & Memory Safety ---\n";
    assertTest2(!tree.deleteNode("ghost_file", uni), "deleteNode on non-existent item returns false", passed, failed);
    assertTest2(!tree.deleteNode("anything", notes), "deleteNode targeting a file returns false", passed, failed);

    int countBefore = tree.getTotalDocuments();
    assertTest2(tree.deleteNode("Notes.txt", uni), "deleteNode 'Notes.txt' succeeded", passed, failed);
    assertTest2(tree.findNode("Notes.txt", uni) == nullptr, "'Notes.txt' no longer exists in parent", passed, failed);
    assertTest2(tree.getTotalDocuments() == countBefore - 1, "totalDocuments correctly decremented by 1", passed, failed);

    assertTest2(tree.insertFile("can_insert_now.txt", 40, uni), "Insertion allowed again after freeing a document slot", passed, failed);

    int totalBeforeSubtree = tree.getTotalDocuments();
    tree.setCurrentFolder(finalDir);
    assertTest2(tree.getCurrentFolder() == finalDir, "Standing inside 'final' before deleting its ancestor", passed, failed);

    assertTest2(tree.deleteNode("assignments", uni), "deleteNode 'assignments' (folder with files) succeeded", passed, failed);
    assertTest2(tree.findNode("assignments", uni) == nullptr, "'assignments' detached from 'university'", passed, failed);
    assertTest2(tree.getTotalDocuments() < totalBeforeSubtree, "totalDocuments accurately reduced by entire subtree file count", passed, failed);
    assertTest2(tree.getCurrentFolder() == uni, "currentFolder safely relocated to parent ('university') - NO DANGLING POINTER!", passed, failed);

    assertTest2(tree.deleteNode("university", tree.getRoot()), "deleteNode 'university' succeeded", passed, failed);
    assertTest2(tree.deleteNode("University", tree.getRoot()), "deleteNode 'University' succeeded", passed, failed);

    ExplorerNode *rootFolder = static_cast<ExplorerNode *>(tree.getRoot());
    assertTest2(rootFolder->getChildCount() == 0, "Root has 0 children after full cleanup", passed, failed);
    assertTest2(tree.getTotalDocuments() == 0, "totalDocuments is 0 after full cleanup", passed, failed);

    std::cout << "\nTEST2 RESULT: " << passed << " passed, " << failed << " failed\n";
}
