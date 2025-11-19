#ifdef __cplusplus
#include <vector>
#include "Neuron.h"
using namespace std;

class Brain {
    public:
	static string brainFileName;
	static int promptSize;
	static int layerSize;
	static vector<Brain> loadBrains();
	static vector<int> compute(vector<Brain> brains, vector<int> inputs);
	static string nextWord();

	Brain();
	int compute(vector<int> inputs);
	vector<Neuron> layer1;
	vector<Neuron> layer2;
	vector<Neuron> layer3;
	int score;
};
extern "C" {
#endif
    void loadBrains();
    void insertHealthWord();
    void insertSelectedWord();
#ifdef __cplusplus
}
#endif

