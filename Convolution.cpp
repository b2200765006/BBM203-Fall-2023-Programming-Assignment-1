#include <iostream>

#include "Convolution.h"

// Default constructor
Convolution::Convolution() {
    kernelHeight=3;
    kernelWidth=3;
    stride=1;
    padding=true;
    customKernel=new double*[kernelHeight];
    for(int i = 0;i<kernelHeight;i++){
        customKernel[i]=new double[kernelWidth];
        for(int j = 0;j<kernelWidth;j++){
            customKernel[i][j]=1;
        }
    }
}

// Parametrized constructor for custom kernel and other parameters
Convolution::Convolution(double** customKernel, int kh, int kw, int stride_val, bool pad){
   this-> kernelHeight=kh;
    this->kernelWidth=kw;
    if(stride_val > 0) {
        this->stride = stride_val;
    } else {
        this->stride = 1;
    }

    this->padding=pad;
    this->customKernel=new double*[kernelHeight];

    for(int i = 0;i<kernelHeight;i++){
        this->customKernel[i]=new double[kernelWidth];

        for(int j = 0;j<kernelWidth;j++){
            this->customKernel[i][j]= customKernel[i][j];
        }
    }

}

// Destructor
Convolution::~Convolution() {
    if (customKernel != nullptr) {
        for (int i = 0; i < kernelHeight; i++) {
            delete[] customKernel[i];
        }
        delete[] customKernel;
    }
}

// Copy constructor
Convolution::Convolution(const Convolution &other){
    kernelHeight=other.kernelHeight;
    kernelWidth=other.kernelWidth;
    if(other.stride > 0) {
        stride = other.stride;
    } else {
        stride = 1;
    }
    padding=other.padding;
    customKernel = new double*[kernelHeight];
    for(int i = 0; i < kernelHeight; ++i) {
        customKernel[i] = new double[kernelWidth];
        for(int j = 0; j < kernelWidth; ++j) {
            customKernel[i][j] = other.customKernel[i][j];
        }
    }


}

// Copy assignment operator
Convolution& Convolution::operator=(const Convolution &other) {
    if(this == &other){
        return *this;
    }
    if (customKernel != nullptr) {
        for (int i = 0; i < kernelHeight; ++i) {
            delete[] customKernel[i];
        }
        delete[] customKernel;
        }
    kernelHeight = other.kernelHeight;
    kernelWidth = other.kernelWidth;
    stride = other.stride;
    padding = other.padding;

    if (other.customKernel != nullptr) {
        customKernel = new double*[kernelHeight];
        for (int i = 0; i < kernelHeight; i++) {
            customKernel[i] = new double[kernelWidth];
            for (int j = 0; j < kernelWidth; j++) {
                customKernel[i][j] = other.customKernel[i][j];
            }
        }
    }
    return *this;


}


// Convolve Function: Responsible for convolving the input image with a kernel and return the convolved image.
ImageMatrix Convolution::convolve(const ImageMatrix& input_image) const {

    if(!(padding)){
        int convolvedHeight= ((input_image.get_height() - kernelHeight + 2*padding) / stride)+1;
        int convolvedWidth= ((input_image.get_width() - kernelWidth + 2*padding) / stride)+1;
        ImageMatrix *convolvedImage= new ImageMatrix(convolvedHeight,convolvedWidth);
        for(int i =0;i<convolvedHeight;i++){
            for(int j=0; j<convolvedWidth;j++){
                double value=0;
                for(int h =0;h<kernelHeight;h++){
                    for(int w =0;w<kernelWidth;w++) {
                        if(i+h < input_image.get_height() && j + w < input_image.get_width()) {
                            value += input_image.get_data(i+h,j+w) * customKernel[h][w];

                        }
                    }

                }
                convolvedImage->set_data(i,j,value);

            }
        }
        return *convolvedImage;
    }
    else{
        int paddingHeight= ((input_image.get_height() + 2*padding) / stride);
        int paddingWidth= ((input_image.get_width()  + 2*padding) / stride);

        ImageMatrix *paddingImage= new ImageMatrix(paddingHeight,paddingWidth);
        for(int i = 1;i<paddingHeight-1;i++){
            for(int j =1;j<paddingWidth-1;j++){
                paddingImage->set_data(i,j,input_image.get_data(i-1,j-1));
            }

        }

        ImageMatrix *convolvedImage = new ImageMatrix((input_image.get_height() - kernelHeight + 2 + 1 / stride) , (input_image.get_width() - kernelWidth + 2 + 1) / stride);
        for(int i = 0;i< input_image.get_height(); i++){
            for(int j = 0;j< input_image.get_width(); j++){
                double value =0;
                for(int h = 0;h<kernelHeight;h++){
                    for(int w = 0;w<kernelWidth;w++){
                        if(i+h < paddingHeight && j + w < paddingWidth) {
                            value += paddingImage->get_data(i+h,j+w) * customKernel[h][w];

                         }

                    }
                }
                convolvedImage->set_data(i,j,value);
            }

        }
        return *convolvedImage;

    }
}

