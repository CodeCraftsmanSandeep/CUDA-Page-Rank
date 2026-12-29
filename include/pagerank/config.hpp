#pragma once

// Shared PageRank constants. Macros keep the values usable from CUDA device code.
#define MAX_ITER 1000
#define DAMPING_FACTOR 0.85f
#define THRESHOLD 1e-6f
