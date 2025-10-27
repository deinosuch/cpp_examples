#ifndef _expression_h_
#define _expression_h_

#include "Node.h"

class Expression
{
private:
    Node *root_;
public:
    Expression(const std::string &input);
    ~Expression();
    Result evaluate() const;
};

#endif