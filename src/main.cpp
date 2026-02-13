// Image Denoising Program 
// denoises a greyscale image repressented as 2D martrix with neighboring filter 
// Image denoising program
// reads greyscale image matrix from txt file (not real)
// usage: denoise input.txt output.txt mean iterations 
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <string>
#include <algorithm> //it did not include this
using namespace std;

//Function read matrix from file
// Format is first line "rows cols" then matrix data (0-255)
bool readMatrix(const string& filename, vector<vector<int>>& matrix, int& rows, int& cols) { // int& rows, int& cols
    ifstream infile(filename);
    if (!infile.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        return false;
    }
    
    infile >> rows >> cols;
    matrix.resize(rows, vector<int>(cols));
    
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            infile >> matrix[i][j];
        }
    }
    
    infile.close();
    return true;
}


//Function write matrix to file 
bool writeMatrix(const string& filename, const vector<vector<int>>& matrix, int rows, int cols) {
    ofstream outfile(filename);
    if (!outfile.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        return false;
    }
    
    outfile << rows << " " << cols << endl;
    for (const auto& row : matrix) {
        for (const auto& val : row) {
            outfile << val << " ";
        }
        outfile << endl;
    }
    
    outfile.close();
    return true;
}

// Get pixel value and use border clamping (edge pixels)
int getPixel(const vector<vector<int>>& matrix, int x, int y) {
    int rows = matrix.size();
    int cols = matrix[0].size();
    
    // Border clamping
    x = max(0, min(x, rows - 1));
    y = max(0, min(y, cols - 1));
    
    return matrix[x][y];
}

// Apply the 3x3 mean filter to a pixel
// average all 9 neighbors 
int applyMeanFilter(const vector<vector<int>>& matrix, int x, int y) {
    int sum = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            sum += getPixel(matrix, x + i, y + j);
        }
    }
    return sum / 9; // average of 9 pixels
}


// Denoise the matrix with mean filter 
// supports multiple iterations
void denoiseMatrix(vector<vector<int>>& matrix, int rows, int cols, int iterations) {
    vector<vector<int>> temp = matrix; // temporary matrix for storing results
    for (int iter = 0; iter < iterations; ++iter) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                temp[i][j] = applyMeanFilter(matrix, i, j);
            }
        }
        matrix = temp; // update original matrix with denoised values
    }
}


    // Main function 
    // command line arguments and denoise 
int main(int argc, char* argv[]) {
    if (argc != 5) {
        cerr << "Usage: " << argv[0] << " input.txt output.txt mean iterations" << endl;
        return 1;
    }   

    string inputFile = argv[1];
    string outputFile = argv[2];
    int iterations = stoi(argv[4]);
    
    vector<vector<int>> matrix;
    int rows, cols;
    
    if (!readMatrix(inputFile, matrix, rows, cols)) {
        return 1;
    }
    
    denoiseMatrix(matrix, rows, cols, iterations);
    
    if (!writeMatrix(outputFile, matrix, rows, cols)) {
        return 1;
    }
    
    cout << "Denoising completed. Output written to " << outputFile << endl;
    return 0;
}


