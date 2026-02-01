#include "MlpNetwork.h"
#include <stdexcept>

// Constructor initializes each Dense layer with given parameters
MlpNetwork::MlpNetwork(const Matrix weights[], const Matrix biases[])
    : layers_{ Dense(weights[0], biases[0], activation::relu),
               Dense(weights[1], biases[1], activation::relu),
               Dense(weights[2], biases[2], activation::relu),
               Dense(weights[3], biases[3], activation::softmax) }
{

}

// Operator() passes input through all 4 layers
digit MlpNetwork::operator()(const Matrix& input) const {
    Matrix current_output = input;

    // Apply each layer
    for (int i = 0; i < MLP_SIZE; ++i) {
        current_output = layers_[i](current_output);
    }

    // Find digit with highest probability
    unsigned int max_index = 0;
    float max_probability = current_output[0];

    int elements = current_output.get_rows() * current_output.get_cols();
    for (int i = 1; i < elements; ++i) {
        if (current_output[i] > max_probability) {
            max_probability = current_output[i];
            max_index = i;
        }
    }

    digit result;
    result.value = max_index;
    result.probability = max_probability;
    return result;
}