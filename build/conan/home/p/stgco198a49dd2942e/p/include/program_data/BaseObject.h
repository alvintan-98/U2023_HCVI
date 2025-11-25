#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "UnisonType.h"

namespace stgcore { namespace ProgramData {

    enum class BaseObject_Privacy
    {
        Inherit, // Object inherits privacy policy from parent.
        Public,  // Object contents are visible in a secure program.
        Private, // Object contents are hidden in a secure program.
    };
    template <>
    BaseObject_Privacy from_string<BaseObject_Privacy>(const std::string& label);
    std::string        to_string(BaseObject_Privacy);
    std::ostream&      operator<<(std::ostream&, BaseObject_Privacy);
    template <>
    std::map<std::string, BaseObject_Privacy> getMap<BaseObject_Privacy>();

    class BaseObject
    {
    public:
        Field<UnisonType>         unisonType;     // Unison object type
        Field<std::string>        name;           // Unison Object name
        Field<std::string>        comment;        // Unison object comment
        Field<BaseObject_Privacy> privacy;        // Controls whether object data is visible in a secure program.
        Field<std::string>        metadata;       // Internal use only. Not saved to Ascii syntax.
        Field<std::string>        sourceFile;     // Ascii file from which this object was loaded. Not saved to Ascii syntax.
        Field<std::string>        sourceLocation; // Source File and line number. Meant for use in error messages. Not saved to Ascii syntax.
        Field<int>                errorCode;      // Non zero if object has an error. Not saved to Ascii syntax.
        Field<std::string>        errorString;    // Details for object error. Not saved to Ascii syntax.

        BaseObject();
        BaseObject(BaseObject const& other) = default;
        BaseObject& operator=(BaseObject const& other) = default;
        virtual ~BaseObject();

        virtual bool isEqual(BaseObject const& rhs) const;
        virtual bool isNotEqual(BaseObject const& rhs) const;
        virtual bool isLessThan(BaseObject const& rhs) const;
        virtual bool operator==(BaseObject const& rhs) const = 0;
        virtual bool operator!=(BaseObject const& rhs) const = 0;
        virtual bool operator<(BaseObject const& rhs) const  = 0;

        virtual std::shared_ptr<BaseObject> clone() const = 0;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const = 0;               // pure virtual operator<< implementation
        virtual std::ostream& printBase(std::ostream&) const;               // output BaseObject members to stream
        friend std::ostream&  operator<<(std::ostream&, BaseObject const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
