#include <iostream>
#include "Neuron.h"
#include <random>
using namespace std;

Neuron::Neuron(){
    output = 0;
    numberOfInputs = 0;
}

int Neuron::compute(vector<int> inputs){
	int result = 0;
	for (int i = 0;i < inputs.size();i++) {
		result = result + (inputs[i] * coefficents[i]);
	}
	if (result > 0) {
		output = 1;
	}
	else {
		output = 0;
	}
	return output;
}
