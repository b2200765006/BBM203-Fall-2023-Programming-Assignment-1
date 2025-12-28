// DecodeMessage.cpp

#include "DecodeMessage.h"
#include <iostream>
#include <bitset>

// Default constructor
DecodeMessage::DecodeMessage() {
    // Nothing specific to initialize here
}

// Destructor
DecodeMessage::~DecodeMessage() {
    // Nothing specific to clean up
}


std::string DecodeMessage::decodeFromImage(const ImageMatrix& image, const std::vector<std::pair<int, int>>& edgePixels) {
    std::string total;
    for(auto coordinate:edgePixels){
      int a=image.get_data()[coordinate.first][coordinate.second];
      int modded=a%2;
      total += std::to_string(modded);
    }
    for(int i = 0;i<7;i++){
        if(total.size()%7!=0){
            total = "0" + total;
        } else{
            break;
        }
    }
    int len = 7;
    int numChunks = total.length() / len;
    std::vector<int> binary;

    for (int i = 0; i < numChunks; i++) {
        std::string chunk = total.substr(i * len, len);
        int decimalValue = std::bitset<7>(chunk).to_ulong();
        if(decimalValue<=32){
            decimalValue +=33;
            binary.push_back(decimalValue);
        }
        if(decimalValue>=127){
            decimalValue = 126;
            binary.push_back(decimalValue);
        }

    }
    std::string result;

    for (int number : binary) {
        char character = static_cast<char>(number);
        result += character;
    }

    return result;



}

