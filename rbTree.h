#include "node.h"

class rbTree {
 private:
  // Class Invariant:
  // 1. root points to the root node of the Red-Black tree or
  //    nil if empty.
  // 2. nil is a sentinel node representing all leaf nodes.
  // 3. Every node in the tree points to nil for missing children.
  // 4. Red-Black tree properties (coloring, black height) are
  //    maintained after insertions and rotations.
  
  node* root;   //pointer to the root of the tree
  node* nil;    // sentinel NIL node

  //PRE : x is a pointer to a node or nil
  //POST: recursively deletes all nodes in the subtree rooted at x
  void deleteSubTree(node* x);

  //PRE : x is a pointer to anode or nil
  //POST: returns true if every node in the subtree rooted at x
  //      is either red or black
  bool checkNodeColors(node* x);

  //PRE : none
  //POST: returns true if the root is black
  bool checkRootBlack();

  //PRE : x is a pointer to a node or nil
  //POST: returns true if all leaves in the subtree rooted at
  //      x are black 
  bool checkLeavesBlack(node* x);

  //PRE : x is a pointer to a node or nil
  //POST: returns true if every red node in the subtree rooted at
  //      x has black black children
  bool checkRedNodeChildren(node* x);

  //PRE : x is a pointer to a node or nil
  //POST: returns true if all paths from x to its descendent nil
  //      leaves have the same number of black nodes
  bool checkBlackHeight(node* x, int blackCount, int* pathBlack);
  
 public:

  //PRE : none
  //POST: initialized an empty red black tree with a sentinel node
  rbTree();

  //PRE : tree exists
  //POST: deletes all nodes in the tree and the nil sentinel
  ~rbTree();

  //PRE : none
  //POST: returns pointer to the root of the tree
  node* getRoot();

  //PRE : x is a valid node in the tree
  //POST: performs a left rotation around x
  void leftRotate(node* x);

  //PRE : y is a valid node in the tree
  //POST: performs a right rotation around y
  void rightRotate(node* y);

  //PRE : z is a node that has just been inserted
  //POST: fixes red black tree properties after insertion
  void rbInsertFixup(node* z);

  //PRE : z is a new node to insert
  //POST: inserts z into the red black tree and maintains
  //      tree properties
  void rbInsert(node* z);

  //PRE : x is a pointer to a node or nil
  //POST: prints the tree rooted at x in a horizontal format
  //      visually representing parent child relationships
  void printTree(node* x, int indent = 0);

  //PRE : tree exists
  //POST: verifies all red black tree properties and prints results
  void verifyRBTree();
  
};
