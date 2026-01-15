#include <algorithm>
#include <set>
#include <vector>
#include <map>
#include <string>
#include <iostream>
#include <list>

using namespace std;

struct Node{
    int val;
    Node *next;
    Node *prev;

};

// 1 2 1 3 1 
int main(){
    list <int> vals;
    Node* head = new Node;
    Node* node1 = new Node;
    Node* node2 = new Node;
    Node* node3 = new Node;
    Node* node4 = new Node;
    Node* node5 = new Node;
    head->val = 0;
    node1->val =  1;
    node2->val =  2;
    node3->val =  1;
    node4->val =  4;
    node5->val =  1;
    head->next = node1;
    node1->next = node2;
    node2->next = node3;
    node3->next = node4;
    node4->next = node5;
    node5->next = nullptr;

    head->prev = nullptr;
    node1->prev = head;
    node2->prev = node1;
    node3->prev = node2;
    node4->prev = node3;
    node5->prev = node4;

    Node *curr = head;
    cout << "DEFAULT LIST" << endl;
    while(curr!= nullptr){
        cout << "OUR CURR VAL " << curr->val << endl;
        vals.push_back(curr->val);
        curr = curr->next;
    }

    cout << "Our list has" << endl;
    vals.sort();
    vals.unique();
    for(auto i : vals){
        cout << "List has " << i << endl;
    }

    Node *newCurr = new Node;
    Node *newHead =  newCurr;
    for(auto i : vals){
        Node* newNext = new Node;
        newCurr->val = i;
        newCurr->next =  newNext;
        newCurr =  newCurr->next;

        
    }
    newCurr->next = nullptr;
    cout<< "OUR NEW LIST " << endl;
    Node *newCurr2 = newHead;
    while(newCurr2!= nullptr){
        cout << "OUR CURR VAL " << newCurr2->val << endl;
        newCurr2 = newCurr2->next;
    }
    


    return 0;
}