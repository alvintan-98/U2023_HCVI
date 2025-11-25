#pragma once
#include "BaseObject.h"
#include "UTL_ApplicationLibrary.h"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::UTL_ApplicationLibrary> : public BaseObjectCaster<::UTL_ApplicationLibrary>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        bool                     addCompilerFlag(const char* the_flag);
        bool                     addDependsOnAppl(UTL_ApplicationLibrary* appl);
        bool                     addDependsOnUnso(const char* unsoFile);
        ApplLibReturnCode        addIncludeFileFullname(const char* the_file, bool the_relativeResolved = true);
        bool                     addIncludePath(const char* the_path, bool addDuplicate = false);
        bool                     addLinkerFlag(const char* the_flag);
        bool                     addLinkerPath(const char* the_path, bool addDuplicate = false);
        ApplLibReturnCode        addSourceFileFullname(const char* the_file, bool the_relativeResolved = true);
        const char*              getBuildPath() const;
        AppLibCompileInfo        getCompileInfo() const;
        const char*              getCompilerFlag(unsigned int the_index) const;
        UTL_ApplicationLibrary*  getDependsOnAppl(unsigned int index) const;
        const char*              getDependsOnUnso(unsigned int index) const;
        const EVSODescription*   getDescription() const;
        const char*              getIncludeFile(unsigned int the_index) const;
        EV_RefString             getIncludeFileFullname(unsigned int the_index, bool the_resolved = true, const char* the_from = NULL) const;
        const char*              getIncludePath(unsigned int the_index) const;
        EV_RefString             getIncludePathFullname(unsigned int the_index, bool the_resolved = true, const char* the_from = NULL) const;
        const char*              getLibraryPath() const;
        const char*              getLinkerFlag(unsigned int the_index) const;
        const char*              getLinkerPath(unsigned int the_index) const;
        const char*              getLoadFromFile() const;
        const char*              getLoadFromPath() const;
        unsigned int             getNumCompilerFlags() const;
        unsigned int             getNumDependsOnAppl() const;
        unsigned int             getNumDependsOnUnso() const;
        unsigned int             getNumIncludeFiles() const;
        unsigned int             getNumIncludePaths() const;
        unsigned int             getNumLinkerFlags() const;
        unsigned int             getNumLinkerPaths() const;
        unsigned int             getNumSourceFiles() const;
        std::string              getPathToRunMakefileFrom() const;
        std::vector<std::string> getSourceDestPaths() const;
        const char*              getSourceFile(unsigned int the_src) const;
        EV_RefString             getSourceFileFullname(unsigned int the_src, bool the_resolved = true, const char* the_from = NULL) const;
        bool                     isLibraryTypeOptimized() const;
        bool                     moveCompilerFlag(unsigned int the_from, unsigned int the_num, unsigned int the_to);
        bool                     moveDependsOnAppl(unsigned int from, unsigned int num, unsigned int to);
        bool                     moveDependsOnUnso(unsigned int from, unsigned int num, unsigned int to);
        bool                     moveIncludePath(unsigned int the_from, unsigned int the_num, unsigned int the_to);
        bool                     moveLinkerFlag(unsigned int the_from, unsigned int the_num, unsigned int the_to);
        bool                     moveLinkerPath(unsigned int the_from, unsigned int the_num, unsigned int the_to);
        bool                     needCompilation() const;
        bool                     needReloading() const;
        bool                     removeCompilerFlag(unsigned int the_index);
        bool                     removeDependsOnAppl(unsigned int index);
        bool                     removeDependsOnUnso(unsigned int index);
        bool                     removeIncludeFile(unsigned int the_index);
        bool                     removeIncludePath(unsigned int the_index);
        bool                     removeLinkerFlag(unsigned int the_index);
        bool                     removeLinkerPath(unsigned int the_index);
        bool                     removeSourceFile(unsigned int the_index);
        bool                     renameSourceFile(unsigned int the_index, const char* the_file);
        bool                     replaceCompilerFlag(unsigned int the_index, const char* the_flag);
        bool                     replaceDependsOnAppl(unsigned int index, UTL_ApplicationLibrary* appl);
        bool                     replaceDependsOnUnso(unsigned int index, const char* unsoFile);
        bool                     replaceIncludeFile(unsigned int the_index, const char* the_file);
        bool                     replaceIncludePath(unsigned int the_index, const char* the_path);
        bool                     replaceLinkerFlag(unsigned int the_index, const char* the_flag);
        bool                     replaceLinkerPath(unsigned int the_index, const char* the_path);
        void                     setBuildPath(const char* the_path);
        void                     setLibraryPath(const char* the_path, bool save = true);
        bool                     setLibraryType(bool optimized);
    };

    extern template class Access<::UTL_ApplicationLibrary>;
    extern template class BaseObjectCaster<::UTL_ApplicationLibrary>;
}}
