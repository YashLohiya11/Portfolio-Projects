#ifndef AVL_TREE_HPP
#define AVL_TREE_HPP

#include <algorithm>
#include <iostream>
#include <vector>

// ============================================================
// AVLTree<T> - Self-balancing Binary Search Tree
// Supports: insert, remove, search, inorder traversal,
//           min/max, height, size — all O(log n) balanced ops.
// ============================================================
template <typename T>
class AVLTree {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;
        int height;
        Node(const T& val) : data(val), left(nullptr), right(nullptr), height(1) {}
    };

    Node* root;
    size_t nodeCount;

    int height(Node* n) const { return n ? n->height : 0; }

    int balanceFactor(Node* n) const { return n ? height(n->left) - height(n->right) : 0; }

    void updateHeight(Node* n) {
        n->height = 1 + std::max(height(n->left), height(n->right));
    }

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;
        x->right = y;
        y->left = T2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;
        y->left = x;
        x->right = T2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    Node* rebalance(Node* node) {
        updateHeight(node);
        int bf = balanceFactor(node);

        // Left heavy
        if (bf > 1) {
            if (balanceFactor(node->left) < 0)
                node->left = rotateLeft(node->left); // Left-Right case
            return rotateRight(node);                 // Left-Left case
        }
        // Right heavy
        if (bf < -1) {
            if (balanceFactor(node->right) > 0)
                node->right = rotateRight(node->right); // Right-Left case
            return rotateLeft(node);                     // Right-Right case
        }
        return node;
    }

    Node* insertNode(Node* node, const T& val, bool& inserted) {
        if (!node) {
            inserted = true;
            return new Node(val);
        }
        if (val < node->data)
            node->left = insertNode(node->left, val, inserted);
        else if (val > node->data)
            node->right = insertNode(node->right, val, inserted);
        else
            return node; // no duplicates

        return rebalance(node);
    }

    Node* minValueNode(Node* node) const {
        Node* cur = node;
        while (cur && cur->left) cur = cur->left;
        return cur;
    }

    Node* removeNode(Node* node, const T& val, bool& removed) {
        if (!node) return nullptr;

        if (val < node->data) {
            node->left = removeNode(node->left, val, removed);
        } else if (val > node->data) {
            node->right = removeNode(node->right, val, removed);
        } else {
            removed = true;
            if (!node->left || !node->right) {
                Node* temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            } else {
                Node* successor = minValueNode(node->right);
                node->data = successor->data;
                bool dummy = false;
                node->right = removeNode(node->right, successor->data, dummy);
            }
        }
        return rebalance(node);
    }

    void inorderHelper(Node* node, std::vector<T>& out) const {
        if (!node) return;
        inorderHelper(node->left, out);
        out.push_back(node->data);
        inorderHelper(node->right, out);
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    AVLTree() : root(nullptr), nodeCount(0) {}
    ~AVLTree() { destroy(root); }

    // non-copyable for simplicity
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    void insert(const T& val) {
        bool inserted = false;
        root = insertNode(root, val, inserted);
        if (inserted) ++nodeCount;
    }

    bool remove(const T& val) {
        bool removed = false;
        root = removeNode(root, val, removed);
        if (removed) --nodeCount;
        return removed;
    }

    bool search(const T& val) const {
        Node* cur = root;
        while (cur) {
            if (val == cur->data) return true;
            cur = (val < cur->data) ? cur->left : cur->right;
        }
        return false;
    }

    std::vector<T> inorder() const {
        std::vector<T> out;
        inorderHelper(root, out);
        return out;
    }

    bool empty() const { return root == nullptr; }
    size_t size() const { return nodeCount; }
    int treeHeight() const { return height(root); }

    T minValue() const { return minValueNode(root)->data; }
    T maxValue() const {
        Node* cur = root;
        while (cur->right) cur = cur->right;
        return cur->data;
    }
};

#endif // AVL_TREE_HPP
