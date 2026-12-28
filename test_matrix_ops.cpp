// test_eslam.cpp
// Written by Eslam
// Tests Basic Matrix Operations: add, subtract, transpose, print

#include <iostream>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

// Note: Include your project header or paste Complex & Matrix definitions above if compiling standalone.

int passed = 0;
int total = 0;

void check(string name, bool ok) {
    total++;
    if (ok) {
        passed++;
        cout << "PASS  ";
    } else {
        cout << "FAIL  ";
    }
    cout << name << endl;
}

int main() {
    cout << "=== Testing Basic Matrix Operations (Eslam) ===" << endl << endl;

    hasError = false;

    // Sample 2x2 matrices:
    // A = [1 -2.5; 4 5.2]
    // B = [3 4.5; -1 2.8]
    Matrix A(2, 2);
    A.set(0, 0, Complex(1, 0));    A.set(0, 1, Complex(-2.5, 0));
    A.set(1, 0, Complex(4, 0));    A.set(1, 1, Complex(5.2, 0));

    Matrix B(2, 2);
    B.set(0, 0, Complex(3, 0));    B.set(0, 1, Complex(4.5, 0));
    B.set(1, 0, Complex(-1, 0));   B.set(1, 1, Complex(2.8, 0));

    // Test 1: Addition (A + B)
    cout << "Test 1 (Addition):" << endl;
    Matrix sum = A.add(B);
    check("Addition no error", !hasError);
    cout << "Expected: [4 2;3 8]" << endl;
    cout << "Actual:   "; sum.print();
    cout << endl;

    // Test 2: Subtraction (A - B)
    cout << "Test 2 (Subtraction):" << endl;
    Matrix diff = A.subtract(B);
    check("Subtraction no error", !hasError);
    cout << "Expected: [-2 -7;5 2.4]" << endl;
    cout << "Actual:   "; diff.print();
    cout << endl;

    // Test 3: Transpose (A^T)
    cout << "Test 3 (Transpose):" << endl;
    Matrix trans = A.transpose();
    check("Transpose no error", !hasError);
    cout << "Expected: [1 4;-2.5 5.2]" << endl;
    cout << "Actual:   "; trans.print();
    cout << endl;

    // Test 4: Size Mismatch Error in Addition
    cout << "Test 4 (Size Mismatch Error in Add):" << endl;
    hasError = false;
    Matrix C(2, 3);
    A.add(C);
    check("Size mismatch sets hasError", hasError);
    cout << endl;

    cout << passed << "/" << total << " passed" << endl;
    return (passed == total) ? 0 : 1;
}
