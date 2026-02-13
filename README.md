# Mini-Project 3: Image Denoising Program 
This is a C++ program that removes noise from greyscale images and it does this using a mean filter. 

## How to Compile 
```bash 
clang++ src/main.cpp -o main 
```
## How to Run the Program 
```bash
./main <input.txt> <output.txt> mean <iterations> 
```
**Example**
```bash 
./main tests/test1.txt output.txt mean 1 
```

## Input File 
- The First Line is formatted as : `rows cols`
- The Next Line is: pixel values from 0 to 255 

**Example**
```
3 3 
50 50 50 
50 200 50 
50 50 50 
```
## How it Actually Works 
- Uses a 3 x 3 mean filter to each pixel 
- Averages each pixel with its neighbors (8)
- Uses border clamping which replicates the edge pixels 
- Can be done with multiple iterations 

## Demo 
```
presthi@Presthikas-MacBook-Pro MiniProject3_CopilotPoweredImageDenoising % clang++ src/main.cpp -o main
presthi@Presthikas-MacBook-Pro MiniProject3_CopilotPoweredImageDenoising % ./main tests/test1.txt output.tx
t mean 1
Denoising completed. Output written to output.txt
presthi@Presthikas-MacBook-Pro MiniProject3_CopilotPoweredImageDenoising % cat output.txt
3 3
44 44 44 
44 44 44 
44 44 44 
```

## Copilot Use 

### What did Copilot Help With 
- The File Functions: suggested structure with ifstream and ofstream <fstream>
- Mean filter loop for nested loop structure and averaging 
- Generated the argc validation and the code 
- The basic functions and structure for the code 

### What I Did and Verified 
- I put in a line for what I wanted for copilot to help with 
- Basic Structure and Logic 
- Organization of Code 
- Test file creation and the tests cases themselves 
- The verification along with the correct answers 
- The Documentation 
- The README.md and TESTING.md files along with the 3 tests 

### Bugs that Copilot Missed 
- It did not include this at the beginning: #include <algorithm> 
- It forgot the int& rows, int& cols: bool readMatrix(const string& filename, vector<vector<int>>& matrix, int& rows, int& cols) 
- It missed the Border Handling which means it did not check bounds. It suggested accesing matrix elemnts directly: matrix [row+dr][col+dc]. This would make it crash if it had to handle pixels or the edge/borders. 

## Project Structure 
```
MiniProject3_CopilotPoweredImageDenoising/
- src/ ---> main.cpp
- tests/ ---> test1.txt, test2.txt, test3.txt
- README.md 
- TESTING.md 
```
