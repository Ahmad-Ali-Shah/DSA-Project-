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

        for (int index = 0; index < static_cast<int>(word.length()); index++)
        {

            char character = word[index];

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

        for (int index = 0; index < static_cast<int>(lowered.length()); index++)
        {

            if (lowered[index] >= 'A' && lowered[index] <= 'Z')
            {

                lowered[index] = static_cast<char>(lowered[index] - 'A' + 'a');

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

        Tokenizer().tokenize(lineText, tokens);

        HashSet<string> alreadyWarnedOnLine;

        for (int index = 0; index < tokens.size(); index++)
        {

            const string &token = tokens[index];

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

            Tokenizer().tokenize(currentLineNode->getText(), tokens);

            bool lineHasBlockedWord = false;

            for (int tokenIndex = 0; tokenIndex < tokens.size(); tokenIndex++)
            {

                if (this->isTokenBlocked(tokens[tokenIndex], false))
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

            words.stableSort(words, "name", true);

        }

        for (int index = 0; index < words.size(); index++)
        {

            cout << words[index] << "\n";

        }

        cout << "exact lookups avoided: " << this->exactLookupsAvoided << "\n";

    }

    bool verifyInvariants(string &errorDetail) const
    {

        DynamicArray<string> words;
        this->exactBlockedWords.getKeys(words);

        for (int index = 0; index < words.size(); index++)
        {

            if (!this->countingFilter.contains(words[index]))
            {

                errorDetail = "blocked word missing from counting Bloom filter";
                return false;

            }

        }

        if (!this->countingFilter.verifyCountersWithinLimit())
        {

            errorDetail = "counting Bloom filter counter exceeded 15";
            return false;

        }

        return true;

    }

};
