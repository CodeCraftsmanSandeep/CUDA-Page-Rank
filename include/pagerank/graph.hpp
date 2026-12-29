#pragma once

#include <utility>
#include <vector>

// Incoming CSR for an unweighted directed graph.
struct IncomingCsr {
    int num_nodes = 0;
    int num_edges = 0;
    std::vector<int> row_ptr;
    std::vector<int> col_idx;
    std::vector<int> out_degree;
};

IncomingCsr buildIncomingCsr(int num_nodes, int num_edges, const std::pair<int, int>* edges);
void printPageRank(int num_nodes, const float* page_rank);
