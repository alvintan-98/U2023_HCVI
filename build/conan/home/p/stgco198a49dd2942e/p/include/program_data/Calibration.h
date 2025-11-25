#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "Expression.h"
#include "References.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    class Calibration : public BaseObject
    {
    public:
        Field<Expression>                         calibrationFile;  // Path to calibration file
        std::vector<Field<Calibration_Reference>> compositeObjects; // List of Calibration object references

        Calibration();
        Calibration(Calibration const& other) = default;
        Calibration& operator=(Calibration const& other) = default;
        virtual ~Calibration();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                    // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, Calibration const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
