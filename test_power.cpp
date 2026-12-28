#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using Matrix = std::vector<std::vector<double>>;

// Default to running all three blocks if no -DRUN_* flag is passed.
#if !defined(RUN_MULTIPLY) && !defined(RUN_POWER) && !defined(RUN_ROUTER)
#define RUN_MULTIPLY 1
#define RUN_POWER 1
#define RUN_ROUTER 1
#endif

namespace assem_tests {

void print_matrix(const Matrix& M) {
    for (const auto& row : M) {
        for (double v : row) {
            std::cout << v << " ";
        }
        std::cout << "\n";
    }
}

Matrix multiply(const Matrix& A, const Matrix& B) {
    if (A.empty() || B.empty() || A[0].size() != B.size()) {
        throw std::invalid_argument("Dimension mismatch: cols(A) must equal rows(B).");
    }
    const size_t rows = A.size();
    const size_t inner = B.size();
    const size_t cols = B[0].size();
    Matrix C(rows, std::vector<double>(cols, 0.0));

    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            double sum = 0.0;
            for (size_t k = 0; k < inner; ++k) {
                sum += A[i][k] * B[k][j];
            }
            if (!std::isfinite(sum)) {
                throw std::overflow_error("Overflow or NaN detected in dot product.");
            }
            C[i][j] = sum;
        }
    }
    return C;
}

Matrix identity_matrix(size_t n) {
    Matrix I(n, std::vector<double>(n, 0.0));
    for (size_t i = 0; i < n; ++i) {
        I[i][i] = 1.0;
    }
    return I;
}

Matrix matrix_power(const Matrix& A, int exp) {
    if (A.empty() || A.size() != A[0].size()) {
        throw std::invalid_argument("Matrix must be square for power.");
    }
    if (exp < 1) {
        throw std::invalid_argument("Exponent must be >= 1.");
    }
    Matrix result = identity_matrix(A.size());
    Matrix original = A;
    int x = exp;

    while (x > 0) {
        if (x % 2 == 1) {
            result = multiply(result, original);
        }
        x /= 2;
        if (x > 0) {
            original = multiply(original, original);
        }
    }
    return result;
}

struct ParseResult {
    bool ok = true;
    std::string error;
    Matrix A;
    std::string op;
    Matrix B;
    int power = 0;
};

ParseResult route_demo(std::istream& in) {
    ParseResult out;
    size_t rA = 0, cA = 0;
    if (!(in >> rA >> cA) || rA == 0 || cA == 0) {
        out.ok = false;
        out.error = "Invalid dimensions for A.";
        return out;
    }
    out.A.assign(rA, std::vector<double>(cA, 0.0));
    for (size_t i = 0; i < rA; ++i) {
        for (size_t j = 0; j < cA; ++j) {
            if (!(in >> out.A[i][j])) {
                out.ok = false;
                out.error = "Failed reading matrix A.";
                return out;
            }
        }
    }

    if (!(in >> out.op)) {
        out.ok = false;
        out.error = "Missing operator.";
        return out;
    }

    if (out.op == "^") {
        if (!(in >> out.power)) {
            out.ok = false;
            out.error = "Missing exponent.";
        }
        return out;
    }

    if (out.op == "+" || out.op == "-" || out.op == "*") {
        size_t rB = 0, cB = 0;
        if (!(in >> rB >> cB) || rB == 0 || cB == 0) {
            out.ok = false;
            out.error = "Invalid dimensions for B.";
            return out;
        }
        out.B.assign(rB, std::vector<double>(cB, 0.0));
        for (size_t i = 0; i < rB; ++i) {
            for (size_t j = 0; j < cB; ++j) {
                if (!(in >> out.B[i][j])) {
                    out.ok = false;
                    out.error = "Failed reading matrix B.";
                    return out;
                }
            }
        }
        return out;
    }

    out.ok = false;
    out.error = "Unsupported operator: " + out.op;
    return out;
}

void run_multiply_tests() {
    std::cout << "\n--- Multiplication Tests ---\n";
    try {
        Matrix A = {{1, 2, 3}, {0, 1, 4}};
        Matrix B = {{2, 1}, {1, 0}, {3, 2}};
        std::cout << "[PASS/VALID] 2x3 * 3x2:\n";
        print_matrix(multiply(A, B));
    } catch (const std::exception& e) {
        std::cout << "[FAIL] " << e.what() << "\n";
    }

    try {
        Matrix A = {{1, 0, 2}, {3, 1, 1}};
        Matrix B = {{4, 5}, {6, 7}};
        print_matrix(multiply(A, B));
        std::cout << "[FAIL] Expected dimension error.\n";
    } catch (const std::exception& e) {
        std::cout << "[EXPECTED ERROR] " << e.what() << "\n";
    }
}

void run_power_tests() {
    std::cout << "\n--- Power Tests ---\n";
    try {
        Matrix A = {{1, 2}, {3, 1}};
        std::cout << "[PASS/VALID] [1 2; 3 1] ^ 5:\n";
        print_matrix(matrix_power(A, 5));
    } catch (const std::exception& e) {
        std::cout << "[FAIL] " << e.what() << "\n";
    }

    try {
        Matrix A = {{1, 2, 3}, {4, 5, 6}};
        print_matrix(matrix_power(A, 2));
        std::cout << "[FAIL] Expected non-square error.\n";
    } catch (const std::exception& e) {
        std::cout << "[EXPECTED ERROR] " << e.what() << "\n";
    }

    try {
        Matrix A = {{1, 2}, {0, 1}};
        print_matrix(matrix_power(A, 0));
        std::cout << "[FAIL] Expected exponent error.\n";
    } catch (const std::exception& e) {
        std::cout << "[EXPECTED ERROR] " << e.what() << "\n";
    }
}

void run_router_tests() {
    std::cout << "\n--- Router Tests ---\n";
    struct Case {
        std::string label;
        std::string input;
    };
    std::vector<Case> cases = {
        {"Dispatch *", "2 3 1 2 3 0 1 4 * 3 2 2 1 1 0 3 2"},
        {"Dispatch ^", "2 2 1 2 3 1 ^ 5"},
        {"Dispatch Invalid Op", "2 2 1 2 3 4 % 2 2 1 0 0 1"},
    };

    for (const auto& c : cases) {
        std::istringstream iss(c.input);
        ParseResult res = route_demo(iss);
        std::cout << c.label << " -> ";
        if (res.ok) {
            std::cout << "Routed to '" << res.op << "' (A=" << res.A.size() << "x" << res.A[0].size();
            if (res.op == "^") {
                std::cout << ", exp=" << res.power;
            } else {
                std::cout << ", B=" << res.B.size() << "x" << res.B[0].size();
            }
            std::cout << ")\n";
        } else {
            std::cout << "Error: " << res.error << "\n";
        }
    }
}

}  // namespace assem_tests

int main() {
#if RUN_MULTIPLY
    assem_tests::run_multiply_tests();
#endif
#if RUN_POWER
    assem_tests::run_power_tests();
#endif
#if RUN_ROUTER
    assem_tests::run_router_tests();
#endif
    return 0;
}
