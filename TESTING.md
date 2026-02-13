#Testing File 
# Testing Guide for User 

## How to Compile Code 
```bash 
clang++ src/main.cpp -o main 
```

## Test Cases for Code 

### Test 1: Small Matrix (also manually verify output)
**Purpose: 3x3 small matrix with results that can be verified manually**

**Input File: tests/test1.txt**
```
3 3
25 25 25 
25 200 25
25 25 25 
```

**Run the Following Commands:**
```bash 
clang++ src/main.cpp -o main 
./main tests/test1.txt output1.txt mean 1
cat output1.txt
```

**Expected Output:**
```
3 3 
44 44 44 
44 44 44
44 44 44
```

**Reason: The center pixel is 200 and the other pixels that are 25 average together. The values average with the neighbors (8) which results in the number 44.**

-------------------------------------------------------

### Test 2: Matrix with Impulse Noise ("salt and pepper")

**Purpose: Test Denoising on Impulse Noises(0-255)**

**Input File: tests/test2.txt**
```
5 5 
50 0 50 255 50 
0 50 50 50 255
50 50 255 50 50 
255 50 50 0 50 
50 255 50 50 0 
```
**Run the Following Commands:**
```bash 
clang++ src/main.cpp -o main 
./main tests/test2.txt output2.txt mean 1 
cat output2.txt 
```
**Expected Output: Extremes should be smoothed from ( 0 and 255) to (20-140), which are intermediate values**

**Reason: Mean Filter Removes Noisy Pixels with Neighbors by eliminating extreme values**

----------------------------------------------------

### Test 3: Border Handling Test 

**Purpose: Verify that the Edge Pixels can be Handled without Crashing** 

**Input File: tests/test3.txt**
```
3 3 
100 100 100 
100 0 100
100 100 100 
```
**Run the Following Commands:**
```bash 
clang++ src/main.cpp -o main 
./main tests/test3.txt output3.txt mean 1 
cat output3.txt 
```

**Expected Output:**
```
3 3 
88 88 88
88 88 88 
88 88 88
```
**Reason: The 0 in the middle averages with its 8 neighbors (800/9). The edge pixels use clamping and do not crash.**

--------------------------------------------------------

## SUCCESSFUL PROGRAMS MUST MEET THIS: 
1. Compiles without errors
2. All 3 tests run succesfully 
3. Output values stay with [0,255]
4. Noisy pixels are smoothed with averaging 
5. No crashes at borders 


