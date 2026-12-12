#ifndef PPOIS_LAB4_ORTHOGONAL_GRAPH_HPP
#define PPOIS_LAB4_ORTHOGONAL_GRAPH_HPP

#include <algorithm>
#include <cstddef>
#include <list>
#include <iterator>
#include <ostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <stdexcept>
#include <utility>

namespace ppois::graph {

template <typename T>
class OrthogonalGraph {
private:
    struct Vertex;
    struct Edge;

public:
    using value_type = T;
    using size_type = std::size_t;

    template <bool IsConst>
    class BasicVertexIterator {
    private:
        using BaseIterator = std::conditional_t<
            IsConst,
            typename std::list<Vertex>::const_iterator,
            typename std::list<Vertex>::iterator
        >;

        explicit BasicVertexIterator(BaseIterator current)
            : current_(current) {}

        BaseIterator current_;

        friend class OrthogonalGraph;
        template <bool>
        friend class BasicVertexIterator;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        BasicVertexIterator() = default;

        template <
            bool OtherConst,
            std::enable_if_t<IsConst && !OtherConst, int> = 0
        >
        BasicVertexIterator(
            const BasicVertexIterator<OtherConst>& other
        )
            : current_(other.current_) {}

        reference operator*() const {
            return current_->value;
        }

        pointer operator->() const {
            return &(current_->value);
        }

        BasicVertexIterator& operator++() {
            ++current_;
            return *this;
        }

        BasicVertexIterator operator++(int) {
            BasicVertexIterator previous = *this;
            ++(*this);
            return previous;
        }

        BasicVertexIterator& operator--() {
            --current_;
            return *this;
        }

        BasicVertexIterator operator--(int) {
            BasicVertexIterator previous = *this;
            --(*this);
            return previous;
        }

        bool operator==(const BasicVertexIterator& other) const {
            return current_ == other.current_;
        }

        bool operator!=(const BasicVertexIterator& other) const {
            return !(*this == other);
        }
    };

    template <bool IsConst>
    class BasicEdgeIterator {
    private:
        using BaseIterator = std::conditional_t<
            IsConst,
            typename std::list<Edge>::const_iterator,
            typename std::list<Edge>::iterator
        >;

        explicit BasicEdgeIterator(BaseIterator current)
            : current_(current) {}

        BaseIterator current_;

        friend class OrthogonalGraph;
        template <bool>
        friend class BasicEdgeIterator;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = std::pair<T, T>;
        using difference_type = std::ptrdiff_t;
        using pointer = void;
        using reference = value_type;

        BasicEdgeIterator() = default;

        template <
            bool OtherConst,
            std::enable_if_t<IsConst && !OtherConst, int> = 0
        >
        BasicEdgeIterator(
            const BasicEdgeIterator<OtherConst>& other
        )
            : current_(other.current_) {}

        value_type operator*() const {
            return {
                current_->source->value,
                current_->destination->value
            };
        }

        BasicEdgeIterator& operator++() {
            ++current_;
            return *this;
        }

        BasicEdgeIterator operator++(int) {
            BasicEdgeIterator previous = *this;
            ++(*this);
            return previous;
        }

        BasicEdgeIterator& operator--() {
            --current_;
            return *this;
        }

        BasicEdgeIterator operator--(int) {
            BasicEdgeIterator previous = *this;
            --(*this);
            return previous;
        }

        bool operator==(const BasicEdgeIterator& other) const {
            return current_ == other.current_;
        }

        bool operator!=(const BasicEdgeIterator& other) const {
            return !(*this == other);
        }
    };


    template <bool IsConst, bool IsOutgoing>
    class BasicAdjacencyEdgeIterator {
    private:
        using EdgePointer = std::conditional_t<IsConst, const Edge*, Edge*>;
        using VertexPointer = std::conditional_t<IsConst, const Vertex*, Vertex*>;

        BasicAdjacencyEdgeIterator(
            VertexPointer vertex,
            EdgePointer edge
        ) : vertex_(vertex), edge_(edge) {}

        VertexPointer vertex_ = nullptr;
        EdgePointer edge_ = nullptr;

        friend class OrthogonalGraph;
        template <bool, bool>
        friend class BasicAdjacencyEdgeIterator;

        EdgePointer next(EdgePointer edge) const {
            if constexpr (IsOutgoing) {
                return edge == nullptr ? nullptr : edge->next_outgoing;
            } else {
                return edge == nullptr ? nullptr : edge->next_incoming;
            }
        }

        EdgePointer previous(EdgePointer edge) const {
            if constexpr (IsOutgoing) {
                return edge == nullptr ? nullptr : edge->previous_outgoing;
            } else {
                return edge == nullptr ? nullptr : edge->previous_incoming;
            }
        }

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = std::pair<T, T>;
        using difference_type = std::ptrdiff_t;
        using pointer = void;
        using reference = value_type;

        BasicAdjacencyEdgeIterator() = default;

        template <
            bool OtherConst,
            std::enable_if_t<IsConst && !OtherConst, int> = 0
        >
        BasicAdjacencyEdgeIterator(
            const BasicAdjacencyEdgeIterator<OtherConst, IsOutgoing>& other
        ) : vertex_(other.vertex_), edge_(other.edge_) {}

        value_type operator*() const {
            return {edge_->source->value, edge_->destination->value};
        }

        BasicAdjacencyEdgeIterator& operator++() {
            edge_ = next(edge_);
            return *this;
        }

        BasicAdjacencyEdgeIterator operator++(int) {
            auto previous_position = *this;
            ++(*this);
            return previous_position;
        }

        BasicAdjacencyEdgeIterator& operator--() {
            if (edge_ == nullptr) {
                if constexpr (IsOutgoing) {
                    edge_ = vertex_->last_outgoing;
                } else {
                    edge_ = vertex_->last_incoming;
                }
            } else {
                edge_ = previous(edge_);
            }
            return *this;
        }

        BasicAdjacencyEdgeIterator operator--(int) {
            auto previous_position = *this;
            --(*this);
            return previous_position;
        }

        bool operator==(const BasicAdjacencyEdgeIterator& other) const {
            return vertex_ == other.vertex_ && edge_ == other.edge_;
        }

        bool operator!=(const BasicAdjacencyEdgeIterator& other) const {
            return !(*this == other);
        }
    };

    using outgoing_edge_iterator = BasicAdjacencyEdgeIterator<false, true>;
    using const_outgoing_edge_iterator = BasicAdjacencyEdgeIterator<true, true>;
    using incoming_edge_iterator = BasicAdjacencyEdgeIterator<false, false>;
    using const_incoming_edge_iterator = BasicAdjacencyEdgeIterator<true, false>;
    using reverse_outgoing_edge_iterator = std::reverse_iterator<outgoing_edge_iterator>;
    using const_reverse_outgoing_edge_iterator = std::reverse_iterator<const_outgoing_edge_iterator>;
    using reverse_incoming_edge_iterator = std::reverse_iterator<incoming_edge_iterator>;
    using const_reverse_incoming_edge_iterator = std::reverse_iterator<const_incoming_edge_iterator>;


    template <bool IsConst>
    class BasicIncidentEdgeIterator {
    private:
        using EdgePointer = std::conditional_t<IsConst, const Edge*, Edge*>;
        using VertexPointer = std::conditional_t<IsConst, const Vertex*, Vertex*>;

        enum class Phase {
            outgoing,
            incoming,
            end
        };

        BasicIncidentEdgeIterator(
            VertexPointer vertex,
            EdgePointer edge,
            Phase phase
        ) : vertex_(vertex), edge_(edge), phase_(phase) {}

        VertexPointer vertex_ = nullptr;
        EdgePointer edge_ = nullptr;
        Phase phase_ = Phase::end;

        friend class OrthogonalGraph;
        template <bool>
        friend class BasicIncidentEdgeIterator;

        static EdgePointer first_non_loop_incoming(VertexPointer vertex) {
            EdgePointer edge = vertex->first_incoming;

            while (edge != nullptr &&
                   edge->source == vertex &&
                   edge->destination == vertex) {
                edge = edge->next_incoming;
            }

            return edge;
        }

        static EdgePointer last_non_loop_incoming(VertexPointer vertex) {
            EdgePointer edge = vertex->last_incoming;

            while (edge != nullptr &&
                   edge->source == vertex &&
                   edge->destination == vertex) {
                edge = edge->previous_incoming;
            }

            return edge;
        }

        static EdgePointer previous_non_loop_incoming(EdgePointer edge) {
            EdgePointer previous = edge->previous_incoming;

            while (previous != nullptr &&
                   previous->source == previous->destination) {
                previous = previous->previous_incoming;
            }

            return previous;
        }

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = std::pair<T, T>;
        using difference_type = std::ptrdiff_t;
        using pointer = void;
        using reference = value_type;

        BasicIncidentEdgeIterator() = default;

        template <
            bool OtherConst,
            std::enable_if_t<IsConst && !OtherConst, int> = 0
        >
        BasicIncidentEdgeIterator(
            const BasicIncidentEdgeIterator<OtherConst>& other
        ) : vertex_(other.vertex_),
            edge_(other.edge_),
            phase_(other.phase_) {}

        value_type operator*() const {
            return {edge_->source->value, edge_->destination->value};
        }

        BasicIncidentEdgeIterator& operator++() {
            if (phase_ == Phase::outgoing) {
                if (edge_->next_outgoing != nullptr) {
                    edge_ = edge_->next_outgoing;
                } else {
                    edge_ = first_non_loop_incoming(vertex_);
                    phase_ = edge_ == nullptr ? Phase::end : Phase::incoming;
                }
            } else if (phase_ == Phase::incoming) {
                edge_ = edge_->next_incoming;

                while (edge_ != nullptr &&
                       edge_->source == vertex_ &&
                       edge_->destination == vertex_) {
                    edge_ = edge_->next_incoming;
                }

                if (edge_ == nullptr) {
                    phase_ = Phase::end;
                }
            }

            return *this;
        }

        BasicIncidentEdgeIterator operator++(int) {
            auto previous_position = *this;
            ++(*this);
            return previous_position;
        }

        BasicIncidentEdgeIterator& operator--() {
            if (phase_ == Phase::end) {
                edge_ = last_non_loop_incoming(vertex_);

                if (edge_ != nullptr) {
                    phase_ = Phase::incoming;
                } else {
                    edge_ = vertex_->last_outgoing;
                    phase_ = edge_ == nullptr ? Phase::end : Phase::outgoing;
                }
            } else if (phase_ == Phase::incoming) {
                EdgePointer previous = previous_non_loop_incoming(edge_);

                if (previous != nullptr) {
                    edge_ = previous;
                } else {
                    edge_ = vertex_->last_outgoing;
                    phase_ = edge_ == nullptr ? Phase::end : Phase::outgoing;
                }
            } else if (phase_ == Phase::outgoing) {
                edge_ = edge_->previous_outgoing;
                if (edge_ == nullptr) {
                    phase_ = Phase::end;
                }
            }

            return *this;
        }

        BasicIncidentEdgeIterator operator--(int) {
            auto previous_position = *this;
            --(*this);
            return previous_position;
        }

        bool operator==(const BasicIncidentEdgeIterator& other) const {
            return vertex_ == other.vertex_ &&
                   edge_ == other.edge_ &&
                   phase_ == other.phase_;
        }

        bool operator!=(const BasicIncidentEdgeIterator& other) const {
            return !(*this == other);
        }
    };

    using incident_edge_iterator = BasicIncidentEdgeIterator<false>;
    using const_incident_edge_iterator = BasicIncidentEdgeIterator<true>;
    using reverse_incident_edge_iterator =
        std::reverse_iterator<incident_edge_iterator>;
    using const_reverse_incident_edge_iterator =
        std::reverse_iterator<const_incident_edge_iterator>;


    template <bool IsConst>
    class BasicAdjacentVertexIterator {
    private:
        using EdgePointer = std::conditional_t<IsConst, const Edge*, Edge*>;
        using VertexPointer = std::conditional_t<IsConst, const Vertex*, Vertex*>;

        VertexPointer owner_ = nullptr;
        EdgePointer edge_ = nullptr;

        BasicAdjacentVertexIterator(VertexPointer owner, EdgePointer edge)
            : owner_(owner), edge_(edge) {}

        friend class OrthogonalGraph;
        template <bool>
        friend class BasicAdjacentVertexIterator;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        BasicAdjacentVertexIterator() = default;

        template <
            bool OtherConst,
            std::enable_if_t<IsConst && !OtherConst, int> = 0
        >
        BasicAdjacentVertexIterator(
            const BasicAdjacentVertexIterator<OtherConst>& other
        ) : owner_(other.owner_), edge_(other.edge_) {}

        reference operator*() const {
            return edge_->destination->value;
        }

        pointer operator->() const {
            return &(edge_->destination->value);
        }

        BasicAdjacentVertexIterator& operator++() {
            edge_ = edge_->next_outgoing;
            return *this;
        }

        BasicAdjacentVertexIterator operator++(int) {
            auto previous_position = *this;
            ++(*this);
            return previous_position;
        }

        BasicAdjacentVertexIterator& operator--() {
            if (edge_ == nullptr) {
                edge_ = owner_->last_outgoing;
            } else {
                edge_ = edge_->previous_outgoing;
            }

            return *this;
        }

        BasicAdjacentVertexIterator operator--(int) {
            auto previous_position = *this;
            --(*this);
            return previous_position;
        }

        bool operator==(const BasicAdjacentVertexIterator& other) const {
            return owner_ == other.owner_ && edge_ == other.edge_;
        }

        bool operator!=(const BasicAdjacentVertexIterator& other) const {
            return !(*this == other);
        }
    };

    using adjacent_vertex_iterator = BasicAdjacentVertexIterator<false>;
    using const_adjacent_vertex_iterator = BasicAdjacentVertexIterator<true>;
    using reverse_adjacent_vertex_iterator =
        std::reverse_iterator<adjacent_vertex_iterator>;
    using const_reverse_adjacent_vertex_iterator =
        std::reverse_iterator<const_adjacent_vertex_iterator>;

    using iterator = BasicVertexIterator<false>;
    using const_iterator = BasicVertexIterator<true>;
    using edge_iterator = BasicEdgeIterator<false>;
    using const_edge_iterator = BasicEdgeIterator<true>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    using reverse_edge_iterator = std::reverse_iterator<edge_iterator>;
    using const_reverse_edge_iterator =
        std::reverse_iterator<const_edge_iterator>;

    OrthogonalGraph() = default;
    ~OrthogonalGraph() = default;

    OrthogonalGraph(const OrthogonalGraph& other);
    OrthogonalGraph& operator=(const OrthogonalGraph& other);

    bool operator==(const OrthogonalGraph& other) const;
    bool operator!=(const OrthogonalGraph& other) const;
    bool operator<(const OrthogonalGraph& other) const;
    bool operator>(const OrthogonalGraph& other) const;
    bool operator<=(const OrthogonalGraph& other) const;
    bool operator>=(const OrthogonalGraph& other) const;

    [[nodiscard]] iterator begin() noexcept {
        return iterator(vertices_.begin());
    }

    [[nodiscard]] iterator end() noexcept {
        return iterator(vertices_.end());
    }

    [[nodiscard]] const_iterator begin() const noexcept {
        return const_iterator(vertices_.begin());
    }

    [[nodiscard]] const_iterator end() const noexcept {
        return const_iterator(vertices_.end());
    }

    [[nodiscard]] const_iterator cbegin() const noexcept {
        return const_iterator(vertices_.cbegin());
    }

    [[nodiscard]] const_iterator cend() const noexcept {
        return const_iterator(vertices_.cend());
    }

    [[nodiscard]] edge_iterator edges_begin() noexcept {
        return edge_iterator(edges_.begin());
    }

    [[nodiscard]] edge_iterator edges_end() noexcept {
        return edge_iterator(edges_.end());
    }

    [[nodiscard]] const_edge_iterator edges_begin() const noexcept {
        return const_edge_iterator(edges_.begin());
    }

    [[nodiscard]] const_edge_iterator edges_end() const noexcept {
        return const_edge_iterator(edges_.end());
    }

    [[nodiscard]] const_edge_iterator edges_cbegin() const noexcept {
        return const_edge_iterator(edges_.cbegin());
    }

    [[nodiscard]] const_edge_iterator edges_cend() const noexcept {
        return const_edge_iterator(edges_.cend());
    }

    [[nodiscard]] reverse_edge_iterator edges_rbegin() noexcept {
        return reverse_edge_iterator(edges_end());
    }

    [[nodiscard]] reverse_edge_iterator edges_rend() noexcept {
        return reverse_edge_iterator(edges_begin());
    }

    [[nodiscard]] const_reverse_edge_iterator edges_rbegin() const noexcept {
        return const_reverse_edge_iterator(edges_end());
    }

    [[nodiscard]] const_reverse_edge_iterator edges_rend() const noexcept {
        return const_reverse_edge_iterator(edges_begin());
    }

    [[nodiscard]] const_reverse_edge_iterator edges_crbegin() const noexcept {
        return const_reverse_edge_iterator(edges_cend());
    }

    [[nodiscard]] const_reverse_edge_iterator edges_crend() const noexcept {
        return const_reverse_edge_iterator(edges_cbegin());
    }

    [[nodiscard]] reverse_iterator rbegin() noexcept {
        return reverse_iterator(end());
    }

    [[nodiscard]] reverse_iterator rend() noexcept {
        return reverse_iterator(begin());
    }

    [[nodiscard]] const_reverse_iterator rbegin() const noexcept {
        return const_reverse_iterator(end());
    }

    [[nodiscard]] const_reverse_iterator rend() const noexcept {
        return const_reverse_iterator(begin());
    }

    [[nodiscard]] const_reverse_iterator crbegin() const noexcept {
        return const_reverse_iterator(cend());
    }

    [[nodiscard]] const_reverse_iterator crend() const noexcept {
        return const_reverse_iterator(cbegin());
    }


    [[nodiscard]] outgoing_edge_iterator outgoing_edges_begin(const T& value) {
        Vertex* vertex = require_mutable_vertex(value);
        return outgoing_edge_iterator(vertex, vertex->first_outgoing);
    }

    [[nodiscard]] outgoing_edge_iterator outgoing_edges_end(const T& value) {
        return outgoing_edge_iterator(require_mutable_vertex(value), nullptr);
    }

    [[nodiscard]] const_outgoing_edge_iterator outgoing_edges_begin(const T& value) const {
        const Vertex* vertex = require_vertex(value);
        return const_outgoing_edge_iterator(vertex, vertex->first_outgoing);
    }

    [[nodiscard]] const_outgoing_edge_iterator outgoing_edges_end(const T& value) const {
        return const_outgoing_edge_iterator(require_vertex(value), nullptr);
    }

    [[nodiscard]] incoming_edge_iterator incoming_edges_begin(const T& value) {
        Vertex* vertex = require_mutable_vertex(value);
        return incoming_edge_iterator(vertex, vertex->first_incoming);
    }

    [[nodiscard]] incoming_edge_iterator incoming_edges_end(const T& value) {
        return incoming_edge_iterator(require_mutable_vertex(value), nullptr);
    }

    [[nodiscard]] const_incoming_edge_iterator incoming_edges_begin(const T& value) const {
        const Vertex* vertex = require_vertex(value);
        return const_incoming_edge_iterator(vertex, vertex->first_incoming);
    }

    [[nodiscard]] const_incoming_edge_iterator incoming_edges_end(const T& value) const {
        return const_incoming_edge_iterator(require_vertex(value), nullptr);
    }

    [[nodiscard]] reverse_outgoing_edge_iterator outgoing_edges_rbegin(const T& value) {
        return reverse_outgoing_edge_iterator(outgoing_edges_end(value));
    }

    [[nodiscard]] reverse_outgoing_edge_iterator outgoing_edges_rend(const T& value) {
        return reverse_outgoing_edge_iterator(outgoing_edges_begin(value));
    }

    [[nodiscard]] reverse_incoming_edge_iterator incoming_edges_rbegin(const T& value) {
        return reverse_incoming_edge_iterator(incoming_edges_end(value));
    }

    [[nodiscard]] reverse_incoming_edge_iterator incoming_edges_rend(const T& value) {
        return reverse_incoming_edge_iterator(incoming_edges_begin(value));
    }

    [[nodiscard]] const_reverse_outgoing_edge_iterator outgoing_edges_rbegin(
        const T& value
    ) const {
        return const_reverse_outgoing_edge_iterator(outgoing_edges_end(value));
    }

    [[nodiscard]] const_reverse_outgoing_edge_iterator outgoing_edges_rend(
        const T& value
    ) const {
        return const_reverse_outgoing_edge_iterator(outgoing_edges_begin(value));
    }

    [[nodiscard]] const_reverse_incoming_edge_iterator incoming_edges_rbegin(
        const T& value
    ) const {
        return const_reverse_incoming_edge_iterator(incoming_edges_end(value));
    }

    [[nodiscard]] const_reverse_incoming_edge_iterator incoming_edges_rend(
        const T& value
    ) const {
        return const_reverse_incoming_edge_iterator(incoming_edges_begin(value));
    }

    [[nodiscard]] const_reverse_outgoing_edge_iterator outgoing_edges_crbegin(const T& value) const {
        return const_reverse_outgoing_edge_iterator(outgoing_edges_end(value));
    }

    [[nodiscard]] const_reverse_outgoing_edge_iterator outgoing_edges_crend(const T& value) const {
        return const_reverse_outgoing_edge_iterator(outgoing_edges_begin(value));
    }

    [[nodiscard]] const_reverse_incoming_edge_iterator incoming_edges_crbegin(const T& value) const {
        return const_reverse_incoming_edge_iterator(incoming_edges_end(value));
    }

    [[nodiscard]] const_reverse_incoming_edge_iterator incoming_edges_crend(const T& value) const {
        return const_reverse_incoming_edge_iterator(incoming_edges_begin(value));
    }


    [[nodiscard]] incident_edge_iterator incident_edges_begin(const T& value) {
        Vertex* vertex = require_mutable_vertex(value);

        if (vertex->first_outgoing != nullptr) {
            return incident_edge_iterator(
                vertex,
                vertex->first_outgoing,
                BasicIncidentEdgeIterator<false>::Phase::outgoing
            );
        }

        Edge* incoming = BasicIncidentEdgeIterator<false>::
            first_non_loop_incoming(vertex);

        return incident_edge_iterator(
            vertex,
            incoming,
            incoming == nullptr
                ? BasicIncidentEdgeIterator<false>::Phase::end
                : BasicIncidentEdgeIterator<false>::Phase::incoming
        );
    }

    [[nodiscard]] incident_edge_iterator incident_edges_end(const T& value) {
        return incident_edge_iterator(
            require_mutable_vertex(value),
            nullptr,
            BasicIncidentEdgeIterator<false>::Phase::end
        );
    }

    [[nodiscard]] const_incident_edge_iterator incident_edges_begin(
        const T& value
    ) const {
        const Vertex* vertex = require_vertex(value);

        if (vertex->first_outgoing != nullptr) {
            return const_incident_edge_iterator(
                vertex,
                vertex->first_outgoing,
                BasicIncidentEdgeIterator<true>::Phase::outgoing
            );
        }

        const Edge* incoming = BasicIncidentEdgeIterator<true>::
            first_non_loop_incoming(vertex);

        return const_incident_edge_iterator(
            vertex,
            incoming,
            incoming == nullptr
                ? BasicIncidentEdgeIterator<true>::Phase::end
                : BasicIncidentEdgeIterator<true>::Phase::incoming
        );
    }

    [[nodiscard]] const_incident_edge_iterator incident_edges_end(
        const T& value
    ) const {
        return const_incident_edge_iterator(
            require_vertex(value),
            nullptr,
            BasicIncidentEdgeIterator<true>::Phase::end
        );
    }

    [[nodiscard]] reverse_incident_edge_iterator incident_edges_rbegin(
        const T& value
    ) {
        return reverse_incident_edge_iterator(incident_edges_end(value));
    }

    [[nodiscard]] reverse_incident_edge_iterator incident_edges_rend(
        const T& value
    ) {
        return reverse_incident_edge_iterator(incident_edges_begin(value));
    }

    [[nodiscard]] const_reverse_incident_edge_iterator incident_edges_rbegin(
        const T& value
    ) const {
        return const_reverse_incident_edge_iterator(incident_edges_end(value));
    }

    [[nodiscard]] const_reverse_incident_edge_iterator incident_edges_rend(
        const T& value
    ) const {
        return const_reverse_incident_edge_iterator(incident_edges_begin(value));
    }

    [[nodiscard]] const_reverse_incident_edge_iterator incident_edges_crbegin(
        const T& value
    ) const {
        return const_reverse_incident_edge_iterator(incident_edges_end(value));
    }

    [[nodiscard]] const_reverse_incident_edge_iterator incident_edges_crend(
        const T& value
    ) const {
        return const_reverse_incident_edge_iterator(incident_edges_begin(value));
    }


    [[nodiscard]] adjacent_vertex_iterator adjacent_vertices_begin(
        const T& value
    ) {
        Vertex* vertex = require_mutable_vertex(value);
        return adjacent_vertex_iterator(vertex, vertex->first_outgoing);
    }

    [[nodiscard]] adjacent_vertex_iterator adjacent_vertices_end(
        const T& value
    ) {
        return adjacent_vertex_iterator(require_mutable_vertex(value), nullptr);
    }

    [[nodiscard]] const_adjacent_vertex_iterator adjacent_vertices_begin(
        const T& value
    ) const {
        const Vertex* vertex = require_vertex(value);
        return const_adjacent_vertex_iterator(vertex, vertex->first_outgoing);
    }

    [[nodiscard]] const_adjacent_vertex_iterator adjacent_vertices_end(
        const T& value
    ) const {
        return const_adjacent_vertex_iterator(require_vertex(value), nullptr);
    }

    [[nodiscard]] reverse_adjacent_vertex_iterator adjacent_vertices_rbegin(
        const T& value
    ) {
        return reverse_adjacent_vertex_iterator(adjacent_vertices_end(value));
    }

    [[nodiscard]] reverse_adjacent_vertex_iterator adjacent_vertices_rend(
        const T& value
    ) {
        return reverse_adjacent_vertex_iterator(adjacent_vertices_begin(value));
    }

    [[nodiscard]] const_reverse_adjacent_vertex_iterator adjacent_vertices_rbegin(
        const T& value
    ) const {
        return const_reverse_adjacent_vertex_iterator(
            adjacent_vertices_end(value)
        );
    }

    [[nodiscard]] const_reverse_adjacent_vertex_iterator adjacent_vertices_rend(
        const T& value
    ) const {
        return const_reverse_adjacent_vertex_iterator(
            adjacent_vertices_begin(value)
        );
    }

    [[nodiscard]] const_reverse_adjacent_vertex_iterator
    adjacent_vertices_crbegin(const T& value) const {
        return const_reverse_adjacent_vertex_iterator(
            adjacent_vertices_end(value)
        );
    }

    [[nodiscard]] const_reverse_adjacent_vertex_iterator
    adjacent_vertices_crend(const T& value) const {
        return const_reverse_adjacent_vertex_iterator(
            adjacent_vertices_begin(value)
        );
    }

    [[nodiscard]] std::string to_string() const;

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

    iterator erase(iterator position) {
        if (position.current_ == vertices_.end()) {
            throw std::out_of_range("Cannot erase the end vertex iterator");
        }

        auto current = position.current_;
        auto next = std::next(current);
        Vertex* vertex = &(*current);

        while (vertex->first_outgoing != nullptr) {
            erase_edge(vertex->first_outgoing);
        }

        while (vertex->first_incoming != nullptr) {
            erase_edge(vertex->first_incoming);
        }

        vertices_.erase(current);
        return iterator(next);
    }

    edge_iterator erase_edge(edge_iterator position) {
        if (position.current_ == edges_.end()) {
            throw std::out_of_range("Cannot erase the end edge iterator");
        }

        auto current = position.current_;
        auto next = std::next(current);
        Edge* edge = &(*current);

        unlink_edge(edge);
        edges_.erase(current);

        return edge_iterator(next);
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

    [[nodiscard]] size_type edge_degree(
        const T& source,
        const T& destination
    ) const {
        const Vertex* source_vertex = find_vertex(source);
        const Vertex* destination_vertex = find_vertex(destination);

        if (source_vertex == nullptr || destination_vertex == nullptr) {
            throw std::out_of_range("Edge endpoint does not exist");
        }

        const Edge* selected_edge = find_edge(
            source_vertex,
            destination_vertex
        );

        if (selected_edge == nullptr) {
            throw std::out_of_range("Edge does not exist");
        }

        size_type count = 0;

        for (const Edge& candidate : edges_) {
            if (&candidate == selected_edge) {
                continue;
            }

            const bool shares_endpoint =
                candidate.source == selected_edge->source
                || candidate.source == selected_edge->destination
                || candidate.destination == selected_edge->source
                || candidate.destination == selected_edge->destination;

            if (shares_endpoint) {
                ++count;
            }
        }

        return count;
    }

private:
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


    [[nodiscard]] Vertex* require_mutable_vertex(const T& value) {
        Vertex* vertex = find_vertex(value);
        if (vertex == nullptr) {
            throw std::out_of_range("Vertex does not exist");
        }
        return vertex;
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

template <typename T>
std::ostream& operator<<(
    std::ostream& output,
    const OrthogonalGraph<T>& graph
) {
    output << "Vertices: [";
    bool first_vertex = true;

    std::for_each(
        graph.cbegin(),
        graph.cend(),
        [&output, &first_vertex](const T& vertex) {
            if (!first_vertex) {
                output << ", ";
            }

            output << vertex;
            first_vertex = false;
        }
    );

    output << "]\nEdges: [";
    bool first_edge = true;

    std::for_each(
        graph.edges_cbegin(),
        graph.edges_cend(),
        [&output, &first_edge](const std::pair<T, T>& endpoints) {
            if (!first_edge) {
                output << ", ";
            }

            output << "(" << endpoints.first
                   << " -> " << endpoints.second << ")";
            first_edge = false;
        }
    );

    output << "]";
    return output;
}

template <typename T>
std::string OrthogonalGraph<T>::to_string() const {
    std::ostringstream output;
    output << *this;
    return output.str();
}

template <typename T>
bool OrthogonalGraph<T>::operator==(
    const OrthogonalGraph& other
) const {
    if (vertices_.size() != other.vertices_.size()
        || edges_.size() != other.edges_.size()) {
        return false;
    }

    const bool vertices_equal = std::equal(
        vertices_.begin(),
        vertices_.end(),
        other.vertices_.begin(),
        [](const Vertex& left, const Vertex& right) {
            return left.value == right.value;
        }
    );

    const bool edges_equal = std::equal(
        edges_.begin(),
        edges_.end(),
        other.edges_.begin(),
        [](const Edge& left, const Edge& right) {
            return left.source->value == right.source->value
                && left.destination->value == right.destination->value;
        }
    );

    return vertices_equal && edges_equal;
}

template <typename T>
bool OrthogonalGraph<T>::operator!=(
    const OrthogonalGraph& other
) const {
    return !(*this == other);
}

template <typename T>
bool OrthogonalGraph<T>::operator<(
    const OrthogonalGraph& other
) const {
    const auto vertex_less = [](const Vertex& left, const Vertex& right) {
        return left.value < right.value;
    };

    if (std::lexicographical_compare(
        vertices_.begin(), vertices_.end(),
        other.vertices_.begin(), other.vertices_.end(),
        vertex_less
    )) {
        return true;
    }

    if (std::lexicographical_compare(
        other.vertices_.begin(), other.vertices_.end(),
        vertices_.begin(), vertices_.end(),
        vertex_less
    )) {
        return false;
    }

    const auto edge_less = [](const Edge& left, const Edge& right) {
        if (left.source->value < right.source->value) {
            return true;
        }

        if (right.source->value < left.source->value) {
            return false;
        }

        return left.destination->value < right.destination->value;
    };

    return std::lexicographical_compare(
        edges_.begin(), edges_.end(),
        other.edges_.begin(), other.edges_.end(),
        edge_less
    );
}

template <typename T>
bool OrthogonalGraph<T>::operator>(
    const OrthogonalGraph& other
) const {
    return other < *this;
}

template <typename T>
bool OrthogonalGraph<T>::operator<=(
    const OrthogonalGraph& other
) const {
    return !(other < *this);
}

template <typename T>
bool OrthogonalGraph<T>::operator>=(
    const OrthogonalGraph& other
) const {
    return !(*this < other);
}

template <typename T>
OrthogonalGraph<T>::OrthogonalGraph(const OrthogonalGraph& other) {
    for (const Vertex& vertex : other.vertices_) {
        vertices_.emplace_back(vertex.value);
    }

    for (const Edge& edge : other.edges_) {
        Vertex* source = find_vertex(edge.source->value);
        Vertex* destination = find_vertex(edge.destination->value);

        edges_.emplace_back(source, destination);
        link_edge(&edges_.back());
    }
}

template <typename T>
OrthogonalGraph<T>& OrthogonalGraph<T>::operator=(
    const OrthogonalGraph& other
) {
    if (this == &other) {
        return *this;
    }

    OrthogonalGraph copy(other);
    vertices_.swap(copy.vertices_);
    edges_.swap(copy.edges_);

    return *this;
}

}  // namespace ppois::graph

#endif
