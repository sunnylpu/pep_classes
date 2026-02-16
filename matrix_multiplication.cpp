#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;

// ==================== BASIC MATRIX MULTIPLICATION ====================
// Time Complexity: O(n^3)
// Space Complexity: O(1) - excluding result matrix
vector<vector<int>> matrixMultiply(const vector<vector<int>> &A,
                                   const vector<vector<int>> &B) {
  int rowsA = A.size();
  int colsA = A[0].size();
  int rowsB = B.size();
  int colsB = B[0].size();

  // Check if multiplication is possible
  if (colsA != rowsB) {
    cout << "Matrix multiplication not possible!" << endl;
    return {};
  }

  // Result matrix will be rowsA x colsB
  vector<vector<int>> result(rowsA, vector<int>(colsB, 0));

  // Multiply matrices
  for (int i = 0; i < rowsA; i++) {
    for (int j = 0; j < colsB; j++) {
      for (int k = 0; k < colsA; k++) {
        result[i][j] += A[i][k] * B[k][j];
      }
    }
  }

  return result;
}

// ==================== OPTIMIZED MATRIX MULTIPLICATION ====================
// Cache-friendly version with loop reordering
vector<vector<int>> matrixMultiplyOptimized(const vector<vector<int>> &A,
                                            const vector<vector<int>> &B) {
  int rowsA = A.size();
  int colsA = A[0].size();
  int rowsB = B.size();
  int colsB = B[0].size();

  if (colsA != rowsB) {
    cout << "Matrix multiplication not possible!" << endl;
    return {};
  }

  vector<vector<int>> result(rowsA, vector<int>(colsB, 0));

  // Reordered loops for better cache performance
  for (int i = 0; i < rowsA; i++) {
    for (int k = 0; k < colsA; k++) {
      int temp = A[i][k];
      for (int j = 0; j < colsB; j++) {
        result[i][j] += temp * B[k][j];
      }
    }
  }

  return result;
}

// ==================== STRASSEN'S MATRIX MULTIPLICATION ====================
// Divide and Conquer approach - O(n^2.807)
// Works best for large matrices that are powers of 2
vector<vector<int>> addMatrix(const vector<vector<int>> &A,
                              const vector<vector<int>> &B) {
  int n = A.size();
  vector<vector<int>> result(n, vector<int>(n));
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
      result[i][j] = A[i][j] + B[i][j];
  return result;
}

vector<vector<int>> subtractMatrix(const vector<vector<int>> &A,
                                   const vector<vector<int>> &B) {
  int n = A.size();
  vector<vector<int>> result(n, vector<int>(n));
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
      result[i][j] = A[i][j] - B[i][j];
  return result;
}

vector<vector<int>> strassenMultiply(const vector<vector<int>> &A,
                                     const vector<vector<int>> &B) {
  int n = A.size();

  // Base case: 1x1 matrix
  if (n == 1) {
    return {{A[0][0] * B[0][0]}};
  }

  // Divide matrices into quadrants
  int newSize = n / 2;
  vector<vector<int>> A11(newSize, vector<int>(newSize));
  vector<vector<int>> A12(newSize, vector<int>(newSize));
  vector<vector<int>> A21(newSize, vector<int>(newSize));
  vector<vector<int>> A22(newSize, vector<int>(newSize));
  vector<vector<int>> B11(newSize, vector<int>(newSize));
  vector<vector<int>> B12(newSize, vector<int>(newSize));
  vector<vector<int>> B21(newSize, vector<int>(newSize));
  vector<vector<int>> B22(newSize, vector<int>(newSize));

  for (int i = 0; i < newSize; i++) {
    for (int j = 0; j < newSize; j++) {
      A11[i][j] = A[i][j];
      A12[i][j] = A[i][j + newSize];
      A21[i][j] = A[i + newSize][j];
      A22[i][j] = A[i + newSize][j + newSize];

      B11[i][j] = B[i][j];
      B12[i][j] = B[i][j + newSize];
      B21[i][j] = B[i + newSize][j];
      B22[i][j] = B[i + newSize][j + newSize];
    }
  }

  // Calculate 7 products (Strassen's formulas)
  vector<vector<int>> M1 =
      strassenMultiply(addMatrix(A11, A22), addMatrix(B11, B22));
  vector<vector<int>> M2 = strassenMultiply(addMatrix(A21, A22), B11);
  vector<vector<int>> M3 = strassenMultiply(A11, subtractMatrix(B12, B22));
  vector<vector<int>> M4 = strassenMultiply(A22, subtractMatrix(B21, B11));
  vector<vector<int>> M5 = strassenMultiply(addMatrix(A11, A12), B22);
  vector<vector<int>> M6 =
      strassenMultiply(subtractMatrix(A21, A11), addMatrix(B11, B12));
  vector<vector<int>> M7 =
      strassenMultiply(subtractMatrix(A12, A22), addMatrix(B21, B22));

  // Calculate result quadrants
  vector<vector<int>> C11 =
      addMatrix(subtractMatrix(addMatrix(M1, M4), M5), M7);
  vector<vector<int>> C12 = addMatrix(M3, M5);
  vector<vector<int>> C21 = addMatrix(M2, M4);
  vector<vector<int>> C22 =
      addMatrix(subtractMatrix(addMatrix(M1, M3), M2), M6);

  // Combine quadrants
  vector<vector<int>> result(n, vector<int>(n));
  for (int i = 0; i < newSize; i++) {
    for (int j = 0; j < newSize; j++) {
      result[i][j] = C11[i][j];
      result[i][j + newSize] = C12[i][j];
      result[i + newSize][j] = C21[i][j];
      result[i + newSize][j + newSize] = C22[i][j];
    }
  }

  return result;
}

// ==================== SPARSE MATRIX MULTIPLICATION ====================
// Efficient for matrices with many zeros
struct SparseElement {
  int row, col, value;
};

vector<SparseElement> sparseMatrixMultiply(const vector<SparseElement> &A,
                                           const vector<SparseElement> &B,
                                           int rowsA, int colsA, int colsB) {
  vector<SparseElement> result;
  vector<vector<int>> temp(rowsA, vector<int>(colsB, 0));

  // Create a map for quick lookup of B elements
  vector<vector<pair<int, int>>> B_map(colsA);
  for (const auto &elem : B) {
    B_map[elem.row].push_back({elem.col, elem.value});
  }

  // Multiply
  for (const auto &a_elem : A) {
    for (const auto &b_elem : B_map[a_elem.col]) {
      temp[a_elem.row][b_elem.first] += a_elem.value * b_elem.second;
    }
  }

  // Convert back to sparse format
  for (int i = 0; i < rowsA; i++) {
    for (int j = 0; j < colsB; j++) {
      if (temp[i][j] != 0) {
        result.push_back({i, j, temp[i][j]});
      }
    }
  }

  return result;
}

// ==================== UTILITY FUNCTIONS ====================
void printMatrix(const vector<vector<int>> &matrix) {
  for (const auto &row : matrix) {
    for (int val : row) {
      cout << setw(6) << val << " ";
    }
    cout << endl;
  }
}

void inputMatrix(vector<vector<int>> &matrix, int rows, int cols) {
  cout << "Enter matrix elements (" << rows << "x" << cols << "):" << endl;
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      cin >> matrix[i][j];
    }
  }
}

// ==================== MAIN FUNCTION ====================
int main() {
  cout << "========== MATRIX MULTIPLICATION DEMO ==========" << endl << endl;

  // Example 1: Basic 3x3 matrices
  cout << "Example 1: Basic Matrix Multiplication (3x3)" << endl;
  vector<vector<int>> A = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};

  vector<vector<int>> B = {{9, 8, 7}, {6, 5, 4}, {3, 2, 1}};

  cout << "Matrix A:" << endl;
  printMatrix(A);
  cout << "\nMatrix B:" << endl;
  printMatrix(B);

  vector<vector<int>> result = matrixMultiply(A, B);
  cout << "\nResult (A × B):" << endl;
  printMatrix(result);

  // Example 2: Non-square matrices
  cout << "\n\nExample 2: Non-Square Matrix Multiplication (2x3 × 3x2)" << endl;
  vector<vector<int>> C = {{1, 2, 3}, {4, 5, 6}};

  vector<vector<int>> D = {{7, 8}, {9, 10}, {11, 12}};

  cout << "Matrix C (2x3):" << endl;
  printMatrix(C);
  cout << "\nMatrix D (3x2):" << endl;
  printMatrix(D);

  vector<vector<int>> result2 = matrixMultiply(C, D);
  cout << "\nResult (C × D):" << endl;
  printMatrix(result2);

  // Example 3: Optimized multiplication
  cout << "\n\nExample 3: Optimized Matrix Multiplication" << endl;
  vector<vector<int>> result3 = matrixMultiplyOptimized(A, B);
  cout << "Result (Optimized):" << endl;
  printMatrix(result3);

  // Example 4: Strassen's algorithm (for power of 2 matrices)
  cout << "\n\nExample 4: Strassen's Algorithm (4x4)" << endl;
  vector<vector<int>> E = {
      {1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};

  vector<vector<int>> F = {
      {16, 15, 14, 13}, {12, 11, 10, 9}, {8, 7, 6, 5}, {4, 3, 2, 1}};

  cout << "Matrix E (4x4):" << endl;
  printMatrix(E);
  cout << "\nMatrix F (4x4):" << endl;
  printMatrix(F);

  vector<vector<int>> result4 = strassenMultiply(E, F);
  cout << "\nResult (Strassen's):" << endl;
  printMatrix(result4);

  // Example 5: Sparse matrix
  cout << "\n\nExample 5: Sparse Matrix Multiplication" << endl;
  vector<SparseElement> sparseA = {{0, 0, 5}, {0, 2, 3}, {1, 1, 2}};
  vector<SparseElement> sparseB = {{0, 0, 2}, {1, 1, 4}, {2, 0, 1}};

  cout << "Sparse Matrix A (non-zero elements): ";
  for (const auto &elem : sparseA) {
    cout << "(" << elem.row << "," << elem.col << "," << elem.value << ") ";
  }
  cout << "\n\nSparse Matrix B (non-zero elements): ";
  for (const auto &elem : sparseB) {
    cout << "(" << elem.row << "," << elem.col << "," << elem.value << ") ";
  }

  vector<SparseElement> sparseResult =
      sparseMatrixMultiply(sparseA, sparseB, 2, 3, 2);
  cout << "\n\nSparse Result (non-zero elements): ";
  for (const auto &elem : sparseResult) {
    cout << "(" << elem.row << "," << elem.col << "," << elem.value << ") ";
  }
  cout << endl;

  // Interactive mode
  cout << "\n\n========== INTERACTIVE MODE ==========" << endl;
  cout << "Do you want to multiply your own matrices? (1 for Yes, 0 for No): ";
  int choice;
  cin >> choice;

  if (choice == 1) {
    int rowsA, colsA, rowsB, colsB;

    cout << "Enter rows and columns for Matrix A: ";
    cin >> rowsA >> colsA;

    cout << "Enter rows and columns for Matrix B: ";
    cin >> rowsB >> colsB;

    if (colsA != rowsB) {
      cout << "Error: Number of columns in A must equal number of rows in B!"
           << endl;
      return 1;
    }

    vector<vector<int>> userA(rowsA, vector<int>(colsA));
    vector<vector<int>> userB(rowsB, vector<int>(colsB));

    inputMatrix(userA, rowsA, colsA);
    inputMatrix(userB, rowsB, colsB);

    vector<vector<int>> userResult = matrixMultiply(userA, userB);

    cout << "\nYour Result:" << endl;
    printMatrix(userResult);
  }

  return 0;
}
