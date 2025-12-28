#include "ImageSharpening.h"

// Default constructor
ImageSharpening::ImageSharpening() {
    kernel_Height=3;
    kernel_width=3;
    blurring_kernel= new double * [kernel_Height];
    for(int i =0; i < kernel_Height; i++){
        blurring_kernel[i] = new double[kernel_width];
        for(int j = 0; j < kernel_width; j++){
            blurring_kernel[i][j] = 1.0 / 9.0;
        }
    }

}

ImageSharpening::~ImageSharpening(){
    if (blurring_kernel != nullptr) {
        for (int i = 0; i < kernel_Height; i++) {
            delete[] blurring_kernel[i];
        }
        delete[] blurring_kernel;
    }

}

ImageMatrix ImageSharpening::sharpen(const ImageMatrix& input_image, double k) {
    Convolution *convolve= new Convolution(blurring_kernel, 3, 3, 1, true);

    ImageMatrix noisy_Image= convolve->convolve(input_image);

    ImageMatrix sharpen= input_image + (input_image-noisy_Image)*k;

    for(int i =0;i<sharpen.get_height();i++){
        for(int j = 0;j<sharpen.get_width();j++){
            if(sharpen.get_data(i,j)>255){
                sharpen.set_data(i,j,255);
            }
            if(sharpen.get_data(i,j)<0){
                sharpen.set_data(i,j,0);
            }
        }
    }
    return sharpen;
}
