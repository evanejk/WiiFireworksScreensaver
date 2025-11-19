#include <iostream>
#include <fstream>
#include "Brain.h"
#include <filesystem>
#include <cstdio>
#include <vector>
#include <string>

#include <grrlib.h>

#include <gccore.h>
#include <unordered_map>

#include <wiiuse/wpad.h>
#include "WordBank.h"
using namespace std;

string Brain::brainFileName = "brain.ptbrain";
int Brain::promptSize = 50;
int Brain::layerSize = 20;
int m = 0;
int maxCount = 0;


static std::vector<Brain> brains;
static vector<int> nnInputs;
static vector<int> nnOutputs;

static string testString;
Brain::Brain() {

}
void insertHealthWord(){
    for (int i = 0;i < nnInputs.size() - 1;i++) {
         nnInputs[i] = nnInputs[i + 1];
    }
    nnInputs[nnInputs.size() - 1] = WordBank::healthWordIndex;
    std::stringstream ss;
    ss << "m0:" << WordBank::wordBank[WordBank::healthWordIndex];
    WordBank::myString = ss.str();
}
void insertSelectedWord(){
    for (int i = 0;i < nnInputs.size() - 1;i++) {
         nnInputs[i] = nnInputs[i + 1];
    }
    nnInputs[nnInputs.size() - 1] = WordBank::myWordIndex;
    std::stringstream ss;
    ss << "m0:" << WordBank::wordBank[WordBank::myWordIndex];
    WordBank::myString = ss.str();
}
void computeOutputs() {
    nnOutputs.clear();
    nnOutputs = Brain::compute(brains, nnInputs);

    for (int i = 0;i < nnOutputs.size();i++) {
        nnOutputs[i] = nnOutputs[i] % WordBank::wordBank.size();
    }
        // 1. Setup the Frequency Map
    // Key: The wordNumber element
    // Value: The count
    unordered_map<int, int> counts;

    // Variables to track the result
    int mode_element = 0;
    int max_count = 0;

    // 2. Count Frequencies and Find Mode (Single Pass - O(N))
    for (const int& element : nnOutputs) {
        // Increment the count for the current element
        int current_count = ++counts[element];

        // Check if this element is the new mode
        if (current_count > max_count) {
            max_count = current_count;
            mode_element = element;
        }
    }
    if(max_count == 1){
        //std::random_device rd;
        //std:mt19937 gen(rd());
            srand(time(NULL));

        mode_element = nnOutputs[rand() % nnOutputs.size()];
    }
    maxCount = max_count;
    m = mode_element;
}

string Brain::nextWord(){
    computeOutputs();
    for (int i = 0;i < nnInputs.size() - 1;i++) {
         nnInputs[i] = nnInputs[i + 1];
    }
    nnInputs[nnInputs.size() - 1] = m;
    std::stringstream ss;
    ss << "m" << maxCount << ":" << WordBank::wordBank[m];
    return ss.str();
    //return testString;
    //return WordBank::wordBank[rand() % WordBank::wordBank.size()];
}

int Brain::compute(vector<int> inputs) {//just 1
    //layer 1
    vector<int> layer1Results;
    for (Neuron neuron : layer1) {
        layer1Results.push_back(neuron.compute(inputs));
    }
    //layer 2
    vector<int> layer2Results;
    for (Neuron neuron : layer2) {
        layer2Results.push_back(neuron.compute(layer1Results));
    }
    //layer 3
    int layer3Result = 0;
    for (Neuron neuron : layer3) {
        for (int i = 0;i < (int) layer2Results.size();i++) {
            layer3Result = layer3Result + (layer2Results[i] * neuron.coefficents[i]);
        }
    }
    return layer3Result;
}

vector<int> Brain::compute(vector<Brain> brains, vector<int> inputs){//for a bunch of them
    vector<int> results;
    for (Brain brain : brains) {
        results.push_back(brain.compute(inputs));
    }
    return results;
}

void loadBrains(){
    int index2 = 0;
    while (true) {//fill prompt
        nnInputs.push_back(index2++);
        if (nnInputs.size() >= Brain::promptSize) {
            break;
        }
    }
    u8 *fileData = NULL; // The pointer that will hold the file contents
    const char *fileName = "brain.ptbrain";
    std::vector<int> read_data;
    int32_t *data_ptr;
    // 2. Call the function
    // We pass the ADDRESS of our pointer (&fileData)
    // so the function can change what fileData points to.
    int fileLength = GRRLIB_LoadFile(fileName, &fileData);
    // 3. Check the return code
    if (fileLength > 0) {
        // SUCCESS: File was loaded, fileLength is the size in bytes
        // ... Your code to process the file data goes here ...
        // read the data back
        // Calculate how many integers were stored
        size_t num_elements = fileLength / sizeof(int); //works

        // Resize the vector to hold the incoming data
        read_data.clear();

        //testString = std::to_string(num_elements);

        for(int offset = 0; offset < fileLength;offset += 4){
            uint32_t littleEndianValue = (uint32_t)fileData[offset]        | // Byte 0
                             (uint32_t)fileData[offset + 1] << 8 | // Byte 1
                             (uint32_t)fileData[offset + 2] << 16 | // Byte 2
                             (uint32_t)fileData[offset + 3] << 24; // Byte 3

            read_data.push_back((int32_t)littleEndianValue);
        }
        //testString = std::to_string(read_data[0]); //


    } else if (fileLength == 0) {
        //WordBank::learnText = {"file_empty"};
    } else {
        // FAILURE: Handle the error codes
        // printf("   Failed to load file '%s'. Error Code: %d\n", fileName, fileLength);

        switch (fileLength) {
            case -1:
                //WordBank::learnText = {"file_not_found"};
                break;
            case -2:
                //WordBank::learnText = {"out_of_memory"};
                break;
            case -3:
                //WordBank::learnText = {"file_read_error"};
                break;
            default:
                //WordBank::learnText = {"unknown_error"};
                break;
        }
    }
    if (fileData != NULL) {
        free(fileData);
        const int* data_ptr = read_data.data();
        int numberOfBrains = *data_ptr; //read number of brains
//testString = std::to_string(numberOfBrains);
        data_ptr++;
        //cout << numberOfBrains << endl;
        brains.reserve(numberOfBrains);
        for (int brainNumber = 0;brainNumber < numberOfBrains;brainNumber++) { // loop brains
            Brain brain = Brain();

            int numberOfNeurons = *data_ptr; //read number of neurons
            data_ptr++;

            brain.layer1.reserve(numberOfNeurons);
            for (int neuronNumber = 0;neuronNumber < numberOfNeurons;neuronNumber++) {

                int numberOfCoefficents = *data_ptr;
                data_ptr++;

                Neuron neuron = Neuron();
                //cout << "numberOfCoefficents " << numberOfCoefficents << endl;
                neuron.numberOfInputs = numberOfCoefficents;
                for (int coefficentNumber = 0; coefficentNumber < numberOfCoefficents; coefficentNumber++) {
                    neuron.coefficents.push_back(*data_ptr);
                    data_ptr++;
                }

                brain.layer1.push_back(neuron);

            }
            //cout << "layer 1 loaded" << endl;



            numberOfNeurons = *data_ptr; //read number of neurons
            data_ptr++;

            brain.layer2.reserve(numberOfNeurons);
            for (int neuronNumber = 0;neuronNumber < numberOfNeurons;neuronNumber++) {

                int numberOfCoefficents = *data_ptr;
                data_ptr++;

                Neuron neuron = Neuron();
                //cout << "numberOfCoefficents " << numberOfCoefficents << endl;
                neuron.numberOfInputs = numberOfCoefficents;
                for (int coefficentNumber = 0; coefficentNumber < numberOfCoefficents; coefficentNumber++) {
                    neuron.coefficents.push_back(*data_ptr);
                    data_ptr++;
                }

                brain.layer2.push_back(neuron);

            }
            //cout << "layer 2 loaded" << endl;



            numberOfNeurons = *data_ptr; //read number of neurons
            data_ptr++;

            brain.layer3.reserve(numberOfNeurons);
            for (int neuronNumber = 0;neuronNumber < numberOfNeurons;neuronNumber++) {

                int numberOfCoefficents = *data_ptr;
                data_ptr++;

                Neuron neuron = Neuron();
                //cout << "numberOfCoefficents " << numberOfCoefficents << endl;
                neuron.numberOfInputs = numberOfCoefficents;
                for (int coefficentNumber = 0; coefficentNumber < numberOfCoefficents; coefficentNumber++) {
                    neuron.coefficents.push_back(*data_ptr);
                    data_ptr++;
                }

                brain.layer3.push_back(neuron);

            }
            //cout << "layer 3 loaded" << endl;
            brains.push_back(brain);
        }
    }
}




