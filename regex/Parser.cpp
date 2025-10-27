#include "Parser.h"
#include "Exception.h"

void Parser::delete_nodes(std::stack<Node *> &node_stack)
{
    while (!node_stack.empty())
    {
        Node *node = node_stack.top();
        node_stack.pop();
        delete node;
    }
}

void Parser::parentize_node(std::stack<Node *> &node_stack, std::stack<char> &operation_stack)
{
    char o = operation_stack.top();
    operation_stack.pop();
    Node *operation;

    if (o == ITERATION_SIGN)
    {
        if (node_stack.size() < 1)
        {
            delete_nodes(node_stack);
            throw ParsingException("Missing operands");
        }
        Node *n = node_stack.top();
        node_stack.pop();

        try
        {
            operation = new IterationNode(n);
        }
        catch (const std::bad_alloc &)
        {
            delete_nodes(node_stack);
            throw MemoryException("Unavailable memory");
        }
    }
    else
    {
        if (node_stack.size() < 2)
        {
            delete_nodes(node_stack);
            throw ParsingException("Missing operands");
        }
        Node *r = node_stack.top();
        node_stack.pop();
        Node *l = node_stack.top();
        node_stack.pop();

        try
        {
            if (o == ALTERNATION_SIGN)
            {
                operation = new AlternationNode(l, r);
            }
            else
            {
                operation = new ChainNode(l, r);
            }
        }
        catch (const std::bad_alloc &)
        {
            delete_nodes(node_stack);
            throw MemoryException("Unavailable memory");
        }
    }
    node_stack.push(operation);
}

void Parser::letter(char t, std::stack<Node *> &node_stack, int &index, bool &escape, std::string &escape_sequence, bool &possible_chain)
{
    if (!escape)
    {
        try
        {
            node_stack.push(new SymbolNode(Symbol(t, ++index)));
        }
        catch (const std::bad_alloc &)
        {
            delete_nodes(node_stack);
            throw MemoryException("Unavailable memory");
        }
        possible_chain = true;
        return;
    }

    escape_sequence += t;
    if (escape_sequence == EPSILON || escape_sequence == EMPTYSET)
    {
        Node *n;
        try
        {
            if (escape_sequence == EPSILON)
            {
                n = new EpsilonNode();
            }
            else
            {
                n = new EmptySetNode();
            }
        }
        catch (const std::bad_alloc &)
        {
            delete_nodes(node_stack);
            throw MemoryException("Unavailable memory");
        }
        node_stack.push(n);
        escape = false;
        possible_chain = true;
        escape_sequence = "";
    }
}

void Parser::right_bracket(std::stack<Node *> &node_stack, std::stack<char> &operation_stack, bool &possible_chain)
{
    while (!operation_stack.empty() && (operation_stack.top() == ALTERNATION_SIGN ||
                                        operation_stack.top() == ITERATION_SIGN || operation_stack.top() == CHAIN_SIGN))
    {
        parentize_node(node_stack, operation_stack);
    }

    if (operation_stack.empty() || operation_stack.top() != LEFT_BRACKET_SIGN)
    {
        delete_nodes(node_stack);
        throw ParsingException("Unmatched closing parenthesis");
    }

    operation_stack.pop();
    possible_chain = true;
}

void Parser::iteration(std::stack<Node *> &node_stack, bool &possible_chain)
{
    if (node_stack.empty())
    {
        delete_nodes(node_stack);
        throw ParsingException("Missing operands");
    }

    Node *p = node_stack.top();
    node_stack.pop();
    try
    {
        node_stack.push(new IterationNode(p));
    }
    catch(const std::bad_alloc &)
    {
        delete_nodes(node_stack);
        throw MemoryException("Unavailable memory");
    }
    
    possible_chain = true;
}

void Parser::binary_operation(char t, std::stack<Node *> &node_stack, std::stack<char> &operation_stack, bool &possible_chain)
{
    while (!operation_stack.empty() && operation_stack.top() != LEFT_BRACKET_SIGN &&
                   (!(operation_stack.top() == ALTERNATION_SIGN) || t == ALTERNATION_SIGN))
    {
        parentize_node(node_stack, operation_stack);
    }
    operation_stack.push(t);
    possible_chain = false;
}

Node *Parser::parse(const std::string &expression)
{
    std::stack<char> operation_stack;
    std::stack<Node *> node_stack;
    int index = 0;
    bool escape = false;
    std::string escape_sequence;
    bool possible_chain = false;

    for (auto &&t : expression)
    {
        if(possible_chain && (isalpha(t) || t == LEFT_BRACKET_SIGN || t == '\\'))
        {
            binary_operation(CHAIN_SIGN, node_stack, operation_stack, possible_chain);
        }

        if (isalpha(t))
        {
            letter(t, node_stack, index, escape, escape_sequence, possible_chain);
        }
        else if (escape)
        {
            delete_nodes(node_stack);
            throw ParsingException("Unknown token");
        }
        else if (t == '\\')
        {
            escape = true;
        }
        else if (t == LEFT_BRACKET_SIGN)
        {
            operation_stack.push(t);
        }
        else if (t == RIGHT_BRACKET_SIGN)
        {
            right_bracket(node_stack, operation_stack, possible_chain);
        }
        else if (t == ITERATION_SIGN)
        {
            iteration(node_stack, possible_chain);
        }
        else if (t == ALTERNATION_SIGN || t == CHAIN_SIGN)
        {
            binary_operation(t, node_stack, operation_stack, possible_chain);
        }
        else
        {
            delete_nodes(node_stack);
            throw ParsingException("Unknown token");
        }
    }

    if (escape)
    {
        delete_nodes(node_stack);
        throw ParsingException("Unknown token");
    }

    while (!operation_stack.empty())
    {
        if (operation_stack.top() == LEFT_BRACKET_SIGN)
        {
            delete_nodes(node_stack);
            throw ParsingException("Unmatched opening parenthesis");
        }
        parentize_node(node_stack, operation_stack);
    }

    if (node_stack.size() > 1)
    {
        delete_nodes(node_stack);
        throw ParsingException("Unused operands");
    }

    if (node_stack.empty())
    {
        throw ParsingException("Empty expression");
    }

    return node_stack.top();
}