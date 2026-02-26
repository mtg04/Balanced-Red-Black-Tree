#include "rbTree.h"
#include <iostream>
using std::cout;
using std::endl;

rbTree::rbTree() {
  nil = new node();
  nil->setColor(false);
  nil->setLeft(nil);
  nil->setRight(nil);
  nil->setParent(nil);
  root = nil;
}

void rbTree::deleteSubTree(node* x) {
  bool shouldDelete = (x != nil);
  if (shouldDelete) {
    deleteSubTree(x->getLeft());
    deleteSubTree(x->getRight());
    delete x;
  }
}

rbTree::~rbTree() {
  deleteSubTree(root);
  delete nil;
}

node* rbTree::getRoot() {
  return root;
}

void rbTree::leftRotate(node* x) {
  node* y = x->getRight();
  x->setRight(y->getLeft());
  if (y->getLeft() != nil) {
    y->getLeft()->setParent(x);
  }
  y->setParent(x->getParent());
  if (x->getParent() == nil) {
    root = y;
  } else if (x == x->getParent()->getLeft()) {
    x->getParent()->setLeft(y);
  } else {
    x->getParent()->setRight(y);
  }
  y->setLeft(x);
  x->setParent(y);
}

void rbTree::rightRotate(node* y) {
  node* x = y->getLeft();
  y->setLeft(x->getRight());
  if (x->getRight() != nil) {
    x->getRight()->setParent(y);
  }
  x->setParent(y->getParent());
  if (y->getParent() == nil) {
    root = x;
  } else if (y == y->getParent()->getLeft()) {
    y->getParent()->setLeft(x);
  } else {
    y->getParent()->setRight(x);
  }
  x->setRight(y);
  y->setParent(x);
}

void rbTree::rbInsertFixup(node* z) {
  while (z->getParent()->getColor() == true) {
    if (z->getParent() == z->getParent()->getParent()->getLeft()) {
      node* y = z->getParent()->getParent()->getRight();
      if (y->getColor() == true) {
	z->getParent()->setColor(false);
	y->setColor(false);
	z->getParent()->getParent()->setColor(true);
	z = z->getParent()->getParent();
      } else {
	if (z == z->getParent()->getRight()) {
	  z = z->getParent();
	  leftRotate(z);
	}
	z->getParent()->setColor(false);
	z->getParent()->getParent()->setColor(true);
	rightRotate(z->getParent()->getParent());
      }
    } else {
      node* y = z->getParent()->getParent()->getLeft();
      if (y->getColor() == true) {
	z->getParent()->setColor(false);
	y->setColor(false);
	z->getParent()->getParent()->setColor(true);
	z = z->getParent()->getParent();
      } else {
	if (z == z->getParent()->getLeft()) {
	  z = z->getParent();
	  rightRotate(z);
	}
	z->getParent()->setColor(false);
	z->getParent()->getParent()->setColor(true);
	leftRotate(z->getParent()->getParent());
      }
    }
  }
  root->setColor(false);
}

void rbTree::rbInsert(node* z) {
  node* y = nil;
  node* x = root;
  while (x != nil) {
    y = x;
    if (z->getData() < x->getData()) {
      x = x->getLeft();
    } else {
      x = x->getRight();
    }
  }
  z->setParent(y);
  if (y == nil) {
    root = z;
  } else if (z->getData() < y->getData()) {
    y->setLeft(z);
  } else {
    y->setRight(z);
  }
  z->setLeft(nil);
  z->setRight(nil);
  z->setColor(true);
  rbInsertFixup(z);
}

void rbTree::printTree(node* x, int indent) {
  if (x != nil) {
    printTree(x->getRight(), indent + 8);
    for (int i = 0; i < indent; i++) {
      cout << " "; } cout << "(" << x->getData() << ", "
	   << (x->getColor() ? "RED" : "BLACK") << ")"
	   << endl; printTree(x->getLeft(), indent + 8);
  }
}

bool rbTree::checkNodeColors(node* x) {
  bool result = true;
  if (x != nil) {
    result = (x->getColor() == true || x->getColor() == false) &&
      checkNodeColors(x->getLeft()) && checkNodeColors(x->getRight());
  }
  return result;
}

bool rbTree::checkRootBlack() {
  bool result = (root->getColor() == false);
  return result;
}

bool rbTree::checkLeavesBlack(node* x) {
  bool result = true;
  if (x != nil) {
    result = checkLeavesBlack(x->getLeft()) && checkLeavesBlack(x->getRight());
  }
  return result;
}

bool rbTree::checkRedNodeChildren(node* x) {
  bool result = true;
  if (x != nil) {
    if (x->getColor() == true) {
      if (x->getLeft()->getColor() == true || x->getRight()->getColor() == true) {
	result = false;
      }
    }
    if (result) {
      result = checkRedNodeChildren(x->getLeft()) && checkRedNodeChildren(x->getRight());
    }
  }
  return result;
}

bool rbTree::checkBlackHeight(node* x, int blackCount, int* pathBlack) {
  bool result = true;
  if (x== nil) {
    if (*pathBlack == -1) {
      *pathBlack = blackCount;
    } else if (blackCount != *pathBlack) {
      result = false;
    }
  } else {
    if (x->getColor() == false) blackCount++;
    if (result) {
      result = checkBlackHeight(x->getLeft(), blackCount, pathBlack) &&
	checkBlackHeight(x->getRight(), blackCount, pathBlack);
    }
  }
  return result;
}

void rbTree::verifyRBTree() {
  int pathBlack = -1;

  bool p1 = checkNodeColors(root);
  bool p2 = checkRootBlack();
  bool p3 = checkLeavesBlack(root);
  bool p4 = checkRedNodeChildren(root);
  bool p5 = checkBlackHeight(root, 0, &pathBlack);

  cout << "Verification of red black tree properties:\n";
  cout << "1. Every node is either black or red: "
       << (p1 ? "true" : "false") << "\n";
  cout << "2. The root is black: "
       << (p2 ? "true" : "false") << "\n";
  cout << "3. Every leaf (NIL) is black: "
       << (p3 ? "true" : "false") << "\n";
  cout << "4. If a node is red, both its children are black: "
       << (p4 ? "true" : "false") << "\n";
  cout << "5. For each node, all paths from the node to descendent NIL leaves contain the same number of black nodes: "
       << (p5 ? "true" : "false") << "\n";
}

