#pragma once
#include "BaseObject.h"
#include "UTL_ImmediateMode.h"

namespace stgcore { namespace PrivacyWrappers {

    template <>
    class Access<::UTL_ImmediateMode> : public BaseObjectCaster<::UTL_ImmediateMode>
    {
    public:
        using BaseObjectCaster::BaseObjectCaster;
        using BaseObjectCaster::type;
        using BaseObjectCaster::operator=;
        using BaseObjectCaster::operator==;
        using BaseObjectCaster::operator!=;
        using BaseObjectCaster::operator->;

        bool         CreateImmediateFile(const std::string& content, bool forceWrite = false);
        std::string  GetRealDisplayName() const;
        bool         RemoveImmediateFile();
        bool         addCompilerFlag(const char* flag);
        bool         addIncludePath(const char* path, bool addDuplicate = false);
        bool         addLinkerFlag(const char* flag);
        bool         addLinkerPath(const char* path, bool addDuplicate = false);
        bool         clearCompilerFlags();
        bool         clearIncludePaths();
        bool         clearLinkerFlags();
        bool         clearLinkerPaths();
        const char*  getBuildPath() const;
        const char*  getCompilerFlag(unsigned int index) const;
        const char*  getImmediateFilePath() const;
        const char*  getIncludePath(unsigned int index) const;
        const char*  getLinkerFlag(unsigned int index) const;
        const char*  getLinkerPath(unsigned int index) const;
        const char*  getLoadFromFile() const;
        unsigned int getNumCompilerFlags() const;
        unsigned int getNumIncludePaths() const;
        unsigned int getNumLinkerFlags() const;
        unsigned int getNumLinkerPaths() const;
        bool         isTemporary() const;
        bool         moveCompilerFlag(unsigned int from, unsigned int num, unsigned int to);
        bool         moveIncludePath(unsigned int from, unsigned int num, unsigned int to);
        bool         moveLinkerFlag(unsigned int from, unsigned int num, unsigned int to);
        bool         moveLinkerPath(unsigned int from, unsigned int num, unsigned int to);
        bool         removeCompilerFlag(unsigned int index);
        bool         removeIncludePath(unsigned int index);
        bool         removeLinkerFlag(unsigned int index);
        bool         removeLinkerPath(unsigned int index);
        bool         replaceCompilerFlag(unsigned int index, const char* flag);
        bool         replaceIncludePath(unsigned int index, const char* path);
        bool         replaceLinkerFlag(unsigned int index, const char* flag);
        bool         replaceLinkerPath(unsigned int index, const char* path);
        void         setBuildPath(const char* path);
        void         setImmediateFilePath(const char* path);
        void         setTemporary(bool temp = true, int pid = -1);
    };

    extern template class Access<::UTL_ImmediateMode>;
    extern template class BaseObjectCaster<::UTL_ImmediateMode>;
}}
