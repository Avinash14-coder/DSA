#include <iostream>
using namespace std;

struct node{
    int data;
     int height;
    node* left;
    node* right;
   

};

int h(node* n){
    return  n ? n->height : 0;
}

node * create(int key){
    return  new node{key,1,NULL,NULL};
}

int balance(node* n){
    return n?   h(n->left)-h(n->right):0;
}

node * rightRotate(node* y){
     node * x=y->left;
     y->left=x->right;
     x->right=y;

     y->height=1+ max(h(y->left),h(y->right));
    x->height=1+ max(h(x->left),h(x->right));

    return x;
}

node * leftRotate(node* x){
    node* y=x->right;
    x->right=y->left;
    y->left=x;
     y->height=1+ max(h(y->left),h(y->right));
    x->height=1+ max(h(x->left),h(x->right));

    return y;
}
node * insert(node * root,int key){
    if(!root)  return create(key);  

    if(key<root->data){
        root->left=insert(root->left,key);
    }
    else if(key>root->data){
        root->right=insert(root->right,key);
    }else{
        return root;
    }
    root->height=1+max(h(root->left),h(root->right));
    int bf=balance(root);

    if(bf>1&& key<root->left->data){
          return rightRotate(root);

    }else if(bf<-1&&key >root->right->data){
        return leftRotate(root);

    }else if(bf >1 && key >root->left->data){
         root->left=leftRotate(root);
         return rightRotate(root);
    }else if(bf<-1 && key < root->right->data){
        root->right=rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void display(node* root){
    if(!root) return ;
    display(root->left);
    cout<<" "<<root->data;
    display(root->right);

}

int main(){
    node * root=NULL;

    root=insert(root,10);
    root=insert(root,2);
    root=insert(root,38);
    root=insert(root,7);
    root=insert(root,29);

    cout<<" "<<endl;
    display(root);

}
