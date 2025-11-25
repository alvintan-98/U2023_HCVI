#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "Expression.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    enum class OperatorVariable_Direct
    {
        Input,  // Variable may be changed by operator
        Output, // Variable is read/write to the operator; Test program may set as well
    };
    template <>
    OperatorVariable_Direct from_string<OperatorVariable_Direct>(const std::string& label);
    std::string             to_string(OperatorVariable_Direct);
    std::ostream&           operator<<(std::ostream&, OperatorVariable_Direct);
    template <>
    std::map<std::string, OperatorVariable_Direct> getMap<OperatorVariable_Direct>();

    enum class OperatorVariable_Mode
    {
        Production,  // Engineering or Production users may change this variable
        Engineering, // Only Engineering users may change this variable
    };
    template <>
    OperatorVariable_Mode from_string<OperatorVariable_Mode>(const std::string& label);
    std::string           to_string(OperatorVariable_Mode);
    std::ostream&         operator<<(std::ostream&, OperatorVariable_Mode);
    template <>
    std::map<std::string, OperatorVariable_Mode> getMap<OperatorVariable_Mode>();

    class OperatorVariable : public BaseObject
    {
    public:
        Field<OperatorVariable_Direct> direction;  // Direction of data
        Field<OperatorVariable_Mode>   userMode;   // Sets Unison execution mode which is allowed to change variable
        Field<std::string>             value;      // Used to set variable evaluation if direction is Output
        Field<Expression>              expression; // OpVar value expression

        OperatorVariable();
        OperatorVariable(OperatorVariable const& other) = default;
        OperatorVariable& operator=(OperatorVariable const& other) = default;
        virtual ~OperatorVariable();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                         // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, OperatorVariable const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
