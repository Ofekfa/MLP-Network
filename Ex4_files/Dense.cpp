// Dense.cpp
#include "Dense.h"
#include <stdexcept>

// Constructor
Dense::Dense(const Matrix &weights, const Matrix &bias,
             activation::ActivationFunction activation_function):
    weights_(weights),
    bias_(bias),
    activation_function_(activation_function) {
    if (weights_.get_rows() != bias_.get_rows() || bias_.get_cols() != 1) {
        throw std::invalid_argument("Dense ctor: weights and bias dimensions mismatch");
        }
    }

    // Getter for weights
    const Matrix& Dense::get_weights() const {
        return weights_;
    }

    // Getter for bias
    const Matrix& Dense::get_bias() const {
        return bias_;
    }

    // Getter for activation function
    activation::ActivationFunction Dense::get_activation() const {
        return activation_function_;
    }

    // Operator() to apply Dense layer calculation
    Matrix Dense::operator()(const Matrix& input) const {
    // Ensure correct input dimensions
    if (weights_.get_cols() != input.get_rows() || input.get_cols() != 1) {
        throw std::invalid_argument("Dense operator(): input dimensions do not match weights dimensions");
    }

    // Calculate z = weights * input + bias
    Matrix z = weights_ * input + bias_;

    // Apply activation function
    return activation_function_(z);

}