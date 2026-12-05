#pragma once

#include <vector>

#include "ADTIndex.hpp"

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
class AVLTree : public ADTIndex<KeyType> {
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
  AVLNode<KeyType>* insert(AVLNode<KeyType>* node, const KeyType& key,
                           std::size_t bookID);
  bool search(AVLNode<KeyType>* node, const KeyType& key,
              std::vector<std::size_t>* result);
  bool searchRange(AVLNode<KeyType>* node, const KeyType& min,
                   const KeyType& max, std::vector<std::size_t>* result);
  AVLNode<KeyType>* minValueNode(AVLNode<KeyType>* node);
  AVLNode<KeyType>* deleteNode(AVLNode<KeyType>* node, const KeyType& key);
  AVLNode<KeyType>* deleteNode(AVLNode<KeyType>* node, const KeyType& key,
                               std::size_t bookID);

  template <typename Function>
  void inorderTraversal(AVLNode<KeyType>* node, Function&& func) {
    if (node == nullptr) return;
    inorderTraversal(node->left, func);
    func(node);
    inorderTraversal(node->right, func);
  }
  template <typename Function>
  void reverseOrderTraversal(AVLNode<KeyType>* node, Function&& func) {
    if (node == nullptr) return;
    reverseOrderTraversal(node->left, func);
    func(node);
    reverseOrderTraversal(node->right, func);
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
  ~AVLTree() {
    postorderTraversal(root,
                       [](AVLNode<KeyType>* node) -> void { delete node; });
  }

  template <typename Function>
  void inorderTraversal(Function&& func) {
    inorderTraversal(root, func);
  }
  template <typename Function>
  void reverseOrderTraversal(Function&& func) {
    reverseOrderTraversal(root, func);
  }
  template <typename Function>
  void postorderTraversal(Function&& func) {
    postorderTraversal(root, func);
  }
  void insert(const KeyType& key, std::size_t bookID) override {
    root = insert(root, key, bookID);
  }
  void remove(const KeyType& key) { root = deleteNode(root, key); }
  void remove(const KeyType& key, std::size_t bookID) override {
    root = deleteNode(root, key, bookID);
  }
  bool search(const KeyType& key,
              std::vector<std::size_t>* result = nullptr) override {
    return search(root, key, result);
  }
  bool searchRange(const KeyType& min, const KeyType& max,
                   std::vector<std::size_t>* result = nullptr) override {
    return searchRange(root, min, max, result);
  }
  IndexType getType() const override { return IndexType::AVL; }
  void printInorder();
};
