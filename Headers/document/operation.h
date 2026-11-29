#pragma once

#include "../allowedLib.h"

enum OperationType
{
    InsertLine,
    EditLine,
    DeleteLine
};

class AVLTree;
class OperationApplier;
class RunnerLinker;

class Operation
{
    friend class AVLTree;
    friend class OperationApplier;
    friend class RunnerLinker;

private:
    OperationType type;
    unsigned long long lineID;
    unsigned long long prevLineID;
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

    Operation(OperationType opType, unsigned long long id, unsigned long long prevId,
              const string &oldT, const string &newT, const string &oldAuth, const string &newAuth)
    {
        this->type = opType;
        this->lineID = id;
        this->prevLineID = prevId;
        this->oldText = oldT;
        this->newText = newT;
        this->oldAuthor = oldAuth;
        this->newAuthor = newAuth;
    }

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

    void setType(OperationType t)
    {
        this->type = t;
    }

    void setLineID(unsigned long long id)
    {
        this->lineID = id;
    }

    void setPrevLineID(unsigned long long id)
    {
        this->prevLineID = id;
    }

    void setOldText(const string &t)
    {
        this->oldText = t;
    }

    void setNewText(const string &t)
    {
        this->newText = t;
    }

    void setOldAuthor(const string &a)
    {
        this->oldAuthor = a;
    }

    void setNewAuthor(const string &a)
    {
        this->newAuthor = a;
    }
};

// InsertLine(newLineID, anchorLineID, text, author)
inline Operation insertLine(unsigned long long lineID, unsigned long long anchorLineID, const string &text, const string &author)
{
    return Operation(InsertLine, lineID, anchorLineID, "", text, "", author);
}

// DeleteLine(lineID, prevLineID, oldText, oldAuthor)
inline Operation makeDelete(unsigned long long lineID, unsigned long long prevLineID, const string &oldText, const string &oldAuthor)
{
    return Operation(DeleteLine, lineID, prevLineID, oldText, "", oldAuthor, "");
}

// EditLine(lineID, oldText, newText, oldAuthor, author)
inline Operation makeEdit(unsigned long long lineID, const string &oldText, const string &newText, const string &oldAuthor, const string &newAuthor)
{
    return Operation(EditLine, lineID, 0, oldText, newText, oldAuthor, newAuthor);
}

// Inverts an operation so it can be un-applied
inline Operation inverse(const Operation &operation)
{
    if (operation.getType() == InsertLine)
    {
        return Operation(DeleteLine, operation.getLineID(), operation.getPrevLineID(), operation.getNewText(), "", operation.getNewAuthor(), "");
    }
    if (operation.getType() == DeleteLine)
    {
        return Operation(InsertLine, operation.getLineID(), operation.getPrevLineID(), "", operation.getOldText(), "", operation.getOldAuthor());
    }
    // EditLine
    return Operation(EditLine, operation.getLineID(), 0, operation.getNewText(), operation.getOldText(), operation.getNewAuthor(), operation.getOldAuthor());
}

// Formats for console output
inline string toString(const Operation &operation)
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
