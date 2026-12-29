<h1 align="center">CUDA PageRank</h1>

<p align="center">
  <b>Serial and CUDA implementations of PageRank for directed graphs, from a vertex-pull baseline to degree-aware kernels.</b>
</p>

<p align="center">
  <img alt="CUDA" src="https://img.shields.io/badge/CUDA-PageRank-76B900?style=for-the-badge">
  <img alt="C++" src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge">
  <img alt="Algorithm" src="https://img.shields.io/badge/Algorithm-PageRank-1A73E8?style=for-the-badge">
  <img alt="License" src="https://img.shields.io/badge/License-MIT-2EA44F?style=for-the-badge">
</p>

<p align="center">
  Damping factor <b>0.85</b> &nbsp;·&nbsp; Incoming CSR &nbsp;·&nbsp; Serial baseline &nbsp;·&nbsp; Six CUDA variants
</p>

---

## About

This repository computes **PageRank** on an unweighted directed graph. Nodes are pages, edges are links, and `pageRank[p]` is the probability that a random surfer is on page `p`.

The serial program is the correctness baseline. Each CUDA variant keeps the same input format and the same damping factor, then changes how ranks or contributions are stored and updated on the GPU. The interim thesis notes are in [`docs/initial-thesis.pdf`](docs/initial-thesis.pdf).

---

## Design

### Pipeline

```mermaid
flowchart LR
    IN["Edge list<br/>n m<br/>u v"] --> CSR["Incoming CSR<br/>row_ptr, col_idx, out_degree"]
    CSR --> CPU["Serial pull"]
    CSR --> GPU["CUDA kernels"]
    CPU --> OUT["pageRank[v] for every node"]
    GPU --> OUT
```

Every solver reads `|V|`, `|E|`, then `E` directed edges `u v`. The host builds an incoming CSR so a vertex can walk the pages that link to it.

### Iteration

```mermaid
flowchart TD
    INIT["rank[v] = 1 / n"] --> PULL["For each v, sum rank[u] / out_degree[u]<br/>over incoming neighbors u"]
    PULL --> UPDATE["rank[v] = (1 - d) / n + d * sum"]
    UPDATE --> MORE{"Iterations remaining?"}
    MORE -->|yes| PULL
    MORE -->|no| DONE["Print ranks"]
```

The default run uses damping `d = 0.85` and 1000 iterations.

---

## Implementations

| Binary | Source | Approach |
|---|---|---|
| `pagerank_serial` | [`src/cpu/pagerank_serial.cpp`](src/cpu/pagerank_serial.cpp) | Sequential pull over incoming CSR |
| `pagerank_vertex_pull` | [`src/gpu/vertex_pull.cu`](src/gpu/vertex_pull.cu) | One thread per vertex; copies new ranks back each iteration |
| `pagerank_vertex_pull_swap` | [`src/gpu/vertex_pull_swap.cu`](src/gpu/vertex_pull_swap.cu) | Swaps rank buffers; stores out-degree beside each incoming neighbor |
| `pagerank_contribution` | [`src/gpu/contribution.cu`](src/gpu/contribution.cu) | Precomputes `rank[u] / out_degree[u]` to avoid repeated divisions |
| `pagerank_push_contribution` | [`src/gpu/push_contribution.cu`](src/gpu/push_contribution.cu) | Iterates on contributions and writes ranks on the last step |
| `pagerank_hybrid_degree` | [`src/gpu/hybrid_degree.cu`](src/gpu/hybrid_degree.cu) | Serial pull for low in-degree; warp reduction for higher in-degree |
| `pagerank_sorted_indegree` | [`src/gpu/sorted_indegree.cu`](src/gpu/sorted_indegree.cu) | Sorts vertices by in-degree and splits low/high degree work |

Reported thesis timings, in the original experiment notes:

| Variant | Graph 2 | Facebook |
|---|---|---|
| Serial | 0.657086 | 0.689932 |
| Vertex pull | 0.2277 | 0.190497 |
| Vertex pull + swap | 0.200191 | 0.200105 |
| Contribution | 0.172564 | 0.16501 |
| Push contribution | 0.161187 | 0.160348 |

---

## Input format

```text
n m
u v
...
```

`examples/sample_graph.txt`:

```text
4 6
0 1
0 2
1 2
2 0
2 3
3 0
```

The graph is unweighted and directed. Multiple edges and self-loops are allowed.

---

## Build and run

The serial baseline needs a C++17 compiler. CUDA variants need `nvcc`.

```bash
git clone https://github.com/CodeCraftsmanSandeep/CUDA-Page-Rank.git
cd CUDA-Page-Rank

make cpu
make test
```

Build every target the machine can compile:

```bash
make
```

Run one solver:

```bash
./bin/pagerank_serial < examples/sample_graph.txt
./bin/pagerank_contribution < examples/sample_graph.txt
```

`make test` checks that the serial ranks are positive, sum to 1, and rank the sample graph’s highest in-degree vertex first.

---

## Repository layout

```text
.
├── include/pagerank/          # Config, timer, CSR helpers
├── src/
│   ├── common/                # Shared host utilities
│   ├── cpu/                   # Serial baseline
│   └── gpu/                   # CUDA variants
├── examples/                  # Sample graph
├── scripts/                   # Serial validation
├── docs/                      # Interim thesis notes
├── Makefile
├── LICENSE
└── README.md
```

---

## Reference

1. [The Anatomy of a Large-Scale Hypertextual Web Search Engine](http://infolab.stanford.edu/~backrub/google.html), Sergey Brin and Lawrence Page.

---

## License

Source code in this repository is released under the [MIT License](LICENSE).
