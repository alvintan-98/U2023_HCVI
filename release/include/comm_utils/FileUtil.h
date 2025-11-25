/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*!
 * @file
 * @brief Provides simple collection of file / OS interface methods.
 * @ingroup CosmLib
 *
 * @class stgcore::CommUtils::FileUtil
 * @brief A collection of simple process and file utility methods / classes.
 * @{
 * @ingroup CosmLib 
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include <fstream>
#include <set>

namespace stgcore {
namespace CommUtils {

    typedef long long long64;

    //! @class stgcore::CommUtils::FileUtil
    class FileUtil
    {
    public:
        // @cond DoNotProcess
        static void setSessionName(const std::string&); // Some unique name, used when applicable.
        static void setSessionId(unsigned int);         // Some unique id, used when applicable.
        // @endcond

        //! These functions are usually called from within the context of a process already running in unison
        //! They will attempt to use the process path to determine the release directory.
        static std::string        getAbsoluteExePath();
        static std::string        getArch();        // E.g: x86_64
        static std::string        getArchName();    // E.g: x86_64_linux_2.6.32
        static std::string        getArchPath();    // E.g: /opt/ltx/releases/U1909/updates/buildNumber/x86_64_linux_3.10.0/
        static std::string        getTargetName();  // E.g: U1.2.3
        static std::string        getBuildNumber(); // 151600
        static std::string        getTargetPath();  // E.g: /opt/ltx/releases/U1909/updates/buildNumber
        static const std::string& getSessionName();
        static const std::string& getSessionRootPath(); // /opt/ltx_nic or /opt/ltx/testers/<sessionName>
        static unsigned int       getSessionId();
        static std::string        getVersionString(); // e.g. U1909@151600
        static std::string        getWorkingPath();   // E.g: /opt/ltx/releases/U1.2.3/working/x86_64_linux_2.6.32
                                                      //! This is the directory formerly known as TRILLIUM_DIR
        static std::string getUnitTestPath();         // E.g: /opt/ltx/releases/U1.2.3/updates/buildNumber/sqa_tests/x86_64_linux_3.10.0/

        //! Parse path to a file in the release to get the releaseName and build number. Return true if successful
        static bool parsePath(const std::string& path, std::string& releaseName, std::string& buildNumber);
        //! These functions allow you to specify the release name / build number and can be called outside the context
        //! of a process already running in a release. For example an evxa client loading a program.
        static std::string getReleaseTargetBase(const std::string& releaseName);                                   // e.g. /opt/ltx/releases/U1909
        static std::string getReleaseDefaultBuildNumber(const std::string& releaseName);                           // e.g. 123400
        static std::string getReleaseTargetPath(const std::string& releaseName, const std::string& buildNumber);   // e.g. /opt/ltx/releases/U1909/updates/buildNumber
        static std::string getReleaseArchPath(const std::string& releaseName, const std::string& buildNumber);     // e.g. /opt/ltx/releases/U1909/updates/buildNumber
        static std::string getReleaseWorkingPath(const std::string& releaseName);                                  // E.g: /opt/ltx/releases/U1.2.3/working/x86_64_linux_2.6.32
        static std::string getLatestArchPath();                                                                    // Arch path from the largest build number of current release
                                                                                                                   //! This is the directory formerly known as TRILLIUM_DIR
        static std::string getReleaseUnitTestPath(const std::string& releaseName, const std::string& buildNumber); // E.g: /opt/ltx/releases/U1.2.3/updates/buildNumber/sqa_tests/x86_64_linux_3.10.0/

        //! Takes a colon-separated path list and updates all of the paths to be under the new release.
        //! Replaces /opt/ltx/releases/.../arch_name with newReleaseArchPath
        //! For example:
        //! /opt/ltx/releases/development/arch_name/bin -> newReleaseArchPath/bin
        //! /opt/ltx/releases/development/updates/123456/arch_name/bin -> newReleaseArchPath/bin
        static std::string updatePathForRelease(const std::string& path, const std::string& newReleaseArchPath);
        //! Get the size of a file in bytes, must be readable.
        /** -1 indicates file does not exist. */
        static long64 getFileSize(const std::string& fileName);

        //! Delete a given file
        /** True indicates file existed and was deleted. */
        static bool deleteFile(const std::string& fileName);

        //! See's if file exists, returning true if it does
        static bool fileExists(const std::string& fileName);

        //! See's if file exists and can be accessed, returning true if it does
        static bool canAccessFile(const std::string& fileName, bool writable);

        //! Returns true if the current workstation is attached to a real tester
        static bool runningOnTester();
        //---------------------------------------------------------------
        //---------------------------------------------------------------
        //! Coverts the path name to the native OS native separator.
        class PathName : public std::string
        {
        public:
            virtual ~PathName();
            PathName();
            PathName(const std::string&, bool needsClean = true, bool appendSep = false);
            PathName(const PathName&);
            PathName& operator=(const PathName&);
            PathName& operator=(const std::string&);

            //! Returns native seperator.  for linux: '/', for windows '\'
            static char seperator();
        };


        //---------------------------------------------------------------
        /*! @brief Coverts the a fileName into is associated parts, with a numericId handling capability.
			 *
			 * Used for logging / calibration support, where last n-versions are maintained. 
			 * Where new file is created in numeric sequence based on current directory contents. */
        class NameParts
        {
            PathName     _fullPath;
            std::string  _parentDir;
            std::string  _fileName;
            std::string  _sortName;
            std::string  _baseName;
            unsigned int _numId;
            std::string  _ext;

        public:
            virtual ~NameParts();
            NameParts(const std::string& fullName, const std::string& sortName = "");
            NameParts(const NameParts& rhs);
            NameParts& operator=(const NameParts&);

            //! The full original filename.
            const PathName& fullPath() const { return _fullPath; }
            //! The path to the parent directory.
            const std::string& parentDir() const { return _parentDir; }
            //! The pure filename.
            const std::string& fileName() const { return _fileName; }
            //! The Name used for sorting (default is baseName).
            const std::string& sortName() const { return _sortName; }
            //! The base name without path, numericId, extension.
            const std::string& baseName() const { return _baseName; }
            //! The numeric id if any:  basename.numId.ext
            unsigned int numericId() const { return _numId; }
            //! The file extension after the trailing '.'.
            const std::string& extension() const { return _ext; }

            //! STL::LT operator for comparing NamePart numericIds.
            struct NPIdComp : public std::binary_function<NameParts, NameParts, void>
            {
            public:
                bool operator()(const NameParts& lhs, const NameParts& rhs) const
                {
                    return (lhs.parentDir() < rhs.parentDir() || (lhs.parentDir() == rhs.parentDir() && (lhs.sortName() < rhs.sortName() || (lhs.sortName() == rhs.sortName() && (lhs.extension() < rhs.extension() || (lhs.extension() == rhs.extension() && (lhs.numericId() < rhs.numericId() || (lhs.numericId() == rhs.numericId() && (lhs.baseName() < rhs.baseName())))))))));
                }
            };

            //! std::set using namePart sorting sequence.
            typedef std::set<NameParts, NPIdComp> NameIdSet;
        };

        //---------------------------------------------------------------
        // Simple istream wrapper to allow it's usage.
        class IstreamWrapper
        {
            std::istream& _ifile;

        public:
            IstreamWrapper(std::istream& inf, std::string const& name)
                : _ifile(inf)
                , _fname(name)
                , _lineCount(1)
            {
            }
            ~IstreamWrapper() {}
            operator std::istream&() { return _ifile; }
            const std::string& fileName() const { return _fname; }
            char               get() { return _ifile.get(); }
            int                rdstate() { return _ifile.rdstate(); }
            void               putback(char c) { _ifile.putback(c); }
            void               clear();
            int                lineCount() const { return _lineCount; }
            char               nextC(bool skipWS = true);
            void               putC(char);

        private:
            IstreamWrapper(const IstreamWrapper&);
            IstreamWrapper& operator=(const IstreamWrapper&);

            const std::string _fname;
            int               _lineCount;
        };

        //-------------------------------------------------------------
    private: // Only  static methods, cannot be instantiated.
        FileUtil();
        ~FileUtil();
        FileUtil(const FileUtil&);
        FileUtil& operator=(const FileUtil&);
    };
}
}
//! @}
