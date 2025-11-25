#include "Wrap_UTL_ImmediateMode.h"

namespace stgcore { namespace PrivacyWrappers {

    bool Access<UTL_ImmediateMode>::CreateImmediateFile(const std::string& content, bool forceWrite)
    {
        return ptr()->::UTL_ImmediateMode::CreateImmediateFile(content, forceWrite);
    }

    std::string Access<UTL_ImmediateMode>::GetRealDisplayName() const
    {
        return ptr()->::UTL_ImmediateMode::GetRealDisplayName();
    }

    bool Access<UTL_ImmediateMode>::RemoveImmediateFile()
    {
        return ptr()->::UTL_ImmediateMode::RemoveImmediateFile();
    }

    bool Access<UTL_ImmediateMode>::addCompilerFlag(const char* flag)
    {
        return ptr()->::UTL_ImmediateMode::addCompilerFlag(flag);
    }

    bool Access<UTL_ImmediateMode>::addIncludePath(const char* path, bool addDuplicate)
    {
        return ptr()->::UTL_ImmediateMode::addIncludePath(path, addDuplicate);
    }

    bool Access<UTL_ImmediateMode>::addLinkerFlag(const char* flag)
    {
        return ptr()->::UTL_ImmediateMode::addLinkerFlag(flag);
    }

    bool Access<UTL_ImmediateMode>::addLinkerPath(const char* path, bool addDuplicate)
    {
        return ptr()->::UTL_ImmediateMode::addLinkerPath(path, addDuplicate);
    }

    bool Access<UTL_ImmediateMode>::clearCompilerFlags()
    {
        return ptr()->::UTL_ImmediateMode::clearCompilerFlags();
    }

    bool Access<UTL_ImmediateMode>::clearIncludePaths()
    {
        return ptr()->::UTL_ImmediateMode::clearIncludePaths();
    }

    bool Access<UTL_ImmediateMode>::clearLinkerFlags()
    {
        return ptr()->::UTL_ImmediateMode::clearLinkerFlags();
    }

    bool Access<UTL_ImmediateMode>::clearLinkerPaths()
    {
        return ptr()->::UTL_ImmediateMode::clearLinkerPaths();
    }

    const char* Access<UTL_ImmediateMode>::getBuildPath() const
    {
        return ptr()->::UTL_ImmediateMode::getBuildPath();
    }

    const char* Access<UTL_ImmediateMode>::getCompilerFlag(unsigned int index) const
    {
        return ptr()->::UTL_ImmediateMode::getCompilerFlag(index);
    }

    const char* Access<UTL_ImmediateMode>::getImmediateFilePath() const
    {
        return ptr()->::UTL_ImmediateMode::getImmediateFilePath();
    }

    const char* Access<UTL_ImmediateMode>::getIncludePath(unsigned int index) const
    {
        return ptr()->::UTL_ImmediateMode::getIncludePath(index);
    }

    const char* Access<UTL_ImmediateMode>::getLinkerFlag(unsigned int index) const
    {
        return ptr()->::UTL_ImmediateMode::getLinkerFlag(index);
    }

    const char* Access<UTL_ImmediateMode>::getLinkerPath(unsigned int index) const
    {
        return ptr()->::UTL_ImmediateMode::getLinkerPath(index);
    }

    const char* Access<UTL_ImmediateMode>::getLoadFromFile() const
    {
        return ptr()->::UTL_ImmediateMode::getLoadFromFile();
    }

    unsigned int Access<UTL_ImmediateMode>::getNumCompilerFlags() const
    {
        return ptr()->::UTL_ImmediateMode::getNumCompilerFlags();
    }

    unsigned int Access<UTL_ImmediateMode>::getNumIncludePaths() const
    {
        return ptr()->::UTL_ImmediateMode::getNumIncludePaths();
    }

    unsigned int Access<UTL_ImmediateMode>::getNumLinkerFlags() const
    {
        return ptr()->::UTL_ImmediateMode::getNumLinkerFlags();
    }

    unsigned int Access<UTL_ImmediateMode>::getNumLinkerPaths() const
    {
        return ptr()->::UTL_ImmediateMode::getNumLinkerPaths();
    }

    bool Access<UTL_ImmediateMode>::isTemporary() const
    {
        return ptr()->::UTL_ImmediateMode::isTemporary();
    }

    bool Access<UTL_ImmediateMode>::moveCompilerFlag(unsigned int from, unsigned int num, unsigned int to)
    {
        return ptr()->::UTL_ImmediateMode::moveCompilerFlag(from, num, to);
    }

    bool Access<UTL_ImmediateMode>::moveIncludePath(unsigned int from, unsigned int num, unsigned int to)
    {
        return ptr()->::UTL_ImmediateMode::moveIncludePath(from, num, to);
    }

    bool Access<UTL_ImmediateMode>::moveLinkerFlag(unsigned int from, unsigned int num, unsigned int to)
    {
        return ptr()->::UTL_ImmediateMode::moveLinkerFlag(from, num, to);
    }

    bool Access<UTL_ImmediateMode>::moveLinkerPath(unsigned int from, unsigned int num, unsigned int to)
    {
        return ptr()->::UTL_ImmediateMode::moveLinkerPath(from, num, to);
    }

    bool Access<UTL_ImmediateMode>::removeCompilerFlag(unsigned int index)
    {
        return ptr()->::UTL_ImmediateMode::removeCompilerFlag(index);
    }

    bool Access<UTL_ImmediateMode>::removeIncludePath(unsigned int index)
    {
        return ptr()->::UTL_ImmediateMode::removeIncludePath(index);
    }

    bool Access<UTL_ImmediateMode>::removeLinkerFlag(unsigned int index)
    {
        return ptr()->::UTL_ImmediateMode::removeLinkerFlag(index);
    }

    bool Access<UTL_ImmediateMode>::removeLinkerPath(unsigned int index)
    {
        return ptr()->::UTL_ImmediateMode::removeLinkerPath(index);
    }

    bool Access<UTL_ImmediateMode>::replaceCompilerFlag(unsigned int index, const char* flag)
    {
        return ptr()->::UTL_ImmediateMode::replaceCompilerFlag(index, flag);
    }

    bool Access<UTL_ImmediateMode>::replaceIncludePath(unsigned int index, const char* path)
    {
        return ptr()->::UTL_ImmediateMode::replaceIncludePath(index, path);
    }

    bool Access<UTL_ImmediateMode>::replaceLinkerFlag(unsigned int index, const char* flag)
    {
        return ptr()->::UTL_ImmediateMode::replaceLinkerFlag(index, flag);
    }

    bool Access<UTL_ImmediateMode>::replaceLinkerPath(unsigned int index, const char* path)
    {
        return ptr()->::UTL_ImmediateMode::replaceLinkerPath(index, path);
    }

    void Access<UTL_ImmediateMode>::setBuildPath(const char* path)
    {
        return ptr()->::UTL_ImmediateMode::setBuildPath(path);
    }

    void Access<UTL_ImmediateMode>::setImmediateFilePath(const char* path)
    {
        return ptr()->::UTL_ImmediateMode::setImmediateFilePath(path);
    }

    void Access<UTL_ImmediateMode>::setTemporary(bool temp, int pid)
    {
        return ptr()->::UTL_ImmediateMode::setTemporary(temp, pid);
    }

    template class Access<::UTL_ImmediateMode>;
    template class BaseObjectCaster<::UTL_ImmediateMode>;
}}
