#ifndef _result_h_
#define _result_h_

#include <set>
#include <iostream>

class Symbol
{
private:
    char symbol_;
    unsigned int index_;

public:
    Symbol(char symbol, unsigned int index);
    friend bool operator< ( const Symbol &left, const Symbol &right);
    void print(std::ostream &stream = std::cout) const;
    const unsigned int index() const;
};

inline const unsigned int Symbol::index() const
{
    return index_;
}

class Neighbors
{
private:
    Symbol left_;
    Symbol right_;

public:
    const Symbol &left() const;
    const Symbol &right() const;
    void print(std::ostream &stream = std::cout) const;
    friend bool operator<(const Neighbors &left, const Neighbors &right);
    Neighbors(const Symbol &left, const Symbol &right);
};

inline const Symbol &Neighbors::left() const
{
    return left_;
}

inline const Symbol &Neighbors::right() const
{
    return right_;
}

class Result
{
public:
    Result(const std::set<Symbol> starting, const std::set<Neighbors> neighbors, const std::set<Symbol> ending, bool epsilon);
    std::set<Symbol> starting;
    std::set<Neighbors> neighbors;
    std::set<Symbol> ending;
    bool epsilon;
};

#endif