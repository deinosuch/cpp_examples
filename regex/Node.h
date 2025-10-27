#ifndef _node_h_
#define _node_h_

#include "Result.h"

class Node
{
public:
    virtual ~Node();
    virtual Result evaluate() const = 0;
};

class EpsilonNode final : public Node
{
public:
    Result evaluate() const override;
};

class EmptySetNode final : public Node
{
public:
    Result evaluate() const override;
};

class SymbolNode final : public Node
{
private:
    Symbol symbol_;

public:
    SymbolNode(Symbol symbol_);
    Result evaluate() const override;
};

class IterationNode final : public Node
{
private:
    Node *child_;

public:
    IterationNode(Node *child_);
    ~IterationNode() override;
    Result evaluate() const override;
};

class BinaryOperationNode : public Node
{
protected:
    Node *left_child;
    Node *right_child;

public:
    BinaryOperationNode(Node *left, Node *right);
    ~BinaryOperationNode() override;
};

class ChainNode final : public BinaryOperationNode
{
public:
    using BinaryOperationNode::BinaryOperationNode;
    Result evaluate() const override;
};

class AlternationNode final : public BinaryOperationNode
{
public:
    using BinaryOperationNode::BinaryOperationNode;
    Result evaluate() const override;
};

#endif