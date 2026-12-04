#include <cassert>
#include <iostream>

#include "AVL.hpp"

void testInsertAndSearch() {
  AVLTree<int> tree;

  assert(!tree.search(2016));

  tree.insert(2016, 1);
  tree.insert(2018, 2);
  tree.insert(2020, 3);

  assert(tree.search(2016));
  assert(tree.search(2018));
  assert(tree.search(2020));
  assert(!tree.search(2030));
}

void testDuplicateKeys() {
  AVLTree<int> tree;

  tree.insert(2016, 1);
  tree.insert(2016, 2);
  tree.insert(2016, 3);

  assert(tree.search(2016));
}

void testRotations() {
  AVLTree<int> tree;

  // LL
  tree.insert(30, 1);
  tree.insert(20, 2);
  tree.insert(10, 3);
  assert(tree.search(10));

  // RR
  AVLTree<int> tree2;
  tree2.insert(10, 1);
  tree2.insert(20, 2);
  tree2.insert(30, 3);
  assert(tree2.search(30));

  // LR
  AVLTree<int> tree3;
  tree3.insert(30, 1);
  tree3.insert(10, 2);
  tree3.insert(20, 3);
  assert(tree3.search(20));

  // RL
  AVLTree<int> tree4;
  tree4.insert(10, 1);
  tree4.insert(30, 2);
  tree4.insert(20, 3);
  assert(tree4.search(20));
}

void testRemove() {
  AVLTree<int> tree;

  tree.insert(20, 1);
  tree.insert(10, 2);
  tree.insert(30, 3);
  tree.insert(5, 4);
  tree.insert(15, 5);

  tree.remove(5);
  assert(!tree.search(5));

  tree.remove(10);
  assert(!tree.search(10));

  tree.remove(20);
  assert(!tree.search(20));

  assert(tree.search(15));
  assert(tree.search(30));
}

void testRemoveMissingKey() {
  AVLTree<int> tree;

  tree.insert(10, 1);
  tree.insert(20, 2);

  tree.remove(100);

  assert(tree.search(10));
  assert(tree.search(20));
}

void testRemoveRoot() {
  AVLTree<int> tree;

  tree.insert(10, 1);
  tree.remove(10);

  assert(!tree.search(10));

  tree.insert(20, 2);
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
  testDuplicateKeys();
  testRotations();
  testRemove();
  testRemoveMissingKey();
  testRemoveRoot();

  std::cout << "All AVL tests passed!\n";
}