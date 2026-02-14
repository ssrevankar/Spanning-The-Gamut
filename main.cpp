#include <iostream>

#include "WGraph.h"


using namespace std; 

int main (int argc, char* argv[]) {
    
    std::string input_file = argv[1];

    WGraph myGraph;

    myGraph.ReadInputFile(input_file);
    
    myGraph.computeMST();

    return 0;
}