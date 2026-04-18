#include <iostream>
#include <vector>
#include <algorithm>
#include <limits> // Додано для очищення буфера cin

using namespace std;

// Структура вузла
struct Node {
    int data;        // Ключ (int)
    char info;       // Символ (char) - для Варіанту 7
    Node* left;
    Node* right;
};

// Прототипи функцій
Node* createNode(int value, char info);
void insert(Node*& root, int value, char info);
void printTree(Node* root, int level, Node* target);
void balanceTree(Node*& root);
Node* findMaxInorder(Node* root);
void deleteNode(Node*& root, int key);
void clearTree(Node*& root);

// Допоміжні функції для балансування
void storeInorder(Node* root, vector<Node*>& nodes);
Node* buildBalancedTree(vector<Node*>& nodes, int start, int end);

int main() {
    Node* root = nullptr;
    int choice, n, val;
    char ch;

    do {
        cout << "\n--- BINARY SEARCH TREE MENU ---" << endl;
        cout << "1. Create tree (batch insert)" << endl;
        cout << "2. Display tree structure" << endl;
        cout << "3. Add new element" << endl;
        cout << "4. Balance the tree" << endl;
        cout << "5. Delete element" << endl;
        cout << "6. Task 7: Find LAST element with MAX value" << endl;
        cout << "0. Exit" << endl;
        cout << "Select option: ";

        // Захист від некоректного вводу (літери замість цифр)
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1; // Продовжуємо цикл
            continue;
        }

        switch (choice) {
        case 1:
            cout << "Enter number of elements: "; cin >> n;
            for (int i = 0; i < n; i++) {
                cout << "Enter value (int) and info (char) #" << i + 1 << ": ";
                cin >> val >> ch;
                insert(root, val, ch);
            }
            break;
        case 2:
            if (root == nullptr) cout << "Tree is currently empty." << endl;
            else {
                cout << "\nTree visualization (rotated 90 degrees left):\n";
                printTree(root, 0, nullptr);
            }
            break;
        case 3:
            cout << "Enter value and info: "; cin >> val >> ch;
            insert(root, val, ch);
            break;
        case 4:
            if (root == nullptr) cout << "Nothing to balance." << endl;
            else {
                balanceTree(root);
                cout << "Tree has been successfully balanced." << endl;
            }
            break;
        case 5:
            if (root == nullptr) cout << "Tree is empty." << endl;
            else {
                cout << "Enter value to delete: ";
                if (!(cin >> val)) {
                    cout << "Error: numeric value expected." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                else {
                    deleteNode(root, val);
                    cout << "Operation completed." << endl;
                }
            }
            break;
        case 6: {
            Node* maxNode = findMaxInorder(root);
            if (maxNode) {
                cout << "Last MAX found: [" << maxNode->data << " (" << maxNode->info << ")]" << endl;
                cout << "Visual highlight (marked with '->'):\n";
                printTree(root, 0, maxNode);
            }
            else {
                cout << "Error: The tree is currently empty." << endl;
            }
            break;
        }
        case 0:
            cout << "Exiting program..." << endl;
            break;
        default:
            if (choice != -1) cout << "Invalid choice." << endl;
        }
    } while (choice != 0);

    clearTree(root);
    return 0;
}

// Реалізація функцій
Node* createNode(int value, char info) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->info = info;
    newNode->left = newNode->right = nullptr;
    return newNode;
}

void insert(Node*& root, int value, char info) {
    if (root == nullptr) {
        root = createNode(value, info);
    }
    else if (value < root->data) {
        insert(root->left, value, info);
    }
    else {
        // Для Варіанту 7: однакові ключі йдуть вправо, 
        // щоб останній доданий максимум був найправішим вузлом.
        insert(root->right, value, info);
    }
}

void printTree(Node* root, int level, Node* target) {
    if (root == nullptr) return;
    printTree(root->right, level + 1, target);
    for (int i = 0; i < level; i++) cout << "    ";

    if (root == target) cout << "->[" << root->data << "]" << endl;
    else cout << root->data << endl;

    printTree(root->left, level + 1, target);
}

// Логіка Варіанту 7: в BST максимум — це найправіший вузол
Node* findMaxInorder(Node* root) {
    if (root == nullptr) return nullptr;
    Node* curr = root;
    while (curr->right != nullptr) curr = curr->right;
    return curr;
}

void deleteNode(Node*& root, int key) {
    if (root == nullptr) return;
    if (key < root->data) deleteNode(root->left, key);
    else if (key > root->data) deleteNode(root->right, key);
    else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            root = temp;
        }
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            root = temp;
        }
        else {
            Node* temp = root->right;
            while (temp->left != nullptr) temp = temp->left;
            root->data = temp->data;
            root->info = temp->info;
            deleteNode(root->right, temp->data);
        }
    }
}

// Балансування (алгоритм DSW або через вектор)
void storeInorder(Node* root, vector<Node*>& nodes) {
    if (root == nullptr) return;
    storeInorder(root->left, nodes);
    nodes.push_back(root);
    storeInorder(root->right, nodes);
}

Node* buildBalancedTree(vector<Node*>& nodes, int start, int end) {
    if (start > end) return nullptr;
    int mid = (start + end) / 2;
    Node* node = nodes[mid];
    node->left = buildBalancedTree(nodes, start, mid - 1);
    node->right = buildBalancedTree(nodes, mid + 1, end);
    return node;
}

void balanceTree(Node*& root) {
    vector<Node*> nodes;
    storeInorder(root, nodes);
    root = buildBalancedTree(nodes, 0, nodes.size() - 1);
}

void clearTree(Node*& root) {
    if (root == nullptr) return;
    clearTree(root->left);
    clearTree(root->right);
    delete root;
    root = nullptr;
}