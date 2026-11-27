#pragma once
#include "allowedLib.h"
#include "dynamicArray.h"
#include "NthtreeArrayNode.h"
#include "fileNode.h"
#include "explorerNode.h"
#include "tree1.h"




class Interpreter
{

private:

    Tree1 *cmdTree;

    treeNode *openedFile;

    int tick; // update when ever a line is executed 

    bool isEchoCommand; // for automated tasks 



    
    // helpers 



    /*

    i am treating following as white spaces


    1) \n -> new line ( normally ignored by get line but for the safety measure i added that check )
    2) " "-> real spaces 
    3) \r -> moving to the start of the line aka left indexing 
    4) \t -> for tab spaces of round about 4-8 spaces  
    
    
    AND WHITE SPACES ARE IGNORED DURING THE TOKKENIZATION 

    
    */

    
    
    DynamicArray<std::string> tokenize(const std::string &line) const
    {
        DynamicArray<std::string> tokens;

        std::string currentToken = "";

        for (int i = 0; i < static_cast<int>(line.length()); i++)
        {
            char currentCharacter = line[i];

            if (currentCharacter == ' ' || currentCharacter == '\t' || currentCharacter == '\r' || currentCharacter == '\n') // ignores space, new line and file reading left over like \r and \t 
            {
                if (!currentToken.empty())
                {

                    tokens.push(currentToken); // push the non spaced tokken 

                    currentToken = "";

                }

            }


            else
            {

                currentToken += currentCharacter; 

            }

        }


        // left over tooken is pushed again 

        if (!currentToken.empty())
        {

            tokens.push(currentToken);

        }


        return tokens;

    }

    


    bool isBlankLine(const std::string &line) const
    {

        for (int i = 0; i < static_cast<int>(line.length()); i++)
        {

            if (line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n')
            {

                return false;

            }

        }

        return true;
    }



   


    bool isCommentLine(const std::string &line) const
    {
        for (int i = 0; i < static_cast<int>(line.length()); i++)
        {

            
            if (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n')
            {

                continue;

            }


            
            return line[i] == '#';

        }
        

        return false;

    }


    //command handlers (Internal implementation details - hidden from outside)


    void handlePwd(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 1)
        {

            /*

            exact provided format

            A command with missing or extra arguments prints 
            error: usage: and its syntax
             for example:
            
               error: usage: new <name>


               where new is command name and <name> is 
               arugment or the file we are working at


               since wee have only one word for pwd so it be 1 

            
            
            
            */



            std::cout << "error: usage: pwd\n";

            return;


        }

        std::cout << this->cmdTree->absPath(this->cmdTree->getCurrentFolder()) << "\n";

        // absolute path is like pwd aka path working directory 


    }




    void handleCd(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            std::cout << "error: usage: cd <path>\n";

            return;

        }


        std::string path = tokens[1];

        
        // for .. 


        if (this->cmdTree->getCurrentFolder() == this->cmdTree->getRoot() && path == "..")
        {

            std::cout << "error: already at the root\n"; // you can't move further up from root 

            return;

        }


        treeNode *target = this->cmdTree->resolve(path);

        if (target == nullptr)
        {

            std::cout << "error: " << path << " does not exist\n";

            return;

        }

        if (!target->isFolder())
        {

            std::cout << "error: " << target->getName() << " is not a folder\n";

            return;
        }

        //  cd closes the current document

        this->cmdTree->setCurrentFolder(target);
        this->openedFile = nullptr;
    }


    // create one folder 

    void handleMkdir(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            std::cout << "error: usage: mkdir <name>\n";

            return;

        }

        std::string name = tokens[1]; // for 0 its mkdir and for 1 its simply name


        if (!this->cmdTree->isValidName(name))
        {

            std::cout << "error: invalid name \"" << name << "\"\n";

            return;

        }

        if (this->cmdTree->findNode(name) != nullptr)
        {


            std::cout << "error: " << name << " already exists in " << this->cmdTree->absPath(this->cmdTree->getCurrentFolder()) << "\n";


            return;


        }

        this->cmdTree->insertFolder(name); // simply insert if file name is correct and not existed only 


    }

    // add file 

    void handleNew(const DynamicArray<std::string> &tokens)
    {


        if (tokens.getCount() != 2)
        {

            std::cout << "error: usage: new <name>\n";


            return;


        }


        std::string name = tokens[1];


        if (!this->cmdTree->isValidName(name))
        {

            std::cout << "error: invalid name \"" << name << "\"\n";


            return;


        }

        if (this->cmdTree->getTotalDocuments() >= 50)
        {

            std::cout << "error: limit of 50 documents reached\n";

            return;


        }

        if (this->cmdTree->findNode(name) != nullptr)
        {

            std::cout << "error: " << name << " already exists in "<< this->cmdTree->absPath(this->cmdTree->getCurrentFolder()) << "\n";


            return;

        }

        int fileId = this->cmdTree->getNextFileId();


        this->cmdTree->insertFile(name, this->tick);



        std::cout << "created " << name << " (F" << fileId << ")\n";

    }


    // opens file in directory


    void handleOpen(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 2)
        {

            std::cout << "error: usage: open <name>\n";


            return;


        }


        std::string name = tokens[1];


        treeNode *target = this->cmdTree->resolve(name);


        if (target == nullptr)
        {

            std::cout << "error: " << name << " does not exist\n";


            return;


        }

        if (target->isFolder())
        {

            std::cout << "error: " << target->getName() << " is a folder, not a document\n";


            return;


        }

        

        this->openedFile = target;


    }

    void handleLs(const DynamicArray<std::string> &tokens)
    {

        if (tokens.getCount() != 1)
        {


            std::cout << "error: usage: ls\n";

            return;

        }


        treeNode *curr = this->cmdTree->getCurrentFolder();


        if (curr == nullptr || !curr->isFolder())
        {
            
            return;

        }


        ExplorerNode *folder = static_cast<ExplorerNode *>(curr);


        DynamicArray<treeNode *> &children = folder->getChildren();// for preventing call of copy constructor that copies eentire array causing o(n) complexity used by ref call aka o(1)


        for (int i = 0; i < children.getCount(); i++)
        {

            treeNode *child = children[i];

            if (child->isFolder())
            {

                std::cout << child->getName() << "/\n"; // folder has extra / at end

            }

            else
            {

                std::cout << child->getName() << "\n";

            }
        }
    }


public:

    Interpreter()
    {

        this->cmdTree = new Tree1();


        this->openedFile = nullptr;
        

        this->tick = 0;


        this->isEchoCommand = false;

    }


    ~Interpreter()
    {

        if (this->cmdTree != nullptr)
        {

            delete this->cmdTree;


            this->cmdTree = nullptr;

            
        }
        

        this->openedFile = nullptr;


    }

    // Getters 


    Tree1 *getTree() const
    {

        return this->cmdTree;

    }


    treeNode *getOpenedFile() const
    {

        return this->openedFile;

    }

    int getTick() const
    {

        return this->tick;

    }


    bool getEchoCommand() const
    {

        return this->isEchoCommand;

    }

    // Setters


    void setEchoCommand(bool echo)
    {
        this->isEchoCommand = echo;
    }

    // Breadcrumb + " $ " as per documentation eg root $

    std::string getPrompt() const
    {

        return this->cmdTree->getBreadcrumb(this->openedFile) + " $ ";

    }

    // Main execution entry point for one line

    bool executeLine(const std::string &line)
    {
        // 1. Skip blank lines and comments (no tick advance, Section 3.3)
        if (this->isBlankLine(line) || this->isCommentLine(line))
        {
            return true;
        }

        // 2. Advance tick counter (every command line counts, even failed ones)
        this->tick++;

        // 3. Echo line if in script mode
        if (this->isEchoCommand)
        {
            std::cout << this->getPrompt() << line << "\n";
        }

        // 4. Tokenize command
        DynamicArray<std::string> tokens = this->tokenize(line);

        if (tokens.getCount() == 0)
        {
            return true;
        }

        std::string cmd = tokens[0];

        // 5. Dispatch command
        if (cmd == "pwd")
        {
            this->handlePwd(tokens);
        }
        else if (cmd == "cd")
        {
            this->handleCd(tokens);
        }
        else if (cmd == "mkdir")
        {
            this->handleMkdir(tokens);
        }
        else if (cmd == "new")
        {
            this->handleNew(tokens);
        }
        else if (cmd == "open")
        {
            this->handleOpen(tokens);
        }
        else if (cmd == "ls")
        {
            this->handleLs(tokens);
        }
        else if (cmd == "exit")
        {
            return false; // signals program termination
        }
        else
        {
            std::cout << "error: unknown command \"" << cmd << "\"\n";
        }

        return true;
    }
};
