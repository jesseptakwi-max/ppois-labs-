#ifndef PPOIS_LAB4_ORTHOGONAL_GRAPH_HPP
#define PPOIS_LAB4_ORTHOGONAL_GRAPH_HPP

#include <cstddef>
#include <list>
#include <stdexcept>
#include <utility>

namespace ppois::graph {

template <typename T>
class OrthogonalGraph {
public:
    using value_type = T;
    using size_type = std::size_t;

    OrthogonalGraph() = default;
    ~OrthogonalGraph() = default;

    OrthogonalGraph(const OrthogonalGraph&) = delete;
    OrthogonalGraph& operator=(const OrthogonalGraph&) = delete;

    [[nodiscard]] bool empty() const noexcept {
        return vertices_.empty();
    }

    [[nodiscard]] size_type vertex_count() const noexcept {
        return vertices_.size();
    }

    [[nodiscard]] size_type edge_count() const noexcept {
        return edges_.size();
    }

    [[nodiscard]] bool contains_vertex(const T& value) const {
        return find_vertex(value) != nullptr;
    }

    [[nodiscard]] bool contains_edge(
        const T& source,
        const T& destination
    ) const {
        const Vertex* source_vertex = find_vertex(source);
        const Vertex* destination_vertex = find_vertex(destination);

        if (source_vertex == nullptr || destination_vertex == nullptr) {
            return false;
        }

        return find_edge(source_vertex, destination_vertex) != nullptr;
    }

    void add_vertex(const T& value) {
        if (contains_vertex(value)) {
            throw std::invalid_argument("Vertex already exists");
        }

        vertices_.emplace_back(value);
    }

    void add_vertex(T&& value) {
        if (contains_vertex(value)) {
            throw std::invalid_argument("Vertex already exists");
        }

        vertices_.emplace_back(std::move(value));
    }

    void add_edge(const T& source, const T& destination) {
        Vertex* source_vertex = find_vertex(source);
        Vertex* destination_vertex = find_vertex(destination);

        if (source_vertex == nullptr || destination_vertex == nullptr) {
            throw std::out_of_range("Edge endpoint does not exist");
        }

        if (find_edge(source_vertex, destination_vertex) != nullptr) {
            throw std::invalid_argument("Edge already exists");
        }

        edges_.emplace_back(source_vertex, destination_vertex);
        link_edge(&edges_.back());
    }

    void remove_edge(const T& source, const T& destination) {
        Vertex* source_vertex = find_vertex(source);
        Vertex* destination_vertex = find_vertex(destination);

        if (source_vertex == nullptr || destination_vertex == nullptr) {
            throw std::out_of_range("Edge endpoint does not exist");
        }

        Edge* edge = find_edge(source_vertex, destination_vertex);

        if (edge == nullptr) {
            throw std::out_of_range("Edge does not exist");
        }

        erase_edge(edge);
    }

    void remove_vertex(const T& value) {
        Vertex* vertex = find_vertex(value);

        if (vertex == nullptr) {
            throw std::out_of_range("Vertex does not exist");
        }

        while (vertex->first_outgoing != nullptr) {
            erase_edge(vertex->first_outgoing);
        }

        while (vertex->first_incoming != nullptr) {
            erase_edge(vertex->first_incoming);
        }

        for (auto it = vertices_.begin(); it != vertices_.end(); ++it) {
            if (&(*it) == vertex) {
                vertices_.erase(it);
                return;
            }
        }
    }

    void clear() noexcept {
        edges_.clear();
        vertices_.clear();
    }

    [[nodiscard]] size_type out_degree(const T& value) const {
        const Vertex* vertex = require_vertex(value);
        size_type count = 0;

        for (const Edge* edge = vertex->first_outgoing;
             edge != nullptr;
             edge = edge->next_outgoing) {
            ++count;
        }

        return count;
    }

    [[nodiscard]] size_type in_degree(const T& value) const {
        const Vertex* vertex = require_vertex(value);
        size_type count = 0;

        for (const Edge* edge = vertex->first_incoming;
             edge != nullptr;
             edge = edge->next_incoming) {
            ++count;
        }

        return count;
    }

    [[nodiscard]] size_type degree(const T& value) const {
        return in_degree(value) + out_degree(value);
    }

private:
    struct Edge;

    struct Vertex {
        explicit Vertex(const T& vertex_value)
            : value(vertex_value) {}

        explicit Vertex(T&& vertex_value)
            : value(std::move(vertex_value)) {}

        T value;
        Edge* first_outgoing = nullptr;
        Edge* last_outgoing = nullptr;
        Edge* first_incoming = nullptr;
        Edge* last_incoming = nullptr;
    };

    struct Edge {
        Edge(Vertex* source_vertex, Vertex* destination_vertex)
            : source(source_vertex), destination(destination_vertex) {}

        Vertex* source;
        Vertex* destination;

        Edge* previous_outgoing = nullptr;
        Edge* next_outgoing = nullptr;
        Edge* previous_incoming = nullptr;
        Edge* next_incoming = nullptr;
    };

    std::list<Vertex> vertices_;
    std::list<Edge> edges_;

    [[nodiscard]] Vertex* find_vertex(const T& value) {
        for (Vertex& vertex : vertices_) {
            if (vertex.value == value) {
                return &vertex;
            }
        }

        return nullptr;
    }

    [[nodiscard]] const Vertex* find_vertex(const T& value) const {
        for (const Vertex& vertex : vertices_) {
            if (vertex.value == value) {
                return &vertex;
            }
        }

        return nullptr;
    }

    [[nodiscard]] const Vertex* require_vertex(const T& value) const {
        const Vertex* vertex = find_vertex(value);

        if (vertex == nullptr) {
            throw std::out_of_range("Vertex does not exist");
        }

        return vertex;
    }

    [[nodiscard]] Edge* find_edge(
        const Vertex* source,
        const Vertex* destination
    ) {
        for (Edge& edge : edges_) {
            if (edge.source == source && edge.destination == destination) {
                return &edge;
            }
        }

        return nullptr;
    }

    [[nodiscard]] const Edge* find_edge(
        const Vertex* source,
        const Vertex* destination
    ) const {
        for (const Edge& edge : edges_) {
            if (edge.source == source && edge.destination == destination) {
                return &edge;
            }
        }

        return nullptr;
    }

    void link_edge(Edge* edge) noexcept {
        Vertex* source = edge->source;
        Vertex* destination = edge->destination;

        edge->previous_outgoing = source->last_outgoing;

        if (source->last_outgoing != nullptr) {
            source->last_outgoing->next_outgoing = edge;
        } else {
            source->first_outgoing = edge;
        }

        source->last_outgoing = edge;

        edge->previous_incoming = destination->last_incoming;

        if (destination->last_incoming != nullptr) {
            destination->last_incoming->next_incoming = edge;
        } else {
            destination->first_incoming = edge;
        }

        destination->last_incoming = edge;
    }

    void unlink_edge(Edge* edge) noexcept {
        Vertex* source = edge->source;
        Vertex* destination = edge->destination;

        if (edge->previous_outgoing != nullptr) {
            edge->previous_outgoing->next_outgoing = edge->next_outgoing;
        } else {
            source->first_outgoing = edge->next_outgoing;
        }

        if (edge->next_outgoing != nullptr) {
            edge->next_outgoing->previous_outgoing = edge->previous_outgoing;
        } else {
            source->last_outgoing = edge->previous_outgoing;
        }

        if (edge->previous_incoming != nullptr) {
            edge->previous_incoming->next_incoming = edge->next_incoming;
        } else {
            destination->first_incoming = edge->next_incoming;
        }

        if (edge->next_incoming != nullptr) {
            edge->next_incoming->previous_incoming = edge->previous_incoming;
        } else {
            destination->last_incoming = edge->previous_incoming;
        }
    }

    void erase_edge(Edge* edge) noexcept {
        unlink_edge(edge);

        for (auto it = edges_.begin(); it != edges_.end(); ++it) {
            if (&(*it) == edge) {
                edges_.erase(it);
                return;
            }
        }
    }
};

}  // namespace ppois::graph

#endif
