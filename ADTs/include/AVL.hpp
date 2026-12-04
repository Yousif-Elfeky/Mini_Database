#pragma once

#define AVLTREE(return)       \
  template <typename KeyType> \
  return AVLTree<KeyType>

template <typename KeyType>
class AVLTree {
 private:
  struct AVLNode {
    KeyType key;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(KeyType k) : key(k), left(nullptr), right(nullptr), height(1) {}
  };

  AVLNode* root;

  int height(AVLNode* node) { return (node == nullptr) ? 0 : node->height; }

  int getBalance(AVLNode* node) {
    return (node == nullptr) ? 0 : height(node->left) - height(node->right);
  }

  AVLNode* rotateRight(AVLNode* y);
  AVLNode* rotateLeft(AVLNode* x);
  AVLNode* insert(AVLNode* node, KeyType key);
  AVLNode* minValueNode(AVLNode* node);
  AVLNode* deleteNode(AVLNode* root, KeyType key);
  void inorderTraversal(AVLNode* node);

 public:
  AVLTree() : root(nullptr) {}

  void insert(int key) { root = insert(root, key); }
  void remove(int key) { root = deleteNode(root, key); }
  bool search(int key);
  void printInorder();
};