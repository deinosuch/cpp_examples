#include "Result.h"

void Neighbors::print(std::ostream &stream) const
{
    stream << "(";
    left_.print(stream);
    stream << ", ";
    right_.print(stream);
    stream << ")";
}

bool operator<(const Neighbors &left, const Neighbors &right)
{
    if (left.left().index() == right.left().index())
    {
        return left.right() < right.right();
    }
    return left.left() < right.left();
}

Neighbors::Neighbors(const Symbol &left, const Symbol &right) : left_(left), right_(right) {}

bool operator< (const Symbol &left, const Symbol &right)
{
    return left.index() < right.index();
}

void Symbol::print(std::ostream &stream) const
{
    stream << symbol_ << index_;
}

Symbol::Symbol(char symbol, unsigned int index) : symbol_(symbol), index_(index) {}

Result::Result(const std::set<Symbol> starting, const std::set<Neighbors> neighbors, const std::set<Symbol> ending, bool epsilon) : starting(starting), neighbors(neighbors), ending(ending), epsilon(epsilon) {}
