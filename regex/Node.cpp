#include "Node.h"

SymbolNode::SymbolNode(Symbol symbol) : symbol_(symbol) {}

IterationNode::IterationNode(Node *child) : child_(child) {}

BinaryOperationNode::BinaryOperationNode(Node *left, Node *right) : left_child(left), right_child(right) {}

Node::~Node() {}

BinaryOperationNode::~BinaryOperationNode()
{
    if (left_child != nullptr)
    {
        delete left_child;
        left_child = nullptr;
    }
    if (right_child != nullptr)
    {
        delete right_child;
        right_child = nullptr;
    }
}

IterationNode::~IterationNode()
{
    if (child_ != nullptr)
    {
        delete child_;
        child_ = nullptr;
    }
}

Result EpsilonNode::evaluate() const
{
    return Result(std::set<Symbol>(), std::set<Neighbors>(), std::set<Symbol>(), true);
}

Result EmptySetNode::evaluate() const
{
    return Result(std::set<Symbol>(), std::set<Neighbors>(), std::set<Symbol>(), false);
}

Result SymbolNode::evaluate() const
{
    std::set<Symbol> starting;
    starting.insert(symbol_);
    std::set<Symbol> ending;
    ending.insert(symbol_);
    return Result(starting, std::set<Neighbors>(), ending, false);
}

Result IterationNode::evaluate() const
{
    Result child_result = child_->evaluate();

    std::set<Neighbors> neighbors(child_result.neighbors);
    for (auto &&left : child_result.ending)
    {
        for (auto &&right : child_result.starting)
        {
            neighbors.insert(Neighbors(left, right));
        }
    }

    return Result(child_result.starting, neighbors, child_result.ending, true);
}

Result ChainNode::evaluate() const
{
    Result left_result = left_child->evaluate();
    Result right_result = right_child->evaluate();

    std::set<Symbol> starting(left_result.starting);
    if (left_result.epsilon)
    {
        starting.insert(right_result.starting.begin(), right_result.starting.end());
    }

    std::set<Neighbors> neighbors(left_result.neighbors);
    neighbors.insert(right_result.neighbors.begin(), right_result.neighbors.end());
    for (auto &&left : left_result.ending)
    {
        for (auto &&right : right_result.starting)
        {
            neighbors.insert(Neighbors(left, right));
        }
    }
    
    std::set<Symbol> ending(right_result.ending);
    if (right_result.epsilon)
    {
        ending.insert(left_result.ending.begin(), left_result.ending.end());
    }

    bool epsilon = left_result.epsilon && right_result.epsilon;

    return Result(starting, neighbors, ending, epsilon);
}

Result AlternationNode::evaluate() const
{
    Result left_result = left_child->evaluate();
    Result right_result = right_child->evaluate();

    std::set<Symbol> starting(left_result.starting);
    starting.insert(right_result.starting.begin(), right_result.starting.end());

    std::set<Neighbors> neighbors(left_result.neighbors);
    neighbors.insert(right_result.neighbors.begin(), right_result.neighbors.end());

    std::set<Symbol> ending(left_result.ending);
    ending.insert(right_result.ending.begin(), right_result.ending.end());

    bool epsilon = left_result.epsilon || right_result.epsilon;

    return Result(starting, neighbors, ending, epsilon);
}