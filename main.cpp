#include<iostream>
using namespace std;

struct Node{
    int data;
    Node* prev=nullptr;
    Node* next=nullptr;

    Node(int val):data(val);
}
typedef struct Node node;

class Doublylinkedlist
{
    private:
    node* head;
    node* tail;
    public:
    //constructor
    Doublylinkedlist(){
        head=nullptr;
        tail=nullptr;
    }

    //destructor
    ~Doublylinkedlist(){
        node* current=head;
        while(current!=nullptr){
            node* next_node=current->next;
            delete current;
            current=next_node;
        }
        head=nullptr;
        tail=nullptr;
    }
};

int main(){
    cout<<"Hello Custom Double linked list!!"
    return 0;
}