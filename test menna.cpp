// test_input_validation.cpp
// Written by Menna Allah Adel (ID: 2500626)
// Tests Input & Validation functions: readLine, readMatrix, readPower

#include <iostream>
#include <string>
using namespace std;

int main() {
    cout << "=== Testing Input & Validation ===" << endl << endl;

    // Test 1: Valid Matrix
    cout << "Test 1 (Valid Matrix) - Enter: [1 2; 3 4]" << endl;
    hasError = false;
    Matrix m1 = readMatrix();
    if (!hasError) {
        cout << "Expected: [1 2;3 4]" << endl;
        cout << "Actual:   "; m1.print();
        cout << "Result:   PASS" << endl;
    } else {
        cout << "Result:   FAIL" << endl;
    }
    cout << endl;

    // Test 2: Missing Brackets Error
    cout << "Test 2 (Missing Brackets) - Enter: 1 2; 3 4" << endl;
    hasError = false;
    readMatrix();
    if (hasError) cout << "Expected: ERROR | Actual: ERROR -> PASS" << endl;
    else cout << "Result:   FAIL" << endl;
    cout << endl;

    // Test 3: Different Row Sizes Error
    cout << "Test 3 (Row Mismatch) - Enter: [1 2; 3 4 5]" << endl;
    hasError = false;
    readMatrix();
    if (hasError) cout << "Expected: ERROR | Actual: ERROR -> PASS" << endl;
    else cout << "Result:   FAIL" << endl;
    cout << endl;

    // Test 4: Invalid Power Error
    cout << "Test 4 (Invalid Power) - Enter: 0" << endl;
    hasError = false;
    readPower();
    if (hasError) cout << "Expected: ERROR | Actual: ERROR -> PASS" << endl;
    else cout << "Result:   FAIL" << endl;

    return 0;
}
