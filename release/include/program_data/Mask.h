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

    class Mask_ParameterMask
    {
    public:
        Field<std::string> parameter;   // Parameter that is masked
        Field<std::string> subCategory; // Column in active Spec Category that is Masked (selected)
        Field<std::string> category;    // Hardcoded category that is Masked (selected) for this parameter

        Mask_ParameterMask();
        Mask_ParameterMask(Mask_ParameterMask const& other) = default;
        Mask_ParameterMask& operator=(Mask_ParameterMask const& other) = default;
        virtual ~Mask_ParameterMask();

        virtual bool operator==(Mask_ParameterMask const& rhs) const;
        virtual bool operator!=(Mask_ParameterMask const& rhs) const;
        virtual bool operator<(Mask_ParameterMask const& rhs) const;

        virtual void         initialize();                                         // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Mask_ParameterMask const&); // ostream operator
    };

    class Mask : public BaseObject
    {
    public:
        Field<std::string>                     maskDefault;    // Default Mask column if another is not chosen
        std::vector<Field<Spec_Reference>>     specs;          // List of Specs this Mask fits on
        std::vector<Field<Mask_ParameterMask>> parameterMasks; // List of masked parameters

        Mask();
        Mask(Mask const& other) = default;
        Mask& operator=(Mask const& other) = default;
        virtual ~Mask();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;             // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, Mask const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
