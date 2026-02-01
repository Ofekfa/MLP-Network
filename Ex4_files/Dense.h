// Dense.h
#ifndef DENSE_H
#define DENSE_H

#include "Activation.h"

// Insert Dense class here...

class Dense {
    private:
    Matrix weights_;
    Matrix bias_;
    activation::ActivationFunction activation_function_;

    public:
    // Constructor
    Dense(const Matrix& weights, const Matrix& bias, activation::ActivationFunction activation_function);

    // Getters
    const Matrix& get_weights() const;
    const Matrix& get_bias() const;
    activation::ActivationFunction get_activation() const;

    // Operator to apply the Dense layer
    Matrix operator()(const Matrix& input) const;
};









#endif //DENSE_H