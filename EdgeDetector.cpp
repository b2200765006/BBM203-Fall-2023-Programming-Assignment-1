// EdgeDetector.cpp

#include "EdgeDetector.h"
#include <cmath>

#include "EdgeDetector.h"
#include <cmath>

// Default constructor
EdgeDetector::EdgeDetector() {
    Gx = new double*[3];
    Gy = new double*[3];
    Gx[0]= new double[3]{-1.0,0.0,1.0};
    Gx[1]= new double[3]{-2.0,0.0,2.0};
    Gx[1]= new double[3]{-1.0,0.0,1.0};
    Gy[0]= new double[3]{-1.0,-2.0,-1.0};
    Gy[1]= new double[3]{0.0,0.0,0.0};
    Gy[2]= new double[3]{1.0,2.0,1.0};


}

// Destructor
EdgeDetector::~EdgeDetector() {
    for (int i = 0; i < 3; i++) {
        delete[] Gx[i];
        delete[] Gy[i];
    }

    delete[] Gx;
    delete[] Gy;


}

// Detect Edges using the given algorithm
std::vector<std::pair<int, int>> EdgeDetector::detectEdges(const ImageMatrix& input_image) {
    Convolution *convolve_x= new Convolution(Gx,3,3,1,true);
    Convolution *convolve_y= new Convolution(Gy,3,3,1,true);
    ImageMatrix edge_x_image = convolve_x->convolve(input_image);
    ImageMatrix edge_y_image = convolve_y->convolve(input_image);
    std::vector<std::vector<int>> twoDimensionalVector(edge_x_image.get_height(), std::vector<int>(edge_x_image.get_width(),0));
    for(int i = 0; i<edge_x_image.get_height();i++){
        for(int j = 0;j<edge_x_image.get_width();j++){
            twoDimensionalVector[i][j] = std::sqrt(std::pow(edge_x_image.get_data(i,j),2) + std::pow(edge_y_image.get_data(i,j),2));
        }
    }
    double summarize =0;
    for(int i = 0;i<twoDimensionalVector.size();i++){
        for(int j = 0;j<twoDimensionalVector.size();j++){
            summarize+= twoDimensionalVector[i][j];

        }
    }
    double avarage = summarize/(edge_x_image.get_height()*edge_x_image.get_width());
    std::vector<std::pair<int, int>> Coordinates;
    for(int i = 0;i<twoDimensionalVector.size();i++){
        for(int j = 0;j<twoDimensionalVector.size();j++){
            if (twoDimensionalVector[i][j] > avarage){
                Coordinates.push_back({i,j});
            }

        }
    }
    return Coordinates;







}

