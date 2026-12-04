#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* left;
    Node* right;
};

Node* createNode(int value)
{
    Node* newNode = new Node;

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

Node* insert(Node* root, int value)
{
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else
        root->right = insert(root->right, value);

    return root;
}

int height(Node* root)
{
    if (root == NULL)
        return 0;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    if (leftHeight > rightHeight)
        return leftHeight + 1;

    return rightHeight + 1;
}

int balanceFactor(Node* root)
{
    if (root == NULL)
        return 0;

    return height(root->left) - height(root->right);
}

Node* rightRotate(Node* y)
{
    Node* x = y->left;
    Node* temp = x->right;

    x->right = y;
    y->left = temp;

    return x;
}

Node* leftRotate(Node* x)
{
    Node* y = x->right;
    Node* temp = y->left;

    y->left = x;
    x->right = temp;

    return y;
}

Node* convertToAVL(Node* root)
{
    if (root == NULL)
        return NULL;

    // First balance left and right subtrees
    root->left = convertToAVL(root->left);
    root->right = convertToAVL(root->right);

    int bf = balanceFactor(root);

    if (bf > 1)
    {
        // Left Right case
        if (balanceFactor(root->left) < 0)
            root->left = leftRotate(root->left);

        // Left Left case
        return rightRotate(root);
    }

    if (bf < -1)
    {
        // Right Left case
        if (balanceFactor(root->right) > 0)
            root->right = rightRotate(root->right);

        // Right Right case
        return leftRotate(root);
    }

    return root;
}

void inorder(Node* root)
{
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void displayBalance(Node* root)
{
    if (root == NULL)
        return;

    displayBalance(root->left);

    cout << "Node: " << root->data << " Balance Factor: " << balanceFactor(root) << endl;

    displayBalance(root->right);
}

int countNodes(Node* root)
{
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Verify all balance factors
bool isAVL(Node* root)
{
    if (root == NULL)
        return true;

    int bf = balanceFactor(root);

    if (bf < -1 || bf > 1)
        return false;

    return isAVL(root->left) && isAVL(root->right);
}

int main()
{
    Node* root = NULL;

    int values[] = {100, 90, 80, 70, 60, 50, 40, 30, 20, 10};

    for (int i = 0; i < 10; i++)
    {
        root = insert(root, values[i]);
    }

    cout << "Original BST Inorder: ";
    inorder(root);
    cout << endl;

    cout << "\nOriginal BST Height: " << height(root) << endl;

    cout << "\nOriginal Balance Factors:" << endl;
    displayBalance(root);

    int originalCount = countNodes(root);

    root = convertToAVL(root);

    cout << "\nFinal AVL Tree Inorder: ";
    inorder(root);
    cout << endl;

    cout << "\nFinal Height: " << height(root) << endl;

    cout << "\nFinal Inorder Traversal:" << endl;
    inorder(root);

    cout << "\nFinal Balance Factors:" << endl;
    displayBalance(root);

    cout << "\nIs AVL Tree? ";

    if (isAVL(root))
        cout << "Yes";
    else
        cout << "No";

    cout << "\nOriginal Nodes: " << originalCount;
    cout << "\nFinal Nodes: " << countNodes(root);

    return 0;
}
