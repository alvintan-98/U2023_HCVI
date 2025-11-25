#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "BaseObject.h"
#include "ObjectReference.h"

namespace stgcore { namespace ProgramData {

    class SuspendState : public BaseObject
    {
    public:
        std::vector<Field<ObjectReference>> entry; // Array of entry object references

        SuspendState();
        SuspendState(SuspendState const& other) = default;
        SuspendState& operator=(SuspendState const& other) = default;
        virtual ~SuspendState();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                     // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, SuspendState const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
