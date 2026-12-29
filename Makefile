# CUDA PageRank
# The serial baseline builds with g++. GPU variants require nvcc.

CXX       ?= g++
NVCC      ?= nvcc
CXXFLAGS  ?= -O3 -std=c++17 -Iinclude
NVCCFLAGS ?= -O3 -std=c++17 -Iinclude

COMMON := src/common/timer.cpp src/common/graph.cpp

CPU_BIN := bin/pagerank_serial
GPU_BINS := \
	bin/pagerank_vertex_pull \
	bin/pagerank_vertex_pull_swap \
	bin/pagerank_contribution \
	bin/pagerank_push_contribution \
	bin/pagerank_hybrid_degree \
	bin/pagerank_sorted_indegree

.PHONY: all cpu gpu test clean

all: cpu
	@if command -v $(NVCC) >/dev/null 2>&1; then \
		$(MAKE) gpu; \
	else \
		echo "nvcc not found; built CPU target only."; \
	fi

cpu: $(CPU_BIN)

gpu: $(GPU_BINS)

bin:
	mkdir -p bin

$(CPU_BIN): bin $(COMMON) src/cpu/pagerank_serial.cpp
	$(CXX) $(CXXFLAGS) -o $@ $(COMMON) src/cpu/pagerank_serial.cpp

bin/pagerank_vertex_pull: bin src/common/timer.cpp src/gpu/vertex_pull.cu
	$(NVCC) $(NVCCFLAGS) -o $@ src/common/timer.cpp src/gpu/vertex_pull.cu

bin/pagerank_vertex_pull_swap: bin src/common/timer.cpp src/gpu/vertex_pull_swap.cu
	$(NVCC) $(NVCCFLAGS) -o $@ src/common/timer.cpp src/gpu/vertex_pull_swap.cu

bin/pagerank_contribution: bin src/common/timer.cpp src/gpu/contribution.cu
	$(NVCC) $(NVCCFLAGS) -o $@ src/common/timer.cpp src/gpu/contribution.cu

bin/pagerank_push_contribution: bin src/common/timer.cpp src/gpu/push_contribution.cu
	$(NVCC) $(NVCCFLAGS) -o $@ src/common/timer.cpp src/gpu/push_contribution.cu

bin/pagerank_hybrid_degree: bin src/common/timer.cpp src/gpu/hybrid_degree.cu
	$(NVCC) $(NVCCFLAGS) -o $@ src/common/timer.cpp src/gpu/hybrid_degree.cu

bin/pagerank_sorted_indegree: bin src/common/timer.cpp src/gpu/sorted_indegree.cu
	$(NVCC) $(NVCCFLAGS) -o $@ src/common/timer.cpp src/gpu/sorted_indegree.cu

test: cpu
	python3 scripts/validate_serial.py

clean:
	rm -rf bin
