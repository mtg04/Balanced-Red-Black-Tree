-----Purpose of Program-----

	This program reads a sequence of integers from an input file
	and inserts them into a red black tree in the order they
	appear. After all insertions, the program prints the final
	red black tree structure in a horizontal format where each
	node is displayed as (key, color)

	The program then verifies that the resulting tree satisfies
	all five red black tree properties, printing whether each
	property passes or fails. 

-----How to Compile / Run-----

	While in the program directory, type:

	make

	This will compile all source files and create an executable
	named 'main'

	To run the program, type:

	./main <input_file>

	where '<input_file>' is the name of a text file containing the
	list of integers to be inserted into the red black tree.

-----Input File Format-----

	The input file should contain a list of integers separated by
	spaces or newlines. All integers will be inserted into the
	tree in the given order. Example:

	10 5 15 1 7 12 20

-----Program Behavior-----

Correctly Accomplishes:
1) Inserts integers into a red black tree while maintaining
   red black balancing rules.
2) Performs the required rotations and recoloring operations
   during insertion fix up.
3) Prints the final tree in a horizontal format, showing parent child
   structure clearly.
4) Verifies the following red black tree properties:
   - Every node is either red or black.
   - The root is black.
   - Every leaf is black.
   - Red nodes have black children.
   - Every path from a node to its descendant NIL nodes contains
     the same number of black nodes.

Does Not Correctly Accomplish:
1) The program assumes a properly formatted input file. Empty files
   may cause errors.
2) The program only supports insertion.
