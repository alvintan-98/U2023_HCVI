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

    class Shmoo : public BaseObject
    {
    public:
        Field<std::string>                 title;           // String used as a Plot title
        std::vector<Field<Axis_Reference>> axes;            // List of Axis objects
        Field<bool>                        testGroupEnable; // True if the Shmoo is in SHMOO_TESTGROUP mode
        Field<TestGroup_Reference>         testGroup;       // TestGroup to use if the Shmoo is in SHMOO_TESTGROUP mode
        Field<std::string>                 block;           // Block name within testGroup to use if the Shmoo is in SHMOO_TESTGROUP mode
        Field<bool>                        byPin;           // True to set the Shmoo into ByPin mode
        Field<std::string>                 algorithm;       // String to set Shmoo algorithm
        Field<std::string>                 formatter;       // String to set Shmoo formatter

        Shmoo();
        Shmoo(Shmoo const& other) = default;
        Shmoo& operator=(Shmoo const& other) = default;
        virtual ~Shmoo();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;              // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, Shmoo const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
