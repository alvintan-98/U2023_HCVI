#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "BaseObject.h"
#include "Expression.h"

namespace stgcore { namespace ProgramData {

    class DeviceSetup_Row
    {
    public:
        Field<std::string> tag;     // Name of the row
        Field<std::string> task;    // Name of task to execute for this row
        Field<Expression>  pins;    // Pins for this row
        Field<Expression>  value;   // Parameter for task
        Field<std::string> comment; // Row comment

        DeviceSetup_Row();
        DeviceSetup_Row(DeviceSetup_Row const& other) = default;
        DeviceSetup_Row& operator=(DeviceSetup_Row const& other) = default;
        virtual ~DeviceSetup_Row();

        virtual bool operator==(DeviceSetup_Row const& rhs) const;
        virtual bool operator!=(DeviceSetup_Row const& rhs) const;
        virtual bool operator<(DeviceSetup_Row const& rhs) const;

        virtual void         initialize();                                      // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, DeviceSetup_Row const&); // ostream operator
    };

    class DeviceSetup : public BaseObject
    {
    public:
        std::vector<Field<DeviceSetup_Row>> rows; // List of DeviceSetup rows

        DeviceSetup();
        DeviceSetup(DeviceSetup const& other) = default;
        DeviceSetup& operator=(DeviceSetup const& other) = default;
        virtual ~DeviceSetup();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                    // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, DeviceSetup const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
