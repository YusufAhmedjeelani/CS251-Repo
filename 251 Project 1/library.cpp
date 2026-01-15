//Yusuf Ahmedjeelani
//CS 251 Project 1 
//Professor Koehler

    /*PROGRAM DESCRIPTION
    A LIBRARY PROGRAM THAT ALLOWS A USER TO ADD TITLES MANUALLY OR FROM A FILE. 
    THE ENTRIES CAN BE DISPLAYED OR SEARCHED FOR. ENTRIES CAN ALSO BE REMOVED OR
    CLEARED COMPLETELY. FINALLY THE USER CAN CHECK FOR TITLES THAT INVALID PROPERTIES,
    PRINT OUT CHECKOUT STATUS OF THE ENTIRE LIBRARY AND OUTPUT A FILE.*/

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cctype>

using namespace std;

// Function prototypes for all the glorious function decomposition
void printMenu();
void add_entry(vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status);
void clear_library(vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status);
void display_library(vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status);
void list_invalid_entries(vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status);
void load_file(string datafile, vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status);
void output_file(string filename, vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status);
void print_checkout_stats(vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status);
void remove_entry(int option, string term,  vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status);
void search_entry(int option, string term, vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status);


int main()
{
    string command;
    vector<string> Titles;
    vector<string> ISBN;
    vector<string> Checkout_Status;

    
    cout << "Welcome to the Library Management System" << endl;
    cout << "----------------------------------------" << endl;

    do 
    {
        // Output the menu and acquire a user selection
        printMenu();
        cout << "Enter a command (case does not matter): ";

        // We use getline for all user input to avoid needing to handle
        // input buffer issues relating to using both >> and getline
        getline(cin, command);
        cout << endl;

        // TODO: Execute non-exit commands
        if(command == "a"||command == "A"){
            add_entry(Titles, ISBN, Checkout_Status);
        }
        else if(command == "c"||command =="C"){
            clear_library(Titles, ISBN, Checkout_Status);
        }
        else if(command == "d" || command == "D"){
            display_library(Titles, ISBN, Checkout_Status);
        }
        else if(command == "i" || command == "I"){
            list_invalid_entries(Titles, ISBN, Checkout_Status);
        }
        else if(command == "l" || command == "L"){
            string datafile; 
            cout << "What database to read from? ";
            getline(cin, datafile);
            cout << endl;
            load_file(datafile, Titles, ISBN, Checkout_Status);

        }
        else if(command == "o" || command == "O"){
            string name;
            cout << "Where should the database output to? ";
            getline(cin, name);
            output_file(name, Titles, ISBN, Checkout_Status);
        }
        else if(command == "p" || command == "P"){
            print_checkout_stats(Titles, ISBN, Checkout_Status);
        }
        else if(command == "r" || command == "R"){
            string option;
            string term;
            cout << "Would you like remove by (1) name or (2) ISBN." << endl;
            cout << "Enter the numeric choice:  " << endl;
            getline(cin, option);
            if(option == "1"){
                cout << "Enter the book name: " << endl;
                getline(cin, term);
                remove_entry(1, term, Titles, ISBN, Checkout_Status);

            }//END OPTION 1 branch
            else if(option == "2"){
                cout << "Enter the book 13-digit ISBN (with dashes): ";
                getline(cin, term);
                remove_entry(2, term, Titles, ISBN, Checkout_Status);

            }//END OPTION 2 branch

            else{cout << "Invalid remove by choice option." << endl;}
        }// END BRANCH
        else if(command == "s" || command == "S"){
            string option;
            string term;
            cout << "Would you like to search by (1) name or (2) ISBN." << endl;
            cout << "Enter the numeric choice:" << endl;
            getline(cin, option);
            if(option == "1"){
                cout << "Enter the book name: " << endl;
                getline(cin, term);
                search_entry(1, term, Titles, ISBN, Checkout_Status);

            }//END OPTION 1 branch
            else if(option == "2"){
                cout << "Enter the book 13-digit ISBN (with dashes): ";
                getline(cin, term);
                search_entry(2, term, Titles, ISBN, Checkout_Status);

            }//END OPTION 2 branch

            else{cout << "Invalid search by choice option." << endl;}
        }//END BRANCH
        else if(command == "x" || command == "X"){ }

        else{ cout << "Unknown command." << endl;}

    } while (!(command == "x" || command == "X"));

    return 0;
}

// Function definitions for all the glorious function decomposition
// Tip: alphabetical order makes it easy to find things if you have
//      a lot of function decomposition.

/// @brief print out the main menu of the management system
void printMenu()
{
    cout << "Library Management Menu" << endl;
    cout << "-----------------------" << endl;
    cout << "A - Add Item To Library" << endl;
    cout << "C - Clear The Library Of All Entries" << endl;
    cout << "D - Display Library Entries" << endl;    
    cout << "I - List Invalid Library Entries" << endl;
    cout << "L - Load Library From File" << endl;    
    cout << "O - Output Library To File" << endl;
    cout << "P - Print Out Checkout Stats" << endl;
    cout << "R - Remove A Library Entry" << endl;      
    cout << "S - Search For A Library Entry" << endl;    
    cout << "X - Exit Program" << endl;
}
// Passes vectors by reference and adds values to them
void add_entry(vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status){
    string temp_title; 
    string temp_ISBN;
    cout << "What is the book title? " << endl;
    getline(cin, temp_title);
    if(temp_title.find(',') != std::string::npos){ //Checks to find commas in the Title string
        cout << "The book title cannot contain commas." << endl;
    }
    else{
    cout << "What is the 13-digit ISBN (with hyphens)? " << endl;
    getline(cin, temp_ISBN);
    Title.push_back(temp_title);
    ISBN.push_back(temp_ISBN);
    Checkout_Status.push_back("0");  
    cout << "The Following Entry Was Added" << endl;
    cout << "-----------------------------" << endl;
    cout << temp_title << " --- ";
    cout << temp_ISBN << " --- ";
    cout << "In Library" << endl;;
    }
}
// Loops through vector to print out information at the vector indexes
void display_library(vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status){
    cout << "Your Current Library" << endl << "--------------------" << endl;
    if(Title.size() == 0){cout << "The library has no books." << endl << endl;}
    else{
    for(int i = 0; i < Title.size(); i++){
        cout << Title.at(i) << " --- ";
        cout << ISBN.at(i) << " --- ";
        if(Checkout_Status.at(i) == "0"){
            cout << "In Library" << endl << endl;
        }
        else if(Checkout_Status.at(i) == "1"){
            cout << "Checked out" << endl << endl;
        }
        else if(Checkout_Status.at(i) == "2"){
            cout << "On Loan" << endl << endl;
        }
        else if(Checkout_Status.at(i) == "3"){
            cout << "Unknown State" << endl << endl;
        }
        else{
            cout << "Invalid State" << endl << endl;
        }
    }//END FOR LOOP
    }
}
//Clears vectors storing library information
void clear_library(vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status){
    Title.clear();
    ISBN.clear();
    Checkout_Status.clear();
    cout << "Your library is now empty." << endl << endl;
}   
//Lists invalid entries for titles that break some rule of checkout status or ISBN # rule
void list_invalid_entries(vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status){
    vector<int> positions; //Indexes of where INVALID entries are in all the reference vectors
    cout << "The Following Library Entries Have Invalid Data" << endl;
    cout << "-----------------------------------------------" << endl;
    if(Title.size() != 0){
    for(int i = 0; i < Checkout_Status.size(); i++){ 
        if(Checkout_Status.at(i) != "0"  && Checkout_Status.at(i) != "1" && Checkout_Status.at(i) != "2" && Checkout_Status.at(i) != "3"){
            positions.push_back(i);}
        
    }// For Loop checks for Checkout Status rules being broken
    for(int i = 0; i < ISBN.size(); i++){
        string temp = ISBN.at(i);
        int check_val = 0;
        if(temp.length() != 17){
            positions.push_back(i);
        }
    }//For Loop checks for entries that are NOT 13 digits long

    for(int i = 0; i < ISBN.size(); i++){
        vector<int> isbn_digits;
        int check_sum = 0;
        int final_val;
       if(ISBN.at(i).size() == 17){ //Only tests the ISBN algorithm on entries with 13 digits
            for(int j = 0; j < ISBN.at(i).size(); j++){
                if(ISBN.at(i).at(j) != '-' && ISBN.at(i).at(j) != ' '){
                    isbn_digits.push_back( (int)ISBN.at(i).at(j)-'0');//Pushes back ISBN digits into vector of int
                }// END BRANCH THAT ADD DIGITS TO ISBN VECTOR

            }// END LOOP THAT LOOPS THRU ISBN STRING
            for(int k = 0; k < isbn_digits.size()-1; k++){ //Loops through first 12 ISBN digits
                if (k % 2 == 0){//Checks for even values
                    check_sum = check_sum + isbn_digits.at(k);
                }
                else{//Checks for odd values
                    check_sum = check_sum + (isbn_digits.at(k) * 3);
                }
            }// END LOOP
            if(check_sum != 0){//Calculates the check sum for the last digit of the ISBN
            final_val = (10 - (check_sum % 10));
            }
            else{
                final_val = 0;
            }
            if(final_val != isbn_digits.at(isbn_digits.size()-1)){
                positions.push_back(i);
            }
       }
    }// For loop checks for entries that fail the ISBN numbering system
    if(positions.size() != 0){ //Checks for any invalid entries in library
        sort(positions.begin(), positions.end()); //Sorts positions from least to greatest
        auto last = unique(positions.begin(), positions.end()); //Shifts all duplicated positions to the back
        positions.erase(last, positions.end()); //Erases all duplicated values leaving a sort vector with no repetion

        for(int i = 0; i < positions.size(); i++){
            cout<<Title.at(positions.at(i)) << " --- " << ISBN.at(positions.at(i)) << " --- ";
            if(Checkout_Status.at(positions.at(i)) == "0"){cout << "In Library" << endl;}
            else if(Checkout_Status.at(positions.at(i)) == "1"){cout << "Checked Out" << endl;}
            else if(Checkout_Status.at(positions.at(i)) == "2"){cout << "On Loan" << endl;}
            else if(Checkout_Status.at(positions.at(i)) == "3"){cout << "Unknown State" << endl;}
            else{cout << "Invalid State" << endl;}
        }// END LOOP
    }// END BRANCH
   else{
        cout << "The library has no invalid entries." << endl;
   }
    }//Branch checks for if library has books in it
    else{
        cout << "The library has no books." << endl;
    }
}
//Loads a file from a string input into the vectors
void load_file(string datafile, vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status){
    ifstream inFS;
    string tempdata;
    string datastring;
    string temp_title;
    string temp_ISBN;
    string temp_status;
    int counter = 0;
    
    inFS.open(datafile);
    if(!inFS.is_open()){
        cout << "Could not find the database file." << endl;
    }
    else{
        while(getline(inFS, datastring)){
            counter++;
            tempdata = datastring;
            size_t pos1 = tempdata.find(","); //Look for first appearance of a comma
            size_t pos2;
            if(pos1 != string::npos){ //IF the first comma is found
                temp_title = tempdata.substr(0, (pos1));
                tempdata.erase(0, (pos1+1));//Erases Title and first comma from string
                pos2 = tempdata.find(","); //Finds the Second comma
                if(pos2 != string::npos){//IF the second comma is found
                temp_ISBN = tempdata.substr(1, (pos2-1));
                tempdata.erase(0, (pos2+1));//Erases the ISBN from the string
                temp_status = tempdata.at(1);//Adds the remaining value as the status
                }//END INNER IF BRANCH
                else{//IF the Title and ISBN exists (1 comma) but no Checkout status
                    temp_ISBN = tempdata.substr(1, (pos2-1));
                    temp_status = "0";
                }//END ELSE BRANCH
    
            }//END OUTER IF BRANCH
            else{// IF there is NO information besides title
                temp_title = tempdata;
                temp_ISBN = "000-0-00-000000-0";
                temp_status = "0";
            }
            Title.push_back(temp_title);
            ISBN.push_back(temp_ISBN);
            Checkout_Status.push_back(temp_status);
        }//END WHILE LOOP 
        cout << "Read in " << counter << " lines from the file." << endl << endl;
    }
    inFS.close(); 
}
//Outputs file to a location of user choice
void output_file(string filename, vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status){
    ofstream outFS;
    string output_data;
    outFS.open(filename);
    for(int i = 0;  i < Title.size(); i++){
        output_data = Title.at(i) + ", " + ISBN.at(i) + ", " + Checkout_Status.at(i);
        outFS << output_data << endl;
    }
    outFS.close();
}
//Prints out the checkout status for all titles in the library
void print_checkout_stats(vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status){
    int total_books = Title.size();
    int in_library = 0;
    int checked_out = 0;
    int on_loan = 0;
    int unknown = 0;
    int other = 0;
    for(string e : Checkout_Status){ //Uses a for each loop for all the checkout stautus of all titles
        if(e == "0"){in_library += 1;}
        else if(e == "1"){checked_out += 1;}
        else if(e == "2"){on_loan += 1;}
        else if(e == "3"){unknown += 1;}
        else{other += 1;}
    }
    cout << "Your Current Library's Stats" << endl;
    cout << "----------------------------" << endl;
    cout << "Total Books: " << total_books << endl;
    cout << "   In Library: " << in_library << endl;
    cout << "   Checked Out: " << checked_out << endl;
    cout << "   On Loan: " << on_loan << endl;
    cout << "   Unknown: " << unknown << endl;
    cout << "   Other: " << other << endl;
}
//Conducts either a title or ISBN search to find a specific book entry
void search_entry(int option, string term, vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status){
    cout << "The Following Are Your Search Results" << endl;
    cout << "-------------------------------------" << endl;
    if(option == 1){
        int index = -1; //Initialize value to not found

        for(int i = Title.size() - 1; i >= 0; i--){
            if(Title.at(i) == term){
                index = i;
                break;
            }// Finds the most recent instance of the search term
        }// 
        if(index != -1){//If the search term is found 
            cout << Title.at(index) << " --- " << ISBN.at(index) << " --- ";
            if(Checkout_Status.at(index) == "0"){cout << "In Library" << endl;}
            else if(Checkout_Status.at(index) == "1"){cout << "Checked Out" << endl;}
            else if(Checkout_Status.at(index) == "2"){cout << "On Loan" << endl;}
            else if(Checkout_Status.at(index) == "3"){cout << "Unknown State" << endl;}
            else{cout << "Invalid State" << endl;}
        }// END BRANCH
        else{cout << "No matching entry found in the library." << endl;}
       
    }// Branch for book title search

    if(option == 2){
        int index = -1; //Initialize value to not found

        for(int i = ISBN.size() - 1; i >= 0; i--){
            if(ISBN.at(i) == term){
                index = i;
                break;
            }// Finds the most recent instance of the search term
        }// Finds the most recent instance of the ISBN search term
        if(index != -1){//If the ISBN is found
            cout << Title.at(index) << " --- " << ISBN.at(index) << " --- ";
            if(Checkout_Status.at(index) == "0"){cout << "In Library" << endl;}
            else if(Checkout_Status.at(index) == "1"){cout << "Checked Out" << endl;}
            else if(Checkout_Status.at(index) == "2"){cout << "On Loan" << endl;}
            else if(Checkout_Status.at(index) == "3"){cout << "Unknown State" << endl;}
            else{cout << "Invalid State" << endl;}
        }// END BRANCH
        else{cout << "No matching entry found in the library." << endl;}
    }// Branch for ISBN search
}
//Searches for an ISBN or Title and removes it
void remove_entry(int option, string term,  vector<string>& Title, vector<string>& ISBN, vector<string>& Checkout_Status){
    cout << "The Following Entry Was Removed From The Library" << endl;
    cout << "------------------------------------------------" << endl;
    if(option == 1){
        int index = -1;
        for(int i = Title.size() - 1; i >= 0; i--){
            if(Title.at(i) == term){
                index = i;
                break;
            }
        }// Finds the most recent instance of the search term
            if(index != -1){//If the search is found
            cout << Title.at(index) << " --- " << ISBN.at(index) << " --- ";
            if(Checkout_Status.at(index) == "0"){cout << "In Library" << endl;}
            else if(Checkout_Status.at(index) == "1"){cout << "Checked Out" << endl;}
            else if(Checkout_Status.at(index) == "2"){cout << "On Loan" << endl;}
            else if(Checkout_Status.at(index) == "3"){cout << "Unknown State" << endl;}
            else{cout << "Invalid State" << endl;}
            Title.erase(Title.begin() + index);
            ISBN.erase(ISBN.begin() + index);
            Checkout_Status.erase(Checkout_Status.begin() + index);
            }

            else{cout << "No matching entry found in the library." << endl;}
    }// Branch for removing by Book Title 

    else if(option == 2){
        int index = -1;
        for(int i = ISBN.size() - 1; i >= 0; i--){
            if(ISBN.at(i) == term){
                index = i;
                break;
            }
        }// Finds the most recent instance of the search term
            if(index != -1){//If the ISBN is found
            cout << Title.at(index) << " --- " << ISBN.at(index) << " --- ";
            if(Checkout_Status.at(index) == "0"){cout << "In Library" << endl;}
            else if(Checkout_Status.at(index) == "1"){cout << "Checked Out" << endl;}
            else if(Checkout_Status.at(index) == "2"){cout << "On Loan" << endl;}
            else if(Checkout_Status.at(index) == "3"){cout << "Unknown State" << endl;}
            else{cout << "Invalid State" << endl;}
            Title.erase(Title.begin() + index);
            ISBN.erase(ISBN.begin() + index);
            Checkout_Status.erase(Checkout_Status.begin() + index);
        }
        else{cout << "No matching entry found in the library." << endl;}
    }// Branch for removing by ISBN

}// END FUNCTION
