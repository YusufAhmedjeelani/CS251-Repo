//Yusuf Ahmedjeelani
//CS251 Project 2 
//Professor Koehler 
//Search project
/*Using maps, sets and string, the functions take a file
add unqiue words to a set and then pair it to a map with 
another set that contains the links in which the words are found.
The user can then search for one or numerous with additional search
modifiers*/

#include "search.h"

using namespace std;


void test_cleanToken(string test){
        cout << cleanToken(test) << endl;

    }

void test_gather_token(string test){
    set<string> return_set;
    return_set= gatherTokens(test);

    for(string e : return_set){
        cout<< "In gather token set " << e << endl;
    }
}

void test_buildIndex(string filename){
    map<string, set<string> > test_map;
    int counter;
    counter = buildIndex(filename, test_map);

    cout << "the build index # is " << to_string(counter) << endl;
}

void test_Findmatches(string filename, string sentance){
    map<string, set<string> > test_map;
    set<string> results;
    int counter;
    counter = buildIndex(filename, test_map);

    results = findQueryMatches(test_map, sentance);

    cout << "here are some results for the term/s " << sentance << endl;
    for (auto e : results){
        cout << "Results: " << e << endl; 
    }
}
int main() {
    
    //predefined work
    /*string filename;
    getline(cin, filename);
    searchEngine(filename);
    */

    /*Test case cleanToken*/
    test_cleanToken("1HELLL.O");
    /*Test case cleanToken*/
    test_cleanToken("!Yusuf.theCS251student.");
    /*Test case cleanToken*/
    test_cleanToken("1+1=2");

    /*Test case getToken*/
    test_gather_token("!hello I am a student");
    /*Test case getToken*/
    test_gather_token("3253 there i.s a fox.");
    /*Test case getToken*/
    test_gather_token("Back t.o. School!");


    /*Test case buildIndex*/
    test_buildIndex("tiny.txt");
    /*Test case buildIndex*/
    test_buildIndex("wiki-uni.txt");
    /*Test case buildIndex1*/
    test_buildIndex("cplusplus.txt");

    /*Test case Findmatches1*/
    test_Findmatches("tiny.txt", "Red");
    /*Test case Findmatches2*/
    test_Findmatches("tiny.txt", "Red + Blue");
    /*Test case Findmatches3*/
    test_Findmatches("uiccs-news.txt", "Operations Jobs");
    /*Test case Findmatches4*/
    test_Findmatches("wiki-uni.txt", "Research -Places Time");
    /*Test case Findmatches5*/
    test_Findmatches("cplusplus.txt", "Reference +Vector Pointer -Class");
    /*Test case Findmatches6*/
    test_Findmatches("uiccs-news.txt", "College -Zebra +Microsoft");
    /*Test case Findmatches7*/
    test_Findmatches("wiki-uni.txt", "seven -career");

  
    return 0;
}