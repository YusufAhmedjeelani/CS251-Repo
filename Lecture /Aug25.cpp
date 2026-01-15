#include <iostream>
#include <string>
#include <vector>

using namespace std;


void test_function(string name){
    
    cout << "Hello " << name << endl;


}

struct testS{
    int age;
    string job;
};

int main(){
    string testN;
    cout << "Name: ";
    cin >> testN;
    test_function(testN);
    testS person;
    cout << "Enter age";
    cin >> person.age;
    cout << "Enter job";
    cin >> person.job;

    cout << testN + " is " + to_string(person.age) + " years old and is a " + person.job << endl;



    return 0;
}
