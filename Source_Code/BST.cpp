#include "BST.h"
#include <iostream>

// ---------------------------------------------------------------
// SceneBST - manual (unbalanced) Binary Search Tree indexed by Scene ID.
// Each node holds a NON-OWNING Scene* that points into SceneList.
// The BST deletes only its own Node objects, never node->scene.
// ---------------------------------------------------------------

namespace {

const char* statusToString(SceneStatus status) {
    switch (status) {
        case SceneStatus::Pending:   return "Pending";
        case SceneStatus::Scheduled: return "Scheduled";
        case SceneStatus::Filmed:    return "Filmed";
    }
    return "Unknown";
}

void printSceneLine(int id, const Scene* scene) {
    if (scene == nullptr) {
        std::cout << "Scene ID: " << id << " (no data)\n";
        return;
    }
    std::cout << "Scene ID: " << id
              << " | Title: " << scene->title
              << " | Duration: " << scene->duration << " min"
              << " | Status: " << statusToString(scene->status) << "\n";
}

} // namespace

// ----------------------- Constructor / Destructor -----------------------

SceneBST::SceneBST() : root(nullptr), count(0) {}

SceneBST::~SceneBST() {
    clearTree(root);
    root = nullptr;
    count = 0;
}

// ----------------------------- Private helpers -----------------------------

// Recursive insert. Sets inserted = true only when a new node is created.
// Smaller IDs go left, greater IDs go right, duplicates are rejected.
SceneBST::Node* SceneBST::insertNode(Node* node, Scene* scene, bool& inserted) {
    if (node == nullptr) {
        Node* fresh = new Node;
        fresh->sceneId = scene->id;
        fresh->scene = scene;
        fresh->left = nullptr;
        fresh->right = nullptr;
        inserted = true;
        return fresh;
    }

    if (scene->id < node->sceneId) {
        node->left = insertNode(node->left, scene, inserted);
    } else if (scene->id > node->sceneId) {
        node->right = insertNode(node->right, scene, inserted);
    } else {
        inserted = false; // duplicate ID
    }
    return node;
}

// Recursive remove handling: leaf, one child, two children.
// Sets removed = true only when a node was actually unlinked.
// Deletes ONLY Node objects, never node->scene.
SceneBST::Node* SceneBST::removeNode(Node* node, int sceneId, bool& removed) {
    if (node == nullptr) {
        removed = false;
        return nullptr;
    }

    if (sceneId < node->sceneId) {
        node->left = removeNode(node->left, sceneId, removed);
        return node;
    }
    if (sceneId > node->sceneId) {
        node->right = removeNode(node->right, sceneId, removed);
        return node;
    }

    // Found the node to remove.
    if (node->left == nullptr && node->right == nullptr) {
        // Case 1: leaf
        delete node;
        removed = true;
        return nullptr;
    }
    if (node->left == nullptr) {
        // Case 2: only right child
        Node* child = node->right;
        delete node;
        removed = true;
        return child;
    }
    if (node->right == nullptr) {
        // Case 2: only left child
        Node* child = node->left;
        delete node;
        removed = true;
        return child;
    }

    // Case 3: two children -> replace with inorder successor (min of right subtree).
    // Key and Scene* are copied TOGETHER so the pairing is preserved.
    Node* successor = findMin(node->right);
    node->sceneId = successor->sceneId;
    node->scene = successor->scene;

    bool successorRemoved = false;
    node->right = removeNode(node->right, successor->sceneId, successorRemoved);
    removed = successorRemoved;
    return node;
}

// Iterative-recursive search; returns nullptr when not found.
Scene* SceneBST::searchNode(Node* node, int sceneId) const {
    if (node == nullptr) {
        return nullptr;
    }
    if (sceneId == node->sceneId) {
        return node->scene;
    }
    if (sceneId < node->sceneId) {
        return searchNode(node->left, sceneId);
    }
    return searchNode(node->right, sceneId);
}

// Leftmost node of a subtree (smallest ID). Returns nullptr for empty subtree.
SceneBST::Node* SceneBST::findMin(Node* node) const {
    if (node == nullptr) {
        return nullptr;
    }
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

// Left -> Root -> Right (ascending IDs)
void SceneBST::inorderTraversal(Node* node) const {
    if (node == nullptr) return;
    inorderTraversal(node->left);
    printSceneLine(node->sceneId, node->scene);
    inorderTraversal(node->right);
}

// Root -> Left -> Right
void SceneBST::preorderTraversal(Node* node) const {
    if (node == nullptr) return;
    printSceneLine(node->sceneId, node->scene);
    preorderTraversal(node->left);
    preorderTraversal(node->right);
}

// Left -> Right -> Root
void SceneBST::postorderTraversal(Node* node) const {
    if (node == nullptr) return;
    postorderTraversal(node->left);
    postorderTraversal(node->right);
    printSceneLine(node->sceneId, node->scene);
}

// Post-order deletion of Node objects only (the Scene objects belong to SceneList).
void SceneBST::clearTree(Node* node) {
    if (node == nullptr) return;
    clearTree(node->left);
    clearTree(node->right);
    delete node;
}

// ----------------------------- Public interface -----------------------------

// Time: O(h)  (average O(log n), worst O(n))
bool SceneBST::insert(Scene* scene) {
    if (scene == nullptr) {
        return false; // reject null pointer
    }
    bool inserted = false;
    root = insertNode(root, scene, inserted);
    if (inserted) {
        ++count;
    }
    return inserted;
}

// Time: O(h)
bool SceneBST::remove(int sceneId) {
    bool removed = false;
    root = removeNode(root, sceneId, removed);
    if (removed) {
        --count;
    }
    return removed;
}

// Time: O(h)
Scene* SceneBST::search(int sceneId) const {
    return searchNode(root, sceneId);
}

// Time: O(n) for each traversal
void SceneBST::inorder() const {
    if (isEmpty()) {
        std::cout << "BST is empty.\n";
        return;
    }
    inorderTraversal(root);
}

void SceneBST::preorder() const {
    if (isEmpty()) {
        std::cout << "BST is empty.\n";
        return;
    }
    preorderTraversal(root);
}

void SceneBST::postorder() const {
    if (isEmpty()) {
        std::cout << "BST is empty.\n";
        return;
    }
    postorderTraversal(root);
}

// Time: O(1)
bool SceneBST::isEmpty() const {
    return root == nullptr;
}

std::size_t SceneBST::size() const {
    return count;
}
