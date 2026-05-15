#include<iostream>
#include<queue>
using namespace std;
struct Node{
    char data;
    Node* left;
    Node* right;
};
void LevelOrder(Node* root){
    if(root==NULL) return;
    queue<Node*> q;
    q.push(root);
    while(!q.empty()){
        Node* temp=q.front();
        cout<<temp->data<<" ";
        q.pop();
        if(temp->left!=NULL) q.push(temp->left);
        if(temp->right!=NULL) q.push(temp->right);
    }
}
void insert(Node* &root,char data){
    if(root==NULL){
        root=new Node();
        root->data=data;
        root->left=NULL;
        root->right=NULL;
    }
    else if(data<root->data) insert(root->left,data);
    else insert(root->right,data);
}

int main()
{
    Node* root=NULL;

    insert(root,'F');
    insert(root,'D');   
    insert(root,'J');
    insert(root,'B');
    insert(root,'E');
    insert(root,'G');
    insert(root,'K');
    insert(root,'A');
    insert(root,'C');
    insert(root,'I');
    insert(root,'H');

    cout<<"Level Order Traversal: ";
    LevelOrder(root);
    return 0;
}