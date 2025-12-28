#include "EncodeMessage.h"
#include <cmath>
#include <bitset>


// Default Constructor
EncodeMessage::EncodeMessage() {

}

// Destructor
EncodeMessage::~EncodeMessage() {
    
}
// fibonacci
int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}
bool isPrime(int n) {
    if (n <= 1) {
        return false;
    }
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

// Function to encode a message into an image matrix
ImageMatrix EncodeMessage::encodeMessageToImage(const ImageMatrix &img, const std::string &message, const std::vector<std::pair<int, int>>& positions) {
    std::vector<int> asciiValues;
    std::string binary;

    for (char character : message) {
        int asciiValue = static_cast<int>(character);
        asciiValues.push_back(asciiValue);
    }
    for (int i =0;i<asciiValues.size();i++){
        if(isPrime(i)){
            asciiValues[i]+= fibonacci(i);
        }
    }
    for(int i=0; i<asciiValues.size();i++){
        std::string binaryString = std::bitset<7>(asciiValues[i]).to_string();
        binary+=binaryString;
    }
    ImageMatrix image_embeding = img;
    for(auto index_pixel : positions){
        int my_value= img.get_data(index_pixel.first,index_pixel.second);
        int modded=my_value%2;
        if(modded==0 && my_value==1){
            my_value-=1;
        }
        if(modded==1 && my_value==0){
            my_value+=1;
        }
        image_embeding.set_data(index_pixel.first,index_pixel.second,my_value);
    }
return image_embeding;
}
