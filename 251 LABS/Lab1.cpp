#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <filesystem>
#include <istream>

using namespace std;

int main(){
    string line;
    string findword;
    vector<string> wordsv;
    int wordcount = 1;
    cout << "ENTER WORDS:" << endl;

    getline(cin, line);

    for(int i = 0; i<line.size(); i++ ){
        if(line.at(i) == ' ' ) {
            wordcount += 1;
        }
    }

    cout << line << endl << wordcount;
    

    return 0;
}