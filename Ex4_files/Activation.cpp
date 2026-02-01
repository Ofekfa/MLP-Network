#include "Activation.h"
#include <cmath>

namespace activation {

    // For every x in R^n, if x < 0 returns 0, else returns x
    Matrix relu(const Matrix &m){
    Matrix result = m;
    int R = result.get_rows();
    int C = result.get_cols();

    for (int i = 0; i < R; i++){
      for (int j = 0; j < C; j++){
        float x = result(i, j);
        // Check if x < 0
        if (x > 0.0f){
          result(i, j) = x;
          }
        else {
          result(i, j) = 0.0f;
        }
      }
    }
    return result;
  }

  //
  Matrix softmax(const Matrix &m){
    Matrix result = m;
    int R = result.get_rows();
    int C = result.get_cols();

    float sum = 0.0f;
    // Compute sum of exponentials over the entire matrix
    for (int i = 0; i < R; i++){
      for (int j = 0; j < C; j++){
        sum += std::exp(result(i, j));
      }
    }

    // Normalize each element by sum
    for (int i = 0; i < R; i++){
      for (int j = 0; j < C; j++){
        result(i, j) = std::exp(result(i, j)) / sum;
      }
    }

  return result;
  }


}