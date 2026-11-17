#include "graph.h"

#include <algorithm>
#include <iomanip>
#include <set>
#include <stdexcept>

namespace lab6 {

std::size_t MatrixGraph::index(Vertex v) const {
    const auto it = std::find(vertices_.begin(), vertices_.end(), v);
    if (it == vertices_.end()) throw std::invalid_argument("Вершина не найдена.");
    return static_cast<std::size_t>(it - vertices_.begin());
}

const std::vector<Vertex>& MatrixGraph::vertices() const { return vertices_; }

bool MatrixGraph::contains(Vertex v) const {
    return std::find(vertices_.begin(), vertices_.end(), v) != vertices_.end();
}

void MatrixGraph::add_vertex(Vertex v) {
    if (contains(v)) throw std::invalid_argument("Метка вершины уже занята.");
    vertices_.push_back(v);
    for (auto& row : data_) row.push_back(0);
    data_.push_back(std::vector<int>(vertices_.size(), 0));
}

bool MatrixGraph::edge(Vertex u, Vertex v) const { return data_[index(u)][index(v)] != 0; }

void MatrixGraph::set_edge(Vertex u, Vertex v, bool value) {
    if (u == v) throw std::invalid_argument("Петли не допускаются.");
    int i = static_cast<int>(index(u));
    int j = static_cast<int>(index(v));
    data_[i][j] = data_[j][i] = value ? 1 : 0;
}

std::vector<Vertex> MatrixGraph::neighbors(Vertex v) const {
    std::vector<Vertex> result;
    for (Vertex u : vertices_) if (edge(u, v)) result.push_back(u);
    return result;
}

Vertex MatrixGraph::fresh_vertex() const {
    Vertex v = 1;
    while (contains(v)) ++v;
    return v;
}

// Объединяем вершины u и v, оставляя метку u.
MatrixGraph MatrixGraph::identify(Vertex u, Vertex v) const {
    index(u); index(v);
    if (u == v) throw std::invalid_argument("Нужны две различные вершины.");
    MatrixGraph result;
    for (Vertex w : vertices_) if (w != v) result.add_vertex(w);
    for (Vertex a : vertices_) for (Vertex b : vertices_) {
        if (a >= b || !edge(a, b)) continue;
        const Vertex x = a == v ? u : a;
        const Vertex y = b == v ? u : b;
        if (x != y) result.set_edge(x, y);
    }
    return result;
}

// Стягивание допустимо только для существующего ребра.
MatrixGraph MatrixGraph::contract(Vertex u, Vertex v) const {
    if (!edge(u, v)) throw std::invalid_argument("Для стягивания нужно существующее ребро.");
    return identify(u, v);
}

// Создаём новую вершину и переносим к ней выбранных соседей.
MatrixGraph MatrixGraph::split(Vertex u, const std::vector<Vertex>& moved) const {
    index(u);
    std::set<Vertex> unique;
    for (Vertex v : moved) {
        if (!edge(u, v)) throw std::invalid_argument("Переносить можно только соседей вершины.");
        if (!unique.insert(v).second) throw std::invalid_argument("Сосед указан повторно.");
    }
    MatrixGraph result = *this;
    const Vertex z = fresh_vertex();
    result.add_vertex(z);
    for (Vertex v : moved) {
        result.set_edge(u, v, false);
        result.set_edge(z, v);
    }
    result.set_edge(u, z);
    return result;
}

std::size_t ListGraph::index(Vertex v) const {
    const auto it = std::find(vertices_.begin(), vertices_.end(), v);
    if (it == vertices_.end()) throw std::invalid_argument("Вершина не найдена.");
    return static_cast<std::size_t>(it - vertices_.begin());
}

const std::vector<Vertex>& ListGraph::vertices() const { return vertices_; }

bool ListGraph::contains(Vertex v) const {
    return std::find(vertices_.begin(), vertices_.end(), v) != vertices_.end();
}

void ListGraph::add_vertex(Vertex v) {
    if (contains(v)) throw std::invalid_argument("Метка вершины уже занята.");
    vertices_.push_back(v);
    data_.push_back({});
}

bool ListGraph::edge(Vertex u, Vertex v) const {
    index(v);
    const auto& list = data_[index(u)];
    return std::find(list.begin(), list.end(), v) != list.end();
}

void ListGraph::set_edge(Vertex u, Vertex v, bool value) {
    if (u == v) throw std::invalid_argument("Петли не допускаются.");
    auto& first = data_[index(u)];
    auto& second = data_[index(v)];
    if (value) {
        if (!edge(u, v)) {
            first.push_back(v);
            second.push_back(u);
        }
    } else {
        first.erase(std::remove(first.begin(), first.end(), v), first.end());
        second.erase(std::remove(second.begin(), second.end(), u), second.end());
    }
}

std::vector<Vertex> ListGraph::neighbors(Vertex v) const {
    std::vector<Vertex> result;
    for (Vertex u : vertices_) if (edge(u, v)) result.push_back(u);
    return result;
}

Vertex ListGraph::fresh_vertex() const {
    Vertex v = 1;
    while (contains(v)) ++v;
    return v;
}

// Объединяем вершины u и v, оставляя метку u.
ListGraph ListGraph::identify(Vertex u, Vertex v) const {
    index(u); index(v);
    if (u == v) throw std::invalid_argument("Нужны две различные вершины.");
    ListGraph result;
    for (Vertex w : vertices_) if (w != v) result.add_vertex(w);
    for (Vertex a : vertices_) for (Vertex b : vertices_) {
        if (a >= b || !edge(a, b)) continue;
        const Vertex x = a == v ? u : a;
        const Vertex y = b == v ? u : b;
        if (x != y) result.set_edge(x, y);
    }
    return result;
}

// Стягивание допустимо только для существующего ребра.
ListGraph ListGraph::contract(Vertex u, Vertex v) const {
    if (!edge(u, v)) throw std::invalid_argument("Для стягивания нужно существующее ребро.");
    return identify(u, v);
}

// Создаём новую вершину и переносим к ней выбранных соседей.
ListGraph ListGraph::split(Vertex u, const std::vector<Vertex>& moved) const {
    index(u);
    std::set<Vertex> unique;
    for (Vertex v : moved) {
        if (!edge(u, v)) throw std::invalid_argument("Переносить можно только соседей вершины.");
        if (!unique.insert(v).second) throw std::invalid_argument("Сосед указан повторно.");
    }
    ListGraph result = *this;
    const Vertex z = fresh_vertex();
    result.add_vertex(z);
    for (Vertex v : moved) {
        result.set_edge(u, v, false);
        result.set_edge(z, v);
    }
    result.set_edge(u, z);
    return result;
}

ListGraph to_list(const MatrixGraph& source) {
    ListGraph result;
    for (Vertex v : source.vertices()) result.add_vertex(v);
    for (Vertex u : source.vertices()) for (Vertex v : source.vertices())
        if (u < v && source.edge(u, v)) result.set_edge(u, v);
    return result;
}

MatrixGraph random_graph(int n, double probability, std::mt19937& generator) {
    if (n < 0 || !(probability >= 0 && probability <= 1))
        throw std::invalid_argument("Некорректные параметры генерации.");
    MatrixGraph result;
    std::bernoulli_distribution distribution(probability);
    for (int i = 1; i <= n; ++i) result.add_vertex(i);
    for (int i = 1; i <= n; ++i) for (int j = i + 1; j <= n; ++j)
        if (distribution(generator)) result.set_edge(i, j);
    return result;
}

MatrixGraph combine(const MatrixGraph& a, const MatrixGraph& b, BinaryOperation op) {
    std::set<Vertex> labels(a.vertices().begin(), a.vertices().end());
    labels.insert(b.vertices().begin(), b.vertices().end());
    MatrixGraph result;
    for (Vertex v : labels)
        if (op != BinaryOperation::Intersection || (a.contains(v) && b.contains(v)))
            result.add_vertex(v);
    for (Vertex u : result.vertices()) for (Vertex v : result.vertices()) {
        if (u >= v) continue;
        const bool x = a.contains(u) && a.contains(v) && a.edge(u, v);
        const bool y = b.contains(u) && b.contains(v) && b.edge(u, v);
        bool keep = false;
        if (op == BinaryOperation::Union) keep = x || y;
        else if (op == BinaryOperation::Intersection) keep = x && y;
        else if (op == BinaryOperation::RingSum) keep = x != y;
        if (keep) result.set_edge(u, v);
    }
    // По определению из методички кольцевая сумма не содержит изолированных вершин.
    if (op == BinaryOperation::RingSum) {
        MatrixGraph filtered;
        for (Vertex v : result.vertices()) if (!result.neighbors(v).empty()) filtered.add_vertex(v);
        for (Vertex u : filtered.vertices()) for (Vertex v : filtered.vertices())
            if (u < v && result.edge(u, v)) filtered.set_edge(u, v);
        return filtered;
    }
    return result;
}

Product cartesian_product(const MatrixGraph& a, const MatrixGraph& b) {
    Product result;
    int id = 1;
    for (Vertex u : a.vertices()) for (Vertex v : b.vertices()) {
        result.graph.add_vertex(id);
        result.labels[id++] = {u, v};
    }
    for (const auto& [i, x] : result.labels) for (const auto& [j, y] : result.labels)
        if (i < j && ((x.first == y.first && b.edge(x.second, y.second)) ||
                      (x.second == y.second && a.edge(x.first, y.first))))
            result.graph.set_edge(i, j);
    return result;
}

void print_matrix(std::ostream& out, const MatrixGraph& graph) {
    if (graph.vertices().empty()) { out << "Пустой граф.\n"; return; }
    out << std::setw(5) << "";
    for (Vertex v : graph.vertices()) out << std::setw(5) << v;
    out << '\n';
    for (Vertex u : graph.vertices()) {
        out << std::setw(5) << u;
        for (Vertex v : graph.vertices()) out << std::setw(5) << (graph.edge(u, v) ? 1 : 0);
        out << '\n';
    }
}

void print_list(std::ostream& out, const ListGraph& graph) {
    if (graph.vertices().empty()) out << "Пустой граф.\n";
    for (Vertex u : graph.vertices()) {
        out << u << ":";
        for (Vertex v : graph.neighbors(u)) out << ' ' << v;
        out << '\n';
    }
}
} // namespace lab6



