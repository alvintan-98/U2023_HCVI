/*************************************************************************\
 *
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "FileUtil.h" // Assure can compile standalone.
#include <dirent.h>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <limits.h>
#include <string>
#include <sys/utsname.h>
#include <unistd.h>
#include <vector>
#include "boost/filesystem.hpp"
#include "cosmlib/thread_support/Mutex.h" // Assure can compile standalone.

using namespace LTXC;
using Cosmos::FileUtil;
namespace fs = boost::filesystem;

//---------------------------------------------------------------------------------------------------
namespace {
    class MyRoot {
        std::string  _sessionRootPath;
        std::string  _releases;
        std::string  _sessionName;
        MyRoot(): _sessionId(0), _nativeSep('/'), _convertSep('\\') {}
        ~MyRoot() {}
    public:
        static MyRoot &get() {
            static MyRoot *self(new MyRoot);
            return *self;
        }

        Cosmos::Mutex _mu;
        unsigned int _sessionId;
        const char _nativeSep;
        const char _convertSep;

        void setSessionName(const std::string &name) {
            Cosmos::Mutex::Lock lock(_mu);
            _sessionName = name;
        }
        const std::string &getReleaseDir() {
            Cosmos::Mutex::Lock lock(_mu);
            if (_releases.empty())
                _releases = std::string(getenv("LTX") ?: "/opt/ltx") + "/releases";
            return _releases;
        }
        bool isUnisonPath(const std::string& pathString)
        {
            static const std::string& releaseDir = getReleaseDir();
            if (pathString.find(releaseDir) == 0)
                return true;

            return false;
        }
        const std::string &getSessionName() {
            Cosmos::Mutex::Lock lock(_mu);
            return _sessionName;
        }
        const std::string &getSessionRootPath() {
            boost::system::error_code ec; // Use err code interface for no exceptions
            Cosmos::Mutex::Lock lock(_mu);
            if (_sessionRootPath.empty() && !_sessionName.empty()) {
                fs::path tmp("/opt/ltx_nic"); // Start with hw direct path.
                if (fs::is_directory(tmp, ec)) 
                    _sessionRootPath = tmp.string(); // Save path
                else {
                    const char * LTXHOME = getenv("LTXHOME");
                    if (LTXHOME) {
                        tmp = fs::path(LTXHOME) / "testers" / _sessionName;
                        if (fs::is_directory(tmp, ec))
                            _sessionRootPath = tmp.string(); // Save path
                    }
                    if (_sessionRootPath.empty()) {
                        // try /opt/ltx/ltx_os, this is where evxa and restart_tester look
                        fs::path osBase = fs::read_symlink("/opt/ltx/ltx_os", ec);
                        if (!osBase.empty()) {
                            tmp = osBase / "testers" / _sessionName;
                            if (fs::is_directory(tmp, ec)) // Directory exists.
                                _sessionRootPath = tmp.string(); // Save path
                        }
                    }
                }
            }
            return _sessionRootPath; 
        }
    };

    //-----------------------------------------------------------------------------
    // Normalizes a path by following symbolic links and removing . or .. from the path.
    std::string normalize(const std::string& path) {
        char resolved[PATH_MAX + 1];

        if (realpath(path.c_str(), resolved))
            return resolved;
        else
            return path;
    }

} // namespace

//---------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------

void FileUtil::setSessionId(unsigned int id) { MyRoot::get()._sessionId = id; }

void FileUtil::setSessionName(const std::string& name) { MyRoot::get().setSessionName(name); }

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

std::string FileUtil::getAbsoluteExePath()
{
    char resolved[PATH_MAX + 1];
    realpath("/proc/self/exe", resolved);

    return resolved;
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

std::string FileUtil::getArch()
{
    std::string arch;

    utsname buf;
    if (uname(&buf) == 0)
        arch = buf.machine;

    return arch;
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

std::string FileUtil::getArchName()
{
    std::string archName;

    utsname buf;
    if (uname(&buf) == 0) {
        // Reformat the parts to match the format we want.

        for (char* ptr = buf.sysname; *ptr; ++ptr)
            *ptr = tolower(*ptr);

        for (char* ptr = buf.release; *ptr; ++ptr) {
            if (*ptr == '-') {
                *ptr = 0;
                break;
            }
        }

        // Put all the parts together.

        archName = buf.machine;
        archName += "_";
        archName += buf.sysname;
        archName += "_";
        archName += buf.release;
    }

    return archName;
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

std::string FileUtil::getArchPath()
{
    std::string ar_path = getTargetPath();
    if (!ar_path.empty())
        return ar_path + "/" + getArchName();
    return "";
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

std::string FileUtil::getTargetName()
{
    std::string targetPath = getTargetPath();
    std::string releaseName, buildNumber;
    // First try to use the path to the current executable
    // This should work when running an executable from the Unison release
    parsePath(targetPath, releaseName, buildNumber);
    // Next try TARGET_NAME environment variable. This will work if target
    // is set or if running from the build
    if (releaseName.empty())
        releaseName = getenv("TARGET_NAME") ?: "";
    // Next try parsing the /opt/ltx/ltx_os link
    // It should point to /opt/ltx/releases/<target_name>/<arch_path>
    if (releaseName.empty()) {
        try {
            releaseName = fs::weakly_canonical("/opt/ltx/ltx_os").parent_path().filename().string();
        }
        catch (std::exception&) {
        }
    }

    return releaseName;
}

std::string FileUtil::getBuildNumber()
{
    // first check the build number of the current executable
    // This will work for executables being run out of the Unison release
    std::string targetPath = getTargetPath();
    std::string releaseName, buildNumber;
    parsePath(targetPath, releaseName, buildNumber);

    // next look for the environment variable
    // This will be set in the build. It will also be there if we were started
    // by launcher.
    if (buildNumber.empty())
        buildNumber = getenv("UTL_TPRA_BUILD_NUMBER") ?: "";

    return buildNumber;
}

//-----------------------------------------------------------------------------
//
// Returns the target path. E.g: /opt/ltx/releases/<name>/updates/<build_number>
// this is the path of the currently running executable. This won't work for
// executables that are not part of Unison (e.g. evxa clients)
//
// Finding the target path can involve multiple directory accesses, so the
// path is cached during the first call.
//
//-----------------------------------------------------------------------------

std::string FileUtil::getTargetPath()
{
    // cout << __PRETTY_FUNCTION__ << " " << endl;
    static std::string* targetPath = new std::string();
    if (targetPath->empty()) {
        std::string releaseName;
        std::string buildNumber;

        // Can we find out where we are running from?
        std::string exePath = normalize(FileUtil::getAbsoluteExePath());

        // don't use the exe path if we are running from the vobs
        if (exePath.find("/vobs") == 0) {
            releaseName = getenv("TARGET_NAME") ?: "";
            buildNumber = getenv("UTL_TPRA_BUILD_NUMBER") ?: "";
            // cout << "running from vobs " << ", " << releaseName << ", " << buildNumber << endl;
        }
        else // running from the build
        {
            parsePath(exePath, releaseName, buildNumber);
            // cout << "running from release " << exePath << ", " << releaseName << ", " << buildNumber << endl;
        }
        // releaseName might be empty if we are not running from the vobs or an executable under the release.
        // This can happen in a customer evxa target, for example.
        if (!releaseName.empty())
            *targetPath = FileUtil::getReleaseTargetPath(releaseName, buildNumber);
    }
    return *targetPath;
}

std::string FileUtil::getReleaseDefaultBuildNumber(const std::string& releaseName)
{
    std::string updatesPath = getReleaseTargetBase(releaseName) + "/updates/";
    std::string buildNumber;

    // Check latest
    if (buildNumber.empty()) {
        // Check latest
        struct dirent* entry = nullptr;
        DIR*           dp    = nullptr;

        dp                = opendir(updatesPath.c_str());
        if (dp != nullptr) {
            while ((entry = readdir(dp)))
                buildNumber = std::max(buildNumber, std::string(entry->d_name));
            closedir(dp);
        }
    }
    return buildNumber;
}

// e.g. /opt/ltx/releases/U1909
std::string FileUtil::getReleaseTargetBase(const std::string& releaseNameArg)
{
    MyRoot &root(MyRoot::get());
    // cout << __PRETTY_FUNCTION__ << " " << releaseNameArg << endl;
    std::string releaseTargetBase;
    releaseTargetBase = root.getReleaseDir() + "/" + releaseNameArg;

    return releaseTargetBase;
}

// Get path under the tpra build number
std::string FileUtil::getReleaseTargetPath(const std::string& releaseName,
                                           const std::string& buildNumber)
{
    // cout << __PRETTY_FUNCTION__ << " " << releaseName << endl;
    std::string targetPath;
    targetPath = getReleaseTargetBase(releaseName);
    if (buildNumber.empty()) {
        if (fs::exists(targetPath + "/updates"))
            return (targetPath + "/updates/" + getReleaseDefaultBuildNumber(releaseName));
        else
            return targetPath;
    }
    else
        return targetPath + "/updates/" + buildNumber;
}

// e.g. /opt/ltx/releases/U1909/updates/buildNumber/x86_64_linux_3.10.0
std::string FileUtil::getReleaseArchPath(const std::string& releaseName, const std::string& buildNumber, bool checkExists)
{
    // cout << __PRETTY_FUNCTION__ << " " << releaseName << endl;
    if (!checkExists)
        return getReleaseTargetPath(releaseName, buildNumber) + "/" + getArchName();

    fs::path target = getReleaseTargetPath(releaseName, buildNumber);
    fs::path path   = target / getArchName();

    // if path does not exist but the target path exists, search for different arch name directories
    if (!fs::exists(path) && fs::exists(target))
    {
        std::set<std::string> archPaths;
        for (const auto &file : fs::directory_iterator(target))
        {
            if (fs::is_directory(file.status()) && fs::exists(file.path() / "unison/ltx/include"))
                archPaths.insert(file.path().string());
        }

        // return x86_64_linux_3.10.0 if x86_64_linux_2.6.32 exists as well
        auto itr = archPaths.rbegin();
        if (itr != archPaths.rend())
            return *itr;
    }

    return path.string();
}

std::string FileUtil::getReleaseWorkingPath(const std::string& releaseName)  // E.g: /opt/ltx/releases/U1.2.3/working/x86_64_linux_2.6.32
{
    // cout << __PRETTY_FUNCTION__ << " " << releaseName << endl;
    return getReleaseTargetBase(releaseName) + "/working/" + getArchName();
}

std::string FileUtil::getLatestArchPath()	// Arch path from the largest build number of current release
{
    std::string targetPath = getTargetPath();
    std::string releaseName, buildNumber;
    // First try to use the path to the current executable
    // This should work when running an executable from the Unison release
    parsePath(targetPath, releaseName, buildNumber);

    // Next try parsing the /opt/ltx/ltx_os link
    // It should point to /opt/ltx/releases/<target_name>/<arch_path>
    if (releaseName.empty()) {
        try {
            releaseName = fs::weakly_canonical("/opt/ltx/ltx_os").parent_path().filename().string();
        }
        catch (std::exception&) {
        }
    }
    return getReleaseArchPath(releaseName, getReleaseDefaultBuildNumber(releaseName));
}

std::string FileUtil::getReleaseUnitTestPath(const std::string& releaseName,
                                           const std::string& buildNumber)
{
    return getReleaseTargetPath(releaseName, buildNumber) + "/sqa_tests/" + getArchName();
}

std::string FileUtil::updatePathForRelease(const std::string& path, const std::string& newReleaseArchPath)
{
    MyRoot &root(MyRoot::get());
    std::string rval;
    static std::string matchArchName = getArchName();
    static std::string matchLtxOs = "/opt/ltx/ltx_os";
    // split up colon separated paths
    std::vector<std::string> paths;
    size_t start = 0U;
    size_t end = path.find(':');
    while (end != std::string::npos) {
        paths.push_back (path.substr(start, end - start));
        start = end + 1;
        end = path.find(':', start);
    }
    paths.push_back (path.substr(start, end));

    // Now patch the individual paths
    for (auto& onePath : paths) {
        // Special case, replace /opt/ltx/ltx_os
        size_t loc = onePath.find(matchLtxOs);
        if (loc != std::string::npos)
            onePath.replace(loc, loc + matchLtxOs.size(), newReleaseArchPath);
        // if the path does not begin with /opt/ltx/releases or the path is already under the new release
        // skip
        if (!root.isUnisonPath(onePath) || onePath.find(newReleaseArchPath) == 0)
            continue;
        
        size_t oldArchPathEndPos = onePath.find(matchArchName);
        if (oldArchPathEndPos != std::string::npos)
            onePath.replace (0, oldArchPathEndPos + matchArchName.size(), newReleaseArchPath);
    }
    // put the string back together
    for (auto& onePath : paths)
        rval = rval.empty() ? onePath : (rval + ":" + onePath);

    return rval;
}

// Get the version string for the currently running release. This is only valid if called from
// an executable running from the unison release.
std::string FileUtil::getVersionString()
{
    std::string targetPath = getTargetPath();
    std::string releaseName, buildNumber;
    parsePath(targetPath, releaseName, buildNumber);
    std::string rval(releaseName + "@" + buildNumber);
    return releaseName + "@" + buildNumber;
}

std::string FileUtil::getWorkingPath()
{
    // cout << __PRETTY_FUNCTION__ << " "  << endl;
    static std::string* workingPath = new std::string();
    
    *workingPath = getReleaseWorkingPath(getTargetName());
    return *workingPath;
}
// This is the directory formerly known as TRILLIUM_DIR
std::string FileUtil::getUnitTestPath()  // E.g: /opt/ltx/releases/U1.2.3/updates/buildNumber/sqa_tests/x86_64_linux_3.10.0/
{
    return getReleaseUnitTestPath(getTargetName(), getBuildNumber());
}

unsigned int FileUtil::getSessionId() { return MyRoot::get()._sessionId; }

const std::string& FileUtil::getSessionName() { return MyRoot::get().getSessionName(); }

const std::string& FileUtil::getSessionRootPath() { return MyRoot::get().getSessionRootPath(); }

bool FileUtil::parsePath(const std::string& path, std::string& releaseName, std::string& buildNumber)
{
    releaseName.clear();
    buildNumber.clear();
    // trim the exe path down to the target path
    // e.g. /opt/ltx/releases/<releaseName>/updates/<buildNumber>
    std::string pastParent;
    if (path.find("updates") != std::string::npos) {
        for (fs::path execPath(fs::weakly_canonical(path)); execPath.has_parent_path(); execPath = execPath.parent_path()) {
            if (execPath.filename().string() == "updates") {
                releaseName = execPath.parent_path().filename().string();
                buildNumber = pastParent;
                break;
            }
            pastParent = execPath.filename().string();
        }
    }
    else if (MyRoot::get().isUnisonPath(path)) {
        // Note: do not make this one weakly canonical, /opt/ltx/releases/releasename could be a link
        for (fs::path execPath(path); execPath.has_parent_path(); execPath = execPath.parent_path()) {
            if (execPath.filename().string() == "releases") {
                releaseName = pastParent;
                break;
            }
            pastParent = execPath.filename().string();
        }
    }
    return (!(buildNumber.empty() && releaseName.empty()));
}

//---------------------------------------------------------------------------------------------------
FileUtil::PathName::PathName() // Empty creation, nothing to do.
{
}

// PathName cleans a path converting it to the native os seperators, also
// removes leading/trailing ws.
FileUtil::PathName::PathName(const std::string& name, bool needsClean, bool appendSep)
{
    MyRoot &root(MyRoot::get());
    if (needsClean && !name.empty()) {
        std::string::size_type firstC(0);
        std::string::size_type lastC(name.length() - 1);
        for (; firstC <= lastC; ++firstC) // Find leading ws.
            if (!isspace(name[firstC]))
                break;
        for (; lastC > firstC; --lastC) // Find trailing ws.
            if (!isspace(name[lastC]))
                break;

        // Extract the true path.
        (std::string&)* this = name.substr(firstC, lastC - firstC + 1);

        // Final, convert the seperators.
        for (std::string::size_type i(0); i < length(); ++i)
            if ((*this)[i] == root._convertSep)
                (*this)[i] = root._nativeSep;
    }
    else
        (std::string&)* this = name;

    if (length() > 0) {
        if (appendSep) { // Add trailing separator.
            if ((*this)[length() - 1] == root._convertSep)
                (*this)[length() - 1] = root._nativeSep;
            else if ((*this)[length() - 1] != root._nativeSep)
                (*this) += root._nativeSep;
        }
    }
}

FileUtil::PathName::PathName(const FileUtil::PathName& rhs)
    : std::string(rhs)
{
}

FileUtil::PathName::~PathName() {}

FileUtil::PathName& FileUtil::PathName::
operator=(const FileUtil::PathName& rhs)
{
    if (this != &rhs)
        (std::string&)* this = rhs;
    return *this;
}

FileUtil::PathName& FileUtil::PathName::operator=(const std::string& str)
{
    (std::string&)* this = str;

    MyRoot &root(MyRoot::get());
    for (std::string::size_type i(0); i < length(); ++i)
        if ((*this)[i] == root._convertSep)
            (*this)[i] = root._nativeSep;

    return *this;
}

char FileUtil::PathName::seperator() { return MyRoot::get()._nativeSep; }

//---------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------
namespace {
    int findRev(const std::string &fpath, std::string::size_type nIdx, std::string::size_type endPos) {
        std::string::size_type rIdx(0);
        std::string            rkey("rev");
        for (; (nIdx < endPos) && (rIdx < rkey.length()); ++nIdx, ++rIdx) {
            if (isdigit(fpath[nIdx]))
                break;
            if (tolower(fpath[nIdx]) != rkey[rIdx])
                break;
        }
        int num=0;
        for (; (nIdx < endPos) && (isdigit(fpath[nIdx])); ++nIdx) {
            num *= 10;
            num += fpath[nIdx] - '0';
        }
        return nIdx != endPos ? -1 : num;
    }
}

// NameParts breaks path into its component pieces.
FileUtil::NameParts::NameParts(const std::string& theName, const std::string& sortBy)
    : _fullPath(theName, false)
    , _sortName(sortBy)
    , _numId(0)
{
    MyRoot &root(MyRoot::get());
    std::string::size_type lastSep(_fullPath.length());
    std::string::size_type nendDot(0);
    std::string::size_type lastDot(0); // Only scan string once.
    for (std::string::size_type idx(0); idx < _fullPath.length(); ++idx) {
        char c(_fullPath[idx]);
        if (c == '.')
            nendDot = lastDot, lastDot = idx;
        else if (c == root._nativeSep)
            lastSep = idx;
        else if (c == root._convertSep)
        {
            lastSep        = idx;
            _fullPath[idx] = root._nativeSep;
        }
    }

    std::string::size_type startName(0);
    if (lastSep < _fullPath.length()) {
        startName = lastSep + 1;
        _fileName = _fullPath.substr(startName, _fullPath.length() - startName);
        if (lastSep > 0)
            _parentDir = _fullPath.substr(0, startName); // Includes separator.
    }
    else
        _fileName = _fullPath;

    if (lastDot > startName) {
        _ext = _fullPath.substr(lastDot + 1, _fullPath.length() - lastDot - 1);
        if (nendDot > startName) {
            // See if name-ending dot (second 2-last dot) delimits a rev number.
            int rev = findRev(_fullPath, nendDot+1, lastDot);
            if (rev >= 0)
                _numId = rev;
            else {
                _numId  = 0;       // Not a numeric rev.
                nendDot = lastDot; // Set name end to last dot.
            }
        }
        else { // Single suffix
            nendDot = lastDot; // Set name end to last dot.
            int rev = findRev(_ext, 0, _ext.size());
            if (rev >= 0) {
                _numId = rev;
                _ext.clear();
            }
        }

        _baseName = _fullPath.substr(startName, nendDot - startName);
    }
    else
        _baseName = _fileName;

    if (_sortName.empty())
        _sortName = _baseName;
}

FileUtil::NameParts::NameParts(const FileUtil::NameParts& rhs)
    : _fullPath(rhs._fullPath)
    , _parentDir(rhs._parentDir)
    , _fileName(rhs._fileName)
    , _sortName(rhs._sortName)
    , _baseName(rhs._baseName)
    , _numId(rhs._numId)
    , _ext(rhs._ext)
{
}

FileUtil::NameParts::~NameParts() {}

FileUtil::NameParts& FileUtil::NameParts::
operator=(const FileUtil::NameParts& rhs)
{
    if (this != &rhs) {
        _fullPath  = rhs._fullPath;
        _parentDir = rhs._parentDir;
        _fileName  = rhs._fileName;
        _sortName  = rhs._sortName;
        _baseName  = rhs._baseName;
        _numId     = rhs._numId;
        _ext       = rhs._ext;
    }
    return *this;
}

//------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------
char FileUtil::IstreamWrapper::nextC(bool skipSpace)
{
    while (true) {
        char c = get();
        if (c == 0)
            return c; // End of file found.
        if (!isspace(c))
            return c;
        if (c == '\n')
            _lineCount++;
        if (!skipSpace)
            return c;
    }
}

void FileUtil::IstreamWrapper::putC(char c)
{
    if (c == '\n')
        _lineCount--;
    putback(c);
}

void FileUtil::IstreamWrapper::clear()
{
    _ifile.clear();
    _lineCount = 1;
}

//------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------
#include <sys/stat.h>
//---------------------------------------------------------------------------------------------------
//! Get the size of a file in bytes, must be readable.
Cosmos::long64 FileUtil::getFileSize(const std::string& fileName)
{
    struct stat64 buf;
    int           errStat(stat64(fileName.c_str(), &buf));

    if (!errStat)
        return buf.st_size;

    return -1;
}

//! Delete a given file
bool FileUtil::deleteFile(const std::string& fileName)
{
    int errStat(unlink(fileName.c_str()));

    return errStat == 0; // File was deleted if true.
}

//! See's if file exists, returning true if it does
bool FileUtil::fileExists(const std::string& fileName)
{
    int errStat(access(fileName.c_str(), F_OK /* Check existence only */));

    return errStat == 0;
}

//! See's if file is accessable Read/Write.
bool FileUtil::canAccessFile(const std::string& fileName, bool writable)
{
    int errStat(access(fileName.c_str(), (writable ? W_OK : R_OK)));

    return errStat == 0;
}

//! Returns true if the current workstation is attached to a real tester
bool FileUtil::runningOnTester()
{ 
    boost::system::error_code ec;
    fs::path testerPath = fs::read_symlink("/opt/ltx/sys/node_data/ltx", ec);
    return (!testerPath.empty());
}
