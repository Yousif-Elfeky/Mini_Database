#include "AVL.hpp"

#include <algorithm>
#include <print>

AVLTREE()::~AVLTree() {
  postorderTraversal(root, [](AVLNode<KeyType>* node) -> void { delete node; });
}
AVLTREE(void)::updateHight(AVLNode<KeyType>* node) {
  node->height = std::max(height(node->left), height(node->right)) + 1;
}
AVLTREE(AVLNode<KeyType>*)::rotateRight(AVLNode<KeyType>* a) {
  AVLNode<KeyType>* b = a->left;
  a->left = b->right;
  b->right = a;
  updateHight(a);
  updateHight(b);
  return b;
}
AVLTREE(AVLNode<KeyType>*)::rotateLeft(AVLNode<KeyType>* a) {
  AVLNode<KeyType>* b = a->right;
  a->right = b->left;
  b->left = a;
  updateHight(a);
  updateHight(b);
  return b;
}
AVLTREE(AVLNode<KeyType>*)::insert(AVLNode<KeyType>* node, KeyType key) {
  // if starting from nothing, create a new node
  if (node == nullptr) {
    return new AVLNode<KeyType>(key);
  }
  // BST rules
  if (key < node->key) {
    node->left = insert(node->left, key);
  } else if (key > node->key) {
    node->right = insert(node->right, key);
  } else {
    return node;
  }
  // update the hight after insertion
  updateHight(node);
  int balance = getBalance(node);
  // AVL rules
  if (balance > 1 && key < node->left->key) {  // left left case
    return rotateRight(node);
  } else if (balance < -1 && key > node->right->key) {  // right right case
    return rotateLeft(node);
  } else if (balance > 1 && key > node->left->key) {  // left right case
    node->left = rotateLeft(node->left);
    return rotateRight(node);
  } else if (balance < -1 && key < node->right->key) {  // right left case
    node->right = rotateRight(node->right);
    return rotateLeft(node);
  }
  return node;
}
AVLTREE(bool)::search(AVLNode<KeyType>* node, KeyType key) {
  if (node == nullptr) {
    return false;
  } else if (node->key == key) {
    return true;
  } else if (key < node->key) {
    return search(node->left, key);
  } else if (key > node->key) {
    return search(node->right, key);
  }
  return false;
}
AVLTREE(void)::printInorder() {
  inorderTraversal(root, [](const AVLNode<KeyType>* node) -> void {
    std::println("Key: {}", node->key);
  });
}

template class AVLTree<int>;