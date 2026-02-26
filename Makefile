main: main.o rbTree.o
	g++ main.o rbTree.o -o main

main.o: main.cc rbTree.cc rbTree.h
	g++ -c main.cc

rbTree.o: rbTree.cc rbTree.h node.h
	g++ -c rbTree.cc
