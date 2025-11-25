#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    class Bin : public BaseObject
    {
    public:
        Field<int>  number;        // Software bin number
        Field<int>  maxCount;      // Maximum number of devices to be binned to this bin. Reaching the maximum triggers the action described in checkOverFlow.
        Field<bool> checkOverFlow; // Action to take when the bin count exceeds the maximum count: True to Bypass, false to Stop.
        Field<bool> result;        // Type of Bin: True for Pass Bin, false for Failing Bin
        Field<int>  color;         // Bin color: 0 and 9 to specify one of ten bin colors.

        Bin();
        Bin(Bin const& other) = default;
        Bin& operator=(Bin const& other) = default;
        virtual ~Bin();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;            // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, Bin const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
