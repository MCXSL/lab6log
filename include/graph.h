#pragma once

#include <map>
#include <ostream>
#include <random>
#include <vector>

namespace lab6 {
using Vertex = int;

class MatrixGraph {
    std::vector<Vertex> vertices_;
    std::vector<std::vector<int>> data_;
    std::size_t index(Vertex v) const;
public:
    const std::vector<Vertex>& vertices() const;
    bool contains(Vertex v) const;
    void add_vertex(Vertex v);
    bool edge(Vertex u, Vertex v) const;
    void set_edge(Vertex u, Vertex v, bool value = true);
    std::vector<Vertex> neighbors(Vertex v) const;
    Vertex fresh_vertex() const;
    MatrixGraph identify(Vertex u, Vertex v) const;
    MatrixGraph contract(Vertex u, Vertex v) const;
    MatrixGraph split(Vertex u, const std::vector<Vertex>& moved) const;
};

class ListGraph {
    std::vector<Vertex> vertices_;
    std::vector<std::vector<int>> data_;
    std::size_t index(Vertex v) const;
public:
    const std::vector<Vertex>& vertices() const;
    bool contains(Vertex v) const;
    void add_vertex(Vertex v);
    bool edge(Vertex u, Vertex v) const;
    void set_edge(Vertex u, Vertex v, bool value = true);
    std::vector<Vertex> neighbors(Vertex v) const;
    Vertex fresh_vertex() const;
    ListGraph identify(Vertex u, Vertex v) const;
    ListGraph contract(Vertex u, Vertex v) const;
    ListGraph split(Vertex u, const std::vector<Vertex>& moved) const;
};

enum class BinaryOperation { Union, Intersection, RingSum };

struct Product {
    MatrixGraph graph;
    std::map<Vertex, std::pair<Vertex, Vertex>> labels;
};

ListGraph to_list(const MatrixGraph& source);
MatrixGraph random_graph(int n, double probability, std::mt19937& generator);
MatrixGraph combine(const MatrixGraph& a, const MatrixGraph& b, BinaryOperation op);
Product cartesian_product(const MatrixGraph& a, const MatrixGraph& b);
void print_matrix(std::ostream& out, const MatrixGraph& graph);
void print_list(std::ostream& out, const ListGraph& graph);
} // namespace lab6


