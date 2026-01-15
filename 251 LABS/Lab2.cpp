#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <filesystem>
#include <istream>
#include <algorithm>
using namespace std;

int main(){
    string line;
    string dataloc;
    string data;
    string outp;
    ifstream inFS;
    ifstream ob2;
    ofstream outFS;
    //cin >> line;
    vector <string> la;
    inFS.open("datalocations.txt");
    string templine;


  
   while( inFS>>dataloc){
      //Open up data
      cout << dataloc << endl;
        ob2.open(dataloc);
      // open datalines
        while(ob2>>data){
            la.push_back(data);
        }
      //Close data file
      ob2.close();
      //go again
   }
    inFS.close();
    
    for(int i =0; i < la.size(); i++){
        outp += la[i];
    }
    outFS.open("TESTOUT.txt");
    outFS << outp << endl;
    outFS.close();

    return 0;
}