#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    class ExternalInterface_Setting
    {
    public:
        Field<std::string> field; // Field (variable) name
        Field<std::string> value; // Value to assign to the field

        ExternalInterface_Setting();
        ExternalInterface_Setting(ExternalInterface_Setting const& other) = default;
        ExternalInterface_Setting& operator=(ExternalInterface_Setting const& other) = default;
        virtual ~ExternalInterface_Setting();

        virtual bool operator==(ExternalInterface_Setting const& rhs) const;
        virtual bool operator!=(ExternalInterface_Setting const& rhs) const;
        virtual bool operator<(ExternalInterface_Setting const& rhs) const;

        virtual void         initialize();                                                // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, ExternalInterface_Setting const&); // ostream operator
    };

    class ExternalInterface : public BaseObject
    {
    public:
        Field<std::string>                            robotName; // Name of the equipment
        std::vector<Field<ExternalInterface_Setting>> settings;  // List of interface variables/settings

        ExternalInterface();
        ExternalInterface(ExternalInterface const& other) = default;
        ExternalInterface& operator=(ExternalInterface const& other) = default;
        virtual ~ExternalInterface();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                          // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, ExternalInterface const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
