
class node{
  // Class Invariant:
  // 1. left, right, and parent are either nullptr or point to
  //    valid nodes.
  // 2. isRed is either true (RED) or false (BLACK).
  // 3. For any node, its children and parent pointers are consistent
  //    with the Red-Black tree structure.
 private:
  bool isRed;    //true = RED, false = BLACK
  int data;      //key stored in the node
  node* left;    //pointer to left child
  node* right;   //pointer to right child
  node* parent;  //pointer to parent
 public:
  
  //PRE : none
  //POST: node is initialized as BLACK with data = 0 and all
  //      pointers nullptr
  node() { isRed = false; data = 0; left = nullptr; right = nullptr; parent = nullptr; }

  //PRE : d is an integer key for the node
  //POST: node is initialized as RED with data = d and all pointers
  //      nullptr
  node(int d) { isRed = true; data = d; left = nullptr; right = nullptr; parent = nullptr; }

  //PRE : iR is true or false
  //POST: nodes color is set to iR
  void setColor(bool iR) { isRed = iR; }

  //PRE : d is the value to store in the node
  //POST: nodes data is set to d
  void setData(int d) { data = d; }

  //PRE : l is a pointer to a node or nullptr
  //POST: nodes left child pointer is set to l
  void setLeft(node* l) { left = l; }

  //PRE : r is a pointer to a node or nullptr
  //POST: nodes right child pointer is set to r
  void setRight(node* r) { right = r; }

  //PRE : p is a pointer to a node or nullptr
  //POST: nodes parent pointer is set to p
  void setParent(node* p) { parent = p; }

  //PRE : none
  //POST: returns nodes color (true = RED, false = BLACK)
  bool getColor() { return isRed; }

  //PRE : none
  //POST: returns nodes data
  int getData() { return data; }

  //PRE : none
  //POST: returns pointer to nodes left child
  node* getLeft() { return left; }
  
  //PRE : none
  //POST: returns pointer to nodes right child
  node* getRight() { return right; }

  //PRE : none
  //POST: returns pointer to nodes parent
  node* getParent() { return parent; }
};
