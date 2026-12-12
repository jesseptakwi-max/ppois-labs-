#include "graph/orthogonal_graph.hpp"

#include <catch2/catch_test_macros.hpp>

#include <stdexcept>
#include <string>

using ppois::graph::OrthogonalGraph;

TEST_CASE("Graph starts empty") {
    OrthogonalGraph<int> graph;

    REQUIRE(graph.empty());
    REQUIRE(graph.vertex_count() == 0);
    REQUIRE(graph.edge_count() == 0);
}

TEST_CASE("Graph adds vertices") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(10);
    graph.add_vertex(20);

    REQUIRE_FALSE(graph.empty());
    REQUIRE(graph.vertex_count() == 2);
    REQUIRE(graph.contains_vertex(10));
    REQUIRE(graph.contains_vertex(20));
    REQUIRE_FALSE(graph.contains_vertex(30));
}

TEST_CASE("Graph rejects duplicate vertices") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(10);

    REQUIRE_THROWS_AS(graph.add_vertex(10), std::invalid_argument);
    REQUIRE(graph.vertex_count() == 1);
}

TEST_CASE("Graph supports user-defined value types") {
    OrthogonalGraph<std::string> graph;

    graph.add_vertex("Alpha");
    graph.add_vertex("Beta");
    graph.add_edge("Alpha", "Beta");

    REQUIRE(graph.contains_vertex("Alpha"));
    REQUIRE(graph.contains_edge("Alpha", "Beta"));
    REQUIRE(graph.edge_count() == 1);
}

TEST_CASE("Graph adds directed edges") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(1, 2);
    graph.add_edge(2, 3);

    REQUIRE(graph.edge_count() == 2);
    REQUIRE(graph.contains_edge(1, 2));
    REQUIRE(graph.contains_edge(2, 3));
    REQUIRE_FALSE(graph.contains_edge(2, 1));
}

TEST_CASE("Graph rejects edges with missing endpoints") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);

    REQUIRE_THROWS_AS(graph.add_edge(1, 2), std::out_of_range);
    REQUIRE_THROWS_AS(graph.add_edge(2, 1), std::out_of_range);
    REQUIRE(graph.edge_count() == 0);
}

TEST_CASE("Graph rejects duplicate edges") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);

    REQUIRE_THROWS_AS(graph.add_edge(1, 2), std::invalid_argument);
    REQUIRE(graph.edge_count() == 1);
}

TEST_CASE("Graph calculates incoming and outgoing degrees") {
    OrthogonalGraph<int> graph;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.add_vertex(vertex);
    }

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);
    graph.add_edge(2, 3);
    graph.add_edge(4, 3);

    REQUIRE(graph.out_degree(1) == 2);
    REQUIRE(graph.in_degree(1) == 0);
    REQUIRE(graph.out_degree(3) == 0);
    REQUIRE(graph.in_degree(3) == 3);
    REQUIRE(graph.degree(2) == 2);
    REQUIRE(graph.degree(3) == 3);
}

TEST_CASE("Graph counts a self-loop in both degree directions") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_edge(1, 1);

    REQUIRE(graph.contains_edge(1, 1));
    REQUIRE(graph.edge_count() == 1);
    REQUIRE(graph.out_degree(1) == 1);
    REQUIRE(graph.in_degree(1) == 1);
    REQUIRE(graph.degree(1) == 2);
}

TEST_CASE("Graph removes an edge") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);

    graph.remove_edge(1, 2);

    REQUIRE(graph.edge_count() == 0);
    REQUIRE_FALSE(graph.contains_edge(1, 2));
    REQUIRE(graph.out_degree(1) == 0);
    REQUIRE(graph.in_degree(2) == 0);
}

TEST_CASE("Graph rejects removal of a missing edge") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);

    REQUIRE_THROWS_AS(graph.remove_edge(1, 2), std::out_of_range);
}

TEST_CASE("Graph rejects edge removal with missing endpoints") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);

    REQUIRE_THROWS_AS(graph.remove_edge(1, 2), std::out_of_range);
    REQUIRE_THROWS_AS(graph.remove_edge(2, 1), std::out_of_range);
}

TEST_CASE("Graph removes a vertex and all connected edges") {
    OrthogonalGraph<int> graph;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.add_vertex(vertex);
    }

    graph.add_edge(1, 2);
    graph.add_edge(2, 3);
    graph.add_edge(3, 2);
    graph.add_edge(4, 2);

    graph.remove_vertex(2);

    REQUIRE(graph.vertex_count() == 3);
    REQUIRE(graph.edge_count() == 0);
    REQUIRE_FALSE(graph.contains_vertex(2));
    REQUIRE_FALSE(graph.contains_edge(1, 2));
    REQUIRE_FALSE(graph.contains_edge(2, 3));
}

TEST_CASE("Graph removes a vertex containing a self-loop") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 1);
    graph.add_edge(1, 2);

    graph.remove_vertex(1);

    REQUIRE(graph.vertex_count() == 1);
    REQUIRE(graph.edge_count() == 0);
    REQUIRE_FALSE(graph.contains_vertex(1));
}

TEST_CASE("Graph rejects removal of a missing vertex") {
    OrthogonalGraph<int> graph;

    REQUIRE_THROWS_AS(graph.remove_vertex(10), std::out_of_range);
}

TEST_CASE("Graph clears all vertices and edges") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);

    graph.clear();

    REQUIRE(graph.empty());
    REQUIRE(graph.vertex_count() == 0);
    REQUIRE(graph.edge_count() == 0);
}

TEST_CASE("Graph can be reused after clear") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.clear();

    graph.add_vertex(2);
    graph.add_vertex(3);
    graph.add_edge(2, 3);

    REQUIRE(graph.vertex_count() == 2);
    REQUIRE(graph.edge_count() == 1);
    REQUIRE(graph.contains_edge(2, 3));
}

TEST_CASE("Graph throws when degree is requested for a missing vertex") {
    OrthogonalGraph<int> graph;

    REQUIRE_THROWS_AS(graph.out_degree(10), std::out_of_range);
    REQUIRE_THROWS_AS(graph.in_degree(10), std::out_of_range);
    REQUIRE_THROWS_AS(graph.degree(10), std::out_of_range);
}
