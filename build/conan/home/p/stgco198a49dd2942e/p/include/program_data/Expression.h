#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>

namespace stgcore { namespace ProgramData {

    enum class ExpressionMode
    {
        JamOnly, // Normal Expression
        Output,  // Expression is a function return value
    };
    template <>
    ExpressionMode from_string<ExpressionMode>(const std::string& label);
    std::string    to_string(ExpressionMode);
    std::ostream&  operator<<(std::ostream&, ExpressionMode);
    template <>
    std::map<std::string, ExpressionMode> getMap<ExpressionMode>();

    class Expression
    {
    public:
        Field<std::string>    inputString; // The expression formula
        Field<std::string>    type;        // Expression type
        Field<ExpressionMode> mode;

        Expression();
        Expression(Expression const& other) = default;
        Expression& operator=(Expression const& other) = default;
        virtual ~Expression();

        virtual bool operator==(Expression const& rhs) const;
        virtual bool operator!=(Expression const& rhs) const;
        virtual bool operator<(Expression const& rhs) const;

        virtual void         initialize();                                 // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Expression const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
