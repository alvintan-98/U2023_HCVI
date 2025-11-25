#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "References.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    class BinMap_BinNumber
    {
    public:
        Field<Bin_Reference> bin;         // Soft Bin
        Field<int>           hwBinNumber; // Hardware bin number

        BinMap_BinNumber();
        BinMap_BinNumber(BinMap_BinNumber const& other) = default;
        BinMap_BinNumber& operator=(BinMap_BinNumber const& other) = default;
        virtual ~BinMap_BinNumber();

        virtual bool operator==(BinMap_BinNumber const& rhs) const;
        virtual bool operator!=(BinMap_BinNumber const& rhs) const;
        virtual bool operator<(BinMap_BinNumber const& rhs) const;

        virtual void         initialize();                                       // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, BinMap_BinNumber const&); // ostream operator
    };

    class BinMap : public BaseObject
    {
    public:
        std::vector<Field<BinMap_BinNumber>> binMap; // List of hard-to-soft bin mappings

        BinMap();
        BinMap(BinMap const& other) = default;
        BinMap& operator=(BinMap const& other) = default;
        virtual ~BinMap();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;               // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, BinMap const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
