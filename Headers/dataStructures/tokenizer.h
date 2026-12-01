#pragma once

#include "../allowedLib.h"
#include "dynamicArray.h"

class Tokenizer
{

public:

    Tokenizer()
    {

    }

    void split(const string &input, DynamicArray<string> &tokens) const
    {

        int len = static_cast<int>(input.length());
        int tokenStart = 0;
        string lower = input;

        for (int i = 0; i < len; i++)
        {

            char c = lower[i];
            bool isUpper = (c >= 'A' && c <= 'Z');
            bool isLower = (c >= 'a' && c <= 'z');
            bool isDigit = (c >= '0' && c <= '9');

            if (isUpper || isLower || isDigit)
            {

                if (isUpper)
                {

                    lower[i] = static_cast<char>(c + 32);

                }

            }
            else
            {

                if (i > tokenStart)
                {

                    tokens.push(lower.substr(tokenStart, i - tokenStart));

                }
                tokenStart = i + 1;

            }

        }

        if (len > tokenStart)
        {

            tokens.push(lower.substr(tokenStart, len - tokenStart));

        }

    }

    static void tokenize(const string &input, DynamicArray<string> &tokens)
    {

        Tokenizer tokenizer;
        tokenizer.split(input, tokens);

    }

};
