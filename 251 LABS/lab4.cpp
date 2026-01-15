#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <set>
#include <string>
using namespace std;

int main(){
int dataval1;
int dataval2;
set<int> data1;
data1.insert(1);
data1.insert(4);
data1.insert(7);
data1.insert(8);
set<int> data2;
data2.insert(2);
data2.insert(3);
data2.insert(5);
data2.insert(8);
set<int> combined;


set_difference(data1.begin(), data1.end(), data2.begin(), data2.end(), inserter(combined, combined.begin()));
set_difference(data2.begin(), data2.end(), data1.begin(), data1.end(), inserter(combined, combined.begin()));
for(auto e : combined){
    cout << e << " ";
}



}