// build: g++ -std=c++17 -Wall test/runTests.cpp -o output/tests && ./output/tests

#include "test1.h"

int main()
{
    return runTest1() == 0 ? 0 : 1;
}
