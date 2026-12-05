#pragma once

#include <iostream>

#include <fstream> 

#include <string>  

#include <cmath>


// these are used for the allocation tracker as mentioned in pdf 


/*


Every allocation goes through a tracker.
 
Because std::string allocates internally, 

the tracker is implemented by overriding the global operator new 

and operator delete (all forms, including array versions).
s
On exit the program prints the report and fails on a leak:


*/



#include <cstdlib> // for malloc and free in allowed .h 

#include <new> // use for bad_alloc



using namespace std;
