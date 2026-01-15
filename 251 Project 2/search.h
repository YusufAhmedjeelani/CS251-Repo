//Yusuf Ahmedjeelani
//CS251 Project 2 
//Professor Koehler 
//Search project
/*Using maps, sets and string, the functions take a file
add unqiue words to a set and then pair it to a map with 
another set that contains the links in which the words are found.
The user can then search for one or numerous with additional search
modifiers*/

#pragma once

#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <set>
#include <map>
#include <cctype>
#include <vector>
#include <algorithm>


using namespace std;


/*User passes a string that is then looped through to check for a letter
then it checks for punctiation at the beginning and end of the string
and returns a string with no punctuation at the start or end that is all lowercase
IF the string contains ATLEAST ONE letter*/
string cleanToken(string s) {
    
    bool string_format = false;
    for(int i = 0; i < s.size(); i++){
        if(isalpha(s.at(i))){
            string_format = true;
        }
    }//Checks for if there are any letters in the string
    if(string_format == true){
    size_t begin = 0;
    size_t end = s.size() - 1;

    while(begin < s.size() && ispunct(s[begin])){
        begin += 1;
    }//Checks for punctation at the start of string
    while(end >= 0 && ispunct(s[end])){
        end -= 1;
    }//Checks for punctation at the end of string
    if(begin >  end){
        return "";
    }//If string does not contain a letter
    string cleaned = s.substr(begin, end - begin + 1);
    for(size_t i = 0; i < cleaned.size(); i++){
        cleaned.at(i) = tolower(cleaned.at(i));
    }//If the string follows the right format it is then lowered
    return cleaned;}

    else{return "";}


}

/*Takes a string of words, splits them, passes them to cleanTokens to 
set up correct format and then adds them to a set of strings which
is returned*/
set<string> gatherTokens(string text) {
    set<string> tokens;
    
    stringstream ss(text);
    string temp;
    while(ss >> temp){
        string clean_token = cleanToken(temp);
        if(clean_token != ""){
        tokens.insert(clean_token);}
    }//Gets words individual from the input string
    
    return tokens; 
}

/*Passing in a filename, urls and summary of the urls are read in
the urls are added to a set of strings for each unique words which 
is in a set of tokens so that a map is built of words that are keyed
to what URL links they appear in. It finally counts and returns the 
number of documents passed from the file */
int buildIndex(string filename, map<string, set<string> >& index) {
    ifstream data(filename);
    int counter = 0;
    if(data.is_open()){
        string url;
        string summary;
        while(getline(data, url)){
            if(getline(data, summary)){
                set<string> tokens = gatherTokens(summary); //Adds all the words from the summary into a set
                for(auto i : tokens){ //Loops through the set of words
                    index[i].insert(url); //Takes the words in the set and inserts them along with their URL into the map
                }
            }
            counter++;
        }//Grabs both the summary and the URL link at the same time
        data.close();
        return counter;
    }
    else{
        return 0;
    }
    

}

/*Uses a user generated search term to search the map for URLs 
using a comboniation of search terms. Search terms are checked
for number of terms, tokenized for each term and checked for 
search modifiers. Then sets are created for each term in the
query. Then the modifiers are used to complete the set operations
indicated in the query. The final set of URLS is returned*/
set<string> findQueryMatches(map<string, set<string> >& index, string sentence) {
    set<string> result;
    set<string> combine;

    istringstream iss(sentence);


    string term;
    bool firstTerm = true;
    string cleaned_token;
    int counter = 0;
    for(char c : sentence){
        if(c == ' '){counter++;}
    }//Checks for the spaces in between words
    if(counter == 0){
        cleaned_token = cleanToken(sentence);
        result = index[cleaned_token];
    }//For if there is a single search term 


    if(counter == 1){
    while(iss >> term){
        if(term.empty()){
            continue;
        }
        if(firstTerm && term[0] != '+' && term[0] !='-' && term.size() != sentence.size()){
            cleaned_token = cleanToken(term);
            
            firstTerm = false;
        }//Grabs the first word in sentance

        else{
            if(term[0] == '+'){
                string cleaned_token2 = cleanToken(term);
                set<string>one = index[cleaned_token];
                set<string>two = index[cleaned_token2];
                set_intersection(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
                result = combine;
            }//Checks for Set intersection
            else if(term[0] == '-'){
                string cleaned_token2 = cleanToken(term);
                set<string>one = index[cleaned_token];
                set<string>two = index[cleaned_token2];
                set_difference(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));  
                result = combine;              
            }//Checks for set difference

            else{
                string cleaned_token2 = cleanToken(term);
                set<string>one = index[cleaned_token];
                set<string>two = index[cleaned_token2];
                set_union(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin())); 
                result = combine;               
            }//Checks for set union

        }/*Evaluates the set modifiers on the second word*/

    }//Loops through the search term words
    }//If there are two search terms

    if(counter == 2){
        /*Declares helper variables for the number of search terms and their sets*/
        vector<string> temp_terms;
        set<string> one;
        string cleanone;
        set<string> two;
        string cleantwo;
        char operator1;
        set<string> three;
        string cleanthree;
        char operator2;
        set<string> combine;
        set<string> combine2;
        set<string> combine3;
        while(iss>>term){
            temp_terms.push_back(term);
        }//Splits and sends backs search terms WITH the modifiers

        cleanone = cleanToken(temp_terms.at(0));
        one = index[cleanone];//Creates a temporary set for EACH search term 

        if(temp_terms.at(1)[0] == '+'){ 
            operator1 = '+';
        }//Checks for modifiers
        else if(temp_terms.at(1)[0] == '-'){
            operator1 = '-';
        }//Checks for modifiers
        else{
            operator1 = ' ';
        }//Checks for modifiers
        cleantwo = cleanToken(temp_terms.at(1));
        two = index[cleantwo];
        if(temp_terms.at(2)[0] == '+'){
            operator2 = '+';
        }//Checks for modifiers
        else if(temp_terms.at(2)[0] == '-'){
            operator2 = '-';
        }//Checks for modifiers
        else{
            operator2 = ' ';
        }//Checks for modifiers
        cleanthree = cleanToken(temp_terms.at(2));
        three = index[cleanthree];
        
        /*THESE BRANCHES ARE USED TO CARRY OUT THE DIFFERENT SET OPERATIONS FOR EVERY TYPE OF MODIFIER COMBO*/
        if(operator1 == ' ' && operator2 == ' '){
            set_union(one.begin(), one.end(), two.begin(), two.end(), inserter(combine3, combine3.begin()));
            set_union(combine3.begin(), combine3.end(), three.begin(), three.end(), inserter(combine2, combine2.begin()));
            result = combine2;
        }

        if(operator1 == '+' && operator2 == '+'){
            set_intersection(one.begin(), one.end(), two.begin(), two.end(), inserter(combine3, combine3.begin()));
            set_intersection(combine3.begin(), combine3.end(), three.begin(), three.end(), inserter(combine2, combine2.begin()));
            result = combine2;           
        }

        if(operator1 == '-' && operator2 == '-'){
            set_difference(one.begin(), one.end(), two.begin(), two.end(), inserter(combine3, combine3.begin()));
            set_difference(combine3.begin(), combine3.end(), three.begin(), three.end(), inserter(combine2, combine2.begin()));
            result = combine2;
        }

        if(operator1 == ' ' && operator2 == '+'){
            set_union(one.begin(), one.end(), two.begin(), two.end(), inserter(combine3, combine3.begin()));
            set_intersection(combine3.begin(), combine3.end(), three.begin(), three.end(), inserter(combine2, combine2.begin()));
            result = combine2;
        }

        if(operator1 == ' ' && operator2 == '-'){
            set_union(one.begin(), one.end(), two.begin(), two.end(), inserter(combine3, combine3.begin()));
            set_difference(combine3.begin(), combine3.end(), three.begin(), three.end(), inserter(combine2, combine2.begin()));
            result = combine2;
        }

        if(operator1 == '+' && operator2 == ' '){
            set_intersection(one.begin(), one.end(), two.begin(), two.end(), inserter(combine3, combine3.begin()));
            set_union(combine3.begin(), combine3.end(), three.begin(), three.end(), inserter(combine2, combine2.begin()));
            result = combine2;
        }

        if(operator1 == '+' && operator2 == '-'){
            set_intersection(one.begin(), one.end(), two.begin(), two.end(), inserter(combine3, combine3.begin()));
            set_difference(combine3.begin(), combine3.end(), three.begin(), three.end(), inserter(combine2, combine2.begin()));
            result = combine2;
        }

        if(operator1 == '-' && operator2 == ' '){
            set_difference(one.begin(), one.end(), two.begin(), two.end(), inserter(combine3, combine3.begin()));
            set_union(combine3.begin(), combine3.end(), three.begin(), three.end(), inserter(combine2, combine2.begin()));
            result = combine2;
        }
        
        if(operator1 == '-' && operator2 == '+'){
            set_difference(one.begin(), one.end(), two.begin(), two.end(), inserter(combine3, combine3.begin()));
            set_intersection(combine3.begin(), combine3.end(), three.begin(), three.end(), inserter(combine2, combine2.begin()));
            result = combine2;
        }

    }//If there are three search terms

    if(counter == 3){
        /*Declares helper variables for the number of search terms and their sets*/
        vector<string> temp_terms; 
        set<string> one;
        set<string> two;
        set<string> three;
        set<string> four;
        string cleanone;
        string cleantwo;
        string cleanthree;
        string cleanfour;
        set<string> combine;
        set<string> combine2;
        set<string> combine3;
        char operator1;
        char operator2;
        char operator3;
        
        while(iss>>term){
            temp_terms.push_back(term);
        }//Splits and sends back strings
        cleanone = cleanToken(temp_terms.at(0));
        one = index[cleanone];
        /*Creates sets for EACH search term*/
        
        if(temp_terms.at(1)[0] == '+'){
            operator1 = '+';
        }
        else if(temp_terms.at(1)[0] == '-'){
            operator1 = '-';
        }
        else{
            operator1 = ' ';
        }

        cleantwo = cleanToken(temp_terms.at(1));
        two = index[cleantwo];

        if(temp_terms.at(2)[0] == '+'){
            operator2 = '+';
        }
        else if(temp_terms.at(2)[0] == '-'){
            operator2 = '-';
        }
        else{
            operator2 = ' ';
        }

        cleanthree = cleanToken(temp_terms.at(2));
        three = index[cleanthree];      

        if(temp_terms.at(3)[0] == '+'){
            operator3 = '+';
        }
        else if(temp_terms.at(3)[0] == '-'){
            operator3 = '-';
        }
        else{
            operator3 = ' ';
        }
        /*The branches above check the sentence string and its words for modifiers*/
        cleanfour = cleanToken(temp_terms.at(3));
        four = index[cleanfour];
        /*THESE BRANCHES ARE USED TO CARRY OUT THE DIFFERENT SET OPERATIONS FOR EVERY TYPE OF MODIFIER COMBO*/
        if(operator1 == '+' && operator2 == '+' && operator3 == '+'){
            set_intersection(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_intersection(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_intersection(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));
        }

        if(operator1 == '+' && operator2 == '+' && operator3 == '-'){
            set_intersection(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_difference(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_intersection(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));
        }
        if(operator1 == '+' && operator2 == '+' && operator3 == ' '){
            set_intersection(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_union(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_intersection(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));
        }

        if(operator1 == '+' && operator2 == '-' && operator3 == '+'){
            set_intersection(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_intersection(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_difference(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == '+' && operator2 == '-' && operator3 == '-'){
            set_intersection(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_difference(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_difference(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == '+' && operator2 == '-' && operator3 == ' '){
            set_intersection(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_union(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_difference(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == '+' && operator2 == ' ' && operator3 == '+'){
            set_intersection(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_intersection(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_union(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == '+' && operator2 == ' ' && operator3 == '-'){
            set_intersection(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_difference(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_union(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == '+' && operator2 == ' ' && operator3 == ' '){
            set_intersection(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_union(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_union(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == '-' && operator2 == '+' && operator3 == '+'){
            set_difference(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_intersection(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_intersection(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == '-' && operator2 == '+' && operator3 == '-'){
            set_difference(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_difference(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_intersection(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == '-' && operator2 == '+' && operator3 == ' '){
            set_difference(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_union(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_intersection(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == '-' && operator2 == '-' && operator3 == '+'){
            set_difference(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_intersection(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_difference(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == '-' && operator2 == '-' && operator3 == '-'){
            set_difference(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_difference(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_difference(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == '-' && operator2 == '-' && operator3 == ' '){
            set_difference(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_union(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_difference(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == '-' && operator2 == ' ' && operator3 == '+'){
            set_difference(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_intersection(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_union(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == '-' && operator2 == ' ' && operator3 == '-'){
            set_difference(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_intersection(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_union(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == '-' && operator2 == ' ' && operator3 == ' '){
            set_difference(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_union(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_union(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == ' ' && operator2 == '+' && operator3 == '+'){
            set_union(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_intersection(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_intersection(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == ' ' && operator2 == '+' && operator3 == '-'){
            set_union(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_difference(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_intersection(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == ' ' && operator2 == '+' && operator3 == ' '){
            set_union(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_union(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_intersection(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == ' ' && operator2 == '-' && operator3 == '+'){
            set_union(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_intersection(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_difference(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == ' ' && operator2 == '-' && operator3 == '-'){
            set_union(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_difference(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_difference(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == ' ' && operator2 == '-' && operator3 == ' '){
            set_union(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_union(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_difference(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == ' ' && operator2 == ' ' && operator3 == '+'){
            set_union(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_union(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_intersection(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == ' ' && operator2 == ' ' && operator3 == '-'){
            set_union(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_difference(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_intersection(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }

        if(operator1 == ' ' && operator2 == ' ' && operator3 == ' '){
            set_union(one.begin(), one.end(), two.begin(), two.end(), inserter(combine, combine.begin()));
            set_union(three.begin(), three.end(), four.begin(), four.end(), inserter(combine2, combine2.begin()));
            set_union(combine.begin(), combine.end(), combine2.begin(), combine2.end(), inserter(combine3, combine3.begin()));

        }
        /*THESE BRANCHES ARE USED TO CARRY OUT THE DIFFERENT SET OPERATIONS FOR EVERY TYPE OF MODIFIER COMBO*/
        result = combine3; //The final set which contains the proper set after the operations are finished
    }//If there are four search terms
    return result;  // TODO:  update this.
}

/*Using the previously defined functions, the user gives filename
from the index is built then gives search terms that are printed alongside
the number of unique terms and pages from the index until they hit enter*/
void searchEngine(string filename) {

    int counter;
    int pages = 0;
    string input;
    map<string, set<string> > temp_map;
    set<string> temp_set;
    cout << "Stand by while building index..." << endl;
    counter = buildIndex(filename, temp_map); //Builds the inverted search from file and returns count 
    for(auto c : temp_map){
        pages++;
    }//Loops through the entires 
    cout <<"Indexed " + to_string(counter) + " pages containing " + to_string(pages) + "  unique terms" << endl;
    cout << "Enter query sentence (press enter to quit): ";
    getline(cin, input);

   while(input != ""){
    temp_set = findQueryMatches(temp_map, input);
    cout << "Found " + to_string(temp_set.size()) + " matching pages" << endl;
    for(auto i : temp_set){
        cout << i << endl;
    }//Outputs the links found for each word 
    cout << "Enter query sentence (press enter to quit):";
    getline(cin, input);
   }
   
   cout << "Thank you for searching!" << endl;

}


