#include "Wrap_UTL_ApplicationLibrary.h"

namespace stgcore { namespace PrivacyWrappers {

    bool Access<UTL_ApplicationLibrary>::addCompilerFlag(const char* the_flag)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::addCompilerFlag(the_flag);
        else 
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::addDependsOnAppl(UTL_ApplicationLibrary* appl)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::addDependsOnAppl(appl);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::addDependsOnUnso(const char* unsoFile)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::addDependsOnUnso(unsoFile);
        else
            return false;
    }

    ApplLibReturnCode Access<UTL_ApplicationLibrary>::addIncludeFileFullname(const char* the_file, bool the_relativeResolved)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::addIncludeFileFullname(the_file, the_relativeResolved);
        else
            return ApplLib_InternalError;
    }

    bool Access<UTL_ApplicationLibrary>::addIncludePath(const char* the_path, bool addDuplicate)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::addIncludePath(the_path, addDuplicate);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::addLinkerFlag(const char* the_flag)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::addLinkerFlag(the_flag);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::addLinkerPath(const char* the_path, bool addDuplicate)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::addLinkerPath(the_path, addDuplicate);
        else
            return false;
    }

    ApplLibReturnCode Access<UTL_ApplicationLibrary>::addSourceFileFullname(const char* the_file, bool the_relativeResolved)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::addSourceFileFullname(the_file, the_relativeResolved);
        else
            return ApplLib_InternalError;
    }

    const char* Access<UTL_ApplicationLibrary>::getBuildPath() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getBuildPath();
        else
            return "";
    }

    AppLibCompileInfo Access<UTL_ApplicationLibrary>::getCompileInfo() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getCompileInfo();
        else
            return AppLibCompileInfo();
    }

    const char* Access<UTL_ApplicationLibrary>::getCompilerFlag(unsigned int the_index) const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getCompilerFlag(the_index);
        else
            return "";
    }

    UTL_ApplicationLibrary* Access<UTL_ApplicationLibrary>::getDependsOnAppl(unsigned int index) const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getDependsOnAppl(index);
        else
            return NULL;
    }

    const char* Access<UTL_ApplicationLibrary>::getDependsOnUnso(unsigned int index) const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getDependsOnUnso(index);
        else
            return "";
    }

    const EVSODescription* Access<UTL_ApplicationLibrary>::getDescription() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getDescription();
        else
            return NULL;
    }

    const char* Access<UTL_ApplicationLibrary>::getIncludeFile(unsigned int the_index) const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getIncludeFile(the_index);
        else
            return "";
    }

    EV_RefString Access<UTL_ApplicationLibrary>::getIncludeFileFullname(unsigned int the_index, bool the_resolved, const char* the_from) const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getIncludeFileFullname(the_index, the_resolved, the_from);
        else
            return EV_RefString();
    }

    const char* Access<UTL_ApplicationLibrary>::getIncludePath(unsigned int the_index) const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getIncludePath(the_index);
        else
            return "";
    }

    EV_RefString Access<UTL_ApplicationLibrary>::getIncludePathFullname(unsigned int the_index, bool the_resolved, const char* the_from) const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getIncludePathFullname(the_index, the_resolved, the_from);
        else
            return EV_RefString();
    }

    const char* Access<UTL_ApplicationLibrary>::getLibraryPath() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getLibraryPath();
        else
            return "";
    }

    const char* Access<UTL_ApplicationLibrary>::getLinkerFlag(unsigned int the_index) const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getLinkerFlag(the_index);
        else
            return "";
    }

    const char* Access<UTL_ApplicationLibrary>::getLinkerPath(unsigned int the_index) const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getLinkerPath(the_index);
        else
            return "";
    }

    const char* Access<UTL_ApplicationLibrary>::getLoadFromFile() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getLoadFromFile();
        else
            return "";
    }

    const char* Access<UTL_ApplicationLibrary>::getLoadFromPath() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getLoadFromPath();
        else
            return "";
    }

    unsigned int Access<UTL_ApplicationLibrary>::getNumCompilerFlags() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getNumCompilerFlags();
        else
            return 0;
    }

    unsigned int Access<UTL_ApplicationLibrary>::getNumDependsOnAppl() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getNumDependsOnAppl();
        else
            return 0;
    }

    unsigned int Access<UTL_ApplicationLibrary>::getNumDependsOnUnso() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getNumDependsOnUnso();
        else
            return 0;
    }

    unsigned int Access<UTL_ApplicationLibrary>::getNumIncludeFiles() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getNumIncludeFiles();
        else
            return 0;
    }

    unsigned int Access<UTL_ApplicationLibrary>::getNumIncludePaths() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getNumIncludePaths();
        else
            return 0;
    }

    unsigned int Access<UTL_ApplicationLibrary>::getNumLinkerFlags() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getNumLinkerFlags();
        else
            return 0;
    }

    unsigned int Access<UTL_ApplicationLibrary>::getNumLinkerPaths() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getNumLinkerPaths();
        else
            return 0;
    }

    unsigned int Access<UTL_ApplicationLibrary>::getNumSourceFiles() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getNumSourceFiles();
        else
            return 0;
    }

    std::string Access<UTL_ApplicationLibrary>::getPathToRunMakefileFrom() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getPathToRunMakefileFrom();
        else
            return "";
    }

    std::vector<std::string> Access<UTL_ApplicationLibrary>::getSourceDestPaths() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getSourceDestPaths();
        else
            return std::vector<std::string>();
    }

    const char* Access<UTL_ApplicationLibrary>::getSourceFile(unsigned int the_src) const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getSourceFile(the_src);
        else
            return "";
    }

    EV_RefString Access<UTL_ApplicationLibrary>::getSourceFileFullname(unsigned int the_src, bool the_resolved, const char* the_from) const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::getSourceFileFullname(the_src, the_resolved, the_from);
        else
            return EV_RefString();
    }

    bool Access<UTL_ApplicationLibrary>::isLibraryTypeOptimized() const
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::isLibraryTypeOptimized();
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::moveCompilerFlag(unsigned int the_from, unsigned int the_num, unsigned int the_to)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::moveCompilerFlag(the_from, the_num, the_to);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::moveDependsOnAppl(unsigned int from, unsigned int num, unsigned int to)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::moveDependsOnAppl(from, num, to);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::moveDependsOnUnso(unsigned int from, unsigned int num, unsigned int to)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::moveDependsOnUnso(from, num, to);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::moveIncludePath(unsigned int the_from, unsigned int the_num, unsigned int the_to)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::moveIncludePath(the_from, the_num, the_to);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::moveLinkerFlag(unsigned int the_from, unsigned int the_num, unsigned int the_to)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::moveLinkerFlag(the_from, the_num, the_to);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::moveLinkerPath(unsigned int the_from, unsigned int the_num, unsigned int the_to)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::moveLinkerPath(the_from, the_num, the_to);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::needCompilation() const
    {
        return ptr()->::UTL_ApplicationLibrary::needCompilation();
    }

    bool Access<UTL_ApplicationLibrary>::needReloading() const
    {
        return ptr()->::UTL_ApplicationLibrary::needReloading();
    }

    bool Access<UTL_ApplicationLibrary>::removeCompilerFlag(unsigned int the_index)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::removeCompilerFlag(the_index);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::removeDependsOnAppl(unsigned int index)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::removeDependsOnAppl(index);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::removeDependsOnUnso(unsigned int index)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::removeDependsOnUnso(index);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::removeIncludeFile(unsigned int the_index)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::removeIncludeFile(the_index);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::removeIncludePath(unsigned int the_index)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::removeIncludePath(the_index);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::removeLinkerFlag(unsigned int the_index)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::removeLinkerFlag(the_index);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::removeLinkerPath(unsigned int the_index)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::removeLinkerPath(the_index);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::removeSourceFile(unsigned int the_index)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::removeSourceFile(the_index);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::renameSourceFile(unsigned int the_index, const char* the_file)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::renameSourceFile(the_index, the_file);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::replaceCompilerFlag(unsigned int the_index, const char* the_flag)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::replaceCompilerFlag(the_index, the_flag);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::replaceDependsOnAppl(unsigned int index, UTL_ApplicationLibrary* appl)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::replaceDependsOnAppl(index, appl);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::replaceDependsOnUnso(unsigned int index, const char* unsoFile)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::replaceDependsOnUnso(index, unsoFile);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::replaceIncludeFile(unsigned int the_index, const char* the_file)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::replaceIncludeFile(the_index, the_file);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::replaceIncludePath(unsigned int the_index, const char* the_path)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::replaceIncludePath(the_index, the_path);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::replaceLinkerFlag(unsigned int the_index, const char* the_flag)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::replaceLinkerFlag(the_index, the_flag);
        else
            return false;
    }

    bool Access<UTL_ApplicationLibrary>::replaceLinkerPath(unsigned int the_index, const char* the_path)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::replaceLinkerPath(the_index, the_path);
        else
            return false;
    }

    void Access<UTL_ApplicationLibrary>::setBuildPath(const char* the_path)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::setBuildPath(the_path);
    }

    void Access<UTL_ApplicationLibrary>::setLibraryPath(const char* the_path, bool save)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::setLibraryPath(the_path, save);
    }

    bool Access<UTL_ApplicationLibrary>::setLibraryType(bool optimized)
    {
        if (IsDisplayAccessAllowed())
            return ptr()->::UTL_ApplicationLibrary::setLibraryType(optimized);
        else
            return false;
    }

    template class Access<::UTL_ApplicationLibrary>;
    template class BaseObjectCaster<::UTL_ApplicationLibrary>;
}}
