#include "graph/orthogonal_graph.hpp"

#include <catch2/catch_test_macros.hpp>

#include <stdexcept>
#include <sstream>
#include <string>
#include <vector>
#include <utility>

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

TEST_CASE("Graph iterates over vertices in insertion order") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(10);
    graph.add_vertex(20);
    graph.add_vertex(30);

    std::vector<int> values(graph.begin(), graph.end());

    REQUIRE(values == std::vector<int>{10, 20, 30});
}

TEST_CASE("Graph supports bidirectional vertex iteration") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(10);
    graph.add_vertex(20);
    graph.add_vertex(30);

    auto position = graph.end();
    --position;

    REQUIRE(*position == 30);

    --position;
    REQUIRE(*position == 20);

    ++position;
    REQUIRE(*position == 30);
}

TEST_CASE("Graph supports const vertex iteration") {
    OrthogonalGraph<int> graph;
    graph.add_vertex(10);
    graph.add_vertex(20);

    const OrthogonalGraph<int>& const_graph = graph;

    std::vector<int> values(
        const_graph.cbegin(),
        const_graph.cend()
    );

    REQUIRE(values == std::vector<int>{10, 20});
}

TEST_CASE("Graph converts mutable vertex iterator to const iterator") {
    OrthogonalGraph<int> graph;
    graph.add_vertex(42);

    OrthogonalGraph<int>::const_iterator position = graph.begin();

    REQUIRE(*position == 42);
}

TEST_CASE("Graph supports reverse vertex iteration") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(10);
    graph.add_vertex(20);
    graph.add_vertex(30);

    std::vector<int> values(
        graph.rbegin(),
        graph.rend()
    );

    REQUIRE(values == std::vector<int>{30, 20, 10});
}

TEST_CASE("Graph supports range-based vertex traversal") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(5);
    graph.add_vertex(15);
    graph.add_vertex(25);

    std::vector<int> values;

    for (const int vertex : graph) {
        values.push_back(vertex);
    }

    REQUIRE(values == std::vector<int>{5, 15, 25});
}

TEST_CASE("Graph iterates over edges in insertion order") {
    OrthogonalGraph<int> graph;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.add_vertex(vertex);
    }

    graph.add_edge(1, 2);
    graph.add_edge(2, 3);
    graph.add_edge(4, 1);

    using Edge = std::pair<int, int>;
    std::vector<Edge> edges(
        graph.edges_begin(),
        graph.edges_end()
    );

    REQUIRE(edges == std::vector<Edge>{
        {1, 2}, {2, 3}, {4, 1}
    });
}

TEST_CASE("Graph supports bidirectional edge iteration") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(1, 2);
    graph.add_edge(2, 3);

    auto position = graph.edges_end();
    --position;

    REQUIRE(*position == std::pair<int, int>{2, 3});

    --position;
    REQUIRE(*position == std::pair<int, int>{1, 2});

    ++position;
    REQUIRE(*position == std::pair<int, int>{2, 3});
}

TEST_CASE("Graph supports const edge iteration") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);

    const OrthogonalGraph<int>& const_graph = graph;

    std::vector<std::pair<int, int>> edges(
        const_graph.edges_cbegin(),
        const_graph.edges_cend()
    );

    REQUIRE(edges == std::vector<std::pair<int, int>>{{1, 2}});
}

TEST_CASE("Graph converts mutable edge iterator to const iterator") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);

    OrthogonalGraph<int>::const_edge_iterator position =
        graph.edges_begin();

    REQUIRE(*position == std::pair<int, int>{1, 2});
}


TEST_CASE("Graph iterates over outgoing edges") {
    OrthogonalGraph<int> graph;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.add_vertex(vertex);
    }

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);
    graph.add_edge(4, 1);

    std::vector<std::pair<int, int>> edges(
        graph.outgoing_edges_begin(1),
        graph.outgoing_edges_end(1)
    );

    REQUIRE(edges == std::vector<std::pair<int, int>>{
        {1, 2}, {1, 3}
    });
}

TEST_CASE("Graph iterates over incoming edges") {
    OrthogonalGraph<int> graph;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.add_vertex(vertex);
    }

    graph.add_edge(1, 2);
    graph.add_edge(3, 2);
    graph.add_edge(4, 2);

    std::vector<std::pair<int, int>> edges(
        graph.incoming_edges_begin(2),
        graph.incoming_edges_end(2)
    );

    REQUIRE(edges == std::vector<std::pair<int, int>>{
        {1, 2}, {3, 2}, {4, 2}
    });
}

TEST_CASE("Graph supports reverse outgoing edge iteration") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);

    std::vector<std::pair<int, int>> edges(
        graph.outgoing_edges_rbegin(1),
        graph.outgoing_edges_rend(1)
    );

    REQUIRE(edges == std::vector<std::pair<int, int>>{
        {1, 3}, {1, 2}
    });
}

TEST_CASE("Graph supports reverse incoming edge iteration") {
    OrthogonalGraph<int> graph;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.add_vertex(vertex);
    }

    graph.add_edge(1, 4);
    graph.add_edge(2, 4);
    graph.add_edge(3, 4);

    std::vector<std::pair<int, int>> edges(
        graph.incoming_edges_rbegin(4),
        graph.incoming_edges_rend(4)
    );

    REQUIRE(edges == std::vector<std::pair<int, int>>{
        {3, 4}, {2, 4}, {1, 4}
    });
}

TEST_CASE("Graph supports const reverse outgoing and incoming edge iteration") {
    OrthogonalGraph<int> graph;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.add_vertex(vertex);
    }

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);
    graph.add_edge(2, 1);
    graph.add_edge(4, 1);

    const OrthogonalGraph<int>& const_graph = graph;

    std::vector<std::pair<int, int>> outgoing(
        const_graph.outgoing_edges_rbegin(1),
        const_graph.outgoing_edges_rend(1)
    );

    std::vector<std::pair<int, int>> incoming(
        const_graph.incoming_edges_rbegin(1),
        const_graph.incoming_edges_rend(1)
    );

    REQUIRE(outgoing == std::vector<std::pair<int, int>>{
        {1, 3}, {1, 2}
    });

    REQUIRE(incoming == std::vector<std::pair<int, int>>{
        {4, 1}, {2, 1}
    });
}

TEST_CASE("Graph supports const adjacency edge iteration") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(1, 2);
    graph.add_edge(3, 1);

    const OrthogonalGraph<int>& const_graph = graph;

    std::vector<std::pair<int, int>> outgoing(
        const_graph.outgoing_edges_begin(1),
        const_graph.outgoing_edges_end(1)
    );

    std::vector<std::pair<int, int>> incoming(
        const_graph.incoming_edges_begin(1),
        const_graph.incoming_edges_end(1)
    );

    REQUIRE(outgoing == std::vector<std::pair<int, int>>{{1, 2}});
    REQUIRE(incoming == std::vector<std::pair<int, int>>{{3, 1}});
}

TEST_CASE("Graph handles vertices without incoming or outgoing edges") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);

    REQUIRE(
        graph.outgoing_edges_begin(1) ==
        graph.outgoing_edges_end(1)
    );

    REQUIRE(
        graph.incoming_edges_begin(2) ==
        graph.incoming_edges_end(2)
    );
}

TEST_CASE("Graph adjacency iterators reject missing vertices") {
    OrthogonalGraph<int> graph;

    REQUIRE_THROWS_AS(
        graph.outgoing_edges_begin(99),
        std::out_of_range
    );

    REQUIRE_THROWS_AS(
        graph.incoming_edges_begin(99),
        std::out_of_range
    );

    REQUIRE_THROWS_AS(
        graph.outgoing_edges_end(99),
        std::out_of_range
    );

    REQUIRE_THROWS_AS(
        graph.incoming_edges_end(99),
        std::out_of_range
    );
}


TEST_CASE("Graph iterates over all incident edges") {
    OrthogonalGraph<int> graph;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.add_vertex(vertex);
    }

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);
    graph.add_edge(4, 1);

    std::vector<std::pair<int, int>> edges(
        graph.incident_edges_begin(1),
        graph.incident_edges_end(1)
    );

    REQUIRE(edges == std::vector<std::pair<int, int>>{
        {1, 2}, {1, 3}, {4, 1}
    });
}

TEST_CASE("Graph supports reverse incident-edge iteration") {
    OrthogonalGraph<int> graph;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.add_vertex(vertex);
    }

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);
    graph.add_edge(4, 1);

    std::vector<std::pair<int, int>> edges(
        graph.incident_edges_rbegin(1),
        graph.incident_edges_rend(1)
    );

    REQUIRE(edges == std::vector<std::pair<int, int>>{
        {4, 1}, {1, 3}, {1, 2}
    });
}

TEST_CASE("Graph supports const reverse incident-edge iteration") {
    OrthogonalGraph<int> graph;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.add_vertex(vertex);
    }

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);
    graph.add_edge(2, 1);
    graph.add_edge(4, 1);

    const OrthogonalGraph<int>& const_graph = graph;

    std::vector<std::pair<int, int>> edges(
        const_graph.incident_edges_rbegin(1),
        const_graph.incident_edges_rend(1)
    );

    REQUIRE(edges == std::vector<std::pair<int, int>>{
        {4, 1}, {2, 1}, {1, 3}, {1, 2}
    });
}

TEST_CASE("Graph includes a self-loop only once in incident edges") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(1, 1);
    graph.add_edge(1, 2);
    graph.add_edge(3, 1);

    std::vector<std::pair<int, int>> edges(
        graph.incident_edges_begin(1),
        graph.incident_edges_end(1)
    );

    REQUIRE(edges == std::vector<std::pair<int, int>>{
        {1, 1}, {1, 2}, {3, 1}
    });
    REQUIRE(edges.size() == 3);
}

TEST_CASE("Graph supports const incident-edge iteration") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(1, 2);
    graph.add_edge(3, 1);

    const OrthogonalGraph<int>& const_graph = graph;

    std::vector<std::pair<int, int>> edges(
        const_graph.incident_edges_begin(1),
        const_graph.incident_edges_end(1)
    );

    REQUIRE(edges == std::vector<std::pair<int, int>>{
        {1, 2}, {3, 1}
    });
}

TEST_CASE("Graph iterates incident edges when only incoming edges exist") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(2, 1);
    graph.add_edge(3, 1);

    std::vector<std::pair<int, int>> edges(
        graph.incident_edges_begin(1),
        graph.incident_edges_end(1)
    );

    REQUIRE(edges == std::vector<std::pair<int, int>>{
        {2, 1}, {3, 1}
    });
}

TEST_CASE("Graph iterates incident edges when only outgoing edges exist") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);

    std::vector<std::pair<int, int>> edges(
        graph.incident_edges_begin(1),
        graph.incident_edges_end(1)
    );

    REQUIRE(edges == std::vector<std::pair<int, int>>{
        {1, 2}, {1, 3}
    });
}

TEST_CASE("Graph incident-edge iterators reject missing vertices") {
    OrthogonalGraph<int> graph;

    REQUIRE_THROWS_AS(
        graph.incident_edges_begin(99),
        std::out_of_range
    );

    REQUIRE_THROWS_AS(
        graph.incident_edges_end(99),
        std::out_of_range
    );
}


TEST_CASE("Graph iterates over adjacent vertices") {
    OrthogonalGraph<int> graph;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.add_vertex(vertex);
    }

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);
    graph.add_edge(4, 1);

    std::vector<int> adjacent(
        graph.adjacent_vertices_begin(1),
        graph.adjacent_vertices_end(1)
    );

    REQUIRE(adjacent == std::vector<int>{2, 3});
}

TEST_CASE("Graph supports reverse adjacent-vertex iteration") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);

    std::vector<int> adjacent(
        graph.adjacent_vertices_rbegin(1),
        graph.adjacent_vertices_rend(1)
    );

    REQUIRE(adjacent == std::vector<int>{3, 2});
}

TEST_CASE("Graph supports const reverse adjacent-vertex iteration") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);

    const OrthogonalGraph<int>& const_graph = graph;

    std::vector<int> adjacent(
        const_graph.adjacent_vertices_rbegin(1),
        const_graph.adjacent_vertices_rend(1)
    );

    REQUIRE(adjacent == std::vector<int>{3, 2});
}

TEST_CASE("Graph supports const adjacent-vertex iteration") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);

    const OrthogonalGraph<int>& const_graph = graph;

    std::vector<int> adjacent(
        const_graph.adjacent_vertices_begin(1),
        const_graph.adjacent_vertices_end(1)
    );

    REQUIRE(adjacent == std::vector<int>{2, 3});
}

TEST_CASE("Graph prevents modification through adjacent-vertex iterators") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);

    using AdjacentReference = decltype(
        *graph.adjacent_vertices_begin(1)
    );

    static_assert(
        std::is_const_v<std::remove_reference_t<AdjacentReference>>,
        "Adjacent vertex values must be read-only."
    );

    REQUIRE(*graph.adjacent_vertices_begin(1) == 2);
    REQUIRE(graph.contains_vertex(2));
    REQUIRE_FALSE(graph.contains_vertex(20));
}

TEST_CASE("Graph handles vertices without adjacent vertices") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);

    REQUIRE(
        graph.adjacent_vertices_begin(1) ==
        graph.adjacent_vertices_end(1)
    );
}

TEST_CASE("Graph adjacent-vertex iterators reject missing vertices") {
    OrthogonalGraph<int> graph;

    REQUIRE_THROWS_AS(
        graph.adjacent_vertices_begin(99),
        std::out_of_range
    );

    REQUIRE_THROWS_AS(
        graph.adjacent_vertices_end(99),
        std::out_of_range
    );
}

TEST_CASE("Graph supports reverse edge iteration") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(1, 2);
    graph.add_edge(2, 3);

    std::vector<std::pair<int, int>> edges(
        graph.edges_rbegin(),
        graph.edges_rend()
    );

    REQUIRE(edges == std::vector<std::pair<int, int>>{
        {2, 3}, {1, 2}
    });
}

TEST_CASE("Graph erases a vertex using an iterator and returns the next one") {
    OrthogonalGraph<int> graph;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.add_vertex(vertex);
    }

    graph.add_edge(1, 2);
    graph.add_edge(2, 3);
    graph.add_edge(3, 2);
    graph.add_edge(4, 2);

    auto position = graph.begin();
    ++position;

    auto next = graph.erase(position);

    REQUIRE(*next == 3);
    REQUIRE(graph.vertex_count() == 3);
    REQUIRE(graph.edge_count() == 0);
    REQUIRE_FALSE(graph.contains_vertex(2));
    REQUIRE(graph.contains_vertex(1));
    REQUIRE(graph.contains_vertex(3));
    REQUIRE(graph.contains_vertex(4));
}

TEST_CASE("Graph erases the final vertex using an iterator") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);

    auto position = graph.begin();
    ++position;

    auto next = graph.erase(position);

    REQUIRE(next == graph.end());
    REQUIRE(graph.vertex_count() == 1);
    REQUIRE(graph.contains_vertex(1));
    REQUIRE_FALSE(graph.contains_vertex(2));
}

TEST_CASE("Graph rejects erasing its end vertex iterator") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);

    REQUIRE_THROWS_AS(graph.erase(graph.end()), std::out_of_range);
    REQUIRE(graph.vertex_count() == 1);
}

TEST_CASE("Graph erases an edge using an iterator and returns the next one") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);
    graph.add_edge(2, 3);

    auto position = graph.edges_begin();
    ++position;

    auto next = graph.erase_edge(position);

    REQUIRE((*next == std::pair<int, int>{2, 3}));
    REQUIRE(graph.edge_count() == 2);
    REQUIRE(graph.contains_edge(1, 2));
    REQUIRE_FALSE(graph.contains_edge(1, 3));
    REQUIRE(graph.contains_edge(2, 3));
    REQUIRE(graph.out_degree(1) == 1);
    REQUIRE(graph.in_degree(3) == 1);
}

TEST_CASE("Graph erases the final edge using an iterator") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);

    auto position = graph.edges_begin();
    auto next = graph.erase_edge(position);

    REQUIRE(next == graph.edges_end());
    REQUIRE(graph.edge_count() == 0);
    REQUIRE_FALSE(graph.contains_edge(1, 2));
}

TEST_CASE("Graph rejects erasing its end edge iterator") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);

    REQUIRE_THROWS_AS(
        graph.erase_edge(graph.edges_end()),
        std::out_of_range
    );
    REQUIRE(graph.edge_count() == 1);
}

TEST_CASE("Graph copy construction preserves vertices and directed edges") {
    OrthogonalGraph<int> original;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        original.add_vertex(vertex);
    }

    original.add_edge(1, 2);
    original.add_edge(2, 3);
    original.add_edge(3, 3);

    OrthogonalGraph<int> copy(original);

    REQUIRE(copy.vertex_count() == 4);
    REQUIRE(copy.edge_count() == 3);

    REQUIRE(copy.contains_vertex(1));
    REQUIRE(copy.contains_vertex(2));
    REQUIRE(copy.contains_vertex(3));
    REQUIRE(copy.contains_vertex(4));

    REQUIRE(copy.contains_edge(1, 2));
    REQUIRE(copy.contains_edge(2, 3));
    REQUIRE(copy.contains_edge(3, 3));
    REQUIRE_FALSE(copy.contains_edge(2, 1));

    REQUIRE(copy.out_degree(3) == 1);
    REQUIRE(copy.in_degree(3) == 2);
}

TEST_CASE("Graph copy construction creates independent storage") {
    OrthogonalGraph<int> original;

    original.add_vertex(1);
    original.add_vertex(2);
    original.add_vertex(3);
    original.add_edge(1, 2);
    original.add_edge(2, 3);

    OrthogonalGraph<int> copy(original);

    copy.remove_vertex(2);
    copy.add_vertex(4);
    copy.add_edge(1, 4);

    REQUIRE(original.vertex_count() == 3);
    REQUIRE(original.edge_count() == 2);
    REQUIRE(original.contains_edge(1, 2));
    REQUIRE(original.contains_edge(2, 3));
    REQUIRE_FALSE(original.contains_vertex(4));

    REQUIRE(copy.vertex_count() == 3);
    REQUIRE(copy.edge_count() == 1);
    REQUIRE(copy.contains_edge(1, 4));
    REQUIRE_FALSE(copy.contains_vertex(2));
}

TEST_CASE("Graph copy construction supports an empty graph") {
    OrthogonalGraph<int> original;
    // The copy itself is the behavior under test.
    // NOLINTNEXTLINE(performance-unnecessary-copy-initialization)
    OrthogonalGraph<int> copy(original);

    REQUIRE(copy.empty());
    REQUIRE(copy.vertex_count() == 0);
    REQUIRE(copy.edge_count() == 0);
}

TEST_CASE("Graph copy assignment replaces existing contents") {
    OrthogonalGraph<int> original;

    original.add_vertex(1);
    original.add_vertex(2);
    original.add_vertex(3);
    original.add_edge(1, 2);
    original.add_edge(2, 3);

    OrthogonalGraph<int> destination;
    destination.add_vertex(10);
    destination.add_vertex(20);
    destination.add_edge(10, 20);

    destination = original;

    REQUIRE(destination.vertex_count() == 3);
    REQUIRE(destination.edge_count() == 2);
    REQUIRE(destination.contains_edge(1, 2));
    REQUIRE(destination.contains_edge(2, 3));
    REQUIRE_FALSE(destination.contains_vertex(10));
}

TEST_CASE("Graph copy assignment creates independent storage") {
    OrthogonalGraph<int> original;

    original.add_vertex(1);
    original.add_vertex(2);
    original.add_edge(1, 2);

    OrthogonalGraph<int> destination;
    destination = original;

    destination.remove_edge(1, 2);
    destination.add_vertex(3);

    REQUIRE(original.vertex_count() == 2);
    REQUIRE(original.edge_count() == 1);
    REQUIRE(original.contains_edge(1, 2));

    REQUIRE(destination.vertex_count() == 3);
    REQUIRE(destination.edge_count() == 0);
}

TEST_CASE("Graph copy assignment safely handles self-assignment") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);

    OrthogonalGraph<int>& same_graph = graph;
    graph = same_graph;

    REQUIRE(graph.vertex_count() == 2);
    REQUIRE(graph.edge_count() == 1);
    REQUIRE(graph.contains_edge(1, 2));
}

TEST_CASE("Graph copy assignment from an empty graph clears destination") {
    OrthogonalGraph<int> original;

    OrthogonalGraph<int> destination;
    destination.add_vertex(1);
    destination.add_vertex(2);
    destination.add_edge(1, 2);

    destination = original;

    REQUIRE(destination.empty());
    REQUIRE(destination.vertex_count() == 0);
    REQUIRE(destination.edge_count() == 0);
}

TEST_CASE("Graph equality compares identical vertex and edge sequences") {
    OrthogonalGraph<int> first;
    OrthogonalGraph<int> second;

    for (int vertex = 1; vertex <= 3; ++vertex) {
        first.add_vertex(vertex);
        second.add_vertex(vertex);
    }

    first.add_edge(1, 2);
    first.add_edge(2, 3);
    second.add_edge(1, 2);
    second.add_edge(2, 3);

    REQUIRE(first == second);
    REQUIRE_FALSE(first != second);
}

TEST_CASE("Graph equality detects different vertices") {
    OrthogonalGraph<int> first;
    OrthogonalGraph<int> second;

    first.add_vertex(1);
    first.add_vertex(2);

    second.add_vertex(1);
    second.add_vertex(3);

    REQUIRE_FALSE(first == second);
    REQUIRE(first != second);
}

TEST_CASE("Graph equality detects different directed edges") {
    OrthogonalGraph<int> first;
    OrthogonalGraph<int> second;

    for (int vertex = 1; vertex <= 2; ++vertex) {
        first.add_vertex(vertex);
        second.add_vertex(vertex);
    }

    first.add_edge(1, 2);
    second.add_edge(2, 1);

    REQUIRE(first != second);
}

TEST_CASE("Graph ordering compares vertices lexicographically") {
    OrthogonalGraph<int> first;
    OrthogonalGraph<int> second;

    first.add_vertex(1);
    first.add_vertex(3);

    second.add_vertex(1);
    second.add_vertex(4);

    REQUIRE(first < second);
    REQUIRE(second > first);
    REQUIRE(first <= second);
    REQUIRE(second >= first);
}

TEST_CASE("Graph ordering compares edges after equal vertex sequences") {
    OrthogonalGraph<int> first;
    OrthogonalGraph<int> second;

    for (int vertex = 1; vertex <= 3; ++vertex) {
        first.add_vertex(vertex);
        second.add_vertex(vertex);
    }

    first.add_edge(1, 2);
    second.add_edge(1, 3);

    REQUIRE(first < second);
    REQUIRE(second > first);
}

TEST_CASE("Graph ordering considers edge insertion order") {
    OrthogonalGraph<int> first;
    OrthogonalGraph<int> second;

    for (int vertex = 1; vertex <= 3; ++vertex) {
        first.add_vertex(vertex);
        second.add_vertex(vertex);
    }

    first.add_edge(1, 2);
    first.add_edge(2, 3);

    second.add_edge(2, 3);
    second.add_edge(1, 2);

    REQUIRE(first != second);
    REQUIRE(first < second);
}

TEST_CASE("Graph ordering handles an empty graph") {
    OrthogonalGraph<int> empty_graph;
    OrthogonalGraph<int> nonempty_graph;

    nonempty_graph.add_vertex(1);

    REQUIRE(empty_graph < nonempty_graph);
    REQUIRE(nonempty_graph > empty_graph);
    REQUIRE(empty_graph <= nonempty_graph);
    REQUIRE(nonempty_graph >= empty_graph);
    REQUIRE(empty_graph == empty_graph);
}

TEST_CASE("Graph comparison supports string vertices") {
    OrthogonalGraph<std::string> first;
    OrthogonalGraph<std::string> second;

    first.add_vertex("Alpha");
    second.add_vertex("Beta");

    REQUIRE(first < second);
    REQUIRE(second > first);
    REQUIRE(first != second);
}

TEST_CASE("Graph calculates edge degree from shared endpoints") {
    OrthogonalGraph<int> graph;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.add_vertex(vertex);
    }

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);
    graph.add_edge(4, 2);
    graph.add_edge(2, 3);
    graph.add_edge(3, 4);

    REQUIRE(graph.edge_degree(1, 2) == 3);
}

TEST_CASE("Graph counts an edge sharing both endpoints only once") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);

    graph.add_edge(1, 2);
    graph.add_edge(2, 1);

    REQUIRE(graph.edge_degree(1, 2) == 1);
}

TEST_CASE("Graph counts self-loop endpoint sharing only once") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);

    graph.add_edge(1, 1);
    graph.add_edge(1, 2);
    graph.add_edge(2, 1);
    graph.add_edge(2, 3);

    REQUIRE(graph.edge_degree(1, 1) == 2);
}

TEST_CASE("Graph returns zero for an edge with no other shared endpoints") {
    OrthogonalGraph<int> graph;

    for (int vertex = 1; vertex <= 4; ++vertex) {
        graph.add_vertex(vertex);
    }

    graph.add_edge(1, 2);
    graph.add_edge(3, 4);

    REQUIRE(graph.edge_degree(1, 2) == 0);
}

TEST_CASE("Graph rejects edge degree requests for missing edges or vertices") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(1, 2);

    REQUIRE_THROWS_AS(graph.edge_degree(1, 3), std::out_of_range);
    REQUIRE_THROWS_AS(graph.edge_degree(2, 1), std::out_of_range);
    REQUIRE_THROWS_AS(graph.edge_degree(10, 2), std::out_of_range);
}

TEST_CASE("Graph converts an empty graph to text") {
    OrthogonalGraph<int> graph;

    REQUIRE(graph.to_string() == "Vertices: []\nEdges: []");
}

TEST_CASE("Graph converts vertices and directed edges to text") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);
    graph.add_edge(1, 2);
    graph.add_edge(2, 3);

    REQUIRE(
        graph.to_string()
        == "Vertices: [1, 2, 3]\nEdges: [(1 -> 2), (2 -> 3)]"
    );
}

TEST_CASE("Graph text representation supports string vertices") {
    OrthogonalGraph<std::string> graph;

    graph.add_vertex("Alpha");
    graph.add_vertex("Beta");
    graph.add_edge("Alpha", "Beta");

    REQUIRE(
        graph.to_string()
        == "Vertices: [Alpha, Beta]\nEdges: [(Alpha -> Beta)]"
    );
}

TEST_CASE("Graph supports stream insertion") {
    OrthogonalGraph<int> graph;

    graph.add_vertex(10);
    graph.add_vertex(20);
    graph.add_edge(10, 20);

    std::ostringstream output;
    output << graph;

    REQUIRE(output.str() == graph.to_string());
}
