#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main(){
    vector<int> v;
    vector<int> used_int;
    int temp;
    int nums;

    cout << "Enter sum val:" << endl;
    cin >> temp;


    for(int i = 0; i < 5; i++){
        cout <<" Enter nums for vector:" << endl;
        cin >> nums;
        v.push_back(nums);
    }
    for(int i = 0; i < 5; i++){
        int temp_num = v.at(i);
    
        for(int j = i+1; j < 5; j++){
            if(temp_num + v.at(j) == temp && i != j){
                cout << "TRUE for " << temp_num << " and " << v.at(j) << endl;
                used_int.push_back(temp_num);
                used_int.push_back(v.at(j));
            }
        }
    }






    return 0;
}