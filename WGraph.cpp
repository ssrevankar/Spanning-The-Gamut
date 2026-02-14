#include "WGraph.h"

#include <cstdlib>
#include <string>
#include <fstream>
#include <sstream>

using namespace std; 

WGraph::WGraph(){
  m_size = 0;
  m_adj = NULL;
}

WGraph::WGraph(unsigned int sz){
  m_size = sz;
  //allocate sz * sz adj matrix
  m_adj = new double*[sz];
  m_conn = new double*[sz];
  for(int i = 0; i < m_size; ++i){
    m_adj[i] = new double[sz];
    m_conn[i] = new double[sz];
  }
  //start with edges
  for(int i = 0; i < m_size; ++i){
    for(int j = 0; j < m_size; ++j){
      m_adj[i][j] = std::numeric_limits<double>::max();
      m_conn[i][j] = std::numeric_limits<double>::max();
    }
  }


}

WGraph::~WGraph(){
  
}

void WGraph::addEdge(VertexID i, VertexID j, double w){
  if(i < m_size && j < m_size){
    m_adj[i][j] = w;
    m_adj[j][i] = w;
  }
}

void WGraph::removeEdge(VertexID i, VertexID j){
  if(i < m_size && j < m_size){
    m_adj[i][j] = std::numeric_limits<double>::max();
    m_adj[j][i] = std::numeric_limits<double>::max();
  }
}

bool WGraph::areAdjacent(VertexID i, VertexID j){
  return (m_adj[i][j] < std::numeric_limits<double>::max());
}

int WGraph::findVertex(int i)
{
    
    while (parent[i] != i)
        i = parent[i];
    return i;
}


void WGraph::unionMethod(int i, int j){
    int x = findVertex(i);
    int y = findVertex(j);
    parent[x] = y;
}

void WGraph::computeMST(){


  new_matrix_grid = new double* [m_size];

  for (int i = 0; i < m_size; ++i){
      new_matrix_grid[i] = new double [m_size];
      
  }
  
  for (int i = 0; i < m_size; ++i) {
    for (int j = 0; j < m_size; ++j) {
      new_matrix_grid[i][j] = 0;
      
    }
    
  }
  
  int mincost = 0; // Cost of min MST.
 
    // Initialize sets of disjoint sets.
    for (int i = 0; i < m_size; i++)
        parent[i] = i;
 
    // Include minimum weight edges one by one
    int edge_count = 0;

    // for (int i = 0; i < m_size; i++) {
    //         for (int j = 0; j < m_size; j++) {
    //           cout << "testing" << newGrid[i][j] << endl;
    //         }
    // }
    // cout << "hello" << endl;
    
    while (edge_count < m_size - 1) {
        int minimum = std::numeric_limits<int>::max(); 
        int a=  std::numeric_limits<int>::max();  
        int b = std::numeric_limits<int>::max(); 
        for (int i = 0; i < m_size; i++) {
            for (int j = 0; j < m_size; j++) {
              if (newGrid[i][j]!=0) {
                if (findVertex(i) != findVertex(j) && newGrid[i][j] < minimum) {
                  cout << "test1" << endl;
                    minimum = newGrid[i][j];
                      a = i;
                   b = j;
                  
                }
                
              }
                
            }
        }
        // cout << "min" << minimum << endl;

 
        unionMethod(a, b);
        mincost += minimum;
        new_matrix_grid [a][b] = minimum;
        new_matrix_grid [b][a] = minimum;
        // cout << a << endl;
        // cout << b << endl;
        cout << "Edge: (" << a << ", " << b << "), cost: " <<  minimum << endl;
        newGrid[a][b] = 0;

    edge_count++;

    }
    cout << "The total cost is " << mincost << "."<< endl;

    cout << "MST adjacency matrix:" << endl;
    for (int i = 0; i < m_size; i++) {
      for (int j = 0; j < m_size; j++) {
        cout << new_matrix_grid[i][j] << " ";
        
    }
    cout<<endl;
    
  }


    

}



void WGraph::ReadInputFile(string input_file){

    ifstream original_file;
    string line_from_file;

    original_file.open(input_file);

    if (!original_file.is_open()) {
        //std::cout << "Could not open file." << std::endl;
    }
  


    // read number of vertices

    getline(original_file, line_from_file);
    m_size = stoi(line_from_file);


    
    // create a new array
    newGrid = new double* [m_size];

    for (int i = 0; i < m_size; ++i){
        newGrid[i] = new double [m_size];
    }


    for (int i = 0; i < m_size; ++i) {
        getline(original_file, line_from_file);
        if (line_from_file != "END") {

                string s, str;
                s = line_from_file;
                stringstream ss(line_from_file);
                
                int num_column = 0;
                while (getline(ss, str, ' ')) {
                    newGrid[i][num_column] = stod(str);
                    num_column++;
                }
                    
        }
    }
       

}
