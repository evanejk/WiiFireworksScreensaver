
#ifndef WORDBANK_H
#define WORDBANK_H

#ifdef __cplusplus
#include <string>
#include <vector>
class WordBank {
    public:
    static void read_file_example(std::string& fileNameString);
    static void fillWordBank();
	static std::vector<std::string> wordBank;
	static std::string learnText;
    static std::string fileNameString;
    static int healthWordIndex;
    static std::string myString;
    static std::string myWord;
    static int myWordIndex;

};


extern "C" {
#endif
    void setupWordBank();
    void read_file_example();
#ifdef __cplusplus
}
#endif



#endif // WORDBANK_H
