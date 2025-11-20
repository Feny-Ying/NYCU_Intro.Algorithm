#include <iostream>
#include <string>
#include <random>
#include <utility>

using namespace std;

struct Node {
    char value;
    int pri, size;
    Node* left, * right;

    Node(char v) : value(v), pri(rand()), size(1), left(nullptr), right(nullptr) {}
};


int getsize(Node* node) 
{
    return node ? node->size : 0;
}


void updatesize(Node* node) 
{
    if (node) node->size = 1 + getsize(node->left) + getsize(node->right);
}


void split(Node* node,int key,Node*& left, Node*& right,int count=0)
{
    if(node == nullptr)
    {
        left = nullptr;
        right=nullptr;
        return;
    }
    int nowcount = count+getsize(node->left)+1;
    if(key<nowcount)
    {
        split(node->left,key,left,node->left,count);
        right = node;
    }
    else
    {
        split(node->right,key,node->right,right,nowcount);
        left = node;
    }

    updatesize(node);
    
}


Node* merge(Node* left, Node* right) 
{
    if (!left || !right) return left ? left : right;

    if (left->pri > right->pri) 
    {
        left->right = merge(left->right, right);
        updatesize(left);
        return left;
    }
    else 
    {
        right->left = merge(left, right->left);
        updatesize(right);
        return right;
    }
}


Node* insert(Node* root, char value) 
{
    return merge(root, new Node(value));
}


void inorder(Node* node) 
{
    if (!node) return;
    inorder(node->left);
    cout << node->value;
    inorder(node->right);
}


Node* cap(Node* root, int a, int b) 
{
    Node* left, * mid, * right;
    split(root, a - 1, left, mid); 
    split(mid, b - a + 1, mid, right); 
    
    return merge(merge(left, right), mid);
}

int main() {
    int n, m;
    cin >> n >> m;

    string s;
    cin >> s;

    
    Node* root = nullptr;
    for (char c : s) 
    {
        root = insert(root, c);
    }

    
    for (int i = 0; i < m; ++i) 
    {
        int a, b;
        cin >> a >> b;
        root = cap(root, a, b);
    }

     
    inorder(root);
    cout << endl;

    return 0;
}