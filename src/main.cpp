#include "graph.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using namespace lab6;

class EndOfInput : public std::exception {};

int read_int(const std::string& prompt, int minimum, int maximum) {
    for (;;) {
        std::cout << prompt << std::flush;
        std::string line;
        if (!std::getline(std::cin, line)) throw EndOfInput{};
        std::istringstream input(line);
        int value{};
        if ((input >> value) && (input >> std::ws).eof() && value >= minimum && value <= maximum)
            return value;
        std::cout << "Введите одно число от " << minimum << " до " << maximum << ".\n";
    }
}

double read_double(const std::string& prompt, double minimum, double maximum) {
    for (;;) {
        std::cout << prompt << std::flush;
        std::string line;
        if (!std::getline(std::cin, line)) throw EndOfInput{};
        std::istringstream input(line);
        double value{};
        if ((input >> value) && (input >> std::ws).eof() && value >= minimum && value <= maximum)
            return value;
        std::cout << "Введите одно число от " << minimum << " до " << maximum << ".\n";
    }
}

MatrixGraph unary_operation(const MatrixGraph& graph, int operation) {
    const int u = read_int("Метка первой вершины: ", 1, 1000000);
    if (!graph.contains(u)) throw std::invalid_argument("Вершина не найдена.");
    if (operation != 3) {
        const int v = read_int("Метка второй вершины: ", 1, 1000000);
        return operation == 1 ? graph.identify(u, v) : graph.contract(u, v);
    }
    const auto neighbors = graph.neighbors(u);
    std::cout << "Соседи:";
    for (int v : neighbors) std::cout << ' ' << v;
    std::cout << "\nНовая вершина: " << graph.fresh_vertex() << '\n';
    const int count = read_int("Сколько соседей перенести: ", 0, static_cast<int>(neighbors.size()));
    std::vector<Vertex> moved;
    for (int i = 0; i < count; ++i)
        moved.push_back(read_int("Метка переносимого соседа: ", 1, 1000000));
    return graph.split(u, moved);
}

ListGraph unary_operation(const ListGraph& graph, int operation) {
    const int u = read_int("Метка первой вершины: ", 1, 1000000);
    if (!graph.contains(u)) throw std::invalid_argument("Вершина не найдена.");
    if (operation != 3) {
        const int v = read_int("Метка второй вершины: ", 1, 1000000);
        return operation == 1 ? graph.identify(u, v) : graph.contract(u, v);
    }
    const auto neighbors = graph.neighbors(u);
    std::cout << "Соседи:";
    for (int v : neighbors) std::cout << ' ' << v;
    std::cout << "\nНовая вершина: " << graph.fresh_vertex() << '\n';
    const int count = read_int("Сколько соседей перенести: ", 0, static_cast<int>(neighbors.size()));
    std::vector<Vertex> moved;
    for (int i = 0; i < count; ++i)
        moved.push_back(read_int("Метка переносимого соседа: ", 1, 1000000));
    return graph.split(u, moved);
}

void show_graphs(const MatrixGraph& a, const MatrixGraph& b) {
    std::cout << "\nM1 (G1):\n";
    print_matrix(std::cout, a);
    std::cout << "Список смежности G1:\n";
    print_list(std::cout, to_list(a));
    std::cout << "\nM2 (G2):\n";
    print_matrix(std::cout, b);
    std::cout << "Список смежности G2:\n";
    print_list(std::cout, to_list(b));
}

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        std::cout << "Лабораторная работа №6. Унарные и бинарные операции над графами\n";
        const bool demo = argc == 2 && std::string(argv[1]) == "--demo";
        if (argc > 1 && !demo) {
            std::cerr << "Использование: lab6 [--demo]\n";
            return 1;
        }
        const int n1 = demo ? 4 : read_int("Число вершин G1 (0–20): ", 0, 20);
        const int n2 = demo ? 3 : read_int("Число вершин G2 (0–20): ", 0, 20);
        const double p = demo ? 0.5 : read_double("Вероятность ребра (0–1, дробь через точку): ", 0.0, 1.0);
        const int seed = demo ? 42 : read_int("Seed (0 — случайный): ", 0, 2147483647);
        const auto actual_seed = seed == 0 ? std::random_device{}() : static_cast<unsigned int>(seed);
        std::mt19937 generator(actual_seed);
        const auto a = random_graph(n1, p, generator);
        const auto b = random_graph(n2, p, generator);
        std::cout << "Seed: " << actual_seed << '\n';
        show_graphs(a, b);

        if (demo) {
            std::cout << "\nОтождествление 1 и 2 в G1:\n";
            print_matrix(std::cout, a.identify(1, 2));
            std::cout << "Расщепление вершины 1 в списке G1:\n";
            print_list(std::cout, to_list(a).split(1, a.neighbors(1)));
            bool contracted = false;
            for (Vertex u : a.vertices()) {
                if (contracted || a.neighbors(u).empty()) continue;
                const Vertex v = a.neighbors(u).front();
                std::cout << "Стягивание ребра " << u << "–" << v << ":\n";
                print_matrix(std::cout, a.contract(u, v));
                contracted = true;
            }
            for (auto op : {BinaryOperation::Union, BinaryOperation::Intersection, BinaryOperation::RingSum}) {
                std::cout << (op == BinaryOperation::Union ? "Объединение:\n" :
                    op == BinaryOperation::Intersection ? "Пересечение:\n" : "Кольцевая сумма:\n");
                print_matrix(std::cout, combine(a, b, op));
            }
            const auto product = cartesian_product(a, b);
            std::cout << "Декартово произведение (номер = пара):\n";
            for (const auto& [id, pair] : product.labels)
                std::cout << id << " = (" << pair.first << ',' << pair.second << ")\n";
            print_matrix(std::cout, product.graph);
            return 0;
        }

        for (;;) {
            std::cout << "\n1 — исходные графы\n2 — унарные операции над матрицей\n"
                         "3 — унарные операции над списком\n4 — объединение\n5 — пересечение\n"
                         "6 — кольцевая сумма\n7 — декартово произведение\n0 — выход\n";
            const int command = read_int("Выбор: ", 0, 7);
            if (command == 0) break;
            try {
                if (command == 1) show_graphs(a, b);
                else if (command == 2 || command == 3) {
                    const int selected = read_int("Граф (1 или 2): ", 1, 2);
                    const int operation = read_int(
                        "Операция (1 — отождествление, 2 — стягивание, 3 — расщепление): ", 1, 3);
                    const auto& graph = selected == 1 ? a : b;
                    if (command == 2) print_matrix(std::cout, unary_operation(graph, operation));
                    else print_list(std::cout, unary_operation(to_list(graph), operation));
                    std::cout << "Результат получен из исходного графа; исходные G1 и G2 сохранены.\n";
                } else if (command <= 6) {
                    const auto op = command == 4 ? BinaryOperation::Union :
                        command == 5 ? BinaryOperation::Intersection : BinaryOperation::RingSum;
                    print_matrix(std::cout, combine(a, b, op));
                } else {
                    const auto product = cartesian_product(a, b);
                    std::cout << "Соответствие номеров парам вершин:\n";
                    for (const auto& [id, pair] : product.labels)
                        std::cout << id << " = (" << pair.first << ',' << pair.second << ")\n";
                    print_matrix(std::cout, product.graph);
                }
            } catch (const std::invalid_argument& error) {
                std::cout << "Ошибка: " << error.what() << '\n';
            }
        }
    } catch (const EndOfInput&) {
        std::cout << "\nВвод завершён.\n";
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}

