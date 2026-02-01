// Matrix.cpp
#include "Matrix.h"
#include <iostream>
#include <stdexcept> // for std::invalid_argument, std::out_of_range
#include <cmath>
#include <new>

using std::endl;
using std::cout;
//using std::string;
using std::invalid_argument;
using std::swap;
using std::fabs;

// Tolerance for zero comparisons
static constexpr float EPS = 0.000001f;

// ------------Constructors------------
// (1) rows×cols constructor: all zeros
Matrix::Matrix(int rows, int cols):
  rows_(rows),
  cols_(cols)
  {
    if (rows_ <= 0 || cols_ <= 0){
        throw invalid_argument("Matrix dimensions dimension must be positive");
     }

    data_ = new float*[rows_]; // Allocate an array of `rows_` pointers
    for (int i = 0; i < rows_; ++i){
      data_[i] = new float[cols_];
      for (int j = 0; j < cols_; ++j){
        data_[i][j] = 0.0f;
      }
    }
  }

// (2) Default constructor: 1×1 matrix, initialize value to 0
Matrix::Matrix():
  rows_(1),
  cols_(1)
{
  data_ = new float*[1];
  data_[0] = new float[1];
  data_[0][0] = 0.0f;
}

// (3) Copy constructor
Matrix::Matrix(const Matrix &M):
  rows_(M.rows_),
  cols_(M.cols_)
{
  data_ = new float*[rows_];
  for (int i = 0; i < rows_; ++i){
    data_[i] = new float[cols_];
    for (int j = 0; j < cols_; ++j){
      data_[i][j] = M.data_[i][j];
    }
  }
}
// ----------------------------------

// ------------Destructor------------
// Destructor: free all resources
Matrix::~Matrix(){
  if (data_ != nullptr){
    for (int i = 0; i < rows_; ++i){
      delete[] data_[i];
    }
    delete[] data_;
    data_ = nullptr;
  }
}
// ----------------------------------

// -------Methods & Functions--------
// (1) rows getter
int Matrix::get_rows() const{
  return rows_;
}

// (2) cols getter
int Matrix::get_cols() const{
  return cols_;
}

// Transpose: Creates and returns a brand-new
// Matrix whose dimensions are (cols_ × rows_)
Matrix& Matrix::transpose() {
  // allocate new block of size (cols_ × rows_)
  float** new_data = new float*[cols_];
  for (int i = 0; i < cols_; ++i) {
    new_data[i] = new float[rows_];
  }

  // fill it by swapping indices
  for (int r = 0; r < rows_; ++r) {
    for (int c = 0; c < cols_; ++c) {
      new_data[c][r] = data_[r][c];
    }
  }

  // free old storage
  for (int r = 0; r < rows_; ++r) {
    delete[] data_[r];
  }
  delete[] data_;

  // adopt new_data
  std::swap(rows_, cols_);
  data_ = new_data;
  return *this;
}

Matrix &Matrix::vectorize() {
  int new_cols = 1;
  int new_rows = rows_ * cols_;
  Matrix result(new_rows, new_cols);

  // “dst” goes from 0 to (rows_ * cols_ − 1)
  int dst = 0;
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      result(dst, 0) = data_[i][j];
      ++dst;
    }
  }
  *this = result;
  return *this;
}

//  Print each element of a matrix
void Matrix::plain_print() const{
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      cout << data_[i][j] << " ";
    }
    cout << endl;
  }
}

Matrix Matrix::dot(const Matrix &m) const{
  // Dimension check: must have exactly the same rows and columns
  if (rows_ != m.rows_ || cols_ != m.cols_){
    throw invalid_argument("dot: dimension mismatch");
  }

  // Create the result matrix
  Matrix result(rows_, cols_);

  // Dot product each element
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      result.data_[i][j] = this -> data_[i][j] * m.data_[i][j];
    }
  }

  return result;
}

// Returns the Frobenius norm of the given matrix
float Matrix::norm() const{
  float sum_squares = 0.0;
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      double val = static_cast<double>(data_[i][j]);
      sum_squares += (val * val);
    }
  }

  return static_cast<float>(sqrt(sum_squares)); // Convert back to float only in the end for more precision
}

// -------rref helpers--------

// Helper: check if a value is effectively zero
bool Matrix::is_near_zero(float v) {
  return std::fabs(v) < EPS; // Returns the absolute value
}

// Helper: swap two rows
void Matrix::swap_rows(int r1, int r2) {
  for (int c = 0; c < cols_; ++c) {
    swap(data_[r1][c], data_[r2][c]);
  }
}

// Helper: divide row r by pivot_val, and set zero the near-zero entries
void Matrix::normalize_row(int r, int pivot_col, float pivot_val) {
  // Divide each element from pivot_col onward by pivot_val
  for (int c = pivot_col; c < cols_; ++c) {
    float &cell = data_[r][c];
    cell /= pivot_val;

    if (is_near_zero(cell)) {
      cell = 0.0f;
    }
  }
}

// Helper: eliminate column - pivot_col, in row r
void Matrix::eliminate_in_column(int r, int pr, int pivot_col) {
  float factor = data_[r][pivot_col];
  if (is_near_zero(factor)) {
    data_[r][pivot_col] = 0.0f;
    return;
  }
  for (int c = pivot_col; c < cols_; ++c) {
    float &cell = data_[r][c];
    cell -= factor * data_[pr][c];
    if (is_near_zero(cell)) {
      cell = 0.0f;
    }
  }
}
//---------------------

Matrix Matrix::rref() const{
  // Make a copy so original stays unchanged
  Matrix working(*this);
  int nrows = working.rows_;
  int ncols = working.cols_;
  int pivot_row = 0;

  for (int col = 0; col < ncols && pivot_row < nrows; ++col) {
    // 1) Find pivot with a maximum abs value
    int max_row = pivot_row;
    float max_val = fabs(working.data_[pivot_row][col]);
    for (int r = pivot_row + 1; r < nrows; ++r) {
      float val = fabs(working.data_[r][col]);
      if (val > max_val) {
        max_val = val;
        max_row = r;
      }
    }
    // 2) If no pivot skip column
    if (max_val < EPS) {
      continue;
    }
    // 3) Swap into pivot position
    if (max_row != pivot_row) {
      working.swap_rows(pivot_row, max_row);
    }
    // 4) Normalize pivot row
    float pivot_val = working.data_[pivot_row][col];
    working.normalize_row(pivot_row, col, pivot_val);
    // 5) Eliminate this column in all other rows
    for (int r = 0; r < nrows; ++r) {
      if (r == pivot_row) {
        continue;
      }
      working.eliminate_in_column(r, pivot_row, col);
    }
    ++pivot_row;
  }
  return working;
}

// Returns index of the largest number in the matrix
int Matrix::argmax() const{
  if (rows_ == 0 || cols_ == 0) {
    throw invalid_argument("argmax: empty matrix");
  }

  int best_index = 0;
  float best_val = data_[0][0];
  int flat_index = 0;

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      if (data_[i][j] > best_val){
        best_val = data_[i][j];
        best_index = flat_index;
      }
      ++flat_index;
    }
  }

  return best_index;
}

// Returns the sum of all the elements in the matrix
float Matrix::sum() const{
  float total = 0.0f;

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      total += data_[i][j];
    }
  }

  return total;
}

//--------Operators--------
// Matrix addition (a)
Matrix& Matrix::operator+=(const Matrix& m){
  // 1) Check dimensions
  if (rows_ != m.rows_ || cols_ != m.cols_) {
    throw invalid_argument("operator+=: dimension mismatch");
  }

  // 2) Add corresponding elements
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      data_[i][j] += m.data_[i][j];
    }
  }

  // 3) Return *this to allow chaining
  return *this;
}

// Matrix addition (b)
Matrix Matrix::operator+(const Matrix &m) const{
  // Check dimensions
  if (rows_ != m.rows_ || cols_ != m.cols_) {
    throw invalid_argument("operator+=: dimension mismatch");
  }
  // Copy constructor to create a new Matrix whose contents
  // exactly match the current matrix
  Matrix result(*this);

  result += m;
  return result;
}

// Assignment
Matrix& Matrix::operator=(const Matrix &rhs){
  // Self-assignment check
  if (this == &rhs){
    return *this;
  }

  // Delete old data storage
  if (data_ != nullptr){
    for (int i = 0; i < rows_; ++i) {
      delete[] data_[i]; // Free each row
    }
    delete[] data_; // Free the array of row pointers
  }

  // Copy dimensions
  rows_ = rhs.rows_;
  cols_ = rhs.cols_;

  // Allocate new memory for data_
  data_ = new float*[rows_]; // Allocate array of row pointers
  for (int i = 0; i < rows_; ++i) {
    data_[i] = new float[cols_]; // Allocate each row’s float array
  }

  // Copy each element
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      data_[i][j] = rhs.data_[i][j];
    }
  }
  return *this;
}

// Matrix multiplication
Matrix Matrix::operator*(const Matrix& m) const {
  // Dimension check:
  if (cols_ != m.rows_) {
    throw std::invalid_argument("operator*: dimension mismatch");  // :contentReference[oaicite:2]{index=2}
  }

  // Allocate result matrix
  Matrix result(rows_, m.cols_);

  // Loops to compute each entry
  for (int i = 0; i < rows_; ++i) { // Iterate over result rows
    for (int j = 0; j < m.cols_; ++j) { // Iterate over result columns
      float sum = 0.0f;
      for (int k = 0; k < cols_; ++k) {
        sum += data_[i][k] * m.data_[k][j]; // Multiply and accumulate
      }
      result.data_[i][j] = sum;
    }
  }

  return result;
}

// Scalar multiplication on the right
Matrix Matrix::operator*(float scalar) const {
  // Allocate a new Matrix
  Matrix result(rows_, cols_);

  // Traverse each cell and multiply by scalar
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      result.data_[i][j] = data_[i][j] * scalar; // Multiply and assign
    }
  }

  return result;
}

// Scalar multiplication on the left
Matrix operator*(float scalar, const Matrix& m) {
  return m * scalar;
}

// Return the element in cell (i,j)
float& Matrix::operator()(int i, int j){
  if (i < 0 || i >= rows_ || j < 0 || j >= cols_) {
    throw invalid_argument("operator(): index out of bounds");
  }
  return data_[i][j];
}

// Return the element in cell (i,j) (const)
const float& Matrix::operator()(int i, int j) const {
  if (i < 0 || i >= rows_ || j < 0 || j >= cols_) {
    throw invalid_argument("operator(): index out of bounds");
  }
  return data_[i][j];
}

// Return the k'th element as if m is represented as a vector
float& Matrix::operator[](int k) {
  int total = rows_ * cols_;
  if (k < 0 || k >= total) {
    throw invalid_argument("operator[]: index out of bounds");
  }
  int row = k / cols_;
  int col = k % cols_;
  return data_[row][col];
}

// Return the k'th element as if m is represented as a vector (const)
const float& Matrix::operator[](int k) const {
  int total = rows_ * cols_;
  if (k < 0 || k >= total) {
    throw invalid_argument("operator[] const: index out of bounds");
  }
  int row = k / cols_;
  int col = k % cols_;
  return data_[row][col];
}

// Pretty print of matrix
std::ostream& operator<<(std::ostream& os, const Matrix& m) {
  int R = m.get_rows();
  int C = m.get_cols();

  for (int i = 0; i < R; ++i) {
    for (int j = 0; j < C; ++j) {
      os << m(i, j) << ' ';
    }
    os << '\n';
  }
  return os;
}

// Fills matrix elements
std::istream& operator>>(std::istream& is, Matrix& m) {
  int R = m.get_rows();
  int C = m.get_cols();
  int total = R * C;

  for (int idx = 0; idx < total; ++idx) {
    float value;
    char *buf = reinterpret_cast<char*>(&value);
    is.read(buf, sizeof(float));
    if (is.gcount() != sizeof(float)) {
      throw std::invalid_argument("operator>>: not enough data to fill matrix");
    }

    // Compute row and col from flat index
    int row = idx / C;
    int col = idx % C;
    m(row, col) = value;
  }
  return is;
}