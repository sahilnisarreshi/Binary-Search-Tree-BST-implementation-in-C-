#include<iostream>
using namespace std;
class Node{
    public:
    int val;
    Node* left;
    Node* right;

        Node(int val ){
            this->val=val;
            left=right=NULL;
        }
};

Node* insert(Node* root,int  val ){
    if(root==NULL){
        return new Node(val);
    }
        if(root->val>val){
            root->left=insert(root->left, val);
        }else{
            root->right=insert(root->right,val);
        }
        return root;
}
    void inorder(Node* root){
        if(root==NULL) return;
        inorder(root->left);
        cout<<root->val<<" ";
        inorder(root->right);
    }
    // get element
    bool get(Node* root,int val){
        if (root==NULL) return false;
        if(root->val == val) return true;
        if(root->val>val){
            return get(root->left,val);
        }
        else{
            return get(root->right,val);
        }
        return false;
    }
    // inorder predecessor
    Node* inpred(Node* root){
        Node* pred = root->left;
        while(pred->right!=NULL){
            pred = pred->right;
        }
        return pred;
    }

    // delete node 
    Node* deletenode(Node* root,int val){
        if(root==NULL) return NULL;

        if(root->val ==val){
            // case 1 node is leaf node 
            if(root->left==NULL && root->right == NULL) return NULL;
            // CASE 2  node with 1 child
            if(root->left==NULL || root->right==NULL){
                if(root->left!=NULL) return root->left;
                else return root->right;
            }
            // case 3 node with 2 childs
            if(root->left!=NULL && root->right != NULL){
                Node* pred = inpred(root);
                root->val = pred->val;
                root->left = deletenode(root->left,pred->val);
            }
        }
        else if(root->val>val){
            root->left = deletenode(root->left,val);
        }
        else{
            root->right = deletenode(root->right,val);
        }
    }

Node* build(){
    Node* root=NULL;
    int n;
    int val;
    cout<<"Enter number of nodes ";
    cin>>n;

    for(int i=1;i<=n;i++){
        cin>>val;
        root=insert(root,val);
    }
    return root;
};
int main(){
    Node* root = build();
    inorder(root);
    cout<<endl;
    cout<<get(root,20);
    cout<<endl;
    deletenode(root,20);
    inorder(root);
}