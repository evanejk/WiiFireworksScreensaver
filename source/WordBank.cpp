#include "WordBank.h"
#include <fstream>
#include <string.h>
#include <vector>
#include <sstream>
#include <set>
#include <iostream>
#include <grrlib.h>

#include <gccore.h>
#include <wiiuse/wpad.h>

std::vector<std::string> WordBank::wordBank = {"defaultWordBank"};
std::string WordBank::learnText = "leantextdefault1 leantextdefault2 leantextdefault3 leantextdefault4";
std::string WordBank::fileNameString = "file.txt";
std::string WordBank::myString = "DEFAULT STRING";
std::string WordBank::myWord = "DEFAULT_WORD";
int WordBank::myWordIndex = 0;



int WordBank::healthWordIndex = 0;

void read_file_example() {


    //WordBank::learnText = "opendir76123";
// 1. Declare the variables
    u8 *fileData = NULL; // The pointer that will hold the file contents
    const char *fileName = WordBank::fileNameString.c_str();

    // 2. Call the function
    // We pass the ADDRESS of our pointer (&fileData)
    // so the function can change what fileData points to.
    int fileLength = GRRLIB_LoadFile(fileName, &fileData);

    // 3. Check the return code
    if (fileLength > 0) {
        // SUCCESS: File was loaded, fileLength is the size in bytes
        WordBank::learnText = {"file_loaded_success"};
        // ... Your code to process the file data goes here ...
        // 1. Cast the u8* (byte array) to a const char* //    (required for the string constructor).
        const char* rawChars = reinterpret_cast<const char*>(fileData);
        // 2. Create a std::string from the pointer and the known length.
        //    This is the safest way as it doesn't require the file data
        //    to be null-terminated and it handles any embedded nulls correctly.
        std::string fileContent(rawChars, fileLength);

        WordBank::learnText = fileContent;
        //WordBank::learnText = "made_it_here_2332773";

    } else if (fileLength == 0) {
        WordBank::learnText = {"file_empty"};
    } else {
        // FAILURE: Handle the error codes
        // printf("   Failed to load file '%s'. Error Code: %d\n", fileName, fileLength);

        switch (fileLength) {
            case -1:
                WordBank::learnText = {"file_not_found"};
                break;
            case -2:
                WordBank::learnText = {"out_of_memory"};
                break;
            case -3:
                WordBank::learnText = {"file_read_error"};
                break;
            default:
                WordBank::learnText = {"unknown_error"};
                break;
        }
    }

    // 4. IMPORTANT: Free the memory
    // Only call free() if memory was successfully allocated.
    // In our success case (fileLength > 0), fileData is a valid pointer.
    // In the empty file case (fileLength == 0), the function sets fileData to NULL.
    	//closedir(pdir);

    if (fileData != NULL) {
        free(fileData);
        printf(" Memory freed.\n");
    }

    return;
}
static std::vector<std::string> splitString(std::string& s, char delimiter) {
    // 1. Create a stringstream from the input string 's'.
    // A stringstream allows you to treat a string like a stream (like cin or cout).
    std::stringstream ss(s);

    std::string segment;
    std::vector<std::string> parts;

    // 2. Use std::getline to extract segments delimited by the specified character.
    // std::getline(stream, string_variable, delimiter) reads characters from the stream
    // and stores them into the string_variable until the delimiter is found.
    // It returns true as long as it successfully reads a line/segment.
    while (std::getline(ss, segment, delimiter)) {
        // 3. Add the extracted segment to the vector.
        parts.push_back(segment);
    }
    return parts;
}

void WordBank::fillWordBank() {
    // get all the words from file.txt
    std::vector<std::string> allWords = splitString(WordBank::learnText, ' ');
    // 1. Declare a set to store unique strings
    std::set<std::string> uniqueWordsSet;

    // 2. Iterate and insert
    // The set automatically handles the uniqueness check.
    for (const std::string& word : allWords) {
        uniqueWordsSet.insert(word);
    }

    // uniqueWordsSet now contains all unique words, sorted alphabetically.

    std::vector<std::string> stringVector(
        uniqueWordsSet.begin(),
        uniqueWordsSet.end()
    );



    WordBank::wordBank = stringVector;
}

void setupWordBank() {
    read_file_example();
    WordBank::fillWordBank();
    WordBank::healthWordIndex = 0;
    for(;WordBank::healthWordIndex < WordBank::wordBank.size();WordBank::healthWordIndex++){
        if(WordBank::wordBank[WordBank::healthWordIndex] == "health"){
            break;
        }
    }
    return;
}
