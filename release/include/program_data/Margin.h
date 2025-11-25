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

    class Margin_Row
    {
    public:
        Field<Shmoo_Reference> shmoo;  // Shmoo to execute
        Field<Expression>      enable; // True to enable the Shmoo

        Margin_Row();
        Margin_Row(Margin_Row const& other) = default;
        Margin_Row& operator=(Margin_Row const& other) = default;
        virtual ~Margin_Row();

        virtual bool operator==(Margin_Row const& rhs) const;
        virtual bool operator!=(Margin_Row const& rhs) const;
        virtual bool operator<(Margin_Row const& rhs) const;

        virtual void         initialize();                                 // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Margin_Row const&); // ostream operator
    };

    class Margin : public BaseObject
    {
    public:
        std::vector<Field<Margin_Row>> rows; // List of Margin row information

        Margin();
        Margin(Margin const& other) = default;
        Margin& operator=(Margin const& other) = default;
        virtual ~Margin();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;               // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, Margin const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
