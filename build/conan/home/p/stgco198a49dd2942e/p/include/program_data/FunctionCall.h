#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "TestGroup.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    class FunctionCall : public BaseObject
    {
    public:
        Field<std::string>                         function;  // Name of the C++ function
        Field<bool>                                wrapCells; // True to cell-wrap the Unison TestTool GUI; false to force the user to scroll horizontally
        std::vector<Field<TestGroup_ExecArgument>> arguments; // List of function argument-to-value information

        FunctionCall();
        FunctionCall(FunctionCall const& other) = default;
        FunctionCall& operator=(FunctionCall const& other) = default;
        virtual ~FunctionCall();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                     // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, FunctionCall const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
