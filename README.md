# MLP Network

Small C++ project implementing a 4-layer Multilayer Perceptron (MLP) for digit classification. Includes simple matrix utilities, activation functions, dense layer abstraction and a CLI to run inference on binary image files.

## Features
- Lightweight Matrix class with common operations (`Matrix`).
- Activation functions: `relu`, `softmax` (`Activation.*`).
- Dense layer abstraction: `Dense` (weights, bias, activation).
- 4-layer MLP assembled in `MlpNetwork`.
- CLI to load binary parameters and run inference on binary image files.
- Python helper `plot_img.py` to visualize binary image files (optional).

## Requirements
- C++20 compatible compiler (GNU g++)
- Make
- Python 3 + matplotlib (optional, for `plot_img.py`)
- CLion or other C++ IDE (project provided)

## Build
From the project root, run: make
This produces the executable `mlpnetwork`.

## Run / Usage
Program usage (from `main.cpp`):

    ./mlpnetwork w1 w2 w3 w4 b1 b2 b3 b4

- `wi` — path to the i'th layer's weights (binary float32 file).
- `bi` — path to the i'th layer's bias (binary float32 file).

Example with the provided `parameters` directory:

    ./mlpnetwork parameters/w1 parameters/w2 parameters/w3 parameters/w4 \
                 parameters/b1 parameters/b2 parameters/b3 parameters/b4

After startup the program enters a simple CLI:
- You will be prompted: `Please insert image path:`
- Enter a path to a binary image file (28×28 floats, row-major), e.g. `images/im0`
- The program prints the image matrix and predicted digit with probability.
- Enter `q` to quit.

## Directory layout
- `main.cpp` — CLI, parameter loading, entry point.
- `Matrix.h`, `Matrix.cpp` — matrix implementation and utilities.
- `Activation.h`, `Activation.cpp` — `relu`, `softmax`.
- `Dense.h`, `Dense.cpp` — dense (fully-connected) layer class.
- `MlpNetwork.h`, `MlpNetwork.cpp` — network assembly and inference.
- `Makefile` — build rules.
- `parameters/` — example binary parameter files (`w1`..`w4`, `b1`..`b4`).
- `images/` — example binary images (`im0`..`im9`).
- `plot_img.py` — Python script to render binary image files (requires matplotlib).

## Notes & implementation details
- Parameters and images are expected to be binary float32 files in row-major order matching the shapes defined in `MlpNetwork.h`.
- Input images are vectorized before passing through the network (28×28 → 784×1).
- Final layer uses `softmax`; intermediate layers use `relu`.
- The `Matrix` class implements copy, assignment, transpose, rref, dot, norm, argmax, sum and stream operators for binary reads/writes.

## Troubleshooting
- If the program fails with "Error: invalid Parameters file for layer: N" verify file paths and file sizes match the expected matrix dimensions in `MlpNetwork.h`.
- Use `plot_img.py` to visually confirm image files are valid.
