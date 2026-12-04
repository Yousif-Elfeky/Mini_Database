#pragma once

#include <vector>

#define AVLTREE(return)       \
  template <typename KeyType> \
  return AVLTree<KeyType>

template <typename KeyType>
struct AVLNode {
  KeyType key;
  AVLNode* left;
  AVLNode* right;
  int height;
  std::vector<std::size_t> bookIDs;

  AVLNode(KeyType k, std::size_t bookID)
      : key(k), left(nullptr), right(nullptr), height(1), bookIDs{bookID} {}
};

template <typename KeyType>
class AVLTree {
 private:
  AVLNode<KeyType>* root;

  int height(AVLNode<KeyType>* node) {
    return (node == nullptr) ? 0 : node->height;
  }

  int getBalance(AVLNode<KeyType>* node) {
    return (node == nullptr) ? 0 : height(node->left) - height(node->right);
  }

  AVLNode<KeyType>* rotateRight(AVLNode<KeyType>* y);
  AVLNode<KeyType>* rotateLeft(AVLNode<KeyType>* x);
  AVLNode<KeyType>* insert(AVLNode<KeyType>* node, KeyType key,
                           std::size_t bookID);
  bool search(AVLNode<KeyType>* node, KeyType key);
  std::vector<std::size_t> find(AVLNode<KeyType>* node, KeyType key);
  AVLNode<KeyType>* minValueNode(AVLNode<KeyType>* node);
  AVLNode<KeyType>* deleteNode(AVLNode<KeyType>* node, KeyType key);

  template <typename Function>
  void inorderTraversal(AVLNode<KeyType>* node, Function&& func) {
    if (node == nullptr) return;
    inorderTraversal(node->left, func);
    func(node);
    inorderTraversal(node->right, func);
  }
  template <typename Function>
  void postorderTraversal(AVLNode<KeyType>* node, Function&& func) {
    if (node == nullptr) return;
    postorderTraversal(node->left, func);
    postorderTraversal(node->right, func);
    func(node);
  }
  void updateHight(AVLNode<KeyType>* node);

 public:
  AVLTree() : root(nullptr) {}
  ~AVLTree();

  void insert(KeyType key, std::size_t bookID) {
    root = insert(root, key, bookID);
  }
  void remove(KeyType key) { root = deleteNode(root, key); }
  bool search(KeyType key) { return search(root, key); }
  std::vector<std::size_t> find(KeyType key) { return find(root, key); }
  void printInorder();
};