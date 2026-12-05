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

        int inputLength = static_cast<int>(input.length());
        int tokenStart = 0;
        string lower = input;

        for (int charIndex = 0; charIndex < inputLength; charIndex++)
        {

            char character = lower[charIndex];
            bool isUpper = (character >= 'A' && character <= 'Z');
            bool isLower = (character >= 'a' && character <= 'z');
            bool isDigit = (character >= '0' && character <= '9');

            if (isUpper || isLower || isDigit)
            {

                if (isUpper)
                {

                    lower[charIndex] = static_cast<char>(character + 32);

                }

            }
            else
            {

                if (charIndex > tokenStart)
                {

                    tokens.push(lower.substr(tokenStart, charIndex - tokenStart));

                }
                tokenStart = charIndex + 1;

            }

        }

        if (inputLength > tokenStart)
        {

            tokens.push(lower.substr(tokenStart, inputLength - tokenStart));

        }

    }

    static void tokenize(const string &input, DynamicArray<string> &tokens)
    {

        Tokenizer tokenizer;
        tokenizer.split(input, tokens);

    }

};
