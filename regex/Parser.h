#ifndef _parser_h_
#define _parser_h_

#include "Node.h"
#include <stack>

constexpr char LEFT_BRACKET_SIGN = '(';
constexpr char RIGHT_BRACKET_SIGN = ')';
const char EPSILON[] = "epsilon";
const char EMPTYSET[] = "emptyset";

constexpr char ALTERNATION_SIGN = '+';
constexpr char ITERATION_SIGN = '*';
constexpr char CHAIN_SIGN = '.';

class Parser
{
private:
    static void delete_nodes(std::stack<Node *> &node_stack);
    static void parentize_node(std::stack<Node *> &node_stack, std::stack<char> &operation_stack);
    static void create_number(std::stack<Node *> &node_stack, int &number, bool &in_number);
    static void letter(char t, std::stack<Node *> &node_stack, int &index, bool &escape, std::string &escape_sequence, bool &possible_chain);
    static void right_bracket(std::stack<Node *> &node_stack, std::stack<char> &operation_stack, bool &possible_chain);
    static void iteration(std::stack<Node *> &node_stack, bool &possible_chain);
    static void binary_operation(char t, std::stack<Node *> &node_stack, std::stack<char> &operation_stack, bool &possible_chain);
public:
    static Node *parse(const std::string &expression);
};

#endif