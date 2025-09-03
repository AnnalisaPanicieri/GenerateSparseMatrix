// SparseMatrixConverter.cpp.cpp : Questo file contiene la funzione 'main', in cui inizia e termina l'esecuzione del programma.
//

#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <unordered_map>
#include <string>
#include <sstream>
#include <fstream>
#include <unordered_map>
#include <algorithm>
#include <boost/version.hpp>
#include <boost/numeric/ublas/matrix_sparse.hpp>
#include <boost/numeric/ublas/io.hpp>

#include "parser.h"

using namespace std;

int main()
{
	string filename = "C:/Users/annal/Desktop/CMAPF c++/Gen_Nodes_Blocking_Tables/FEMSA/SV/Segments.csv";
	vector<vector<int>> Segments;

	std::unordered_map<int, vector<int>> blocking_startEndPoint_map;
	int numNodes = 0;

	// Read numbero of nodes from csv data
	string NodeFileName = "C:/Users/annal/Desktop/CMAPF c++/Gen_Nodes_Blocking_Tables/FEMSA/SV/Points.csv";
	nodesParser(NodeFileName, numNodes);
	numNodes = 4400;

	// Read file datas
	SE_Parser(filename, Segments, blocking_startEndPoint_map);
	vector<vector<int>> m(numNodes, vector<int>(numNodes));

	// Fill the adj matrix with zeros
	for (int i = 0; i < numNodes; i++) {
		for (int j = 0; j < numNodes; j++) {
			m[i][j] = 0;
		}
	}

	// Usa start point ed end point dei segmenti per definire la matrice sparsa
	//boost::numeric::ublas::compressed_matrix<int> matrice(blocking_startEndPoint_map.size(), 3);

	//Itero sul file e per ogni startpoint - endpoint creo l'arco
	for (int i = 0; i < Segments.size(); i++) {
		//matrice(blocking_startEndPoint_map[i][1],blocking_startEndPoint_map[i][2]) = 1; 
		m[Segments[i][1]][Segments[i][2]] = 1; // TODO cambia con tempo di percorrenza


	}

	ofstream myfile;
	myfile.clear();
	myfile.open("sparseMatrix.csv");
	for (int i = 0; i < m.size(); i++){
		for (int j = 0; j < m[i].size(); j++)
		{
			myfile << m[i][j] << ",";
		}
		myfile << endl;
	}

	myfile.close();
	std::cout << "File Generated Correctly!";
	return 0;

}
