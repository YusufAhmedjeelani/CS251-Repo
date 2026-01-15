using namespace std;
#include <iostream>

def test_function(int og){
    int new_val = 10;
    new_val += og;
    return new_val;
}

int main(){
    int test;
    cout<<"Enter a # value" << endl;
    cin >> test;
    int out;
    out = test_function(test);
    cout << "New value is " << out;

    return 0;
}