#include <iostream>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

// Check if an error happened
bool hasError = false;

// Compare the pivot with the size of its row
const float EPS = 0.000001f;

// Mark an error
void error() {
    hasError = true;
}

// Check if a character is a digit
bool digit(char c) {
    return c >= '0' && c <= '9';
}

// Check if a character is a space
bool space(char c) {
    return c == ' ' || c == '\t' || c == '\r';
}

class Complex {
private:
    float real;
    float imag;

public:
    Complex(float r = 0, float i = 0) {
        real = r;
        imag = i;
    }

    // Add two complex numbers
    Complex add(Complex b) {
        float r = real + b.real;
        float i = imag + b.imag;
        return Complex(r, i);
    }

    void operator += (Complex b) {
        real += b.real;
        imag += b.imag;
    }

    // Subtract two complex numbers
    Complex sub(Complex b) {
        float r = real - b.real;
        float i = imag - b.imag;
        return Complex(r, i);
    }

    // (a + bi)(c + di) = (ac - bd) + (ad + bc)i
    Complex mul(Complex b) {
        float r = real * b.real - imag * b.imag;
        float i = real * b.imag + imag * b.real;
        return Complex(r, i);
    }

    // Divide two complex numbers
    Complex div(Complex b) {
        float x = b.real;
        float y = b.imag;
        if (x == 0 && y == 0) {
            error();
            return Complex(0, 0);
        }

        // Scale both numbers before squaring x and y
        float scale = fabs(x);
        if (fabs(y) > scale) {
            scale = fabs(y);
        }

        x = x / scale;
        y = y / scale;
        float a = real / scale;
        float c = imag / scale;
        float denominator = x * x + y * y;

        float r = (a * x + c * y) / denominator;
        float i = (c * x - a * y) / denominator;
        return Complex(r, i);
    }

    // Check both parts of the complex number
    bool isOk() {
        return isfinite(real) && isfinite(imag);
    }

    // Calculate the magnitude of a complex number
    float magnitude() {
        float magn = hypot(real, imag);
        return magn;
    }
    void print() {
        if (imag == 0) {
            if (real == 0) {
                cout << 0;
            }
            else {
                cout << real;
            }
            return;
        }
        if (real != 0) {
            cout << real;
            if (imag > 0) {
                cout << "+";
            }
        }
        if (imag == 1) {
            cout << "i";
        }
        else if (imag == -1) {
            cout << "-i";
        }
        else {
            cout << imag << "i";
        }
    }
};


int passed = 0;
int total = 0;
void check(string name, bool ok) {
    total++;
    if (ok) {
        passed++;
        cout << "PASS  ";
    }
    else {
        cout << "FAIL  ";
    }
    cout << name << endl;
}

bool same(Complex actual, Complex expected) {
    return actual.sub(expected).magnitude() < EPS;
}

int main() {
    Complex a(3, 4);
    Complex b(1, -2);

    check("Default constructor", same(Complex(), Complex(0, 0)));
    check("Addition", same(a.add(b), Complex(4, 2)));
    check("Subtraction", same(a.sub(b), Complex(2, 6)));
    check("Multiplication", same(a.mul(b), Complex(11, -2)));
    check("Division", same(a.div(b), Complex(-1, 2)));
    check("Magnitude", fabs(a.magnitude() - 5) < EPS);
    check("Original unchanged", same(a, Complex(3, 4)));
    a += b;
    check("Plus equals", same(a, Complex(4, 2)));
    check("Real only", same(Complex(7), Complex(7, 0)));
    check("Finite number", a.isOk());
    check("Infinity", !Complex(INFINITY, 0).isOk());
    check("No unexpected errors", !hasError);

    hasError = false;
    Complex result = a.div(Complex());
    check("Division by zero", hasError && same(result, Complex(0, 0)));
    cout << passed << "/" << total << " passed" << endl;

    cout << "Expected: i  -i  7  3+4i" << endl;
    cout << "Actual:   ";
    Complex(0, 1).print();
    cout << "  ";
    Complex(0, -1).print();
    cout << "  ";
    Complex(7).print();
    cout << "  ";
    Complex(3, 4).print();
    cout << endl;

    if (passed == total) return 0;
    return 1;
}


