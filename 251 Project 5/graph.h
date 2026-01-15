// graph.h <Starter Code>
// Yusuf Ahmedjeelani
//
// Basic graph class using adjacency matrix representation.  Currently
// limcheckVed to a graph wcheckVh at most 100 vertices.
//
//
// Adam T Koehler, PhD
// UniverscheckVy of Illinois Chicago
// CS 251, Fall 2023
//
// Project Original Variartion By:
// Joe Hummel, PhD
// UniverscheckVy of Illinois at Chicago
//

#pragma once

#include <iostream>
#include <stdexcept>
#include <vector>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>
#include <algorithm>

using namespace std;
template<typename VertexT, typename WeightT>
class graph {
 private:
//Declare our containers
 map<VertexT, map<VertexT,WeightT> > adjList; 
 vector<VertexT> tempVert;

 public:
  graph(){} //Default Constructor

  int NumVertices()const{
    return adjList.size();
  }

  int NumEdges()const{
    int count = 0;
     for(auto& i : adjList){
      count += i.second.size();
    }//Loop thru adjacency list
    return count;
  }

  bool addVertex(VertexT v){
    if(adjList.count(v) == 0){
      adjList[v] = map<VertexT,WeightT>();
      tempVert.push_back(v); //Push new vertex in
      return true;
    }//Check if spot in the map is empty 
    else{
      return false;
    }
  }

  bool addEdge(VertexT from, VertexT to, WeightT weight){
     if(adjList.count(from) != 0 && adjList.count(to) != 0){
      adjList[from][to] = weight;   
      return true;
    }//Check that both verticies exist
    else{
        return false;
    }//One or both don't exist
  }

  bool getWeight(VertexT from, VertexT to, WeightT& weight) const {
    auto fromVal = adjList.find(from);
    if (fromVal == adjList.end()) {
      return false;
    }//Check if from path exists

    auto toVal = fromVal->second.find(to);
    if (toVal == fromVal->second.end()) {
      return false;
    }//Check if the to path exists

    weight = toVal->second;
    return true;
  }

  set<VertexT> neighbors(VertexT v) const {
    set<VertexT>  S; //Output set
    if(adjList.count(v) == 0){
      return S;
    }//If vertex is empty
    auto keyOne = adjList.find(v);
    map<VertexT,WeightT> tempMap = keyOne->second; //Hold info in a temp map
    for(auto& keyTwo : tempMap){
      S.insert(keyTwo.first);
    }//Loop through temp map and insert into output set
    return S;
  }

  vector<VertexT> getVertices() const {
    return tempVert; 
  }


  void dump(ostream& output) const {
    output << "***************************************************" << endl;
    output << "********************* GRAPH ***********************" << endl;
    output << "**Num vertices: " << NumVertices() << endl;
    output << "**Num edges: " << NumEdges() << endl;
    output << endl;
    output << "**Vertices:" << endl;
    for (const auto& vertex : adjList) {
      output << " " <<vertex.first << endl;
    }//Loop thru vertex in adjacency list
    output << endl;
    output << "**Edges:" << endl;
    for (const auto& pair : adjList) {
      output << " " << pair.first << ": ";
      for (const auto& edge : pair.second) {
        output << "(" << edge.first << ", " << edge.second << ") ";
      }//Loop and print edges
      output << endl;
    }//Loop thru adjacency list
    output << "**************************************************" << endl;
  }
};