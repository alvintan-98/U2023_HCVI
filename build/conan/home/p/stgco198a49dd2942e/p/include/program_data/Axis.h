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

    class Axis_Variance
    {
    public:
        Field<Expression>               start;     // Start point
        Field<Expression>               stop;      // End point
        Field<Expression>               increment; // Increment size for each step
        Field<Expression>               pinGroup;  // PinGroup to vary
        Field<Expression>               function;  // Algorithm to use instead of start/stop/increment for the Variance evaluation
        std::vector<Field<std::string>> sendTos;   // List of Expressions to update based on the Variance evaluation

        Axis_Variance();
        Axis_Variance(Axis_Variance const& other) = default;
        Axis_Variance& operator=(Axis_Variance const& other) = default;
        virtual ~Axis_Variance();

        virtual bool operator==(Axis_Variance const& rhs) const;
        virtual bool operator!=(Axis_Variance const& rhs) const;
        virtual bool operator<(Axis_Variance const& rhs) const;

        virtual void         initialize();                                    // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Axis_Variance const&); // ostream operator
    };

    class Axis : public BaseObject
    {
    public:
        Field<std::string>                title;     // Axis title
        Field<Expression>                 numSteps;  // Number of steps
        std::vector<Field<Axis_Variance>> variances; // List of Expression variance objects

        Axis();
        Axis(Axis const& other) = default;
        Axis& operator=(Axis const& other) = default;
        virtual ~Axis();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;             // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, Axis const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
