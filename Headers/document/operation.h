#pragma once

#include "../allowedLib.h"

enum OperationType
{

    InsertLine, // insert one line 


    EditLine, // edit one line 


    DeleteLine // delete one line


};


class Operation
{


private:



    OperationType type; // insert , edit or delete 


    unsigned long long lineID; // current line id


    unsigned long long prevLineID; // anchor line before



    string oldText;


    string newText;


    string oldAuthor;


    string newAuthor;



public:

    Operation()
    {

        this->type = InsertLine;

        this->lineID = 0;

        this->prevLineID = 0;


    }

    Operation(OperationType operationType, unsigned long long targetLineID, unsigned long long previousLineID,const string &oldT, const string &newT, const string &oldAuth, const string &newAuth)
    {

        this->type = operationType;
        this->lineID = targetLineID;
        this->prevLineID = previousLineID;
        this->oldText = oldT;
        this->newText = newT;
        this->oldAuthor = oldAuth;
        this->newAuthor = newAuth;

    }


    // getters 

    OperationType getType() const
    {

        return this->type;

    }

    unsigned long long getLineID() const
    {

        return this->lineID;

    }

    unsigned long long getPrevLineID() const
    {

        return this->prevLineID;

    }

    const string &getOldText() const
    {

        return this->oldText;

    }

    const string &getNewText() const
    {

        return this->newText;

    }

    const string &getOldAuthor() const
    {

        return this->oldAuthor;

    }

    const string &getNewAuthor() const
    {

        return this->newAuthor;

    }

    void setType(OperationType newValue)
    {

        this->type = newValue;

    }


    // setters


    void setLineID(unsigned long long targetLineID)
    {

        this->lineID = targetLineID;

    }

    void setPrevLineID(unsigned long long targetLineID)
    {

        this->prevLineID = targetLineID;

    }

    void setOldText(const string &newValue)
    {

        this->oldText = newValue;

    }

    void setNewText(const string &newValue)
    {

        this->newText = newValue;

    }

    void setOldAuthor(const string &newAuthorValue)
    {

        this->oldAuthor = newAuthorValue;

    }

    void setNewAuthor(const string &newAuthorValue)
    {

        this->newAuthor = newAuthorValue;

    }


    // each self objects call and return
    

    Operation insertLine(unsigned long long lineID, unsigned long long anchorLineID, const string &text, const string &author)
    {

        return Operation(InsertLine, lineID, anchorLineID, "", text, "", author);

    }


    Operation makeDelete(unsigned long long lineID, unsigned long long prevLineID, const string &oldText, const string &oldAuthor)
    {

        return Operation(DeleteLine, lineID, prevLineID, oldText, "", oldAuthor, "");

    }


    Operation makeEdit(unsigned long long lineID, const string &oldText, const string &newText, const string &oldAuthor, const string &newAuthor)
    {

        return Operation(EditLine, lineID, 0, oldText, newText, oldAuthor, newAuthor);

    }



    Operation inverse(const Operation &operation)
    {

        if (operation.getType() == InsertLine) // insert to delete and delete to insert 

        {

            return Operation(DeleteLine, operation.getLineID(), operation.getPrevLineID(), operation.getNewText(), "", operation.getNewAuthor(), "");



        }
        if (operation.getType() == DeleteLine)
        {


            return Operation(InsertLine, operation.getLineID(), operation.getPrevLineID(), "", operation.getOldText(), "", operation.getOldAuthor());


        }
        return Operation(EditLine, operation.getLineID(), 0, operation.getNewText(), operation.getOldText(), operation.getNewAuthor(), operation.getOldAuthor());

    }


    string toString(const Operation &operation)
    {


        if (operation.getType() == InsertLine)
        {

            return "InsertLine(L" + to_string(operation.getLineID()) + ")";

        }


        if (operation.getType() == EditLine)
        {

            return "EditLine(L" + to_string(operation.getLineID()) + ")";

        }



        return "DeleteLine(L" + to_string(operation.getLineID()) + ")";

    }



};
