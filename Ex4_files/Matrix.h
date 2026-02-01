// Matrix.h
#ifndef MATRIX_H
#define MATRIX_H

#include <istream>

// You don't have to use the struct. Can help you with MlpNetwork.h
struct matrix_dims {
    int rows, cols;
};


// Insert Matrix class here...
class Matrix{
private:
    int rows_;
    int cols_;
    float **data_;

    // -------rref helpers--------
    void swap_rows(int r1, int r2);
    void normalize_row(int r, int pivot_col, float pivot_val);
    void eliminate_in_column(int r, int pr, int pivot_col);
    static bool is_near_zero(float v);
    //-----------------------------

public:
    Matrix(int rows, int cols);
    Matrix();
    Matrix(const Matrix &M);
    ~Matrix();
    int get_rows() const;
    int get_cols() const;
    Matrix &transpose();
    Matrix &vectorize();
    void plain_print() const;
    Matrix dot(const Matrix &m) const;
    float norm() const;
    Matrix rref() const;
    int argmax() const;
    float sum() const;
    Matrix& operator+=(const Matrix& m);
    Matrix operator+(const Matrix& m) const;
    Matrix& operator=(const Matrix& rhs);
    Matrix operator*(const Matrix& m) const;
    Matrix operator*(float scalar) const;
    friend Matrix operator*(float scalar, const Matrix& m);
    float& operator()(int i, int j);
    const float& operator()(int i, int j) const;
    float& operator[](int k);
    const float& operator[](int k) const;
};

std::istream& operator>>(std::istream& is, Matrix& m);
std::ostream& operator<<(std::ostream& os, const Matrix& m);


#endif //MATRIX_H