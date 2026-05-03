#include <iostream>
using namespace std;

template<class T>
class Tree {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;
        Node(const T& value) : data{value}, left{nullptr}, right{nullptr} {}
    };
    Node* root;
    //Assistant methods for recursion
    Node* insert_assistant(Node* node, const T& value) {
        if (!node) return new Node(value);
        if (value < node->data) node->left = insert_assistant(node->left, value);
        else if (value > node->data) node->right = insert_assistant(node->right, value);
        return node;
    }
    void inorder_assistant(Node* node) const {
        if (!node) return;
        inorder_assistant(node->left);
        cout << node->data << " ";
        inorder_assistant(node->right);
    }
    void preorder_assistant(Node* node) const {
        if (!node) return;
        inorder_assistant(node->right);
        cout << node->data << " ";
        inorder_assistant(node->left);
    }
    void clear_assistant(Node* node) {
        if (!node) return;
        clear_assistant(node->left);
        clear_assistant(node->right);
        delete node;
    }
    bool search_assistant(Node* node, const T& value) const {
        if (!node) return false;
        if (value == node->data) return true;
        if (value < node->data) return search_assistant(node->left, value);
        else return search_assistant(node->right, value);
    }
    int height_assistant(Node* root) const {
        if (!root) return 0;
        int l = height_assistant(root->left);
        int r = height_assistant(root->right);
        return 1 + (l > r ? l : r);
    }
    Node* find_min(Node* node) const {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }
    Node* remove_assistant(Node* node, const T& value) {
        if (!node) return nullptr;
        if (value < node->data) node->left = remove_assistant(node->left, value);
        else if (value > node->data) node->right = remove_assistant(node->right, value);
        else {
            if (!node->left) {
                Node* temp = node->right;
                delete node;
                return temp;
            }
            else if (!node->right) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            //2 childs
            Node* temp = find_min(node->right);
            node->data = temp->data;
            node->data = remove(node->right, temp->data);
        }
    }
    Node* lca_assistant(Node* node, const T& a, const T& b) {
        if (!node) return nullptr;
        if (node->data > a && node->data > b) return lca_assistant(node->left, a, b);
        if (node->data < a && node->data < b) return lca_assistant(node->right, a, b);
        return node;
    }
public:
    Tree() : root{nullptr} {}
    ~Tree() {
        clear_assistant(root);
    }
    void insert(const T& value) {
        root = insert_assistant(root, value);
    }
    void inorder() {
        inorder_assistant(root);
    }
    void preorder() {
        preorder_assistant(root);
    }
    bool search(const T& value) {
        return search_assistant(root, value);
    }
    int height() {
        return height_assistant(root);
    }
    void remove(const T& value) {
        root = remove_assistant(root, value);
    }
    T lca(const T& a, const T& b) {
        Node* result = lca_assistant(root, a, b);
        if (!result) cout << ("LCA not found");
        return result->data;
    }
};

int main()
{
    Tree<int> tree;
    tree.insert(8);
    tree.insert(10);
    tree.insert(3);
    tree.insert(5);
    tree.insert(15);
    tree.insert(12);
    tree.inorder();
    cout << endl;
    cout << "Search 5 == " << tree.search(5) << endl;
    cout << "Height = " << tree.height() << endl;
    cout << "LCA(5, 12) = " << tree.lca(5, 12) << endl;
    return 0;
}