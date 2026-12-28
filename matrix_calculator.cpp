#include <iostream>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

// check if an error happened
bool hasError = false;

// mark an error
void error() {
    hasError = true;
}

// check if a character is a digit
bool digit(char c) {
    return c >= '0' && c <= '9';
}

// chech if character is a space 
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

    // add two complex numbers
    Complex add(Complex b) {
        float r = real + b.real;
        float i = imag + b.imag;
        return Complex(r, i);
    }

    void operator += (Complex b) {
        real += b.real;
        imag += b.imag;
    }


    // substract two complex numbers
    Complex sub(Complex b) {
        float r = real - b.real;
        float i = imag - b.imag;
        return Complex(r, i);
    }

    // multiply two complex numbers
    // (a + bi)(c + di) = (ac - bd) + (ad + bc)i
    Complex mul(Complex b) {
        float r = real * b.real - imag * b.imag;
        float i = real * b.imag + imag * b.real;
        return Complex(r, i);
    }

    // divide two complex numbers 
    // Real part = (ac + bd) / (c^2 + d^2)
    // Imaginary part = (bc - ad) / (c^2 + d^2)
    Complex div(Complex b) {
        double x = b.real;
        double y = b.imag;
        double denominator = x * x + y *y;

        // check for division by zero 
        if (denominator == 0) {
            error();
            return Complex(0, 0);
        }

        float r = (real * x + imag *y) / denominator;
        float i = (imag * x - real * y) / denominator;
        return Complex(r, i);
    }
    // Check if both parts of the complex number are finite
    bool isOk() {
        return isfinite(real) && isfinite(imag);
    }

    // calculate magnitude of complex number
    float magnitude() {
        float magn = hypot(real, imag);
        return magn;
    }

    void print() {
        if (imag == 0) {
            if (real == 0)
                cout << 0;      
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

// change a string to float
float toNumber(string s) {
    if (s == "") {
        error();
        return 0;
    }
    double number = 0;
    double divisor = 1;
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
    for (; i < s.length(); i++) {
        if (s[i] == 'e' || s[i] == 'E') break;    // Stop at the exponent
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
            number = number * 10 + value;
            if (decimal == true) {
                divisor = divisor * 10;
            }
            if (!isfinite(number) || !isfinite(divisor)) {
                error();
                return 0;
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
    if (i < s.length()) {
        i++;  // Skip e or E
        if (i < s.length() && (s[i] == '+' || s[i] == '-')) {     // Check the exponent sign
            if (s[i] == '-') expSign = -1;
            i++;
        }
        // Check if the exponent is missing
        if (i == s.length()) {
            error();
            return 0;
        }
        // Read the exponent digits
        for (; i < s.length(); i++) {
            if (!digit(s[i])) {
                error();
                return 0;
            }
            // Avoid integer overflow
            if (exponent < 1000)
                exponent = exponent * 10 + (s[i] - '0');
        }
    }

    if (number == 0) return 0;

    // Apply the exponent
    double value = sign * (number / divisor)
        * pow(10.0, expSign * exponent);

    // Check if the result exceeds the float range
    if (!isfinite(value) || fabs(value) > 3.4028234663852886e38) {
        error();
        return 0;
    }
    float result = value;
    // Check for underflow to zero
    if (result == 0) error();

    return result;
}
// Change a string to a complex number
Complex toComplex(string s) {
    if (s == "") {
        error();
        return Complex(0, 0);
    }
    if (s[s.length() - 1] != 'i'){
        return Complex(toNumber(s), 0);
}
    s = s.substr(0, s.length() - 1);   

    int pos = 0;
    for (int k = 1; k < s.length(); k++) {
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

// class for matrices 
class Matrix {
private:
    int rows;
    int columns;
    vector<vector<Complex>>data;
    vector<float> rowScales() {

        vector<float> scale(rows, 0);

        for (int i = 0; i < rows; i++)
            for (int j = 0; j < columns; j++)
                if (data[i][j].magnitude() > scale[i])
                    scale[i] = data[i][j].magnitude();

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
    // Add two matrices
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
    // Subtract two matrices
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
    // multiply two matrices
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


    // Transpose the matrix (exchange rows and columns)
    Matrix transpose() {

        // Reverse the dimensions of the original matrix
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
        while (x > 0){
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

    // calculate determinant using Gaussian Elimination 
    Complex determinant() {
        if (rows != columns) {
            error();
            return Complex(0, 0);
        }

        Matrix Det(rows, columns);
        Det.data = data;
        vector<float> scale = rowScales();     // Calculate the scale of each row
        Complex det(1, 0);     //initialize determinant to one
        for (int k = 0; k < rows; k++) {
            int p = -1;
            double best = 0;
            for (int i = k; i < rows; i++) {
                // Skip zero rows
                if (scale[i] == 0) continue;
                // Calculate the scaled ratio
                double value = Det.data[i][k].magnitude();
                double ratio = value / scale[i];
                if (ratio > best) {
                    best = ratio;
                    p = i;
                }
            }

            // Check if a non-zero pivot exists
            if (p == -1) {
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
                if (hasError) return Complex(0, 0);
            }
        }
        for (int i = 0; i < rows; i++) {
            det = det.mul(Det.data[i][i]);
            if (!det.isOk()) {
                error();
                return Complex(0, 0);
            }
        }
        return det;
    }

    // calculate matrix inverse using Gauss-Jordan Elimination
    Matrix inverse() {
        if (rows != columns) {
            error();
            return Matrix(1, 1);
        }
        Matrix Inv(rows, columns);
        Inv.data = data;
        vector<float> scale = rowScales();
        Matrix inv(rows, columns);

        for (int i = 0; i < rows; i++) {
            inv.data[i][i] = Complex(1, 0);
        }

        for (int k = 0; k < rows; k++) {
            int p = -1;
            double best = 0;

            for (int i = k; i < rows; i++) {
                if (scale[i] == 0) continue;
                double value = Inv.data[i][k].magnitude();
                double ratio = value / scale[i];
                if (ratio > best) {
                    best = ratio;
                    p = i;
                }
            }
            if (p == -1) {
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
                if (hasError) return Matrix(1, 1);
                inv.subtractRow(r, k, factor);
                if (hasError) return Matrix(1, 1);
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

    //Divide two matrices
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
    //print the Matrix
    void print() {
        if (hasError) return;
        cout << "[";
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                data[i][j].print();
                if (j < columns - 1) cout << " ";
            }
            if (i < rows - 1) cout << ";";
        }
        cout << "]" << endl;
    }
};

// read one line and remove the spaces from its start and end
string readLine() {
    string s;
    if (!getline(cin, s)) {
        error();
        return "";
    }
    while (s != "" && space(s[s.length() - 1])) 
        s.erase(s.length() - 1);
    while (s != "" && space(s[0]))
        s.erase(0, 1);
    if (s == "") {
        error();
        return"";
    }
    return s;
}
//read a matrix from a string
Matrix readMatrix() {
    string s = readLine();
    if (hasError) return Matrix(1, 1);

    if (s.length() < 3 || s[0] != '[' || s[s.length() - 1] != ']') {
        error();
        return Matrix(1, 1);
    }
    s = s.substr(1, s.length() - 2);   

    vector<vector<Complex> > values;
    vector<Complex> row;
    string word = "";
    s += ';';                          // so the last row is read too
    for (int i = 0; i < s.length(); i++) {
        if (s[i] != ';' && !space(s[i])) {
            word += s[i];
            continue;
        }  
        if (word != "") {
                row.push_back(toComplex(word));
                if (hasError) return Matrix(1, 1);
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
    Matrix m(values.size(), values[0].size());
    for (int i = 0; i < values.size(); i++)
        for (int j = 0; j < values[0].size(); j++)
            m.set
            (i, j, values[i][j]);
    return m;
}
// Read a positive integer power
int readPower() {
    string s = readLine();
    if (hasError) return 0;
    int x = 0;
    for (int i = 0; i < s.length(); i++){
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
    Matrix a = readMatrix();
    if (hasError) {
        cout << "ERROR" << endl;
        return 0;
    }

    string op = readLine();

    if (op == "+") a.add(readMatrix()).print();

    else if (op == "-") a.subtract(readMatrix()).print();

    else if (op == "*") a.multiply(readMatrix()).print();

    else if (op == "/") a.divide(readMatrix()).print();

    else if (op == "^") a.power(readPower()).print();

    else if (op == "T") a.transpose().print();

    else if (op == "I") a.inverse().print();

    else if (op == "D") {
        Complex det = a.determinant();
        if (!hasError) {
            det.print();
            cout << endl;
        }
    }
    else error();
    if (hasError) cout << "ERROR" << endl;

    return 0;
}
