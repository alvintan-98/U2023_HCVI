#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "UnisonType.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    class ObjectReference
    {
    public:
        Field<std::string>                 name;       // The name of the reference object
        Field<std::shared_ptr<BaseObject>> reference;  // For inline objects only, this is a reference to an inlined object
        Field<UnisonType>                  unisonType; // Legal type for referenced object

        ObjectReference();
        ObjectReference(ObjectReference const& other) = default;
        ObjectReference& operator=(ObjectReference const& other) = default;
        virtual ~ObjectReference();

        virtual bool operator==(ObjectReference const& rhs) const;
        virtual bool operator!=(ObjectReference const& rhs) const;
        virtual bool operator<(ObjectReference const& rhs) const;

        virtual void         initialize();                                      // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, ObjectReference const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
