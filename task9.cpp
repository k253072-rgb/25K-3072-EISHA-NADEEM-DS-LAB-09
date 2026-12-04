
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int val) {
        data = val;
        left = right = NULL;
        height = 1;
    }
};

class AVL {
public:

    int height(Node* root) {
        if (root == NULL)
            return 0;
        return root->height;
    }

    int BF(Node* root) {
        if (root == NULL)
            return 0;

        return height(root->left) - height(root->right);
    }

    int max(int a, int b) {
        return (a > b) ? a : b;
    }

    void update(Node* root) {
        root->height = 1 + max(height(root->left), height(root->right));
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        update(y);
        update(x);

        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        update(x);
        update(y);

        return y;
    }

    Node* insert(Node* root, int key) {

        if (root == NULL)
            return new Node(key);

        if (key < root->data)
            root->left = insert(root->left, key);

        else if (key > root->data)
            root->right = insert(root->right, key);

        else
            return root;

        update(root);

        int bf = BF(root);

        if (bf > 1 && key < root->left->data)
            return rightRotate(root);

        if (bf < -1 && key > root->right->data)
            return leftRotate(root);

        if (bf > 1 && key > root->left->data) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        if (bf < -1 && key < root->right->data) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    Node* search(Node* root, int key) {

        if (root == NULL || root->data == key)
            return root;

        if (key < root->data)
            return search(root->left, key);

        return search(root->right, key);
    }

    Node* getSuccessor(Node* root) {

        Node* curr = root->right;

        while (curr->left != NULL)
            curr = curr->left;

        return curr;
    }

    Node* deleteNode(Node* root, int key) {

        if (root == NULL)
            return root;

        if (key < root->data)
            root->left = deleteNode(root->left, key);

        else if (key > root->data)
            root->right = deleteNode(root->right, key);

        else {

            if (root->left == NULL || root->right == NULL) {

                Node* temp = (root->left != NULL) ? root->left : root->right;

                delete root;
                return temp;
            }

            Node* succ = getSuccessor(root);
            root->data = succ->data;
            root->right = deleteNode(root->right, succ->data);
        }

        if (root == NULL)
            return root;

        update(root);

        int bf = BF(root);

        if (bf > 1 && BF(root->left) >= 0)
            return rightRotate(root);

        if (bf > 1 && BF(root->left) < 0) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        if (bf < -1 && BF(root->right) <= 0)
            return leftRotate(root);

        if (bf < -1 && BF(root->right) > 0) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    // Find a leaf greater than 60
    int findGreaterLeaf(Node* root) {

        if (root == NULL)
            return -1;

        int val = findGreaterLeaf(root->left);

        if (val != -1)
            return val;

        if (root->data > 60 &&
            root->left == NULL &&
            root->right == NULL) {
            return root->data;
        }

        return findGreaterLeaf(root->right);
    }

    // Delete all leaf nodes greater than 60
    Node* deleteGreaterLeaves(Node* root) {

        int key;

        while ((key = findGreaterLeaf(root)) != -1) {

            cout << "Deleting leaf: " << key << endl;

            root = deleteNode(root, key);
        }

        return root;
    }

    //return leaves in ascending order without modifying tree
    void getLeaves(Node* root, int arr[], int& count) {

        if (root == NULL)
            return;

        getLeaves(root->left, arr, count);

        if (root->left == NULL && root->right == NULL) {
            arr[count++] = root->data;
        }

        getLeaves(root->right, arr, count);
    }

    void inorder(Node* root) {

        if (root == NULL)
            return;

        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }

    void levelOrder(Node* root) {

        if (root == NULL)
            return;

        Node* q[100];
        int front = 0, rear = 0;

        q[rear++] = root;

        while (front < rear) {

            Node* curr = q[front++];

            cout << curr->data << " ";

            if (curr->left != NULL)
                q[rear++] = curr->left;

            if (curr->right != NULL)
                q[rear++] = curr->right;
        }
    }
};

int main() {

    AVL tree;
    Node* root = NULL;

    int arr[] = {40, 20, 60, 10, 30, 50, 70, 25, 35};

    for (int i = 0; i < 9; i++) {
        root = tree.insert(root, arr[i]);
    }

    int searchArr[] = {25, 55, 70};

    cout << "SEARCH RESULTS\n";

    for (int i = 0; i < 3; i++) {

        if (tree.search(root, searchArr[i]) != NULL)
            cout << searchArr[i] << " Found\n";
        else
            cout << searchArr[i] << " Not Found\n";
    }

    cout << "\nDeleting root: " << root->data << endl;

    int rootValue = root->data;

    root = tree.deleteNode(root, rootValue);

    int newValues[] = {15, 5, 65, 75, 80};

    for (int i = 0; i < 5; i++) {
        root = tree.insert(root, newValues[i]);
    }

    cout << "\nDeleting leaves greater than 60\n";

    root = tree.deleteGreaterLeaves(root);

    cout << "\nFINAL INORDER: ";
    tree.inorder(root);

    cout << "\nFINAL LEVEL ORDER: ";
    tree.levelOrder(root);

    cout << "\nFINAL HEIGHT: " << tree.height(root);

    int leaves[100];
    int count = 0;

    tree.getLeaves(root, leaves, count);

    cout << "\nLEAF NODES IN ASCENDING ORDER: ";

    for (int i = 0; i < count; i++) {
        cout << leaves[i] << " ";
    }

    return 0;
}
