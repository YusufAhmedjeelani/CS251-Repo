

//Test
#include <iostream>
#include <vector>
#include <map>
#include <string>


using namespace std;

class BST{
    private:
        struct NODE{
            int val;
            NODE* rChild;
            NODE* lChild;
        };
    int size;

    public:
    NODE* Root;
    BST(){ Root = nullptr; size = 0;}

    bool search(NODE* Root,int key);
    void insert(int val);
};


void BST::insert(int val){
    if(Root == nullptr){
        Root = new NODE;
        Root->val = val;
        size++;
        cout << "There is a root node now" << endl << "Val is " << Root->val << endl;

    }
    else{
        NODE* prev = nullptr;
        NODE* curr = Root;
        while(curr != nullptr){
            if(val == curr->val){
                cout << "Already in tree" << endl;
                return;
            }
            else if(val < curr->val){
                prev = curr;
                curr = curr->lChild;
            }
            else{
                prev = curr;
                curr = curr->rChild;
            }   
        }

        NODE* addN = new NODE;
        addN->val = val;
        addN->lChild = nullptr;
        addN->rChild = nullptr;
        if(val < prev->val){
            prev->lChild = addN;
        }
        else if(val > prev->val){
            prev->rChild = addN;
        }
        else{
            cout << "Attemped to enter a duplicate";
        }
        
    }


}
bool BST::search(NODE* Root, int key){
    NODE* cur = Root;
    if(cur == nullptr){
        return false;
    }
    else{
        if(key == cur->val){
            return true;
        }
        else if(key < cur->val){
            return search(cur->lChild, key);
        }
        else{
            return search(cur->rChild, key);
        }
    }
}

int main(){

    BST temp;
    temp.insert(3);
    temp.insert(5);
    temp.insert(9);
    temp.insert(5);
   

    




    

    



    return 0;
}