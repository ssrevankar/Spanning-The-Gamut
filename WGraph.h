#ifndef WGraph_H
#define WGraph_H

#include <cstdlib>
#include <iostream>
#include <limits>

#include <fstream>
#include <sstream>
#include <string>


using namespace std; 

typedef unsigned int VertexID;

// template <typename T>
class WGraph{
public:
  WGraph();
  WGraph(unsigned int sz);
  ~WGraph();
  void addEdge(VertexID i, VertexID j, double w);
  void removeEdge(VertexID i, VertexID j);
  bool areAdjacent(VertexID i, VertexID j);

  int findVertex(int i);
  void unionMethod(int i, int j);
  void computeMST();
  void ReadInputFile(string input_file);
  



private:
  double** m_adj;
  double** m_conn;
  unsigned int m_size;
  int* parent;
  double **newGrid;
  double **new_matrix_grid;

};

#endif
