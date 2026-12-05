#pragma once

#include "../allowedLib.h"
#include "../dataStructures/dynamicArray.h"
#include "../dataStructures/hashSet.h"
#include "../dataStructures/countingBloomFilter.h"
#include "../dataStructures/tokenizer.h"
#include "../document/avl.h"

class Blocklist
{

private:

    CountingBloomFilter countingFilter;

    HashSet<string> exactBlockedWords;

    int exactLookupsAvoided;

    bool isValidBlockedWord(const string &word) const
    {

        if (word.empty())
        {

            return false;

        }

        for (int i = 0; i < static_cast<int>(word.length()); i++)
        {

            char character = word[i];

            bool isLetterOrDigit = (character >= 'a' && character <= 'z') ||
                                   (character >= 'A' && character <= 'Z') ||
                                   (character >= '0' && character <= '9');

            if (!isLetterOrDigit)
            {

                return false;

            }

        }

        return true;

    }

    string toLowercase(const string &word) const
    {

        string lowered = word;

        for (int i = 0; i < static_cast<int>(lowered.length()); i++)
        {

            if (lowered[i] >= 'A' && lowered[i] <= 'Z')
            {

                lowered[i] = static_cast<char>(lowered[i] - 'A' + 'a');

            }

        }

        return lowered;

    }

public:

    Blocklist(int counterCount = 1024, int hashCount = 3)
        : countingFilter(counterCount, hashCount)
    {

        this->exactLookupsAvoided = 0;

    }

    int getExactLookupsAvoided() const
    {

        return this->exactLookupsAvoided;

    }

    const CountingBloomFilter &getCountingFilter() const
    {

        return this->countingFilter;

    }

    const HashSet<string> &getExactBlockedWords() const
    {

        return this->exactBlockedWords;

    }

    bool blockWord(const string &rawWord)
    {

        if (!this->isValidBlockedWord(rawWord))
        {

            cout << "error: a blocked word may contain only letters and digits\n";

            return false;

        }

        string normalized = this->toLowercase(rawWord);

        if (this->exactBlockedWords.contains(normalized))
        {

            cout << "error: " << normalized << " is already blocked\n";

            return false;

        }

        this->exactBlockedWords.insert(normalized);

        this->countingFilter.insert(normalized);

        cout << "blocked " << normalized << "\n";

        return true;

    }

    bool unblockWord(const string &rawWord)
    {

        string normalized = this->toLowercase(rawWord);

        if (!this->exactBlockedWords.contains(normalized))
        {

            cout << "error: " << normalized << " is not blocked\n";

            return false;

        }

        this->exactBlockedWords.remove(normalized);

        this->countingFilter.remove(normalized);

        cout << "unblocked " << normalized << "\n";

        return true;

    }

    bool isTokenBlocked(const string &token, bool recordAvoidedLookup = true)
    {

        if (!this->countingFilter.contains(token))
        {

            if (recordAvoidedLookup)
            {

                this->exactLookupsAvoided++;

            }

            return false;

        }

        return this->exactBlockedWords.contains(token);

    }

    void warnForLine(int lineNumber, const string &lineText)
    {

        DynamicArray<string> tokens;

        Tokenizer::tokenize(lineText, tokens);

        HashSet<string> alreadyWarnedOnLine;

        for (int i = 0; i < tokens.size(); i++)
        {

            const string &token = tokens[i];

            if (this->isTokenBlocked(token, true))
            {

                if (!alreadyWarnedOnLine.contains(token))
                {

                    alreadyWarnedOnLine.insert(token);

                    cout << "warning: line " << lineNumber << " contains blocked word \"" << token << "\"\n";

                }

            }

        }

    }

    int countBlockedLines(AVLTree *document)
    {

        if (document == nullptr || this->exactBlockedWords.getSize() == 0)
        {

            return 0;

        }

        int blockedLineCount = 0;

        int totalLines = document->getLineCount();

        for (int lineNumber = 1; lineNumber <= totalLines; lineNumber++)
        {

            linenode *currentLineNode = document->getline(lineNumber);

            if (currentLineNode == nullptr)
            {

                continue;

            }

            DynamicArray<string> tokens;

            Tokenizer::tokenize(currentLineNode->getText(), tokens);

            bool lineHasBlockedWord = false;

            for (int t = 0; t < tokens.size(); t++)
            {

                if (this->isTokenBlocked(tokens[t], false))
                {

                    lineHasBlockedWord = true;

                    break;

                }

            }

            if (lineHasBlockedWord)
            {

                blockedLineCount++;

            }

        }

        return blockedLineCount;

    }

    void printBlockedList() const
    {

        DynamicArray<string> words;

        this->exactBlockedWords.getKeys(words);

        if (words.size() > 1)
        {

            words.stableSort(words, "name", "asc");

        }

        for (int i = 0; i < words.size(); i++)
        {

            cout << words[i] << "\n";

        }

        cout << "exact lookups avoided: " << this->exactLookupsAvoided << "\n";

    }

};
