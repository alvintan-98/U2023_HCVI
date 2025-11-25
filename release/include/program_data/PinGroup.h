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

    class PinGroup : public BaseObject
    {
    public:
        Field<Expression> group; // Unison expression of a set of pins that are treated as a single named entity

        PinGroup();
        PinGroup(PinGroup const& other) = default;
        PinGroup& operator=(PinGroup const& other) = default;
        virtual ~PinGroup();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                 // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, PinGroup const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
