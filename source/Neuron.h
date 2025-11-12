#include <iostream>
#include <vector>
using namespace std;

class Neuron {
public:
	vector<int> coefficents;
	int output;
	int numberOfInputs; //same as how many coefficents
	Neuron();
	int compute(vector<int> inputs);
};
