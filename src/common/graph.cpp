#include "pagerank/graph.hpp"

#include <stdio.h>

IncomingCsr buildIncomingCsr(int num_nodes, int num_edges, const std::pair<int, int>* edges) {
    IncomingCsr graph;
    graph.num_nodes = num_nodes;
    graph.num_edges = num_edges;
    graph.row_ptr.assign(num_nodes + 1, 0);
    graph.col_idx.assign(num_edges, 0);
    graph.out_degree.assign(num_nodes, 0);

    std::vector<std::vector<int>> in_neighbours(num_nodes);
    for (int edge = 0; edge < num_edges; ++edge) {
        const int u = edges[edge].first;
        const int v = edges[edge].second;
        in_neighbours[v].push_back(u);
        graph.out_degree[u] += 1;
    }

    int edge = 0;
    for (int v = 0; v < num_nodes; ++v) {
        for (int u : in_neighbours[v]) {
            graph.col_idx[edge++] = u;
        }
        graph.row_ptr[v + 1] = graph.row_ptr[v] + static_cast<int>(in_neighbours[v].size());
    }
    return graph;
}

void printPageRank(int num_nodes, const float* page_rank) {
    printf("\nFinal pageRank values:\n");
    for (int u = 0; u < num_nodes; ++u) {
        printf("pageRank[%d] = %.6f\n", u, page_rank[u]);
    }
}
