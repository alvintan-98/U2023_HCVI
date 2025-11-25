#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    class ImmediateMode : public BaseObject
    {
    public:
        Field<std::string>              buildPath;     // Immediate Mode build path
        Field<std::string>              filePath;      // Path to the immediate mode source file
        std::vector<Field<std::string>> includePaths;  // List of include paths for the immediate mode source file
        std::vector<Field<std::string>> libraryPaths;  // List of paths for libraries the immediate mode is dependent upon
        std::vector<Field<std::string>> compilerFlags; // List of compiler flags
        std::vector<Field<std::string>> linkerFlags;   // List of linker flags

        ImmediateMode();
        ImmediateMode(ImmediateMode const& other) = default;
        ImmediateMode& operator=(ImmediateMode const& other) = default;
        virtual ~ImmediateMode();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                      // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, ImmediateMode const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
