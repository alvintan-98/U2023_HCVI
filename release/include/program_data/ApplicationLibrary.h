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

    enum class ApplicationLibrary_LibraryType
    {
        Debug,     // Library will be built with debug symbols
        Optimized, // Library will be built without debug symbols
    };
    template <>
    ApplicationLibrary_LibraryType from_string<ApplicationLibrary_LibraryType>(const std::string& label);
    std::string                    to_string(ApplicationLibrary_LibraryType);
    std::ostream&                  operator<<(std::ostream&, ApplicationLibrary_LibraryType);
    template <>
    std::map<std::string, ApplicationLibrary_LibraryType> getMap<ApplicationLibrary_LibraryType>();

    class ApplicationLibrary_SourceFile
    {
    public:
        Field<std::string>              file;          // Source file - absolute path or relative from file containing ApplicationLibrary object
        std::vector<Field<std::string>> compilerFlags; // List of compiler flags

        ApplicationLibrary_SourceFile();
        ApplicationLibrary_SourceFile(ApplicationLibrary_SourceFile const& other) = default;
        ApplicationLibrary_SourceFile& operator=(ApplicationLibrary_SourceFile const& other) = default;
        virtual ~ApplicationLibrary_SourceFile();

        virtual bool operator==(ApplicationLibrary_SourceFile const& rhs) const;
        virtual bool operator!=(ApplicationLibrary_SourceFile const& rhs) const;
        virtual bool operator<(ApplicationLibrary_SourceFile const& rhs) const;

        virtual void         initialize();                                                    // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, ApplicationLibrary_SourceFile const&); // ostream operator
    };

    class ApplicationLibrary : public BaseObject
    {
    public:
        Field<ApplicationLibrary_LibraryType>             libraryType;   // Library Type
        Field<std::string>                                libraryPath;   // Base library path of relative files
        Field<std::string>                                buildPath;     // Library build path
        std::vector<Field<std::string>>                   includePaths;  // List of include paths
        std::vector<Field<std::string>>                   linkerPaths;   // List of linker paths
        std::vector<Field<std::string>>                   includeFiles;  // List of include files - absolute or relative to some includePath
        std::vector<Field<std::string>>                   linkerFlags;   // List of linker flags
        std::vector<Field<std::string>>                   compilerFlags; // List of compiler flags
        std::vector<Field<ApplicationLibrary_SourceFile>> sourceFiles;   // List of source file objects
        std::vector<Field<ApplicationLibrary_Reference>>  dependsOn;     // List of ApplicationLibrary object dependencies
        std::vector<Field<std::string>>                   dependsOnUnso; // List of pre-compiled .un.so file dependencies

        ApplicationLibrary();
        ApplicationLibrary(ApplicationLibrary const& other) = default;
        ApplicationLibrary& operator=(ApplicationLibrary const& other) = default;
        virtual ~ApplicationLibrary();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                           // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, ApplicationLibrary const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
