// application.cpp <Starter Code>
// Yusuf Ahmedjeelani
//
//
// Adam T Koehler, PhD
// University of Illinois Chicago
// CS 251, Fall 2023
//
// Project Original Variartion By:
// Joe Hummel, PhD
// University of Illinois at Chicago
//
// 
// References:
// TinyXML: https://github.com/leethomason/tinyxml2
// OpenStreetMap: https://www.openstreetmap.org
// OpenStreetMap docs:
//   https://wiki.openstreetmap.org/wiki/Main_Page
//   https://wiki.openstreetmap.org/wiki/Map_Features
//   https://wiki.openstreetmap.org/wiki/Node
//   https://wiki.openstreetmap.org/wiki/Way
//   https://wiki.openstreetmap.org/wiki/Relation
//

#include <iostream>
#include <iomanip>  /*setprecision*/
#include <string>
#include <vector>
#include <map>
#include <cstdlib>
#include <cstring>
#include <cassert>

#include "tinyxml2.h"
#include "dist.h"
#include "graph.h"
#include "osm.h"
#include <queue>
#include <stack>

using namespace std;
using namespace tinyxml2;

const double INF = numeric_limits<double>::max();

class prioritize{
public:
  bool operator()(const pair<long long, double>& p1, const pair<long long, double>& p2) const
  {
    return p1.second > p2.second; 
  }
};

void searchBuilding(vector<BuildingInfo>& Buildings, string search, BuildingInfo& outPutB){
 BuildingInfo tempBuild; //Output building info
  for(auto i : Buildings){
   if(search == i.Abbrev){
     tempBuild = i;
   }//Check abbreviation
 }//loop thru buildings vector
 for(auto i : Buildings){
   if(i.Fullname.find(search) != string::npos){
     tempBuild = i;
   }//Check full name 
 }//loop thru buildings vector
  outPutB = tempBuild;
}//Helper function for milestone 7

void DijkstraShortestPath(graph<long long, double>& G, long long& nearest, map<long long, long long>& predecessor, map<long long, double>& nodeDist){
 priority_queue<pair<long long, double>, vector<pair<long long,double> >, prioritize> unVisitedQ;
 set <long long> visitedNodes;

 for(auto& currVal : G.getVertices()){
   nodeDist[currVal] = INF;
   predecessor[currVal] = -1;
   unVisitedQ.push(make_pair(currVal, INF)); //Push into priority Q
  }//Loop thru verticies
 nodeDist[nearest] = 0; //Set nearest node to vertex with minimum distance
 unVisitedQ.push(make_pair(nearest, 0));  
 while(!unVisitedQ.empty()){
   pair<long long, double> currVal = unVisitedQ.top(); 
   unVisitedQ.pop();
   if(currVal.second == INF){
     break;
   }//Check if weight is correct
   else if(visitedNodes.count(currVal.first)){
     continue;
   }
   else{
     visitedNodes.insert(currVal.first);
   }//Insert the vertex into visited
    for (auto& adjV : G.neighbors(currVal.first)) {
      double edgeWeight = 0;
      G.getWeight(currVal.first, adjV, edgeWeight);
      double altPathDist = nodeDist[currVal.first] + edgeWeight; //Calculate alternate path
      if(altPathDist < nodeDist[adjV]){
        nodeDist[adjV] = altPathDist;
        unVisitedQ.push(make_pair(adjV, altPathDist));
        predecessor[adjV] = currVal.first;
      }//If shorter path is found
    }//Loop thru adjacent vertexes
  }//Iterate thru priority Q
}//End Dijkstra's Algorithm function

void application(
    map<long long, Coordinates>& Nodes, vector<FootwayInfo>& Footways,
    vector<BuildingInfo>& Buildings, graph<long long, double>& G){
  string person1Building, person2Building;

  cout << endl;
  cout << "Enter person 1's building (partial name or abbreviation), or #> ";
  getline(cin, person1Building);

  while (person1Building != "#") {
    cout << "Enter person 2's building (partial name or abbreviation)> ";
    getline(cin, person2Building);

    //MileStone 7

    BuildingInfo startB; //Start Building
    BuildingInfo endB;  //End Building

    searchBuilding(Buildings, person1Building, startB);
    searchBuilding(Buildings, person2Building, endB);

   if(startB.Fullname == ""){
       cout << "Person 1's building not found" << endl;
    }//Check if building exists

    else if(endB.Fullname == ""){
       cout << "Person 2's building not found" << endl;
    }//Check if building exists

    else{
      searchBuilding(Buildings, person1Building, startB);
      searchBuilding(Buildings, person2Building, endB);
      //Print out point info
      cout << endl;
      cout << "Person 1's point:" << endl;
      cout << " " << startB.Fullname << endl;
      cout << " (" << startB.Coords.Lat << ", " << startB.Coords.Lon << ")" << endl;
      cout << "Person 2's point:" << endl;
      cout << " " << endB.Fullname << endl;
      cout << " (" << endB.Coords.Lat << ", " << endB.Coords.Lon << ")" << endl;
      //MileStone 8
      BuildingInfo destinationB; //Destionation building
      double distance = distBetween2Points(startB.Coords.Lat, startB.Coords.Lon, endB.Coords.Lat, endB.Coords.Lon); //Calculate distance between the points
      double minVal = numeric_limits<double>::max();

      BuildingInfo nearBuilding;//The building near the middle node
      Coordinates middle = centerBetween2Points(startB.Coords.Lat, startB.Coords.Lon, endB.Coords.Lat, endB.Coords.Lon); //Coordinates version of distance
      for(auto& building : Buildings){
          double currentDistance = distBetween2Points(middle.Lat, middle.Lon, building.Coords.Lat, building.Coords.Lon);
          if(currentDistance < minVal){
              minVal = currentDistance;
              nearBuilding = building;
          }//Find shortest distance and nearest node building
      }//Loop thru buildings vector
   
      cout << "Destination Building:" << endl;
      cout << " " << nearBuilding.Fullname << endl;
      cout << " (" << nearBuilding.Coords.Lat << ", " << nearBuilding.Coords.Lon << ")" << endl << endl;
      //MileStone 9

      //For P1 nearest Node
      long long nodeID = -1; //Set node ID
      double min = INF;
 
    for(auto& FootV : Footways){
      for(int i = 0; i < FootV.Nodes.size(); i++){
        long long node1 = FootV.Nodes[i]; 
        Coordinates tempCord = Nodes.at(node1);
        double tempDist1 = distBetween2Points(tempCord.Lat, tempCord.Lon, startB.Coords.Lat, startB.Coords.Lon); //Calculate distance for startB
        if(tempDist1 < min){
          min = tempDist1;
          nodeID = tempCord.ID;
        }//Find shortest distance
      }//Loop thru Foot vector 
    }//Loop thru footways
      cout << "Nearest P1 node:" << endl << " " << nodeID << endl;
      cout << " (" << Nodes[nodeID].Lat << ", " << Nodes[nodeID].Lon << ")" << endl;


    //For P2 nearest Node
      long long nodeID2 = -1;
      double min2 = INF;
 
    for(auto& FootV : Footways){
      for(int i = 0; i < FootV.Nodes.size(); i++){
        long long node2 = FootV.Nodes[i];
        Coordinates tempCord2 = Nodes.at(node2);
        double tempDist2 = distBetween2Points(tempCord2.Lat, tempCord2.Lon, endB.Coords.Lat, endB.Coords.Lon);//Calculate distance for endB
        if(tempDist2 < min2){
          min2 = tempDist2;
          nodeID2 = tempCord2.ID;
        }//Find shortest distance
      }//Loop thru Foot vector 
    }//Loop thru footways

    cout << "Nearest P2 node:" << endl << " " << nodeID2 << endl;
    cout << " (" << Nodes[nodeID2].Lat << ", " << Nodes[nodeID2].Lon << ")" << endl;

      //Destination nearest Node
    long long nodeID3 = -1;
    double min3 = INF;
 
    for(auto& FootV : Footways){
      for(int i = 0; i < FootV.Nodes.size(); i++){
        long long node3 = FootV.Nodes[i];
        Coordinates tempCord3 = Nodes.at(node3);
        double tempDist3 = distBetween2Points(tempCord3.Lat, tempCord3.Lon, nearBuilding.Coords.Lat, nearBuilding.Coords.Lon);//Calculate distance for nearestB
        if(tempDist3 < min3){
          min3 = tempDist3;
          nodeID3 = tempCord3.ID;
        }//Find shortest distance
      }//Loop thru Foot vector 
    }//Loop thru footways

    cout << "Nearest destination node:" << endl;
    cout << " " << nodeID3 << endl;
    cout << " (" << Nodes[nodeID3].Lat << ", " << Nodes[nodeID3].Lon << ")" << endl;

    //MILESTONES 10 and 11
    //Declare containers here
    map<long long, long long> predecessor1;
    map<long long, double> node1Dist;

    map<long long, long long> predecessor2;
    map<long long, double> node2Dist;
    //Call Dijkstras to calculate paths
    kShortestPath(G,nodeID,predecessor1,node1Dist);
    DijkstraShortestPath(G,nodeID2,predecessor2,node2Dist);

    double startbDist = node1Dist[nodeID3];
    double endbDist = node2Dist[nodeID3];

    if(node1Dist[nodeID2] >= INF){
      cout << "Sorry, destination unreachable." << endl;}

    else{
      cout << "Person 1's distance to dest " << startbDist << "miles" << endl;

      if(startbDist != INF && endbDist != INF){
        cout << endl;
        cout << "Path: ";
        stack <long long> OrderedNodes; //Stack container
        OrderedNodes.push(nodeID3); //Push middle building in
        long long tempNodeCenterID = nodeID3;

      while(predecessor1[tempNodeCenterID] != -1){
          OrderedNodes.push(predecessor1[tempNodeCenterID]);//Push IDs
          tempNodeCenterID = predecessor1[tempNodeCenterID];//Access previous ID
      }//Loop thru all the previous IDs

      while(!OrderedNodes.empty()){
        tempNodeCenterID = OrderedNodes.top(); //Grabs oldest node 
        OrderedNodes.pop();
        if(OrderedNodes.size() >= 1){
           cout << tempNodeCenterID << "->";}
         else{
           cout << tempNodeCenterID;
           cout << endl;
         }//Last node ID in path
      }//Traverse stack
      cout << "Person 2's distance to dest: " << endbDist <<"miles" << endl;
      cout << "Path: ";

      stack <long long> OrderedNodes2;
      OrderedNodes2.push(nodeID3);

      while(predecessor2[tempNodeCenterID] != -1){
         OrderedNodes2.push(predecessor2[tempNodeCenterID]);//Push IDs
         tempNodeCenterID = predecessor2[tempNodeCenterID];//Access previous ID
       }//Loop thru all the previous IDs
      
      while(!OrderedNodes2.empty()){
         tempNodeCenterID = OrderedNodes2.top();
         OrderedNodes2.pop();

        if(OrderedNodes2.size() >= 1){
           cout << tempNodeCenterID << "->";}
        else{
           cout << tempNodeCenterID;}//Last node ID in path
      }//Traverse stack
       cout << endl;
      }
    }//Distances to destination exist 

    }//THE ELSE BRANCH (Both buildings exist)
    cout << endl;
    cout << "Enter person 1's building (partial name or abbreviation), or #> ";
    getline(cin, person1Building);
  }//End while loop
}//End application function

int main() {
  graph<long long, double> G;

  // maps a Node ID to it's coordinates (lat, lon)
  map<long long, Coordinates>  Nodes;
  // info about each footway, in no particular order
  vector<FootwayInfo>          Footways;
  // info about each building, in no particular order
  vector<BuildingInfo>         Buildings;
  XMLDocument                  xmldoc;

  cout << "** Navigating UIC open street map **" << endl;
  cout << endl;
  cout << std::setprecision(8);

  string def_filename = "map.osm";
  string filename;

  cout << "Enter map filename> ";
  getline(cin, filename);

  if (filename == "") {
    filename = def_filename;
  }

  //
  // Load XML-based map file
  //
  if (!LoadOpenStreetMap(filename, xmldoc)) {
    cout << "**Error: unable to load open street map." << endl;
    cout << endl;
    return 0;
  }

  //
  // Read the nodes, which are the various known positions on the map:
  //
  int nodeCount = ReadMapNodes(xmldoc, Nodes);

  //
  // Read the footways, which are the walking paths:
  //
  int footwayCount = ReadFootways(xmldoc, Footways);

  //
  // Read the university Buildings:
  //
  int buildingCount = ReadUniversityBuildings(xmldoc, Nodes, Buildings);

  //
  // Stats
  //
  assert(nodeCount == (int)Nodes.size());
  assert(footwayCount == (int)Footways.size());
  assert(buildingCount == (int)Buildings.size());

  cout << endl;
  cout << "# of nodes: " << Nodes.size() << endl;
  cout << "# of footways: " << Footways.size() << endl;
  cout << "# of buildings: " << Buildings.size() << endl;


  //
  // TO DO: build the graph, output stats:
  //

  //MileStone 5
  for(auto& i: Nodes){
    G.addVertex(i.first);
  }
  //MileStone 6
  for( auto FootVector : Footways){
    for(int i = 0; i < FootVector.Nodes.size() - 1; i++){
      long long val1 =  FootVector.Nodes[i];
      long long val2 = FootVector.Nodes[i+1];
      double distance = distBetween2Points(Nodes[val1].Lat, Nodes[val1].Lon, Nodes[val2].Lat, Nodes[val2].Lon);
      G.addEdge(val1,val2,distance);
      G.addEdge(val2,val1,distance);
   
    } 
  }


  cout << "# of vertices: " << G.NumVertices() << endl;
  cout << "# of edges: " << G.NumEdges() << endl;
  cout << endl;

  // Execute Application
  application(Nodes, Footways, Buildings, G);

  //
  // done:
  //
  cout << "** Done **" << endl;
  return 0;
}
