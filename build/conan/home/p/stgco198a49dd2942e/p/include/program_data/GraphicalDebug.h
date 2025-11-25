#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    class GraphicalDebug_Row
    {
    public:
        Field<std::string>              name;    // Name
        std::vector<Field<std::string>> strings; // List of strings

        GraphicalDebug_Row();
        GraphicalDebug_Row(GraphicalDebug_Row const& other) = default;
        GraphicalDebug_Row& operator=(GraphicalDebug_Row const& other) = default;
        virtual ~GraphicalDebug_Row();

        virtual bool operator==(GraphicalDebug_Row const& rhs) const;
        virtual bool operator!=(GraphicalDebug_Row const& rhs) const;
        virtual bool operator<(GraphicalDebug_Row const& rhs) const;

        virtual void         initialize();                                         // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, GraphicalDebug_Row const&); // ostream operator
    };

    class GraphicalDebug : public BaseObject
    {
    public:
        std::vector<Field<GraphicalDebug_Row>> rows; // List of GraphicalDebug row information

        GraphicalDebug();
        GraphicalDebug(GraphicalDebug const& other) = default;
        GraphicalDebug& operator=(GraphicalDebug const& other) = default;
        virtual ~GraphicalDebug();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                       // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, GraphicalDebug const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
