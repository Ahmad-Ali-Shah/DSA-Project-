#pragma once

#include "../allowedLib.h"
#include "dynamicArray.h"



/*

as mention in pdf


A token is a maximal 

run of ASCII English 

letters (A–Z, a–z) 

and

digits (0–9)

lowercased.


Everything else 

->spaces
->punctuation
-> -
-> '
-> _
-> .
-> brackets
-> $
-> non-ASCII

is a separator and discarded. 

5pm is one token



*/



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

            // only 3 character else all are discarded btw 


            if (isUpper || isLower || isDigit)
            {


                if (isUpper)
                {


                    lower[charIndex] = static_cast<char>(character + 32); // cast to lower 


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

    void tokenize(const string &input, DynamicArray<string> &tokens)
    {

        Tokenizer tokenizer;

        tokenizer.split(input, tokens); // if alpha .dp so it returns [[alpha] , [dp]]
        


    }

};
