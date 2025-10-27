#ifndef _graph_h_
#define _graph_h_

#include "Exception.h"

#include <vector>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>

using Identifier = size_t;

constexpr char DATA_START = '{';
constexpr char DATA_END = '}';

const char NEW_NODE_MEMORY_ERROR[] = "Unavailable memory for a new node in the nodes container";
const char MATRIX_MEMORY_ERROR[] = "Unavailable memory for the adjacency matrix extension";
const char NEW_EDGE_MEMORY_ERROR[] = "Unavailable memory for a new edge in the edges container";
const char NODE_TOKEN[] = "node";
const char EDGE_TOKEN[] = "edge";

constexpr Identifier PLACEHOLDER_VALUE = (Identifier)-1;

enum class Type
{
    DIRECTED,
    UNDIRECTED
};

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------

template <typename NData>
class Node
{
private:
    Identifier id_;
    NData data_;

public:
    Node(Identifier id, const NData &data);
    Node(Identifier id, NData &&data);
    Node(Identifier id);
    Identifier getId() const;
    NData &getData();
    const NData &getData() const;
};

template <typename NData>
Node<NData>::Node(Identifier id, const NData &data) : id_(id), data_(data) {}

template <typename NData>
Node<NData>::Node(Identifier id, NData &&data) : id_(id), data_(std::move(data)) {}

template <typename NData>
Node<NData>::Node(Identifier id) : id_(id) {}

template <typename NData>
inline Identifier Node<NData>::getId() const
{
    return id_;
}

template <typename NData>
NData &Node<NData>::getData()
{
    return data_;
}

template <typename NData>
const NData &Node<NData>::getData() const
{
    return data_;
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------

template <typename EData>
class Edge
{
private:
    Identifier id_;
    Identifier source_;
    Identifier target_;
    EData data_;

public:
    Edge(Identifier id, Identifier source, Identifier target, const EData &data);
    Edge(Identifier id, Identifier source, Identifier target, EData &&data);
    Edge(Identifier id, Identifier source, Identifier target);
    Identifier getId() const;
    Identifier getSource() const;
    Identifier getTarget() const;
    EData &getData();
    const EData &getData() const;
};

template <typename EData>
Edge<EData>::Edge(Identifier id, Identifier source, Identifier target, const EData &data) : id_(id), source_(source), target_(target), data_(data) {}

template <typename EData>
Edge<EData>::Edge(Identifier id, Identifier source, Identifier target, EData &&data) : id_(id), source_(source), target_(target), data_(std::move(data)) {}

template <typename EData>
Edge<EData>::Edge(Identifier id, Identifier source, Identifier target) : id_(id), source_(source), target_(target) {}

template <typename EData>
inline Identifier Edge<EData>::getId() const
{
    return id_;
}

template <typename EData>
Identifier Edge<EData>::getSource() const
{
    return source_;
}

template <typename EData>
Identifier Edge<EData>::getTarget() const
{
    return target_;
}

template <typename EData>
EData &Edge<EData>::getData()
{
    return data_;
}

template <typename EData>
const EData &Edge<EData>::getData() const
{
    return data_;
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------

template <typename NData, typename EData>
class Edges
{
private:
    std::vector<Edge<EData>> edges_;
    std::vector<std::vector<Identifier>> matrix_;
    size_t node_count = 0;
    Type graph_type_;

    void add_node();
    void verify_edge_addition(Identifier id_of_added_edge);

    template <typename, typename>
    friend class Nodes;

    friend class Request;
    class Request
    {
    private:
        const Edges<NData, EData> &edges_;
        size_t row_;
        Request(const Edges<NData, EData> &edges, size_t row);
        friend class Edges<NData, EData>;

    public:
        Edge<EData> &operator[](size_t column);
        const Edge<EData> &operator[](size_t column) const;
    };

public:
    Edges(Type graph_type);
    Edges<NData, EData> &operator=(const Edges<NData, EData> &other);
    Edges<NData, EData> &operator=(Edges<NData, EData> &&other) noexcept;

    void print(std::ostream &stream = std::cout) const;
    void printMatrix(std::ostream &stream = std::cout) const;

    Edge<EData> &add(Identifier id, Identifier source, Identifier target, const EData &data);
    Edge<EData> &add(Identifier id, Identifier source, Identifier target, EData &&data);
    Edge<EData> &add(Identifier source, Identifier target, const EData &data);
    Edge<EData> &add(Identifier source, Identifier target, EData &&data);

    size_t size() const;
    bool exists(Identifier id) const;
    bool exists(Identifier source, Identifier target) const;
    Edge<EData> &get(Identifier id);
    const Edge<EData> &get(Identifier id) const;
    Edge<EData> &get(Identifier source, Identifier target);
    const Edge<EData> &get(Identifier source, Identifier target) const;

    typename std::vector<Edge<EData>>::iterator begin();
    typename std::vector<Edge<EData>>::iterator end();

    typename std::vector<Edge<EData>>::const_iterator begin() const;
    typename std::vector<Edge<EData>>::const_iterator end() const;

    typename Edges<NData, EData>::Request operator[](size_t row);
    const typename Edges<NData, EData>::Request operator[](size_t row) const;

    void clear();
};

template <typename NData, typename EData>
Edges<NData, EData>::Edges(Type graph_type) : graph_type_(graph_type) {}

template <typename NData, typename EData>
Edges<NData, EData> &Edges<NData, EData>::operator=(const Edges<NData, EData> &other)
{
    this->edges_ = other.edges_;
    this->matrix_ = other.matrix_;
    this->node_count = other.node_count;
    this->graph_type_ = other.graph_type_;
    
    return *this;
}

template <typename NData, typename EData>
Edges<NData, EData> &Edges<NData, EData>::operator=(Edges<NData, EData> &&other) noexcept
{
    this->edges_ = std::move(other.edges_);
    this->matrix_ = std::move(other.matrix_);
    this->node_count = std::move(other.node_count);
    this->graph_type_ = std::move(other.graph_type_);

    return *this;
}

template <typename NData, typename EData>
void Edges<NData, EData>::add_node()
{
    size_t i = 0;
    try
    {
        for(;i < node_count; ++i)
        {
            matrix_[i].push_back(PLACEHOLDER_VALUE);
        }
        matrix_.push_back(std::vector<Identifier>(++node_count, PLACEHOLDER_VALUE));
    }
    catch (const std::bad_alloc &)
    {
        for(size_t j = 0; j < i; ++j)
        {
            matrix_[j].pop_back();
        }
        throw MemoryException(MATRIX_MEMORY_ERROR);
    }
}

template <typename NData, typename EData>
Edges<NData, EData>::Request::Request(const Edges<NData, EData> &edges, size_t row) : edges_(edges), row_(row) {}

template <typename NData, typename EData>
Edge<EData> &Edges<NData, EData>::Request::operator[](size_t column)
{
    return const_cast<Edge<EData> &>(edges_.get(row_, column));
}

template <typename NData, typename EData>
const Edge<EData> &Edges<NData, EData>::Request::operator[](size_t column) const
{
    return edges_.get(row_, column);
}

template <typename NData, typename EData>
typename Edges<NData, EData>::Request Edges<NData, EData>::operator[](size_t row)
{
    return Request(*this, row);
}

template <typename NData, typename EData>
const typename Edges<NData, EData>::Request Edges<NData, EData>::operator[](size_t row) const
{
    return Request(*this, row);
}

template <typename NData, typename EData>
void Edges<NData, EData>::print(std::ostream &stream) const
{
    for (auto &&edge : edges_)
    {
        stream << edge << std::endl;
    }
}

template <typename NData, typename EData>
void Edges<NData, EData>::printMatrix(std::ostream &stream) const
{
    for (size_t row = 0; row < node_count; ++row)
    {
        for (size_t column = 0; column < node_count; ++column)
        {
            if (matrix_[row][column] == PLACEHOLDER_VALUE)
            {
                stream << '-';
            }
            else
            {
                stream << matrix_[row][column];
            }

            if (column + 1 != node_count)
            {
                stream << "|";
            }
        }
        stream << std::endl;
    }
}

template <typename NData, typename EData>
void Edges<NData, EData>::verify_edge_addition(Identifier id_of_added_edge)
{
    if (exists(id_of_added_edge))
    {
        throw ConflictException("Edge with identifier " + std::to_string(id_of_added_edge) + " already exists");
    }

    if (id_of_added_edge != edges_.size())
    {
        throw IdentifierException("Invalid edge identifier " + std::to_string(id_of_added_edge) + " requested");
    }
}

template <typename NData, typename EData>
Edge<EData> &Edges<NData, EData>::add(Identifier id, Identifier source, Identifier target, const EData &data)
{
    verify_edge_addition(id);
    return add(source, target, data);
}

template <typename NData, typename EData>
Edge<EData> &Edges<NData, EData>::add(Identifier id, Identifier source, Identifier target, EData &&data)
{
    verify_edge_addition(id);
    return add(source, target, std::move(data));
}

template <typename NData, typename EData>
Edge<EData> &Edges<NData, EData>::add(Identifier source, Identifier target, const EData &data)
{
    if (exists(source, target))
    {
        throw ConflictException("Edge between nodes " + std::to_string(source) + " and " + std::to_string(target) + " already exists");
    }

    Edge<EData> edge(edges_.size(), source, target, data);

    try
    {
        edges_.push_back(edge);
    }
    catch (const std::bad_alloc &)
    {
        throw MemoryException(NEW_EDGE_MEMORY_ERROR);
    }

    matrix_[source][target] = edges_.size() - 1;
    if (graph_type_ == Type::UNDIRECTED)
    {
        matrix_[target][source] = edges_.size() - 1;
    }
    return edges_.back();
}

template <typename NData, typename EData>
Edge<EData> &Edges<NData, EData>::add(Identifier source, Identifier target, EData &&data)
{
    if (exists(source, target))
    {
        throw ConflictException("Edge between nodes " + std::to_string(source) + " and " + std::to_string(target) + " already exists");
    }

    Edge<EData> edge(edges_.size(), source, target, std::move(data));

    try
    {
        edges_.push_back(edge);
    }
    catch (const std::bad_alloc &)
    {
        throw MemoryException(NEW_EDGE_MEMORY_ERROR);
    }

    matrix_[source][target] = edges_.size() - 1;
    if (graph_type_ == Type::UNDIRECTED)
    {
        matrix_[target][source] = edges_.size() - 1;
    }
    return edges_.back();
}

template <typename NData, typename EData>
size_t Edges<NData, EData>::size() const
{
    return edges_.size();
}

template <typename NData, typename EData>
bool Edges<NData, EData>::exists(Identifier id) const
{
    return id < edges_.size();
}

template <typename NData, typename EData>
bool Edges<NData, EData>::exists(Identifier source, Identifier target) const
{
    if (source >= node_count)
    {
        throw ElementException("Source node with identifier " + std::to_string(source) + " does not exist");
    }

    if (target >= node_count)
    {
        throw ElementException("Target node with identifier " + std::to_string(target) + " does not exist");
    }

    return matrix_[source][target] != PLACEHOLDER_VALUE;
}

template <typename NData, typename EData>
Edge<EData> &Edges<NData, EData>::get(Identifier id)
{
    if (!exists(id))
    {
        throw ElementException("Edge with identifier " + std::to_string(id) + " does not exist");
    }
    return edges_[id];
}

template <typename NData, typename EData>
const Edge<EData> &Edges<NData, EData>::get(Identifier id) const
{
    if (!exists(id))
    {
        throw ElementException("Edge with identifier " + std::to_string(id) + " does not exist");
    }
    return edges_[id];
}

template <typename NData, typename EData>
Edge<EData> &Edges<NData, EData>::get(Identifier source, Identifier target)
{
    if (!exists(source, target))
    {
        throw ElementException("Edge between nodes " + std::to_string(source) + " and " + std::to_string(target) + " does not exist");
    }

    return get(matrix_[source][target]);
}

template <typename NData, typename EData>
const Edge<EData> &Edges<NData, EData>::get(Identifier source, Identifier target) const
{
    if (!exists(source, target))
    {
        throw ElementException("Edge between nodes " + std::to_string(source) + " and " + std::to_string(target) + " does not exist");
    }

    return get(matrix_[source][target]);
}

template <typename NData, typename EData>
typename std::vector<Edge<EData>>::iterator Edges<NData, EData>::begin()
{
    return edges_.begin();
}

template <typename NData, typename EData>
typename std::vector<Edge<EData>>::iterator Edges<NData, EData>::end()
{
    return edges_.end();
}

template <typename NData, typename EData>
typename std::vector<Edge<EData>>::const_iterator Edges<NData, EData>::begin() const
{
    return edges_.cbegin();
}

template <typename NData, typename EData>
typename std::vector<Edge<EData>>::const_iterator Edges<NData, EData>::end() const
{
    return edges_.cend();
}

template <typename NData, typename EData>
void Edges<NData, EData>::clear()
{
    edges_.clear();
    matrix_.clear();
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------

template <typename NData, typename EData>
class Nodes
{
private:
    std::vector<Node<NData>> nodes_;
    Edges<NData, EData> &edges_;

    void verify_node_addition(Identifier id_of_added_node);

public:
    Nodes(Edges<NData, EData> &edges);
    Nodes<NData, EData> &operator=(const Nodes<NData, EData> &other);
    Nodes<NData, EData> &operator=(Nodes<NData, EData> &&other) noexcept;

    void print(std::ostream &stream = std::cout) const;

    Node<NData> &add(Identifier id, const NData &data);
    Node<NData> &add(Identifier id, NData &&data);
    Node<NData> &add(const NData &data);
    Node<NData> &add(NData &&data);

    size_t size() const;
    bool exists(Identifier id) const;
    Node<NData> &get(Identifier id);
    const Node<NData> &get(Identifier id) const;
    Node<NData> &operator[](size_t id);
    const Node<NData> &operator[](size_t id) const;

    typename std::vector<Node<NData>>::iterator begin();
    typename std::vector<Node<NData>>::iterator end();

    typename std::vector<Node<NData>>::const_iterator begin() const;
    typename std::vector<Node<NData>>::const_iterator end() const;

    void clear();
};

template <typename NData, typename EData>
Nodes<NData, EData>::Nodes(Edges<NData, EData> &edges) : edges_(edges) {}

template <typename NData, typename EData>
Nodes<NData, EData> &Nodes<NData, EData>::operator=(const Nodes<NData, EData> &other)
{
    this->nodes_ = other.nodes_;
    return *this;
}

template <typename NData, typename EData>
Nodes<NData, EData> &Nodes<NData, EData>::operator=(Nodes<NData, EData> &&other) noexcept
{
    this->nodes_ = std::move(other.nodes_);
    return *this;
}

template <typename NData, typename EData>
void Nodes<NData, EData>::print(std::ostream &stream) const
{
    for (auto &&node : nodes_)
    {
        stream << node << std::endl;
    }
}

template <typename NData, typename EData>
void Nodes<NData, EData>::verify_node_addition(Identifier id_of_added_node)
{
    if (id_of_added_node > nodes_.size())
    {
        throw IdentifierException("Invalid node identifier " + std::to_string(id_of_added_node) + " requested");
    }

    if (exists(id_of_added_node))
    {
        throw ConflictException("Node with identifier " + std::to_string(id_of_added_node) + " already exists");
    }
}

template <typename NData, typename EData>
Node<NData> &Nodes<NData, EData>::add(Identifier id, const NData &data)
{
    verify_node_addition(id);
    return add(data);
}

template <typename NData, typename EData>
Node<NData> &Nodes<NData, EData>::add(Identifier id, NData &&data)
{
    verify_node_addition(id);
    return add(data);
}

template <typename NData, typename EData>
Node<NData> &Nodes<NData, EData>::add(const NData &data)
{
    Node<NData> node(nodes_.size(), data);
    try
    {
        nodes_.push_back(node);
    }
    catch (const std::bad_alloc &)
    {
        throw MemoryException(NEW_NODE_MEMORY_ERROR);
    }

    try
    {
        edges_.add_node();
    }
    catch(...)
    {
        nodes_.pop_back();
        throw;
    }
    
    return nodes_.back();
}

template <typename NData, typename EData>
Node<NData> &Nodes<NData, EData>::add(NData &&data)
{
    Node<NData> node(nodes_.size(), std::move(data));
    try
    {
        nodes_.push_back(node);
    }
    catch (const std::bad_alloc &)
    {
        throw MemoryException(NEW_NODE_MEMORY_ERROR);
    }

    try
    {
        edges_.add_node();
    }
    catch(...)
    {
        nodes_.pop_back();
        throw;
    }
    
    return nodes_.back();
}

template <typename NData, typename EData>
size_t Nodes<NData, EData>::size() const
{
    return nodes_.size();
}

template <typename NData, typename EData>
bool Nodes<NData, EData>::exists(Identifier id) const
{
    return id < size();
}

template <typename NData, typename EData>
Node<NData> &Nodes<NData, EData>::get(Identifier id)
{
    if (!exists(id))
    {
        throw ElementException("Node with identifier " + std::to_string(id) + " does not exist");
    }
    return nodes_[id];
}

template <typename NData, typename EData>
const Node<NData> &Nodes<NData, EData>::get(Identifier id) const
{
    if (!exists(id))
    {
        throw ElementException("Node with identifier " + std::to_string(id) + " does not exist");
    }
    return nodes_[id];
}

template <typename NData, typename EData>
Node<NData> &Nodes<NData, EData>::operator[](size_t id)
{
    return get(id);
}

template <typename NData, typename EData>
const Node<NData> &Nodes<NData, EData>::operator[](size_t id) const
{
    return get(id);
}

template <typename NData, typename EData>
typename std::vector<Node<NData>>::iterator Nodes<NData, EData>::begin()
{
    return nodes_.begin();
}

template <typename NData, typename EData>
typename std::vector<Node<NData>>::iterator Nodes<NData, EData>::end()
{
    return nodes_.end();
}

template <typename NData, typename EData>
typename std::vector<Node<NData>>::const_iterator Nodes<NData, EData>::begin() const
{
    return nodes_.cbegin();
}

template <typename NData, typename EData>
typename std::vector<Node<NData>>::const_iterator Nodes<NData, EData>::end() const
{
    return nodes_.cend();
}

template <typename NData, typename EData>
void Nodes<NData, EData>::clear()
{
    nodes_.clear();
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------

template <typename NData, typename EData>
class Graph
{
protected:
    Edges<NData, EData> edges_;
    Nodes<NData, EData> nodes_;

    std::istringstream get_data_stream(std::istream &stream);

public:
    Graph(Type type);

    virtual Type get_type() const = 0;

    Nodes<NData, EData> &nodes();
    const Nodes<NData, EData> &nodes() const;

    Edges<NData, EData> &edges();
    const Edges<NData, EData> &edges() const;

    void print(std::ostream &stream = std::cout) const;
    void print(const std::string &filename) const;

    void import(std::istream &stream = std::cin);
    void import(const std::string &filename);

    Graph<NData, EData> &operator=(const Graph<NData, EData> &other);
    Graph<NData, EData> &operator=(Graph<NData, EData> &&other) noexcept;
};

template <typename NData, typename EData>
Graph<NData, EData>::Graph(Type type) : edges_(type), nodes_(this->edges_) {}

template <typename NData, typename EData>
Graph<NData, EData> &Graph<NData, EData>::operator=(const Graph<NData, EData> &other)
{
    this->nodes() = other.nodes();
    this->edges() = other.edges();
    return *this;
}

template <typename NData, typename EData>
Graph<NData, EData> &Graph<NData, EData>::operator=(Graph<NData, EData> &&other) noexcept
{
    if (this != &other)
    {
        this->nodes() = std::move(other.nodes());
        this->edges() = std::move(other.edges());
    }

    return *this;
}

template <typename NData, typename EData>
Nodes<NData, EData> &Graph<NData, EData>::nodes()
{
    return nodes_;
}

template <typename NData, typename EData>
const Nodes<NData, EData> &Graph<NData, EData>::nodes() const
{
    return nodes_;
}

template <typename NData, typename EData>
Edges<NData, EData> &Graph<NData, EData>::edges()
{
    return edges_;
}

template <typename NData, typename EData>
const Edges<NData, EData> &Graph<NData, EData>::edges() const
{
    return edges_;
}

template <typename NData, typename EData>
void Graph<NData, EData>::print(std::ostream &stream) const
{
    nodes_.print(stream);
    edges_.print(stream);
}

template <typename NData, typename EData>
void Graph<NData, EData>::print(const std::string &filename) const
{
    std::ofstream os(filename);
    if (!os.good())
    {
        throw FileException("Unable to open output file " + filename);
    }

    print(os);
    os.close();
}

template <typename NData, typename EData>
std::istringstream Graph<NData, EData>::get_data_stream(std::istream &stream)
{
    std::string string_data;
    std::getline(stream, string_data, '}');

    return std::istringstream(string_data);
}

template <typename NData, typename EData>
void Graph<NData, EData>::import(std::istream &stream)
{
    std::string token;
    while (stream >> token)
    {
        if (token == NODE_TOKEN)
        {
            Identifier id;
            NData data;
            char openParenthesis;

            stream >> openParenthesis >> id >> openParenthesis;

            get_data_stream(stream) >> data;
            
            nodes_.add(id, data);
        }
        else if (token == EDGE_TOKEN)
        {
            Identifier sourceId, targetId, id;
            EData data;
            char openParenthesis, closeParenthesis, dash, arrow;

            stream >> openParenthesis >> sourceId >> closeParenthesis >> dash >> openParenthesis >> id >> openParenthesis;
            
            get_data_stream(stream) >> data;

            stream >> closeParenthesis >> dash >> arrow >> openParenthesis >> targetId >> closeParenthesis;
            edges_.add(id, sourceId, targetId, data);
        }
    }
}

template <typename NData, typename EData>
void Graph<NData, EData>::import(const std::string &filename)
{
    std::ifstream ifs;
    ifs.open(filename);
    if (!ifs.good())
    {
        throw FileException("Unable to open input file " + filename);
    }

    import(ifs);
    ifs.close();
}

template <typename NData, typename EData>
class DirectedGraph : public Graph<NData, EData>
{
public:
    Type get_type() const override;
    DirectedGraph();
    DirectedGraph(const DirectedGraph<NData, EData> &other);
    DirectedGraph(DirectedGraph<NData, EData> &&other) noexcept;

    DirectedGraph<NData, EData> &operator=(const DirectedGraph<NData, EData> &other);
    DirectedGraph<NData, EData> &operator=(const DirectedGraph<NData, EData> &&other);
};

template <typename NData, typename EData>
DirectedGraph<NData, EData>::DirectedGraph() : Graph<NData, EData>(Type::DIRECTED) {}

template <typename NData, typename EData>
DirectedGraph<NData, EData>::DirectedGraph(const DirectedGraph<NData, EData> &other) : Graph<NData, EData>(Type::DIRECTED) 
{
    this->nodes() = other.nodes();
    this->edges() = other.edges();
}

template <typename NData, typename EData>
DirectedGraph<NData, EData>::DirectedGraph(DirectedGraph<NData, EData> &&other) noexcept : Graph<NData, EData>(Type::DIRECTED)
{
    this->nodes() = std::move(other.nodes());
    this->edges() = std::move(other.edges());
}

template <typename NData, typename EData>
DirectedGraph<NData, EData> &DirectedGraph<NData, EData>::operator=(const DirectedGraph<NData, EData> &other)
{
    Graph<NData, EData>::operator=(other);
    return *this;
}

template <typename NData, typename EData>
DirectedGraph<NData, EData> &DirectedGraph<NData, EData>::operator=(const DirectedGraph<NData, EData> &&other)
{
    Graph<NData, EData>::operator=(std::move(other));
    return *this;
}

template <typename NData, typename EData>
class UndirectedGraph : public Graph<NData, EData>
{
public:
    Type get_type() const override;
    UndirectedGraph();
    UndirectedGraph(const UndirectedGraph<NData, EData> &other);
    UndirectedGraph(UndirectedGraph<NData, EData> &&other) noexcept;

    UndirectedGraph<NData, EData> &operator=(const UndirectedGraph<NData, EData> &other);
    UndirectedGraph<NData, EData> &operator=(const UndirectedGraph<NData, EData> &&other);
};

template <typename NData, typename EData>
UndirectedGraph<NData, EData>::UndirectedGraph() : Graph<NData, EData>(Type::UNDIRECTED) {}

template <typename NData, typename EData>
UndirectedGraph<NData, EData>::UndirectedGraph(const UndirectedGraph<NData, EData> &other) : Graph<NData, EData>(Type::UNDIRECTED) 
{
    this->nodes() = other.nodes();
    this->edges() = other.edges();
}

template <typename NData, typename EData>
UndirectedGraph<NData, EData>::UndirectedGraph(UndirectedGraph<NData, EData> &&other) noexcept : Graph<NData, EData>(Type::UNDIRECTED)
{
    this->nodes() = std::move(other.nodes());
    this->edges() = std::move(other.edges());
}

template <typename NData, typename EData>
UndirectedGraph<NData, EData> &UndirectedGraph<NData, EData>::operator=(const UndirectedGraph<NData, EData> &other)
{
    Graph<NData, EData>::operator=(other);
    return *this;
}

template <typename NData, typename EData>
UndirectedGraph<NData, EData> &UndirectedGraph<NData, EData>::operator=(const UndirectedGraph<NData, EData> &&other)
{
    Graph<NData, EData>::operator=(std::move(other));
    return *this;
}

template <typename NData, typename EData>
Type DirectedGraph<NData, EData>::get_type() const
{
    return Type::DIRECTED;
}

template <typename NData, typename EData>
Type UndirectedGraph<NData, EData>::get_type() const
{
    return Type::UNDIRECTED;
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------

template <typename NData>
std::ostream &operator<<(std::ostream &stream, const Node<NData> &node)
{
    stream << "node (" << node.getId() << " {" << node.getData() << "})";
    return stream;
}

template <typename EData>
std::ostream &operator<<(std::ostream &stream, const Edge<EData> &edge)
{
    stream << "edge (" << edge.getSource() << ")-[" << edge.getId() << " {" << edge.getData() << "}]->(" << edge.getTarget() << ")";
    return stream;
}

template <typename NData, typename EData>
std::ostream &operator<<(std::ostream &stream, const Nodes<NData, EData> &nodes)
{
    nodes.print(stream);
    return stream;
}

template <typename NData, typename EData>
std::ostream &operator<<(std::ostream &stream, const Edges<NData, EData> &edges)
{
    edges.print(stream);
    return stream;
}

template <typename NData, typename EData>
std::ostream &operator<<(std::ostream &stream, const UndirectedGraph<NData, EData> &graph)
{
    graph.print(stream);
    return stream;
}

template <typename NData, typename EData>
std::ostream &operator<<(std::ostream &stream, const DirectedGraph<NData, EData> &graph)
{
    graph.print(stream);
    return stream;
}

#endif