#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std; 

int main(){

    map<string, int> titles;

    //Open files
    string filename;

    cin >> filename;

    ifstream data(filename);
    string line;
    string title;
    int count;
    while(getline(data, line)){
        string substr;
        string sub2;
        int num;
        stringstream ss(line);

        getline(ss, substr, ',');
        
        getline(ss, sub2);
        num = stoi(sub2);

        titles[substr] = num; //use emplace
    }

    //Compute data
    string max_title;
    int max_num = 0;
    for(auto i = titles.begin(); i != titles.end(); i++){
        if(i->second == 1){
            cout << "The title " << i->first <<" is a movie" << endl;
            //cout << "First letter " << i->first[0] << endl;
        }
        if(i->second > max_num){
            max_title = i->first;
            max_num = titles[max_title];
        }

    }
   
    cout << "Title with the most episodes is " << max_title << " with " << titles[max_title] << endl;





    return 0;
}