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

    class SyncTable_Row
    {
    public:
        Field<std::string> name;           // Name of row
        Field<Expression>  type;           // Sync type
        Field<Expression>  sourcePin;      // Source pin of the sync trigger
        Field<Expression>  destinationPin; // Destination pin(s) of the sync trigger
        Field<bool>        globalFlag;     // True makes a connection from SyncBus to digital hardware, on supported hardware
        Field<std::string> groupId;        // Grouping 2 or more Sync defs with same groupId enforces similar SyncBus pipeline delays on supported hardware. Single-character capitalized A-Z only.

        SyncTable_Row();
        SyncTable_Row(SyncTable_Row const& other) = default;
        SyncTable_Row& operator=(SyncTable_Row const& other) = default;
        virtual ~SyncTable_Row();

        virtual bool operator==(SyncTable_Row const& rhs) const;
        virtual bool operator!=(SyncTable_Row const& rhs) const;
        virtual bool operator<(SyncTable_Row const& rhs) const;

        virtual void         initialize();                                    // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, SyncTable_Row const&); // ostream operator
    };

    class SyncTable : public BaseObject
    {
    public:
        std::vector<Field<SyncTable_Row>> rows; // Array of SyncTable rows

        SyncTable();
        SyncTable(SyncTable const& other) = default;
        SyncTable& operator=(SyncTable const& other) = default;
        virtual ~SyncTable();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                  // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, SyncTable const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
