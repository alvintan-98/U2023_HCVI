#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "BaseObject.h"
#include "ObjectReference.h"

namespace stgcore { namespace ProgramData {

    enum class ExternalReferenceType
    {
        Evo,             // UNO-syntax external reference
        UnitTestLibrary, // Cohu internal use only
    };
    template <>
    ExternalReferenceType from_string<ExternalReferenceType>(const std::string& label);
    std::string           to_string(ExternalReferenceType);
    std::ostream&         operator<<(std::ostream&, ExternalReferenceType);
    template <>
    std::map<std::string, ExternalReferenceType> getMap<ExternalReferenceType>();

    class ExternalReference : public BaseObject
    {
    public:
        Field<ExternalReferenceType>             type;              // Cohu internal use only
        Field<std::string>                       path;              // Path to external ref file(s). If relative, then relative to the file containing this ExtRef
        Field<std::string>                       cacheFile;         // Deprecated; Cohu internal use only
        Field<std::string>                       cachePath;         // Deprecated; Cohu internal use only
        Field<std::string>                       objectInfo;        // Cohu internal use only
        std::vector<Field<std::string>>          files;             // List of external ref files
        Field<bool>                              externalToProgram; // This file is not part of the local program and should not be written on save.
        std::vector<std::shared_ptr<BaseObject>> childObjects;      // Cohu internal use only

        ExternalReference();
        ExternalReference(ExternalReference const& other) = default;
        ExternalReference& operator=(ExternalReference const& other) = default;
        virtual ~ExternalReference();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                          // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, ExternalReference const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
