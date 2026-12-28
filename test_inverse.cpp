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

// Change a string to a float
float toNumber(string s) {
    if (s == "") {
        error();
        return 0;
    }

    float number = 0;
    int decimalPlaces = 0;
    int sign = 1;
    int start = 0;
    bool decimal = false;
    bool hasDigit = false;

    if (s[0] == '-') {
        sign = -1;
        start = 1;
    }
    else if (s[0] == '+') {
        start = 1;
    }

    int i = start;
    int length = (int)s.length();
    for (; i < length; i++) {
        if (s[i] == 'e' || s[i] == 'E') {
            break;
        }
        if (s[i] == '.') {
            if (decimal == true) {
                error();
                return 0;
            }
            decimal = true;
        }
        else if (digit(s[i])) {
            hasDigit = true;
            int value = s[i] - '0';

            // Keep room for the next digit in a float
            if (number < 100000000.0f) {
                number = number * 10 + value;
            }
            else {
                decimalPlaces--;
            }
            if (decimal == true) {
                decimalPlaces++;
            }
        }
        else {
            error();
            return 0;
        }
    }

    if (hasDigit == false) {
        error();
        return 0;
    }

    int exponent = 0;
    int expSign = 1;
    if (i < length) {
        i++;  // Skip e or E
        if (i < length && (s[i] == '+' || s[i] == '-')) {
            if (s[i] == '-') {
                expSign = -1;
            }
            i++;
        }

        // Check if the exponent is missing
        if (i == length) {
            error();
            return 0;
        }
        for (; i < length; i++) {
            if (!digit(s[i])) {
                error();
                return 0;
            }
            if (exponent < 1000) {
                exponent = exponent * 10 + (s[i] - '0');
            }
        }
    }

    if (number == 0) {
        return 0;
    }

    // Move the decimal point and apply the exponent
    int power = expSign * exponent - decimalPlaces;
    float result = sign * number;

    if (power > 38 || power < -54) {
        error();
        return 0;
    }

    if (power >= 0) {
        result = result * pow(10.0f, (float)power);
    }
    else {
        // Split a large divisor to keep it within float range
        if (power < -38) {
            result = result / 1e20f;
            power = power + 20;
        }
        result = result / pow(10.0f, (float)(-power));
    }

    if (!isfinite(result) || result == 0) {
        error();
        return 0;
    }
    return result;
}

// Change a string to a complex number
Complex toComplex(string s) {
    if (s == "") {
        error();
        return Complex(0, 0);
    }
    if (s[s.length() - 1] != 'i') {
        return Complex(toNumber(s), 0);
    }
    s = s.substr(0, s.length() - 1);

    int pos = 0;
    for (int k = 1; k < (int)s.length(); k++) {
        if ((s[k] == '+' || s[k] == '-') &&
            s[k - 1] != 'e' && s[k - 1] != 'E') {
            pos = k;
            break;
        }
    }

    float r = 0;
    if (pos > 0) {
        r = toNumber(s.substr(0, pos));
    }

    string im = s.substr(pos);
    if (im == "" || im == "+") {
        return Complex(r, 1);
    }
    if (im == "-") {
        return Complex(r, -1);
    }
    return Complex(r, toNumber(im));
}

// Class for matrices
class Matrix {
private:
    int rows;
    int columns;
    vector<vector<Complex>> data;

    // Find the largest magnitude in each row
    vector<float> rowScales() {
        vector<float> scale(rows, 0);

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                if (data[i][j].magnitude() > scale[i]) {
                    scale[i] = data[i][j].magnitude();
                }
            }
        }
        return scale;
    }

    void subtractRow(int r, int k, Complex factor) {
        for (int j = 0; j < columns; j++) {
            Complex product = factor.mul(data[k][j]);
            data[r][j] = data[r][j].sub(product);
            if (!data[r][j].isOk()) {
                error();
                return;
            }
        }
    }

public:
    Matrix(int r, int c) {
        if (r < 1 || r > 100 || c < 1 || c > 100) {
            error();
            r = 1;
            c = 1;
        }

        rows = r;
        columns = c;
        data.resize(rows, vector<Complex>(columns));
    }

    void set(int i, int j, Complex x) {
        if (i < 0 || i >= rows || j < 0 || j >= columns) {
            error();
            return;
        }
        if (!x.isOk()) {
            error();
            return;
        }
        data[i][j] = x;
    }

    // add two matrices
    Matrix add(Matrix b) {
        if (rows != b.rows || columns != b.columns) {
            error();
            return Matrix(1, 1);
        }
        Matrix add(rows, columns);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                add.data[i][j] = data[i][j].add(b.data[i][j]);
                if (!add.data[i][j].isOk()) {
                    error();
                    return Matrix(1, 1);
                }
            }
        }
        return add;
    }

    // subtract two matrices
    Matrix subtract(Matrix b) {
        if (rows != b.rows || columns != b.columns) {
            error();
            return Matrix(1, 1);
        }
        Matrix sub(rows, columns);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                sub.data[i][j] = data[i][j].sub(b.data[i][j]);
                if (!sub.data[i][j].isOk()) {
                    error();
                    return Matrix(1, 1);
                }
            }
        }
        return sub;
    }

    // Multiply two matrices
    Matrix multiply(Matrix b) {
        if (columns != b.rows) {
            error();
            return Matrix(1, 1);
        }
        Matrix mul(rows, b.columns);

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < b.columns; j++) {
                Complex sum(0, 0);
                for (int k = 0; k < columns; k++) {
                    Complex product = data[i][k].mul(b.data[k][j]);
                    sum += product;
                }
                if (!sum.isOk()) {
                    error();
                    return Matrix(1, 1);
                }
                mul.data[i][j] = sum;
            }
        }
        return mul;
    }

    // Exchange rows and columns
    Matrix transpose() {
        Matrix trans(columns, rows);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                trans.data[j][i] = data[i][j];
            }
        }
        return trans;
    }

    // Raise a matrix to a positive integer power
    Matrix power(int x) {
        if (rows != columns || x <= 0) {
            error();
            return Matrix(1, 1);
        }
        Matrix original(rows, columns);
        original.data = data;
        Matrix Power(rows, columns);
        for (int i = 0; i < rows; i++) {
            Power.data[i][i] = Complex(1, 0);
        }

        while (x > 0) {
            if (x % 2 == 1) {
                Power = Power.multiply(original);
            }
            x = x / 2;
            if (x > 0) {
                original = original.multiply(original);
            }
            if (hasError) {
                return Matrix(1, 1);
            }
        }
        return Power;
    }

    // Calculate the determinant using Gaussian elimination
    Complex determinant() {
        if (rows != columns) {
            error();
            return Complex(0, 0);
        }

        Matrix Det(rows, columns);
        Det.data = data;
        vector<float> scale = rowScales();
        Complex det(1, 0);

        for (int k = 0; k < rows; k++) {
            int p = -1;
            float best = 0;

            for (int i = k; i < rows; i++) {
                if (scale[i] == 0) {
                    continue;
                }
                float value = Det.data[i][k].magnitude();
                float ratio = value / scale[i];
                if (ratio > best) {
                    best = ratio;
                    p = i;
                }
            }

            // Ignore tiny values left by rounding
            if (p == -1 || best <= EPS) {
                return Complex(0, 0);
            }

            if (p != k) {
                Det.data[k].swap(Det.data[p]);
                float temp = scale[k];
                scale[k] = scale[p];
                scale[p] = temp;
                det = det.mul(Complex(-1, 0));
            }

            for (int i = k + 1; i < rows; i++) {
                Complex factor = Det.data[i][k].div(Det.data[k][k]);
                if (hasError || !factor.isOk()) {
                    error();
                    return Complex(0, 0);
                }
                Det.subtractRow(i, k, factor);
                if (hasError) {
                    return Complex(0, 0);
                }
                Det.data[i][k] = Complex(0, 0);
            }
        }

        // Multiply the diagonal elements
        for (int i = 0; i < rows; i++) {
            det = det.mul(Det.data[i][i]);
            if (!det.isOk()) {
                error();
                return Complex(0, 0);
            }
        }
        return det;
    }

    // Calculate the inverse using Gauss-Jordan elimination
    Matrix inverse() {
        if (rows != columns) {
            error();
            return Matrix(1, 1);
        }

        Matrix Inv(rows, columns);
        Inv.data = data;
        vector<float> scale = rowScales();
        Matrix inv(rows, columns);

        // Start with an identity matrix
        for (int i = 0; i < rows; i++) {
            inv.data[i][i] = Complex(1, 0);
        }

        for (int k = 0; k < rows; k++) {
            int p = -1;
            float best = 0;

            for (int i = k; i < rows; i++) {
                if (scale[i] == 0) {
                    continue;
                }
                float value = Inv.data[i][k].magnitude();
                float ratio = value / scale[i];
                if (ratio > best) {
                    best = ratio;
                    p = i;
                }
            }

            // Ignore tiny values left by rounding
            if (p == -1 || best <= EPS) {
                error();
                return Matrix(1, 1);
            }

            if (p != k) {
                Inv.data[k].swap(Inv.data[p]);
                inv.data[k].swap(inv.data[p]);
                float temp = scale[k];
                scale[k] = scale[p];
                scale[p] = temp;
            }

            Complex pivot = Inv.data[k][k];
            for (int r = 0; r < rows; r++) {
                if (r == k) {
                    continue;
                }
                Complex factor = Inv.data[r][k].div(pivot);
                if (hasError || !factor.isOk()) {
                    error();
                    return Matrix(1, 1);
                }
                Inv.subtractRow(r, k, factor);
                if (hasError) {
                    return Matrix(1, 1);
                }
                inv.subtractRow(r, k, factor);
                if (hasError) {
                    return Matrix(1, 1);
                }
                Inv.data[r][k] = Complex(0, 0);
            }

            for (int j = 0; j < columns; j++) {
                Inv.data[k][j] = Inv.data[k][j].div(pivot);
                inv.data[k][j] = inv.data[k][j].div(pivot);
                if (hasError || !Inv.data[k][j].isOk() ||
                    !inv.data[k][j].isOk()) {
                    error();
                    return Matrix(1, 1);
                }
            }
        }
        return inv;
    }

    // Divide two matrices
    Matrix divide(Matrix b) {
        if (columns != b.rows) {
            error();
            return Matrix(1, 1);
        }
        Matrix inv = b.inverse();
        if (hasError) {
            return Matrix(1, 1);
        }
        Matrix div = multiply(inv);
        return div;
    }

    // Print the matrix
    void print() {
        if (hasError) {
            return;
        }
        cout << "[";
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                data[i][j].print();
                if (j < columns - 1) {
                    cout << " ";
                }
            }
            if (i < rows - 1) {
                cout << ";";
            }
        }
        cout << "]" << endl;
    }
};

// Read one line and remove spaces from its start and end
string readLine() {
    string s;
    if (!getline(cin, s)) {
        error();
        return "";
    }
    while (s != "" && space(s[s.length() - 1])) {
        s.erase(s.length() - 1);
    }
    while (s != "" && space(s[0])) {
        s.erase(0, 1);
    }
    if (s == "") {
        error();
        return "";
    }
    return s;
}

// Read a matrix from a string
Matrix readMatrix() {
    string s = readLine();
    if (hasError) {
        return Matrix(1, 1);
    }
    if (s.length() < 3 || s[0] != '[' || s[s.length() - 1] != ']') {
        error();
        return Matrix(1, 1);
    }
    s = s.substr(1, s.length() - 2);

    vector<vector<Complex>> values;
    vector<Complex> row;
    string word = "";
    s += ';';  // Read the last row too
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] != ';' && !space(s[i])) {
            word += s[i];
            continue;
        }
        if (word != "") {
            row.push_back(toComplex(word));
            if (hasError) {
                return Matrix(1, 1);
            }
            word = "";
        }
        if (row.size() > 100) {
            error();
            return Matrix(1, 1);
        }
        if (s[i] == ';') {
            if (row.size() == 0 || values.size() >= 100) {
                error();
                return Matrix(1, 1);
            }
            if (values.size() > 0 && row.size() != values[0].size()) {
                error();
                return Matrix(1, 1);
            }
            values.push_back(row);
            row.clear();
        }
    }

    Matrix m((int)values.size(), (int)values[0].size());
    for (int i = 0; i < (int)values.size(); i++) {
        for (int j = 0; j < (int)values[0].size(); j++) {
            m.set(i, j, values[i][j]);
        }
    }
    return m;
}

// Read a positive integer power
int readPower() {
    string s = readLine();
    if (hasError) {
        return 0;
    }
    int x = 0;
    for (int i = 0; i < (int)s.length(); i++) {
        if (!digit(s[i])) {
            error();
            return 0;
        }
        int value = s[i] - '0';
        if (x > (2147483647 - value) / 10) {
            error();
            return 0;
        }
        x = x * 10 + value;
    }
    if (x == 0) {
        error();
        return 0;
    }
    return x;
}



int main() {
    Matrix a(2, 2);

    a.set(0, 0, Complex(4));
    a.set(0, 1, Complex(7));
    a.set(1, 0, Complex(2));
    a.set(1, 1, Complex(6));

    cout << "Inverse Test:" << endl;
    a.inverse().print();

    Matrix b(2, 2);
    Matrix c(2, 2);

    b.set(0, 0, Complex(2));
    b.set(0, 1, Complex(4));
    b.set(1, 0, Complex(6));
    b.set(1, 1, Complex(8));

    c.set(0, 0, Complex(2));
    c.set(0, 1, Complex(0));
    c.set(1, 0, Complex(0));
    c.set(1, 1, Complex(4));

    cout << "Division Test:" << endl;
    b.divide(c).print();

    return 0;
}
