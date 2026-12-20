// AVL tree: a binary search tree that keeps itself balanced.
// Smaller IDs go left and bigger IDs go right, so searching 200 records
// needs about 8 steps instead of up to 200.
// T can be any record from Records.h, because they all have an id.
#pragma once
#include <iostream>
#include <vector>
using namespace std;

template<class T>
struct AVLNode
{
    T data;
    AVLNode* left = nullptr;
    AVLNode* right = nullptr;
    int height = 1;

    AVLNode(const T& value)
    {
        data = value;
    }
};

template<class T>
class AVLTree
{
private:
    AVLNode<T>* root = nullptr;
    int rotations = 0;

    int heightOf(AVLNode<T>* node) const
    {
        return node ? node->height : 0;
    }

    // Balance factor = height of left side - height of right side.
    // The tree is balanced when this is -1, 0 or 1 for every node.
    int balanceFactor(AVLNode<T>* node) const
    {
        return heightOf(node->left) - heightOf(node->right);
    }

    void updateHeight(AVLNode<T>* node)
    {
        node->height = 1 + max(heightOf(node->left), heightOf(node->right));
    }

    //       y            x
    //      /            / \.
    //     x     -->    1   y
    //    /
    //   1
    AVLNode<T>* rotateRight(AVLNode<T>* y)
    {
        AVLNode<T>* x = y->left;
        y->left = x->right;
        x->right = y;
        updateHeight(y);
        updateHeight(x);
        rotations++;
        return x;
    }

    //   x                y
    //    \              / \.
    //     y     -->    x   3
    //      \.
    //       3
    AVLNode<T>* rotateLeft(AVLNode<T>* x)
    {
        AVLNode<T>* y = x->right;
        x->right = y->left;
        y->left = x;
        updateHeight(x);
        updateHeight(y);
        rotations++;
        return y;
    }

    // Fixes one node after an insert or a delete, and returns the new top node.
    AVLNode<T>* balance(AVLNode<T>* node)
    {
        updateHeight(node);

        if (balanceFactor(node) > 1)                    // left side is too tall
        {
            if (balanceFactor(node->left) < 0)          // left-right case
                node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        if (balanceFactor(node) < -1)                   // right side is too tall
        {
            if (balanceFactor(node->right) > 0)         // right-left case
                node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    AVLNode<T>* insertNode(AVLNode<T>* node, const T& value, bool& added)
    {
        if (!node)
        {
            added = true;
            return new AVLNode<T>(value);
        }

        if (value.id < node->data.id)
            node->left = insertNode(node->left, value, added);
        else if (value.id > node->data.id)
            node->right = insertNode(node->right, value, added);
        else
            return node;                                // this ID already exists

        return balance(node);
    }

    AVLNode<T>* removeNode(AVLNode<T>* node, int id, bool& removed)
    {
        if (!node)
            return nullptr;

        if (id < node->data.id)
            node->left = removeNode(node->left, id, removed);
        else if (id > node->data.id)
            node->right = removeNode(node->right, id, removed);
        else
        {
            removed = true;

            // No child or one child: the child takes this node's place.
            if (!node->left || !node->right)
            {
                AVLNode<T>* child = node->left ? node->left : node->right;
                delete node;
                return child;
            }

            // Two children: copy the next bigger record here, then remove it
            // from the right side.
            AVLNode<T>* next = node->right;
            while (next->left)
                next = next->left;
            node->data = next->data;
            node->right = removeNode(node->right, next->data.id, removed);
        }

        return balance(node);
    }

    void inorder(AVLNode<T>* node, vector<T>& list) const
    {
        if (!node)
            return;
        inorder(node->left, list);
        list.push_back(node->data);
        inorder(node->right, list);
    }

    void preorder(AVLNode<T>* node, vector<T>& list) const
    {
        if (!node)
            return;
        list.push_back(node->data);
        preorder(node->left, list);
        preorder(node->right, list);
    }

    void postorder(AVLNode<T>* node, vector<T>& list) const
    {
        if (!node)
            return;
        postorder(node->left, list);
        postorder(node->right, list);
        list.push_back(node->data);
    }

    void printNodes(AVLNode<T>* node) const
    {
        if (!node)
            return;
        printNodes(node->left);
        cout << "ID " << node->data.id << " | Height: " << node->height
             << " | Balance factor: " << balanceFactor(node) << "\n";
        printNodes(node->right);
    }

    void deleteAll(AVLNode<T>* node)
    {
        if (!node)
            return;
        deleteAll(node->left);
        deleteAll(node->right);
        delete node;
    }

public:
    AVLTree() = default;

    // Copying is switched off: two trees sharing the same nodes would both
    // try to delete them.
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    ~AVLTree()
    {
        deleteAll(root);
    }

    // Returns false if the ID already exists.
    bool insert(const T& value)
    {
        bool added = false;
        root = insertNode(root, value, added);
        return added;
    }

    // Returns false if the ID was not found.
    bool remove(int id)
    {
        bool removed = false;
        root = removeNode(root, id, removed);
        return removed;
    }

    // Returns the record, or nullptr if the ID was not found.
    T* search(int id)
    {
        AVLNode<T>* node = root;
        while (node && node->data.id != id)
            node = (id < node->data.id) ? node->left : node->right;
        return node ? &node->data : nullptr;
    }

    // The biggest ID is the node furthest to the right.
    // Example: if the last patient is 1250, this gives 1251.
    int nextID() const
    {
        if (!root)
            return 1;
        AVLNode<T>* node = root;
        while (node->right)
            node = node->right;
        return node->data.id + 1;
    }

    // Inorder gives the records sorted by ID.
    vector<T> inorder() const
    {
        vector<T> list;
        inorder(root, list);
        return list;
    }

    vector<T> preorder() const
    {
        vector<T> list;
        preorder(root, list);
        return list;
    }

    vector<T> postorder() const
    {
        vector<T> list;
        postorder(root, list);
        return list;
    }

    int size() const
    {
        return inorder().size();
    }

    void printTreeDetails() const
    {
        printNodes(root);
        cout << "Total records: " << size() << "\n";
        cout << "Tree height: " << heightOf(root) << "\n";
        cout << "Rotations since loading: " << rotations << "\n";
    }

    void clear()
    {
        deleteAll(root);
        root = nullptr;
        rotations = 0;
    }
};
