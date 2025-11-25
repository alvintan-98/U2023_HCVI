#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    class Breakpoint : public BaseObject
    {
    public:
        std::vector<Field<std::string>> breakpoints; // List of breakpoints

        Breakpoint();
        Breakpoint(Breakpoint const& other) = default;
        Breakpoint& operator=(Breakpoint const& other) = default;
        virtual ~Breakpoint();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                   // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, Breakpoint const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
