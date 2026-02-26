#include <iostream>
#include <fstream>
#include "rbTree.h"

using std::cout;
using std::endl;
using std::ifstream;

int main(int argc, char* argv[]) {

  if(argc != 2) {
    cout << "Error: Expected ./main <input_file>\n";
  } else {
    ifstream inFile(argv[1]);
    if (!inFile) {
      cout << "Error: Could not open file.\n";
    } else {
      int d;
      rbTree myTree;
      while (inFile >> d) {
	node* n = new node(d);
	myTree.rbInsert(n);
	myTree.printTree(myTree.getRoot());
	cout << endl;
	myTree.verifyRBTree();
	cout << endl;
      }
      inFile.close();
      cout << "Final red black tree: \n\n";
      myTree.printTree(myTree.getRoot());
      cout << endl;
      myTree.verifyRBTree();
    }
  }
  
  return 0;
}
