#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <set>
#include <string>
using namespace std;

class Node{
    public:
        int value;
        Node* next;
};

int main(){
    Node head;
    head.value = 0;

    Node node1;
    node1.value = 1;

    Node node2;
    node2.value = 2;

    Node node3;
    node3.value = 3;
    
    Node node4;
    node4.value = 4;

    Node node5;
    node5.value = 5;

    head.next = &node1;
    node1.next = &node2;
    node2.next = &node3;
    node3.next = &node4;
    node4.next = &node5;
    node5.next = NULL;

    Node* left;
    Node* middle;
    Node* right;
    Node* restofnode;
//1 2 3 4 
    Node* curr = &head;
    //2 3 4 becomes 4 3 2
    while(curr != NULL){
        /*
        cout << "TEST VA" << curr->value << endl;
        curr = curr->next;*/ //Test the linked list
        if(curr->value == 1){
            left = curr->next;
            middle = curr->next->next;
            right = curr->next->next->next;
            restofnode = right->next;
            curr->next = right;

        }

    }


    return 0;
}