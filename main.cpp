#include <iostream>
#include <string>
#include <cctype>
#include <fstream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

enum Color { RED, BLACK };

struct RBNode {
    int data;
    Color color;
    RBNode* left;
    RBNode* right;
    RBNode* parent;
    RBNode(int val) : data(val), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
};

struct StackNode {
    RBNode* data;
    StackNode* next;
    StackNode(RBNode* node) : data(node), next(nullptr) {}
};

class Stack {
private:
    StackNode* head;

public:
    Stack() : head(nullptr) {}

    void push(RBNode* node) {
        StackNode* newNode = new StackNode(node);
        newNode->next = head;
        head = newNode;
    }

    RBNode* pop() {
        if (isEmpty()) {
            return nullptr;
        }
        StackNode* temp = head;
        RBNode* nodeData = temp->data;
        head = head->next;
        delete temp;
        return nodeData;
    }

    RBNode* peek() {
        if (isEmpty()) {
            return nullptr;
        }
        return head->data;
    }

    bool isEmpty() const {
        return head == nullptr;
    }
};

struct QueueNode {
    RBNode* data;
    QueueNode* next;
    QueueNode(RBNode* node) : data(node), next(nullptr) {}
};

class Queue {
private:
    QueueNode* front;
    QueueNode* rear;

public:
    Queue() : front(nullptr), rear(nullptr) {}

    void push(RBNode* node) {
        QueueNode* newNode = new QueueNode(node);
        if (rear == nullptr) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    RBNode* pop() {
        if (isEmpty()) return nullptr;

        QueueNode* temp = front;
        RBNode* node = temp->data;
        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;
        return node;
    }

    bool isEmpty() {
        return front == nullptr;
    }
};

class RBTree {
private:
    RBNode* root;
    void rotateLeft(RBNode* currentNode) {
        RBNode* rightChild = currentNode->right;
        currentNode->right = rightChild->left;

        if (rightChild->left != nullptr)
            rightChild->left->parent = currentNode;

        rightChild->parent = currentNode->parent;

        if (currentNode->parent == nullptr)
            root = rightChild;
        else if (currentNode == currentNode->parent->left)
            currentNode->parent->left = rightChild;
        else
            currentNode->parent->right = rightChild;

        rightChild->left = currentNode;
        currentNode->parent = rightChild;
    }

    void rotateRight(RBNode* currentNode) {
        RBNode* leftChild = currentNode->left;
        currentNode->left = leftChild->right;

        if (leftChild->right != nullptr)
            leftChild->right->parent = currentNode;

        leftChild->parent = currentNode->parent;

        if (currentNode->parent == nullptr)
            root = leftChild;
        else if (currentNode == currentNode->parent->right)
            currentNode->parent->right = leftChild;
        else
            currentNode->parent->left = leftChild;

        leftChild->right = currentNode;
        currentNode->parent = leftChild;
    }

    void insertBalance(RBNode* node) {
        while (node != root && node->parent->color == RED) {
            RBNode* parent = node->parent;
            RBNode* grandparent = parent->parent;

            if (parent == grandparent->left) {
                RBNode* uncle = grandparent->right;

                if (uncle != nullptr && uncle->color == RED) {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    node = grandparent;
                } else {
                    if (node == parent->right) {
                        node = parent;
                        rotateLeft(node);
                        parent = node->parent;
                        grandparent = parent->parent;
                    }
                    parent->color = BLACK;
                    grandparent->color = RED;
                    rotateRight(grandparent);
                }
            } else {
                RBNode* uncle = grandparent->left;

                if (uncle != nullptr && uncle->color == RED) {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    node = grandparent;
                } else {
                    if (node == parent->left) {
                        node = parent;
                        rotateRight(node);
                        parent = node->parent;
                        grandparent = parent->parent;
                    }
                    parent->color = BLACK;
                    grandparent->color = RED;
                    rotateLeft(grandparent);
                }
            }
        }
        root->color = BLACK;
    }

    void deleteNode(RBNode* nodeToDelete) {
        if (nodeToDelete == nullptr) {
            return;
        }
        RBNode* replacer = nodeToDelete;
        RBNode* child = nullptr;
        RBNode* parentOfChild = nullptr;
        Color originalColor = replacer->color;

        if (nodeToDelete->left == nullptr) {
            child = nodeToDelete->right;
            parentOfChild = nodeToDelete->parent;

            if (nodeToDelete->parent == nullptr) {
                root = child;
            } else if (nodeToDelete == nodeToDelete->parent->left) {
                nodeToDelete->parent->left = child;
            } else {
                nodeToDelete->parent->right = child;
            }

            if (child != nullptr) {
                child->parent = nodeToDelete->parent;
            }
        } else if (nodeToDelete->right == nullptr) {
            child = nodeToDelete->left;
            parentOfChild = nodeToDelete->parent;

            if (nodeToDelete->parent == nullptr) {
                root = child;
            } else if (nodeToDelete == nodeToDelete->parent->left) {
                nodeToDelete->parent->left = child;
            } else {
                nodeToDelete->parent->right = child;
            }

            if (child != nullptr) {
                child->parent = nodeToDelete->parent;
            }
        } else {
            replacer = nodeToDelete->left;
            while (replacer->right != nullptr) {
                replacer = replacer->right;
            }

            originalColor = replacer->color;
            child = replacer->left;

            if (replacer->parent == nodeToDelete) {
                parentOfChild = replacer;
            } else {
                parentOfChild = replacer->parent;

                if (replacer->parent != nullptr) {
                    if (replacer == replacer->parent->left) {
                        replacer->parent->left = child;
                    } else {
                        replacer->parent->right = child;
                    }
                }
                if (child != nullptr) {
                    child->parent = replacer->parent;
                }

                replacer->left = nodeToDelete->left;
                replacer->left->parent = replacer;
            }

            if (nodeToDelete->parent == nullptr) {
                root = replacer;
            } else if (nodeToDelete == nodeToDelete->parent->left) {
                nodeToDelete->parent->left = replacer;
            } else {
                nodeToDelete->parent->right = replacer;
            }

            replacer->parent = nodeToDelete->parent;
            replacer->right = nodeToDelete->right;
            replacer->right->parent = replacer;
            replacer->color = nodeToDelete->color;
        }

        delete nodeToDelete;

        if (originalColor == BLACK) {
            deleteBalance(child, parentOfChild);
        }

        if (root != nullptr) {
            root->color = BLACK;
        }
    }

    void deleteBalance(RBNode* node, RBNode* parentNode) {
        RBNode* bro;
        while (node != root && (node == nullptr || node->color == BLACK)) {
            if (node == parentNode->left) {
                bro = parentNode->right;
                if (bro->color == RED) {
                    bro->color = BLACK;
                    parentNode->color = RED;
                    rotateLeft(parentNode);
                    bro = parentNode->right;
                }
                if ((bro->left == nullptr || bro->left->color == BLACK) && (bro->right == nullptr || bro->right->color == BLACK)) {
                    bro->color = RED;
                    node = parentNode;
                    parentNode = node->parent;
                } else {
                    if (bro->right == nullptr || bro->right->color == BLACK) {
                        if (bro->left != nullptr) {
                            bro->left->color = BLACK;
                        }
                        bro->color = RED;
                        rotateRight(bro);
                        bro = parentNode->right;
                    }
                    bro->color = parentNode->color;
                    parentNode->color = BLACK;
                    if (bro->right != nullptr) {
                        bro->right->color = BLACK;
                    }
                    rotateLeft(parentNode);
                    node = root;
                }
            } else {
                bro = parentNode->left;
                if (bro->color == RED) {
                    bro->color = BLACK;
                    parentNode->color = RED;
                    rotateRight(parentNode);
                    bro = parentNode->left;
                }
                if ((bro->right == nullptr || bro->right->color == BLACK) && (bro->left == nullptr || bro->left->color == BLACK)) {
                    bro->color = RED;
                    node = parentNode;
                    parentNode = node->parent;
                } else {
                    if (bro->left == nullptr || bro->left->color == BLACK) {
                        if (bro->right != nullptr) {
                            bro->right->color = BLACK;
                        }
                        bro->color = RED;
                        rotateLeft(bro);
                        bro = parentNode->left;
                    }
                    bro->color = parentNode->color;
                    parentNode->color = BLACK;
                    if (bro->left != nullptr) {
                        bro->left->color = BLACK;
                    }
                    rotateRight(parentNode);
                    node = root;
                }
            }
        }
        if (node != nullptr) {
            node->color = BLACK;
        }
    }

// (50 (30 (20 (10) (25)) (40)) (80 (70 (60) (75)) (90 (85) (95 (92) (98)))))
public:
    RBTree() : root(nullptr) {}

    void insert(int val) {
        RBNode* newNode = new RBNode(val);

        if (root == nullptr) {
            root = newNode;
            root->color = BLACK;
            return;
        }

        RBNode* current = root;
        RBNode* parent = nullptr;

        while (current != nullptr) {
            parent = current;
            if (val < current->data)
                current = current->left;
            else
                current = current->right;
        }

        newNode->parent = parent;
        if (val < parent->data)
            parent->left = newNode;
        else
            parent->right = newNode;

        insertBalance(newNode);
    }

    void remove(int val) {
        RBNode* nodeToDelete = root;

        while (nodeToDelete != nullptr) {
            if (val == nodeToDelete->data) {
                break;
            }
            if (val < nodeToDelete->data) {
                nodeToDelete = nodeToDelete->left;
            } else {
                nodeToDelete = nodeToDelete->right;
            }
        }

        if (nodeToDelete == nullptr) {
            cout << "Value " << val << " not found\n";
            return;
        }

        deleteNode(nodeToDelete);
    }

    void preorder() {
        if (root == nullptr) {
            return;
        }
        Stack stack;
        RBNode* node = root;
        stack.push(root);
        cout << "RB Tree: Preorder" << "\n";
        while (!stack.isEmpty()) {
            node = stack.pop();
            if (node->color == BLACK)
                cout << node->data << ":B ";
            else
                cout << node->data << ":R ";
            if (node->right != nullptr) {
                stack.push(node->right);
            }
            if (node->left != nullptr) {
                stack.push(node->left);
            }
        }
        cout << endl;
    }

    void inorder() {
        Stack stack;
        RBNode* node = root;
        cout << "RB Tree: Inorder" << "\n";
        while (!stack.isEmpty() || node != nullptr) {
            if (node != nullptr) {
                stack.push(node);
                node = node->left;
            } else {
                node = stack.pop();
                if (node->color == BLACK)
                    cout << node->data << ":B ";
                else
                    cout << node->data << ":R ";
                node = node->right;
            }
        }
        cout << endl;
    }

    void postorder() {
        Stack stack;
        RBNode* node = root;
        RBNode* lastVisited = nullptr;
        cout << "RB Tree: Postorder" << "\n";
        while (!stack.isEmpty() || node != nullptr) {
            if (node != nullptr) {
                stack.push(node);
                node = node->left;
            } else {
                RBNode* peekNode = stack.peek();
                if (peekNode->right != nullptr && lastVisited != peekNode->right) {
                    node = peekNode->right;
                } else {
                    if (peekNode->color == BLACK)
                        cout << peekNode->data << ":B ";
                    else
                        cout << peekNode->data << ":R ";
                    lastVisited = stack.pop();
                }
            }
        }
        cout << endl;
    }

    void bfs() {
        Queue q;
        RBNode* node = root;
        q.push(root);
        cout << "RB Tree: BFS" << "\n";
        while (!q.isEmpty()) {
            RBNode* current = q.pop();
            if (current->color == BLACK)
                cout << current->data << ":B ";
            else
                cout << current->data << ":R ";

            if (current->left != nullptr) {
                q.push(current->left);
            }
            if (current->right != nullptr) {
                q.push(current->right);
            }
        }
    }

};

string s;
int pos = 0;
bool hasError;

void skipSpaces() {
    while (pos < s.size() && s[pos] == ' ')
        pos++;
}

void deleteTree(Node* node) {
    if (!node) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

Node* createBT() {
    if (hasError) return nullptr;
    skipSpaces();
    if (pos >= s.size()) {
        return nullptr;
    }
    if (s[pos] != '(') {
        cout << "Not found '(' at correct position" << endl;
        hasError = true;
        return nullptr;
    }

    pos++;

    skipSpaces();

    if (pos < s.size() && s[pos] == ')') {
        pos++;
        return nullptr;
    }

    int sign = 1;
    if (pos < s.size() && s[pos] == '-') {
        sign = -1;
        pos++;
    }

    if (pos >= s.size() || !isdigit(s[pos])) {
        cout << "No number after sign or an extra character" << endl;
        hasError = true;
        return nullptr;
    }

    int value = 0;
    string number_str = "";
    while (pos < s.size() && isdigit(s[pos])) {
        number_str += s[pos];
        pos++;
    }
    value = stoi(number_str);
    value *= sign;

    Node* node = new Node(value);

    for (int i = 0; i < 2; i++) {
        skipSpaces();
        if (pos < s.size() && s[pos] == '(') {
            Node* child = createBT();
            if (hasError) {
                delete node;
                return nullptr;
            }
            if (i == 0)
                node->left = child;
            else
                node->right = child;
        }
    }

    skipSpaces();
    if (pos < s.size() && s[pos] == '(') {
        cout << "Tree has more than 2 children" << endl;
        hasError = true;
        deleteTree(node);
        return nullptr;
    }

    if (pos >= s.size() || s[pos] != ')') {
        cout << "Unexpected ')' found" << endl;
        hasError = true;
        deleteTree(node);
        return nullptr;
    }

    pos++;

    return node;
}

void copyToRBTree(Node* node, RBTree& tree) {
    if (!node) return;
    tree.insert(node->data);
    copyToRBTree(node->left, tree);
    copyToRBTree(node->right, tree);
}


void btPreorder(Node* node) {
    if (!node) return;
    cout << node->data << " ";
    btPreorder(node->left);
    btPreorder(node->right);
}

int main() {
    hasError = false;

    ifstream file("../tree.txt");
    if (!file.is_open()) {
        cout << "Cannot open tree.txt" << endl;
        return 1;
    }

    getline(file, s);

    pos = 0;
    Node* root = createBT();
    if (!hasError && pos != s.size()) {
        cout << "Unexpected ')' at the end" << endl;
        return 0;
    }

    cout << "Binary Tree built successfully!\n";
    cout << "Binary Tree: Preorder: ";
    btPreorder(root);
    cout << endl;

    RBTree rbTree;
    copyToRBTree(root, rbTree);
    cout << "\nRed-Black Tree built successfully!\n";
    rbTree.preorder();
    rbTree.inorder();
    rbTree.postorder();
    rbTree.bfs();
    int menu = 0;
    int n;
    while (menu != 3) {
        int choice;
        cout << "\n\n1) Insert element into RB Tree\n2) Remove element from RB Tree\n3) Exit\n";
        cin >> choice;
        switch (choice) {
            case 1:
                cout << "Enter element to insert: ";
                cin >> n;
                rbTree.insert(n);
                n = 0;
                rbTree.preorder();
                rbTree.inorder();
                rbTree.postorder();
                rbTree.bfs();
                break;
            case 2:
                cout << "Enter element to remove: ";
                cin >> n;
                rbTree.remove(n);
                n = 0;
                rbTree.preorder();
                rbTree.inorder();
                rbTree.postorder();
                rbTree.bfs();
                break;
            case 3:
                return 0;
        }
    }
}
