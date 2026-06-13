/*
 * ============================================
 *   Binary Search Tree (BST) Implementation
 *   Language: C++
 *   Features: Insert, Delete, Search,
 *             Traversals, Height, ASCII Tree Print
 * ============================================
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

// ============================================
//   Node Structure
// ============================================
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

// ============================================
//   Binary Search Tree Class
// ============================================
class BST {
private:
    Node* root;

    // -------- Recursive Insert --------
    Node* insertNode(Node* node, int value) {
        if (node == nullptr) return new Node(value);

        if (value < node->data)
            node->left = insertNode(node->left, value);
        else if (value > node->data)
            node->right = insertNode(node->right, value);
        // Duplicate values are ignored

        return node;
    }

    // -------- Recursive Search --------
    bool searchNode(Node* node, int value) {
        if (node == nullptr) return false;
        if (node->data == value) return true;

        if (value < node->data)
            return searchNode(node->left, value);
        else
            return searchNode(node->right, value);
    }

    // -------- Find minimum value node (for deletion) --------
    Node* findMin(Node* node) {
        while (node->left != nullptr)
            node = node->left;
        return node;
    }

    // -------- Recursive Delete --------
    Node* deleteNode(Node* node, int value) {
        if (node == nullptr) return node;

        if (value < node->data) {
            node->left = deleteNode(node->left, value);
        } else if (value > node->data) {
            node->right = deleteNode(node->right, value);
        } else {
            // Node found - handle deletion cases

            // Case 1: No children (leaf node)
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                return nullptr;
            }
            // Case 2: One child
            else if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            // Case 3: Two children
            // Find inorder successor (smallest in right subtree)
            else {
                Node* successor = findMin(node->right);
                node->data = successor->data;
                node->right = deleteNode(node->right, successor->data);
            }
        }
        return node;
    }

    // -------- Traversals --------
    void inorderTraversal(Node* node, vector<int>& result) {
        if (node == nullptr) return;
        inorderTraversal(node->left, result);
        result.push_back(node->data);
        inorderTraversal(node->right, result);
    }

    void preorderTraversal(Node* node, vector<int>& result) {
        if (node == nullptr) return;
        result.push_back(node->data);
        preorderTraversal(node->left, result);
        preorderTraversal(node->right, result);
    }

    void postorderTraversal(Node* node, vector<int>& result) {
        if (node == nullptr) return;
        postorderTraversal(node->left, result);
        postorderTraversal(node->right, result);
        result.push_back(node->data);
    }

    // -------- Height of tree --------
    int getHeight(Node* node) {
        if (node == nullptr) return -1;
        return 1 + max(getHeight(node->left), getHeight(node->right));
    }

    // -------- Count total nodes --------
    int countNodes(Node* node) {
        if (node == nullptr) return 0;
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

    // -------- ASCII Tree Printer --------
    // Prints the tree rotated 90 degrees (root on left, grows rightward)
    void printTree(Node* node, string prefix, bool isLeft, bool isRoot) {
        if (node == nullptr) return;

        // Print right subtree first (appears on top)
        printTree(node->right, prefix + (isRoot ? "    " : (isLeft ? "│   " : "    ")), false, false);

        cout << prefix;
        if (!isRoot) {
            cout << (isLeft ? "└── " : "┌── ");
        }
        cout << node->data << "\n";

        // Print left subtree (appears on bottom)
        printTree(node->left, prefix + (isRoot ? "    " : (isLeft ? "    " : "│   ")), true, false);
    }

    // -------- Cleanup (destructor helper) --------
    void destroyTree(Node* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}

    ~BST() {
        destroyTree(root);
    }

    void insert(int value) {
        root = insertNode(root, value);
    }

    bool search(int value) {
        return searchNode(root, value);
    }

    void remove(int value) {
        if (!search(value)) {
            cout << "Value " << value << " not found in the tree.\n";
            return;
        }
        root = deleteNode(root, value);
        cout << "Value " << value << " deleted successfully.\n";
    }

    void displayInorder() {
        vector<int> result;
        inorderTraversal(root, result);
        printVector(result, "Inorder (Sorted)");
    }

    void displayPreorder() {
        vector<int> result;
        preorderTraversal(root, result);
        printVector(result, "Preorder");
    }

    void displayPostorder() {
        vector<int> result;
        postorderTraversal(root, result);
        printVector(result, "Postorder");
    }

    void printVector(const vector<int>& v, const string& label) {
        cout << label << ": ";
        if (v.empty()) {
            cout << "(empty)";
        } else {
            for (size_t i = 0; i < v.size(); i++) {
                cout << v[i];
                if (i != v.size() - 1) cout << ", ";
            }
        }
        cout << "\n";
    }

    void displayHeight() {
        if (root == nullptr) {
            cout << "Tree is empty. Height = -1\n";
            return;
        }
        cout << "Height of tree: " << getHeight(root) << "\n";
    }

    void displayStats() {
        if (root == nullptr) {
            cout << "Tree is empty.\n";
            return;
        }
        cout << "Total nodes: " << countNodes(root) << "\n";
        cout << "Height: " << getHeight(root) << "\n";

        vector<int> result;
        inorderTraversal(root, result);
        cout << "Minimum value: " << result.front() << "\n";
        cout << "Maximum value: " << result.back() << "\n";
    }

    void display() {
        if (root == nullptr) {
            cout << "Tree is empty.\n";
            return;
        }
        cout << "\n--- ASCII Tree (rotated, root on left) ---\n";
        printTree(root, "", true, true);
    }

    bool isEmpty() {
        return root == nullptr;
    }
};

// ============================================
//   Utility: Clear invalid input
// ============================================
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ============================================
//   Main Menu
// ============================================
void showMenu() {
    cout << "\n========== Binary Search Tree Menu ==========\n";
    cout << "1. Insert a value\n";
    cout << "2. Delete a value\n";
    cout << "3. Search for a value\n";
    cout << "4. Display tree (ASCII)\n";
    cout << "5. Inorder traversal (sorted)\n";
    cout << "6. Preorder traversal\n";
    cout << "7. Postorder traversal\n";
    cout << "8. Show tree height\n";
    cout << "9. Show statistics\n";
    cout << "10. Insert multiple values at once\n";
    cout << "11. Exit\n";
    cout << "===============================================\n";
    cout << "Enter your choice: ";
}

// ============================================
//   Main Function
// ============================================
int main() {
    BST tree;
    int choice, value;

    cout << "Binary Search Tree (BST) - Interactive Demo\n";

    do {
        showMenu();

        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number.\n";
            clearInput();
            continue;
        }

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;
                tree.insert(value);
                cout << "Inserted " << value << " into the tree.\n";
                break;

            case 2:
                cout << "Enter value to delete: ";
                cin >> value;
                tree.remove(value);
                break;

            case 3:
                cout << "Enter value to search: ";
                cin >> value;
                if (tree.search(value))
                    cout << "Value " << value << " found in the tree.\n";
                else
                    cout << "Value " << value << " not found.\n";
                break;

            case 4:
                tree.display();
                break;

            case 5:
                tree.displayInorder();
                break;

            case 6:
                tree.displayPreorder();
                break;

            case 7:
                tree.displayPostorder();
                break;

            case 8:
                tree.displayHeight();
                break;

            case 9:
                tree.displayStats();
                break;

            case 10: {
                cout << "Enter number of values to insert: ";
                int n;
                cin >> n;
                cout << "Enter " << n << " values separated by space:\n";
                for (int i = 0; i < n; i++) {
                    cin >> value;
                    tree.insert(value);
                }
                cout << "All values inserted.\n";
                break;
            }

            case 11:
                cout << "\nExiting program. Goodbye!\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 11);

    return 0;
}
