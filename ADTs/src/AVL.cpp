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
AVLTREE(AVLNode<KeyType>*)::insert(AVLNode<KeyType>* node, KeyType key,
                                   std::size_t bookID) {
  // if starting from nothing, create a new node
  if (node == nullptr) {
    return new AVLNode<KeyType>(key, bookID);
  }
  // BST rules
  if (key < node->key) {
    node->left = insert(node->left, key, bookID);
  } else if (key > node->key) {
    node->right = insert(node->right, key, bookID);
  } else {
    if (std::find(node->bookIDs.begin(), node->bookIDs.end(), bookID) ==
        node->bookIDs.end())
      node->bookIDs.push_back(bookID);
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
AVLTREE(bool)::search(AVLNode<KeyType>* node, KeyType key,
                      std::vector<std::size_t>* result) {
  if (node == nullptr) {
    return false;
  } else if (node->key == key) {
    if (result) *result = node->bookIDs;
    return true;
  } else if (key < node->key) {
    return search(node->left, key, result);
  } else if (key > node->key) {
    return search(node->right, key, result);
  }
  return false;
}
AVLTREE(bool)::searchRange(AVLNode<KeyType>* node, KeyType min, KeyType max,
                           std::vector<std::size_t>* result) {
  if (min > max) {
    return false;
  }
  if (node == nullptr) {
    return false;
  }
  bool found = false;
  if (node->key > min) {
    found |= searchRange(node->left, min, max,
                         result);  //  "l |= r" eval r then OR with l
  }
  if (node->key >= min && node->key <= max) {
    found = true;  // important to update found
    if (result)
      result->insert(result->end(), node->bookIDs.begin(), node->bookIDs.end());
  }
  if (node->key < max) {
    found |= searchRange(node->right, min, max, result);
  }
  return found;
}
AVLTREE(void)::printInorder() {
  inorderTraversal(root, [](const AVLNode<KeyType>* node) -> void {
    std::println("Key: {} has books with IDs: {}", node->key, node->bookIDs);
  });
}
AVLTREE(AVLNode<KeyType>*)::deleteNode(AVLNode<KeyType>* node, KeyType key) {
  // node not found
  if (node == nullptr) return nullptr;

  // BST rules
  if (key < node->key) {
    node->left = deleteNode(node->left, key);
  } else if (key > node->key) {
    node->right = deleteNode(node->right, key);
  } else {
    // if leaf
    if (!node->left && !node->right) {
      delete node;
      return nullptr;
    }
    // if one chlide
    if (!node->left || !node->right) {
      AVLNode<KeyType>* child = node->left ? node->left : node->right;
      delete node;
      return child;
    }
    // if two childern
    // get the successor, which is the node with smallest key that i larger than
    // current key. so go right once and keep going left.
    auto succ = minValueNode(node->right);
    node->key = succ->key;
    node->right = deleteNode(node->right, succ->key);
  }
  updateHight(node);
  int balance = getBalance(node);

  if (balance > 1 && getBalance(node->left) >= 0) return rotateRight(node);
  if (balance < -1 && getBalance(node->right) <= 0) return rotateLeft(node);

  if (balance > 1 && getBalance(node->left) < 0) {
    node->left = rotateLeft(node->left);
    return rotateRight(node);
  }
  if (balance < -1 && getBalance(node->right) > 0) {
    node->right = rotateRight(node->right);
    return rotateLeft(node);
  }
  return node;
}
AVLTREE(AVLNode<KeyType>*)::deleteNode(AVLNode<KeyType>* node, KeyType key,
                                       std::size_t bookID) {
  // node not found
  if (node == nullptr) return nullptr;

  // BST rules
  if (key < node->key) {
    node->left = deleteNode(node->left, key, bookID);
  } else if (key > node->key) {
    node->right = deleteNode(node->right, key, bookID);
  } else {
    auto it = std::find(node->bookIDs.begin(), node->bookIDs.end(), bookID);
    if (it == node->bookIDs.end()) return node;

    node->bookIDs.erase(it);

    if (!node->bookIDs.empty()) return node;

    // if leaf
    if (!node->left && !node->right) {
      delete node;
      return nullptr;
    }
    // if one child
    if (!node->left || !node->right) {
      AVLNode<KeyType>* child = node->left ? node->left : node->right;
      delete node;
      return child;
    }
    // if two children
    auto succ = minValueNode(node->right);
    node->key = succ->key;
    node->bookIDs = succ->bookIDs;
    node->right = deleteNode(node->right, succ->key);
  }
  updateHight(node);
  int balance = getBalance(node);

  if (balance > 1 && getBalance(node->left) >= 0) return rotateRight(node);
  if (balance < -1 && getBalance(node->right) <= 0) return rotateLeft(node);

  if (balance > 1 && getBalance(node->left) < 0) {
    node->left = rotateLeft(node->left);
    return rotateRight(node);
  }
  if (balance < -1 && getBalance(node->right) > 0) {
    node->right = rotateRight(node->right);
    return rotateLeft(node);
  }
  return node;
}
AVLTREE(AVLNode<KeyType>*)::minValueNode(AVLNode<KeyType>* node) {
  while (node->left) node = node->left;
  return node;
}

template class AVLTree<int>;
template class AVLTree<double>;