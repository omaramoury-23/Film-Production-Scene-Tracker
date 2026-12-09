#include "BST.h"
#include <iostream>
using namespace std;
SceneBST::SceneBST() {
    root =nullptr;
    count = 0;
}
bool SceneBST::isEmpty() const {
  return root == nullptr;
}
std::size_t SceneBST::size() const {
  return count;
}
SceneBST::Node* SceneBST::insertNode(Node* node, Scene* scene, bool& inserted) {
    if (node == nullptr) {
        Node* newNode = new Node;
        newNode->sceneId = scene->id;
        newNode->scene = scene;
        newNode->left = nullptr;
        newNode->right =nullptr;
        inserted = true;
        return newNode;
    }
if (scene->id < node->sceneId) {
    node->left = insertNode(node->left, scene, inserted);
} else if (scene->id > node->sceneId) {
    node->right = insertNode(node->right, scene, inserted);
} else {
    inserted = false;
}
return node;
}
bool SceneBST::insert(Scene* scene) {
     if (scene == nullptr || scene->id <= 0) {
         return false;
     }
    bool inserted =false;
    root = insertNode(root, scene, inserted);
    if (inserted) {
        count++;
    }
   return inserted;
}
Scene* SceneBST::searchNode(Node* node, int sceneId) const {
    if(node == nullptr) {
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
SceneBST::Node* SceneBST::findMin(Node* node) const {
    if (node == nullptr) {
        return nullptr;
    }
    while (node->left != nullptr) {
        node = node->left;
    }
return node;
}
Scene* SceneBST::search(int sceneId) const {
  return searchNode(root, sceneId);
}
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
    //Found the node: handle the tree cases
     if (node->left == nullptr && node->right == nullptr) {
         delete node;
        removed = true;
        return nullptr;
    }
    if (node->left == nullptr) {
        Node*child = node->right;
        delete node;
        removed =true;
        return child;
    }
    if (node->right == nullptr) {
        Node* child = node->left;
        delete node;
        removed = true;
        return child;
    }
    Node* successor = findMin(node->right);
    node->sceneId = successor->sceneId;
    node->scene = successor->scene;
    bool successorRemoved = false;
    node->right = removeNode(node->right, successor->sceneId, successorRemoved);
    removed = successorRemoved;
    return node;
}
bool SceneBST::remove(int sceneId) {
    bool removed = false;
    root = removeNode(root, sceneId, removed);
    if (removed) {
        count--;
    }
    return removed;
}
void SceneBST::inorderTraversal(Node* node) const {
    if (node == nullptr) {
        return;
    }
inorderTraversal(node->left);
     cout<< "Scene ID: " << node->sceneId
         << " | Title: " << node->scene->title
         << " | Duration: " << node->scene->duration <<" min\n";
inorderTraversal(node->right);
}
void SceneBST::preorderTraversal(Node* node) const {
    if (node == nullptr) {
        return;
}
    cout<< "Scene ID: " <<node->sceneId
        <<  " | Title: " <<node->scene->title
        <<  " | Duration: " <<node->scene->duration <<" min\n";
preorderTraversal(node->left);
preorderTraversal(node->right);
}
void SceneBST::postorderTraversal(Node* node) const {
    if(node == nullptr) {
        return;
    }
postorderTraversal(node->left);
postorderTraversal(node->right);   
     cout << "Scene ID: " <<node->sceneId
          << " | Title: " <<node->scene->title
          << " | Duration: " <<node->scene->duration <<" min\n";
}
void SceneBST::inorder() const {
    if(isEmpty()) {
        cout <<"BST is empty \n";
    return;
    }
inorderTraversal(root);
}
void SceneBST::preorder() const {
    if(isEmpty()) {
        cout <<"BST is empty \n";
    return;
    }
preorderTraversal(root);
}
void SceneBST::postorder() const {
    if(isEmpty()) {
        cout << "BST is empty \n";
    return;
    }
postorderTraversal(root);
}
void SceneBST::clearTree(Node* node) {
    if(node == nullptr) {
       return;
    }
clearTree(node->left);
clearTree(node->right);
delete node;
}
SceneBST::~SceneBST() {
    clearTree(root);
    root = nullptr;
    count = 0;
}






