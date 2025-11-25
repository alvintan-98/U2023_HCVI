#pragma once

#include <iostream>
#include <iomanip>

class IndentOperator
{
public:
    IndentOperator()
        : indentLevel(0)
    {
    }
    IndentOperator& operator++()
    {
        ++indentLevel;
        return *this;
    }
    IndentOperator& operator--()
    {
        --indentLevel;
        return *this;
    }
    friend std::ostream& operator<<(std::ostream& out, IndentOperator& i);

private:
    int indentLevel;
};

inline std::ostream& operator<<(std::ostream& out, IndentOperator& i)
{
    if (i.indentLevel)
        out << std::setw(i.indentLevel * 4) << " " << std::setw(0);
    return out;
}
