#include<iostream>
using namespace std;

struct Node{
    int data;
    Node* prev=nullptr;
    Node* next=nullptr;

    Node(int val):data(val);
}


int main(){
    cout<<"Hello Custom Double linked list!!"
    return 0;
}