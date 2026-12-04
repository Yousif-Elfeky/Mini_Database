#include <cassert>
#include <iostream>

#include "AVL.hpp"

void testInsertAndSearch() {
  AVLTree<int> tree;

  assert(!tree.search(10));

  tree.insert(10);
  tree.insert(20);
  tree.insert(30);

  assert(tree.search(10));
  assert(tree.search(20));
  assert(tree.search(30));
  assert(!tree.search(40));
}

void testDuplicateInsertion() {
  AVLTree<int> tree;

  tree.insert(10);
  tree.insert(10);

  assert(tree.search(10));
}

void testRemove() {
  AVLTree<int> tree;

  tree.insert(20);
  tree.insert(10);
  tree.insert(30);
  tree.insert(5);
  tree.insert(15);

  tree.remove(5);  // Leaf
  assert(!tree.search(5));

  tree.remove(10);  // Node with one child
  assert(!tree.search(10));

  tree.remove(20);  // Node with two children
  assert(!tree.search(20));

  assert(tree.search(15));
  assert(tree.search(30));
}

void testRemoveMissingKey() {
  AVLTree<int> tree;

  tree.insert(10);
  tree.insert(20);

  tree.remove(100);

  assert(tree.search(10));
  assert(tree.search(20));
}

void testRemoveRoot() {
  AVLTree<int> tree;

  tree.insert(10);
  tree.remove(10);

  assert(!tree.search(10));

  tree.insert(20);
  assert(tree.search(20));
}

void testEmptyTree() {
  AVLTree<int> tree;

  assert(!tree.search(10));
  tree.remove(10);
}

int main() {
  testEmptyTree();
  testInsertAndSearch();
  testDuplicateInsertion();
  testRemove();
  testRemoveMissingKey();
  testRemoveRoot();

  std::cout << "All AVL tests passed!\n";
}