#include "GPDBManagerImpl.h"
#include <iostream>
#include <algorithm>
#include <sys/stat.h>
#include <sstream>
#include <cstring>
#include <unistd.h>
#include <wx/filename.h>
#include "symtab.hxx"
#include "UTL_ApplicationLibrary.h"
#include "encryption/IsEncryptedFile.h" // :TODO: might be able to remove after Bronze LSP refactor
#include "UnisonPlugin.h"

#include <wordexp.h>
//+ #define LOG_GPDB "/u/amovsisy/gpdb.log"

using namespace std;
namespace bfs = boost::filesystem;

#define MOD_MASK 0x7FFF
#define _MOD_MASK_ 0xFFFF8000
#define MOD_STATIC 0x1
#define MOD_CONST 0x2
#define MOD_EXTERN 0x4
#define MOD_SIGNED 0x8
#define MOD_UNSIGNED 0x10
#define MOD_AUTO 0x20
#define MOD_MUTABLE 0x40
#define MOD_VOLATILE 0x80
#define MOD_REGISTER 0x100
#define MOD_VIRTUAL 0x200
#define MOD_FRIEND 0x400
#define MOD_INLINE 0x800
#define MOD_OPERATOR 0x1000
#define MOD_TEMPLATE 0x2000 // 14
#define GET_MOD(x) (x) & MOD_MASK
#define SET_MOD(x, mod) x |= (mod & MOD_MASK)

#define TYPE_MASK 0x3FFC000
#define _TYPE_MASK_ 0xFC003FFF
#define TYPE_BASE 0x8000
#define TYPE_FUNCTION 0x4000
#define TYPE_DEFINE 0x10000
#define TYPE_TYPEDEF 0x20000
#define TYPE_UNION 0x40000
#define TYPE_ENUM 0x80000
#define TYPE_STRUCT 0x100000
#define TYPE_CLASS 0x200000
#define TYPE_NAMESPACE 0x400000
#define TYPE_TYPENAME 0x800000
#define TYPE_ENUMERATOR 0x1000000
#define TYPE_VARIABLE 0x2000000 //26
#define GET_TYPE(x) (x) & TYPE_MASK
#define SET_TYPE(x, type) x = ((x) ^ GET_TYPE(x)) | (type & TYPE_MASK)
unsigned int type_mask[] = {0, TYPE_UNION, TYPE_STRUCT, TYPE_CLASS, TYPE_DEFINE, TYPE_TYPEDEF, TYPE_ENUM, TYPE_ENUMERATOR, TYPE_NAMESPACE};

#define ACCESS_MASK 0x1C000000
#define _ACCESS_MASK_ 0xE3FFFFFF
#define ACCESS_PUBLIC 0x4000000
#define ACCESS_PROTECT 0x8000000
#define ACCESS_PRIVATE 0x10000000 // 29
#define GET_ACCESS(x) (x) & ACCESS_MASK
#define SET_ACCESS(x, access) x = ((x) ^ GET_ACCESS(x)) | (access & ACCESS_MASK)
unsigned int access_mask[] = {0, ACCESS_PUBLIC, ACCESS_PROTECT, ACCESS_PRIVATE};

using namespace stgcore::LSP;

namespace {
    //COPIED FROM GpInterfaceImpl.cpp.
    static void appendCwd(const char* path, char* dst)
    {
        if (path[0] == '/')
        {
            strcpy(dst, path);
        }
        else
        {
            getcwd(dst, PATH_MAX);
            strcat(dst, "/");
            strcat(dst, path);
        }
    }

    static void removeJunk(char* begin, char* end)
    {
        while (*end != 0)
        {
            *begin++ = *end++;
        }
        *begin = 0;
    }

    static char* manualPathFold(char* path)
    {
        char *s, *priorSlash;
        while ((s = strstr(path, "/../")) != NULL)
        {
            *s = 0;
            if ((priorSlash = strrchr(path, '/')) == NULL)
            { /* oops */
                *s = '/';
                break;
            }
            removeJunk(priorSlash, s + 3);
        }
        while ((s = strstr(path, "/./")) != NULL)
        {
            removeJunk(s, s + 2);
        }
        while ((s = strstr(path, "//")) != NULL)
        {
            removeJunk(s, s + 1);
        }
        int len = strlen(path);
        if (len > 1)
        {
            s = path + (len - 1);
            if (*s == '/')
            {
                *s = '\0';
            }
        }
        return path;
    }


    char* absolute_path(const char* file_name, char* resolved_name)
    {
        char      buff[PATH_MAX + 1];
        wordexp_t p;
        if (wordexp(file_name, &p, 0) == 0)
        {
            appendCwd(p.we_wordv[0], buff);
            wordfree(&p);
        }
        else
        {
            appendCwd(file_name, buff);
        }
        if (realpath(buff, resolved_name) == NULL)
        {
            strcpy(resolved_name, manualPathFold(buff));
        }
        return resolved_name;
    }
    /////////////////

    //return absolute path for given PathFileName
    std::string gpdbFileNameToFullDir(const std::string& filename)
    {
        std::string dir = filename;
        // Get the dir first
        size_t pos = dir.rfind('/');
        if (pos != std::string::npos)
        {
            dir = dir.substr(0, pos + 1);
        }

        // Resolve the path, get rid of all . and ..
        if (dir.length() > 0)
        {
            static char rpath[PATH_MAX];
            char*       resolved = realpath(dir.c_str(), rpath);
            if (resolved != NULL)
            {
                dir = resolved;
            }
        }
        return dir;
    }

    void makePathAbsolute(std::string& path, std::string& dir)
    {
        if (path.length() > 0 && path[0] != '/')
        {
            path = dir + "/" + path;
        }
        // Resolve the path, get rid of all . and ..
        if (path.length() > 0)
        {
            boost::system::error_code accessErr; // likely permissions disallowing us access
            if (bfs::exists(path, accessErr))
                path = bfs::canonical(path).string();

            char buff[PATH_MAX + 1];
            absolute_path(path.c_str(), buff);
            path = buff;
        }
    }
}


#ifndef LOG_GPDB

#define LOGFILE2(desc, val) ;
#define LOGFILE1(desc) ;

#else // LOG_GPDB

#define LOGFILE2(desc, val) LogFile(desc, val)
#define LOGFILE1(desc) LogFile(desc)

std::ofstream logFile;

static string getDbType(unsigned int type)
{
    string retStr;

    unsigned int bmType = GET_TYPE(type);
    if (bmType & TYPE_BASE)
        retStr += " TYPE_BASE";
    if (bmType & TYPE_FUNCTION)
        retStr += " TYPE_FUNCTION";
    if (bmType & TYPE_DEFINE)
        retStr += " TYPE_DEFINE";
    if (bmType & TYPE_TYPEDEF)
        retStr += " TYPE_TYPEDEF";
    if (bmType & TYPE_UNION)
        retStr += " TYPE_UNION";
    if (bmType & TYPE_ENUM)
        retStr += " TYPE_ENUM";
    if (bmType & TYPE_STRUCT)
        retStr += " TYPE_STRUCT";
    if (bmType & TYPE_CLASS)
        retStr += " TYPE_CLASS";
    if (bmType & TYPE_NAMESPACE)
        retStr += " TYPE_NAMESPACE";
    if (bmType & TYPE_TYPENAME)
        retStr += " TYPE_TYPENAME";
    if (bmType & TYPE_ENUMERATOR)
        retStr += " TYPE_ENUMERATOR";
    if (bmType & TYPE_VARIABLE)
        retStr += " TYPE_VARIABLE";

    unsigned int bmMod = GET_MOD(type);
    if (bmMod & MOD_STATIC)
        retStr += " MOD_STATIC";
    if (bmMod & MOD_CONST)
        retStr += " MOD_CONST";
    if (bmMod & MOD_EXTERN)
        retStr += " MOD_EXTERN";
    if (bmMod & MOD_SIGNED)
        retStr += " MOD_SIGNED";
    if (bmMod & MOD_UNSIGNED)
        retStr += " MOD_UNSIGNED";
    if (bmMod & MOD_AUTO)
        retStr += " MOD_AUTO";
    if (bmMod & MOD_MUTABLE)
        retStr += " MOD_MUTABLE";
    if (bmMod & MOD_VOLATILE)
        retStr += " MOD_VOLATILE";
    if (bmMod & MOD_REGISTER)
        retStr += " MOD_REGISTER";
    if (bmMod & MOD_VIRTUAL)
        retStr += " MOD_VIRTUAL";
    if (bmMod & MOD_FRIEND)
        retStr += " MOD_FRIEND";
    if (bmMod & MOD_INLINE)
        retStr += " MOD_INLINE";
    if (bmMod & MOD_OPERATOR)
        retStr += " MOD_OPERATOR";
    if (bmMod & MOD_TEMPLATE)
        retStr += " MOD_TEMPLATE";

    unsigned int bmAcc = GET_ACCESS(type);
    if (bmAcc & ACCESS_PUBLIC)
        retStr += " ACCESS_PUBLIC";
    if (bmAcc & ACCESS_PROTECT)
        retStr += " ACCESS_PROTECTED";
    if (bmAcc & ACCESS_PRIVATE)
        retStr += " ACCESS_PRIVATE";

    return retStr;
}

inline void LogFile(const std::string& desc, const std::string& value = "")
{
    logFile << desc << value << endl;
}

inline void LogFile(const std::string& desc, int value)
{
    logFile << desc << value << endl;
}
#endif // LOG_GPDB

stgcore::LSP::GpDbManagerImpl::GpDbManagerImpl()
{
    m_currGuardRecursive = 0;
    m_usePrivate         = false;
    m_gpdbPath           = "";

#ifdef LOG_GPDB
    logFile.open(LOG_GPDB, ios::out | ios::trunc);
#endif // LOG_GPDB

    ReloadStaticGpDatabase();
}

stgcore::LSP::GpDbManagerImpl::~GpDbManagerImpl()
{
#ifdef LOG_GPDB
    logFile.close();
#endif // LOG_GPDB
}

void stgcore::LSP::GpDbManagerImpl::ReloadStaticGpDatabase()
{
    m_dbTypesLoaded.clear();

    m_dbTypesParsed.clear();
    DbType type;
    type.name = "::";
    SET_TYPE(type.dbTypeInfo, TYPE_NAMESPACE);
    m_dbTypesParsed.insert(make_pair("::", type));
    m_namespaces.insert("::");

    string dbPath;
    char*  cdPath = getenv("CUSTOMER_DIR");
    if (cdPath != 0)
    {
        m_customerDir = cdPath;
        m_customerDir += "/";

        dbPath = cdPath;
        dbPath += "/../common/UnisonAPIGP/";
    }
    else
        dbPath = "./";

    // Load Unison DB with adding customer dir to file paths
    LoadGpDatabase(string(dbPath + "unison.gpdb").c_str());

    // Load STD DB without changes in the path. Don't use customer dir. Get paths later by GetGccVersionDirs()
    m_customerDir = "";
    LoadGpDatabase(string(dbPath + "std.gpdb").c_str());
    GetGccVersionDirs();

    BuildAppLibIncludePaths();
}

bool stgcore::LSP::GpDbManagerImpl::LoadGpDatabase(const char* pathname)
{
    m_dbFile.open(pathname, ios::in | ios::binary);
    if (!m_dbFile.is_open())
    {
        cerr << "stgcore::LSP::GpDbManagerImpl::LoadGpDatabase: Cannot open file " << pathname << endl;
        return false;
    }

    m_gpdbPath = gpdbFileNameToFullDir(pathname);
    if (!readDbMap(m_dbTypesLoaded))
        return false;

    m_dbFile.close();
    m_gpdbPath = "";

    return true;
}

bool stgcore::LSP::GpDbManagerImpl::LoadUserDatabase(const char* pathname)
{
    std::set<std::string>::iterator it = m_gpdbFileListLoaded.find(pathname);
    if (it == m_gpdbFileListLoaded.end())
    {
        m_gpdbFileListLoaded.insert(pathname); // not loaded yet
    }
    else
    {
        return true; // already loaded
    }

    m_gpdbPath = gpdbFileNameToFullDir(pathname);
    m_dbFile.open(pathname, ios::in | ios::binary);
    if (!m_dbFile.is_open())
    {
        return false;
    }

    if (!readDbMap(m_dbTypesUser, true)) //second param = true for user DB
        return false;

    m_dbFile.close();
    m_gpdbPath = "";

    return true;
}

void stgcore::LSP::GpDbManagerImpl::InitializeProcessingUsingNamespacesList(int pos)
{
    m_processedUsingNamespacesList.clear();

    std::map<int, std::string>::iterator itFound = m_allUsingNamespaceMap.upper_bound(pos);
    std::map<int, std::string>::iterator it      = m_allUsingNamespaceMap.begin();
    for (; it != itFound; ++it)
        m_processedUsingNamespacesList.push_back(it->second);
}

template <class T>
bool stgcore::LSP::GpDbManagerImpl::readDbMap(std::multimap<std::string, T>& dbLoaded, bool bUserDB)
{
    unsigned int sz = 0;

    if (!readDbNum(sz))
    {
        cerr << "stgcore::LSP::GpDbManagerImpl::readDbMap: Cannot read number from file" << endl;
        return false;
    }

    if (sz == 0x62647067) //means that gpdb file starts with "gpdb" string. "gpdb" string at the beginning indicates that we have header info
    {
        if (!readHeader())
            return false;
        if (!readDbNum(sz))
        {
            cerr << "stgcore::LSP::GpDbManagerImpl::readDbMap: Cannot read number from file" << endl;
            return false;
        }
    }

    T buff;
    for (unsigned int i = 0; i < sz; i++)
    {
        if (!readDbRecord(buff, bUserDB))
        {
            cerr << "stgcore::LSP::GpDbManagerImpl::readDbList: Cannot read vector" << endl;
            return false;
        }
        dbLoaded.insert(make_pair(buff.name, buff));
    }
    return true;
}

bool stgcore::LSP::GpDbManagerImpl::readHeader()
{
    string str;
    m_strHelpPath = "";

    while (1)
    {
        if (!readDbString(str))
            return false;

        if (!strcmp(str.c_str(), "helppath"))
        {
            if (!readDbString(str))
                return false;
            makePathAbsolute(str, m_gpdbPath);
            m_strHelpPath = str;
        }
        else if (!strcmp(str.c_str(), "hdrend"))
            break;
    }

    return true;
}

void stgcore::LSP::GpDbManagerImpl::headerGetHelpPath(std::string& path)
{
    path = m_strHelpPath;
}

template <class DbList>
bool stgcore::LSP::GpDbManagerImpl::readDbList(DbList& lst, bool bUserDB)
{
    lst.clear();
    unsigned int sz = 0;

    if (!readDbNum(sz))
    {
        cerr << "stgcore::LSP::GpDbManagerImpl::readDbList: Cannot read number from file" << endl;
        return false;
    }

    lst.resize(sz);
    typename DbList::iterator it;
    for (it = lst.begin(); it != lst.end(); ++it)
    {
        if (!readDbRecord(*it, bUserDB))
        {
            cerr << "stgcore::LSP::GpDbManagerImpl::readDbList: Cannot read vector" << endl;
            return false;
        }
    }
    return true;
}

bool stgcore::LSP::GpDbManagerImpl::readDbString(string& str)
{
    unsigned int sz = 0;
    if (!readDbNum(sz))
        return false;

    str.resize(sz);
    char* p = new char[sz + 1];

    m_dbFile.read(p, sz);

    p[sz] = '\0';
    str   = p;
    delete[] p;
    return true;
}

bool stgcore::LSP::GpDbManagerImpl::readDbNum(unsigned int& num)
{
    m_dbFile.read((char*)&num, sizeof(unsigned int));

    return true;
}

bool stgcore::LSP::GpDbManagerImpl::readDbNum(int& num)
{
    m_dbFile.read((char*)&num, sizeof(int));

    return true;
}

bool stgcore::LSP::GpDbManagerImpl::readDbRecord(DbType& type, bool bUserDB)
{
    LOGFILE1("DbType --------------------------------------------------------");
    if (!readDbNum(type.dbTypeInfo))
        return false;
    LOGFILE2("DbType.dbTypeInfo = ", getDbType(type.dbTypeInfo));

    if (!readDbString(type.name))
    {
        cerr << "DbType::readDbRecord: Cannot read name" << endl;
        return false;
    }
    LOGFILE2("DbType.name = ", type.name);

    if (!readDbString(type.helpLink))
    {
        cerr << "DbType::readDbRecord: Cannot read helpLink" << endl;
        return false;
    }
    LOGFILE2("DbType.helpLink = ", type.helpLink);

    if (!readDbString(type.fileName))
    {
        cerr << "DbType::readDbRecord: Cannot read fileName" << endl;
        return false;
    }

    makePathAbsolute(type.fileName, m_gpdbPath);
    // LSP TODO
    // if (bUserDB)
    //     m_interface->InterfaceAddStaticUserLibFile(type.fileName);
    LOGFILE2("DbType.fileName = ", type.fileName);
    AddUnisonFileName(type.fileName);

    if (!readDbNum(type.locationNum))
        return false;
    LOGFILE2("DbType.lineNum = ", type.locationNum);

    if (!readDbString(type.scope))
    {
        cerr << "DbType::readDbRecord: Cannot read scope" << endl;
        return false;
    }
    LOGFILE2("DbType.scope = ", type.scope);

    if (!readDbString(type.implements))
    {
        cerr << "DbType::readDbRecord: Cannot read implements" << endl;
        return false;
    }
    LOGFILE2("DbType.implements = ", type.implements);

    if (!readDbList(type.funcs, bUserDB))
        return false;

    if (!readDbList(type.vars, bUserDB))
        return false;

    unsigned int sz = 0;
    if (!readDbNum(sz))
        return false;

    if (sz)
        LOGFILE1("----------- DbType.names[i] -----------------------------------");

    type.names.resize(sz);
    for (list<DbName>::iterator itn = type.names.begin(); itn != type.names.end(); ++itn)
    {
        if (!readDbNum(itn->dbTypeInfo))
            return false;
        LOGFILE2("            DbType.names[i].dbTypeInfo = ", getDbType(itn->dbTypeInfo));

        if (!readDbString(itn->name))
            return false;
        LOGFILE2("            DbType.names[i].name = ", itn->name);

        if (!readDbString(itn->helpLink))
            return false;
        LOGFILE2("            DbType.names[i].helpLink = ", itn->helpLink);

        if (!readDbString(itn->fileName))
            return false;
        LOGFILE2("            DbType.names[i].fileName = ", itn->fileName);

        makePathAbsolute(itn->fileName, m_gpdbPath);
        // LSP TODO
        // if (bUserDB)
        //     m_interface->InterfaceAddStaticUserLibFile(type.fileName);
        AddUnisonFileName(itn->fileName);

        if (!readDbNum(itn->locationNum))
            return false;
        LOGFILE2("            DbType.names[i].lineNum = ", itn->locationNum);
    }

    unsigned int bmType = GET_TYPE(type.dbTypeInfo);
    if (bmType & TYPE_NAMESPACE)
        m_namespaces.insert(type.name);

    return true;
}

bool stgcore::LSP::GpDbManagerImpl::readDbRecord(DbFunc& func, bool bUserDB)
{
    LOGFILE1("--- DbFunc ----------------------------------------------------");
    if (!readDbNum(func.dbTypeInfo))
        return false;
    LOGFILE2("    DbFunc.dbTypeInfo = ", getDbType(func.dbTypeInfo));
    if (!readDbString(func.retval))
        return false;
    LOGFILE2("    DbFunc.retval = ", func.retval);
    if (!readDbString(func.name))
        return false;
    LOGFILE2("    DbFunc.name = ", func.name);
    if (!readDbString(func.helpLink))
        return false;
    LOGFILE2("    DbFunc.helpLink = ", func.helpLink);
    if (!readDbString(func.fileName))
        return false;
    LOGFILE2("    DbFunc.fileName = ", func.fileName);

    makePathAbsolute(func.fileName, m_gpdbPath);
    // LSP TODO
    // if (bUserDB)
    //     m_interface->InterfaceAddStaticUserLibFile(func.fileName);
    AddUnisonFileName(func.fileName);
    if (!readDbNum(func.locationNum))
        return false;
    LOGFILE2("    DbFunc.lineNum = ", func.locationNum);
    if (!readDbString(func.params))
        return false;
    LOGFILE2("    DbFunc.params = ", func.params);
    if (!readDbString(func.prompt))
        return false;
    LOGFILE2("    DbFunc.prompt = ", func.prompt);
    if (!readDbString(func.parprompts))
        return false;
    LOGFILE2("    DbFunc.parprompts = ", func.parprompts);

    return true;
}

bool stgcore::LSP::GpDbManagerImpl::readDbRecord(DbVar& var, bool bUserDB)
{
    LOGFILE1("------- DbVar -------------------------------------------------");
    if (!readDbNum(var.dbTypeInfo))
        return false;
    LOGFILE2("        DbVar.dbTypeInfo = ", getDbType(var.dbTypeInfo));
    if (!readDbString(var.name))
        return false;
    LOGFILE2("        DbVar.name = ", var.name);
    if (!readDbString(var.helpLink))
        return false;
    LOGFILE2("        DbVar.helpLink = ", var.helpLink);
    if (!readDbString(var.fileName))
        return false;
    LOGFILE2("        DbVar.fileName = ", var.fileName);

    makePathAbsolute(var.fileName, m_gpdbPath);
    // LSP TODO
    // if (bUserDB)
    //     m_interface->InterfaceAddStaticUserLibFile(var.fileName);
    AddUnisonFileName(var.fileName);
    if (!readDbNum(var.locationNum))
        return false;
    LOGFILE2("        DbVar.lineNum = ", var.locationNum);
    if (!readDbString(var.scope))
        return false;
    LOGFILE2("        DbVar.scope = ", var.scope);
    if (!readDbString(var.typeInfo))
        return false;
    var.typeInfoFull = var.typeInfo;
    LOGFILE2("        DbVar.typeInfo = ", var.typeInfo);
    return true;
}

void stgcore::LSP::GpDbManagerImpl::AddUnisonFileName(std::string& fileName)
{
    if (m_customerDir.empty())
        return; // not Unison

    // Change file name to full
    fileName = m_customerDir + fileName;

    // Add file dir to include path
    size_t idx = fileName.find_last_of("/");
    if (idx != string::npos)
    {
        string      dir = fileName.substr(0, idx + 1);
        struct stat st;
        if (stat(dir.c_str(), &st) == 0) // Dir exists
        {
            m_includeDirList.insert(dir); // list of dirs to look for include
        }
    }
}

// Returns false, in same file, but object position is more (not visible) than current position

bool stgcore::LSP::GpDbManagerImpl::isInFileScopeType(std::multimap<std::string, DbType>::iterator type, const std::string& currFileName, int currPos)
{
    int objValidPos = (type->second.locationEnd == -1) ? type->second.locationNum : type->second.locationEnd + 1;

    return (currPos > objValidPos || currFileName != type->second.fileName);
}

bool stgcore::LSP::GpDbManagerImpl::isInFileScopeFunc(std::list<DbFunc>::iterator itf, const std::string& currFileName, int currPos)
{
    string objFileName(itf->fileName);
    int    objValidPos = (itf->locationEnd == -1) ? itf->locationNum : itf->locationEnd + 1;
    if (objFileName.empty()) // Global function
    {
        objFileName = itf->fileNameDefinition;
        objValidPos = (itf->locationEndDefinition == -1) ? itf->locationNumDefinition : itf->locationEndDefinition + 1;
    }

    return (currPos > objValidPos || currFileName != objFileName);
}

bool stgcore::LSP::GpDbManagerImpl::isInFileScopeVar(std::list<DbVar>::iterator itv, const std::string& currFileName, int currPos)
{
    int objValidPos = (itv->locationEnd == -1) ? itv->locationNum : itv->locationEnd + 1;

    return (currPos > objValidPos || currFileName != itv->fileName);
}

bool stgcore::LSP::GpDbManagerImpl::isInFileScopeName(std::list<DbName>::iterator itn, std::multimap<std::string, DbType>::iterator type, const std::string& currFileName, int currPos)
{
    string objFileName(itn->fileName);
    int    objValidPos = (itn->locationEnd == -1) ? itn->locationNum : itn->locationEnd + 1;
    if (objFileName.empty()) // Enumerator
    {
        objFileName = type->second.fileName;
        objValidPos = (type->second.locationEnd == -1) ? type->second.locationNum : type->second.locationEnd + 1;
    }

    return (currPos > objValidPos || currFileName != objFileName);
}

void stgcore::LSP::GpDbManagerImpl::GetTypeSelectionList(const std::string& requestType, const std::string& scope, std::set<GPListElem>& selLst, bool onlyEnum, const std::string currFileName, int currPos)
{
    m_currGuardRecursive = 0;

    GetTypeSelectionListImpl(requestType, scope, selLst, onlyEnum, currFileName, currPos);
}

void stgcore::LSP::GpDbManagerImpl::GetTypeSelectionListImpl(
    const std::string&    requestType,
    const std::string&    scope,
    std::set<GPListElem>& selLst,
    bool                  onlyEnum,
    const std::string     currFileName,
    int                   currPos)
{
    std::set<GPListElem> selLstUser;

    GetTypeSelectionListImpl(requestType, scope, selLst, onlyEnum, false, "", -1, m_dbTypesLoaded);
    GetTypeSelectionListImpl(requestType, scope, selLst, onlyEnum, false, currFileName, currPos, m_dbTypesParsed);
    GetTypeSelectionListImpl(requestType, scope, selLst, onlyEnum, false, currFileName, currPos, m_dbTypesLocal);
    GetTypeSelectionListImpl(requestType, scope, selLst, onlyEnum, false, currFileName, currPos, m_dbTypesUser);
    //+     GetTypeSelectionListImpl(requestType, scope, selLstUser, onlyEnum, false, currFileName, currPos, m_dbTypesUser);

    if (requestType == "::" && m_namespaces.find(scope) == m_namespaces.end())
    {
        GetTypeSelectionListImpl(scope, "", selLst, onlyEnum, true, "", -1, m_dbTypesLoaded);
        GetTypeSelectionListImpl(scope, "", selLst, onlyEnum, true, currFileName, currPos, m_dbTypesParsed);
        GetTypeSelectionListImpl(scope, "", selLst, onlyEnum, true, currFileName, currPos, m_dbTypesLocal);
        GetTypeSelectionListImpl(scope, "", selLst, onlyEnum, true, currFileName, currPos, m_dbTypesUser);
        //+         GetTypeSelectionListImpl(scope, "", selLstUser, onlyEnum, true, currFileName, currPos, m_dbTypesUser);
    }

    // Use list from dynamic database. Use only tooltip info from the user static database.
    //+     MergeElemSetTooltips(selLstUser, selLst);
}

void stgcore::LSP::GpDbManagerImpl::GetTypeSelectionListImpl(
    const std::string&     requestType,
    const std::string&     scope,
    std::set<GPListElem>&  selLst,
    bool                   onlyEnum,
    bool                   requestTypeIsScope,
    const std::string      currFileName,
    int                    currPos,
    std::multimap<std::string,
                  DbType>& dbTypes)
{
    InitializeProcessingUsingNamespacesList(currPos);

    m_currGuardRecursive++;
    if (m_currGuardRecursive > m_cMaxGuardRecursive)
        return;

    if (requestType.empty())
    {
        return;
    }

    string namesp, name;
    ParseScope(requestType, namesp, name);
    string templname = ParseTemplate(name);
    if (onlyEnum && 0 == name.compare(0, 4, "Enum"))
        GetTypeSelectionListImpl(templname, scope, selLst, onlyEnum, currFileName, currPos); // Call recursively for getting valid Enumerator list for EnumS kind typedefs


    std::multimap<std::string, DbType>::iterator pos;
    // for (pos = dbTypes.lower_bound(name); pos != dbTypes.upper_bound(name); ++pos)
    for (pos = dbTypes.begin(); pos != dbTypes.end(); ++pos)
    {
        std::list<std::string>::iterator usingNamespaceIt = std::find(m_processedUsingNamespacesList.begin(), m_processedUsingNamespacesList.end(), pos->first);
        /*
    	if((pos->first != name) &&
		((usingNamespaceIt == m_processedUsingNamespacesList.end()) || ((usingNamespaceIt != m_processedUsingNamespacesList.end()) && ((name != "::") && (!namesp.empty())))))
		continue;
	*/
        /*
	if( (usingNamespaceIt != m_processedUsingNamespacesList.end()) && (name != "::") )
		continue;
	else */
        if ((usingNamespaceIt == m_processedUsingNamespacesList.end()) && (pos->first != name))
            continue;


        // if(!namesp.empty() && namesp!=pos->second.scope)
        if (!namesp.empty() && (pos->second.scope.find(namesp) == std::string::npos))
            continue;

        // Call recursively for base classes and typedefs/defines
        std::list<std::string> lst;
        if (SplitList(pos->second.implements, lst))
        {
            for (std::list<std::string>::iterator it = lst.begin(); it != lst.end(); ++it)
            {
                string             implementsName(*it);
                INHERITANCE_ACCESS access = INHERITANCE_NONE;
                ParseImplements(implementsName, access);

                if (access != INHERITANCE_PRIVATE)
                    GetTypeSelectionListImpl(implementsName, scope, selLst, onlyEnum, currFileName, currPos);
            }
        }

        unsigned int bmType = GET_TYPE(pos->second.dbTypeInfo);
        if (onlyEnum && !(bmType & TYPE_ENUM))
            continue;

        GPListElem elem;

        for (list<DbFunc>::iterator itf = pos->second.funcs.begin(); itf != pos->second.funcs.end(); ++itf)
        {
            if (!itf->name.empty() && itf->name[0] != '_' && itf->declared)
            {
                if (isInFileScopeFunc(itf, currFileName, currPos))
                {
                    unsigned int bmAccess = GET_ACCESS(itf->dbTypeInfo);
                    if (bmAccess & ACCESS_PUBLIC)
                        elem.elemType = LM_MEMB_PUBLIC_FUNC;
                    else if (bmAccess & ACCESS_PROTECT)
                        elem.elemType = LM_MEMB_PROTECTED_FUNC;
                    else if (bmAccess & ACCESS_PRIVATE)
                        if (requestTypeIsScope)
                            elem.elemType = LM_MEMB_PRIVATE_FUNC;
                        else
                            continue; // Don't display private
                    else
                        elem.elemType = LM_GLB_FUNC;

                    elem.elemName = itf->name;
                    ParseArray(elem.elemName);
                    elem.elemToolTip = itf->prompt;
                    selLst.insert(elem);
                }
            }
        }

        for (list<DbVar>::iterator itv = pos->second.vars.begin(); itv != pos->second.vars.end(); ++itv)
        {
            if (!itv->name.empty() && itv->name[0] != '_' && itv->declared)
            {
                if (isInFileScopeVar(itv, currFileName, currPos))
                {
                    unsigned int bmAccess = GET_ACCESS(itv->dbTypeInfo);
                    if (bmAccess & ACCESS_PUBLIC)
                        elem.elemType = LM_MEMB_PUBLIC_VAR;
                    else if (bmAccess & ACCESS_PROTECT)
                        elem.elemType = LM_MEMB_PROTECTED_VAR;
                    else if (bmAccess & ACCESS_PRIVATE)
                        if (requestTypeIsScope)
                            elem.elemType = LM_MEMB_PRIVATE_FUNC;
                        else
                            continue; // Don't display private
                    else
                        elem.elemType = LM_GLB_VAR;

                    elem.elemName = itv->name;
                    ParseArray(elem.elemName);
                    elem.elemToolTip = "";
                    selLst.insert(elem);
                }
            }
        }

        for (list<DbName>::iterator itn = pos->second.names.begin(); itn != pos->second.names.end(); ++itn)
        {
            //selLst.insert(GPListElem(itn->name, LM_CLASS));

            string namespl, namel; // FIXME do in db
            ParseScope(itn->name, namespl, namel);
            if (!namel.empty() && namel[0] != '@' && namel[0] != '_' && itn->declared)
            {
                if (isInFileScopeName(itn, pos, currFileName, currPos))
                {
                    unsigned int bmType = GET_TYPE(itn->dbTypeInfo);
                    if ((bmType & TYPE_ENUM) || (bmType & TYPE_ENUMERATOR))
                        elem.elemType = LM_ENUM;
                    else if ((bmType & TYPE_STRUCT) || (bmType & TYPE_UNION))
                        elem.elemType = LM_STRUCT;
                    else if (bmType & TYPE_CLASS)
                        elem.elemType = LM_CLASS;
                    else if (bmType & TYPE_TYPEDEF)
                        elem.elemType = LM_TYPEDEF;
                    else if (bmType & TYPE_DEFINE)
                        elem.elemType = LM_MACROS;
                    else if (bmType & TYPE_NAMESPACE)
                        elem.elemType = LM_NAMESPACE;
                    else
                        elem.elemType = LM_STRUCT;

                    elem.elemName = namel;
                    ParseArray(elem.elemName);
                    elem.elemToolTip = "";
                    selLst.insert(elem);
                }
            }
        }
    }
}

void stgcore::LSP::GpDbManagerImpl::GetTypeFunctionList(
    const std::string&   requestType,
    const std::string&   scope,
    const std::string&   requestFunc,
    std::list<FuncDesc>& funcLst,
    const std::string    currFileName,
    int                  currPos)
{
    m_currGuardRecursive = 0;

    GetTypeFunctionListImpl(requestType, scope, requestFunc, funcLst, currFileName, currPos);
}

void stgcore::LSP::GpDbManagerImpl::GetTypeFunctionListImpl(
    const std::string&   requestType,
    const std::string&   scope,
    const std::string&   requestFunc,
    std::list<FuncDesc>& funcLst,
    const std::string    currFileName,
    int                  currPos)
{
    bool requestTypeIsScope = m_usePrivate ? true : (requestType == scope);
    if (!requestType.empty())
    {
        GetTypeFunctionListImpl(requestType, scope, requestFunc, funcLst, requestTypeIsScope, "", -1, m_dbTypesLoaded);
        GetTypeFunctionListImpl(requestType, scope, requestFunc, funcLst, requestTypeIsScope, "", -1, m_dbTypesUser);
        GetTypeFunctionListImpl(requestType, scope, requestFunc, funcLst, requestTypeIsScope, currFileName, currPos, m_dbTypesParsed);
    }
    else
    {
        requestTypeIsScope = true;
        GetTypeFunctionListImpl("::", scope, requestFunc, funcLst, requestTypeIsScope, "", -1, m_dbTypesLoaded);
        GetTypeFunctionListImpl("::", scope, requestFunc, funcLst, requestTypeIsScope, "", -1, m_dbTypesUser);
        GetTypeFunctionListImpl("::", scope, requestFunc, funcLst, requestTypeIsScope, currFileName, currPos, m_dbTypesParsed);
    }
    /*if(!scope.empty())
    {
        requestTypeIsScope = true;
        GetTypeFunctionListImpl(scope, "", requestFunc, funcLst, requestTypeIsScope, "", -1, m_dbTypesLoaded );
        GetTypeFunctionListImpl(scope, "", requestFunc, funcLst, requestTypeIsScope, currFileName, currPos, m_dbTypesParsed );
    }*/
    if (funcLst.empty()) // For constructors
    {
        requestTypeIsScope = false;
        GetTypeFunctionListImpl(requestFunc, scope, requestFunc, funcLst, requestTypeIsScope, "", -1, m_dbTypesLoaded);
        GetTypeFunctionListImpl(requestFunc, scope, requestFunc, funcLst, requestTypeIsScope, "", -1, m_dbTypesUser);
        GetTypeFunctionListImpl(requestFunc, scope, requestFunc, funcLst, requestTypeIsScope, currFileName, currPos, m_dbTypesParsed);
    }
}

void stgcore::LSP::GpDbManagerImpl::GetTypeFunctionListImpl(
    const std::string&     requestType,
    const std::string&     scope,
    const std::string&     requestFunc,
    std::list<FuncDesc>&   funcLst,
    bool                   requestTypeIsScope,
    const std::string      currFileName,
    int                    currPos,
    std::multimap<std::string,
                  DbType>& dbTypes)
{
    m_currGuardRecursive++;
    if (m_currGuardRecursive > m_cMaxGuardRecursive)
        return;

    if (requestType.empty() || requestFunc.empty())
    {
        return;
    }

    string namesp, name;
    ParseScope(requestType, namesp, name);
    ParseTemplate(name);

    std::multimap<std::string, DbType>::iterator pos;
    for (pos = dbTypes.lower_bound(name); pos != dbTypes.upper_bound(name); ++pos)
    {
        // if(!namesp.empty() && namesp!=pos->second.scope)
        if (!namesp.empty() && (pos->second.scope.find(namesp) == std::string::npos))
            continue;

        for (list<DbFunc>::iterator itf = pos->second.funcs.begin(); itf != pos->second.funcs.end(); ++itf)
        {
            if (itf->name == requestFunc && itf->declared)
            {
                if (isInFileScopeFunc(itf, currFileName, currPos))
                {
                    unsigned int bmAccess = GET_ACCESS(itf->dbTypeInfo);
                    if ((bmAccess & ACCESS_PRIVATE) && !requestTypeIsScope)
                        continue; // Don't display private

                    FuncDesc func;
                    func.retval = itf->retval;
                    SplitList(itf->params, func.params);
                    list<FuncDesc>::iterator found = find(funcLst.begin(), funcLst.end(), func);
                    if (found == funcLst.end())
                        funcLst.push_back(func);
                }
            }
        }

        // Call recursively for base classes and typedefs/defines
        std::list<std::string> lst;
        if (SplitList(pos->second.implements, lst))
        {
            for (std::list<std::string>::iterator it = lst.begin(); it != lst.end(); ++it)
            {
                string             implementsName(*it);
                INHERITANCE_ACCESS access = INHERITANCE_NONE;
                ParseImplements(implementsName, access);

                if (access != INHERITANCE_PRIVATE)
                    GetTypeFunctionListImpl(implementsName, scope, requestFunc, funcLst, currFileName, currPos);
            }
        }
    }
}

bool stgcore::LSP::GpDbManagerImpl::CheckNameType(const std::string& requestName, const std::string& nameType)
{
    m_currGuardRecursive = 0;

    return CheckNameTypeImpl(requestName, nameType);
}

bool stgcore::LSP::GpDbManagerImpl::CheckNameTypeImpl(const std::string& requestName, const std::string& nameType)
{
    return CheckNameTypeImpl(requestName, nameType, m_dbTypesLoaded)
           || CheckNameTypeImpl(requestName, nameType, m_dbTypesUser)
           || CheckNameTypeImpl(requestName, nameType, m_dbTypesParsed);
}

bool stgcore::LSP::GpDbManagerImpl::CheckNameTypeImpl(
    const std::string&     requestName,
    const std::string&     nameType,
    std::multimap<std::string,
                  DbType>& dbTypes)
{
    m_currGuardRecursive++;
    if (m_currGuardRecursive > m_cMaxGuardRecursive)
        return false;

    if (requestName.empty() || nameType.empty())
    {
        return false;
    }

    string namesp, name;
    ParseScope(nameType, namesp, name);
    string templname = ParseTemplate(name);
    if (CheckNameTypeImpl(requestName, templname, dbTypes) && 0 == name.compare(0, 4, "Enum"))
        return true; // For checking valid Enumerator list for EnumS kind typedefs

    std::multimap<std::string, DbType>::iterator pos;
    for (pos = dbTypes.lower_bound(name); pos != dbTypes.upper_bound(name); ++pos)
    {
        // if(!namesp.empty() && namesp!=pos->second.scope)
        if (!namesp.empty() && (pos->second.scope.find(namesp) == std::string::npos))
            continue;

        for (list<DbFunc>::iterator itf = pos->second.funcs.begin(); itf != pos->second.funcs.end(); ++itf)
        {
            if (itf->name == requestName && itf->declared)
                return true;
        }
        for (list<DbVar>::iterator itv = pos->second.vars.begin(); itv != pos->second.vars.end(); ++itv)
        {
            if (itv->name == requestName && itv->declared)
                return true;
        }
        for (list<DbName>::iterator itn = pos->second.names.begin(); itn != pos->second.names.end(); ++itn)
        {
            if (itn->name == requestName && itn->declared)
                return true;
        }

        // Call recursively for base classes and typedefs/defines
        std::list<std::string> lst;
        if (SplitList(pos->second.implements, lst))
            for (std::list<std::string>::iterator it = lst.begin(); it != lst.end(); ++it)
                if (CheckNameTypeImpl(requestName, *it))
                    return true;
    }

    return false;
}

void stgcore::LSP::GpDbManagerImpl::GetNameType(
    const std::string& requestName,
    const std::string& scope,
    std::string&       nameType,
    char               currLocalLevel)
{
    m_currGuardRecursive = 0;

    GetNameTypeImpl(requestName, scope, nameType, currLocalLevel);
}

void stgcore::LSP::GpDbManagerImpl::GetNameTypeImpl(
    const std::string& requestName,
    const std::string& scope,
    std::string&       nameType,
    char               currLocalLevel)
{
    if (requestName == "::") // FIXME add to db
    {
        nameType = "::";
        return;
    }
    GetNameTypeImpl(requestName, scope, nameType, currLocalLevel, m_dbTypesLocal);
    if (nameType.empty())
    {
        GetNameTypeImpl(requestName, scope, nameType, 0, m_dbTypesLoaded);
        GetNameTypeImpl(requestName, scope, nameType, 0, m_dbTypesUser);
        GetNameTypeImpl(requestName, scope, nameType, 0, m_dbTypesParsed);
    }
}

void stgcore::LSP::GpDbManagerImpl::GetNameTypeImpl(
    const std::string&     requestName,
    const std::string&     scope,
    std::string&           nameType,
    char                   currLocalLevel,
    std::multimap<std::string,
                  DbType>& dbTypes)
{
    m_currGuardRecursive++;
    if (m_currGuardRecursive > m_cMaxGuardRecursive)
        return;

    if (requestName.empty())
    {
        return;
    }

    string namesp, name;
    ParseScope(requestName, namesp, name);
    ParseTemplate(name);

    for (std::multimap<std::string, DbType>::iterator pos = dbTypes.lower_bound(name); pos != dbTypes.upper_bound(name); ++pos)
    {
        // if(!namesp.empty() && namesp!=pos->second.scope)
        if (!namesp.empty() && (pos->second.scope.find(namesp) == std::string::npos))
            continue;

        if (pos->second.name == name && pos->second.declared)
        {
            if (scope.empty() || pos->second.scope == scope || m_namespaces.find(pos->second.scope) != m_namespaces.end())
            {
                // requested name is a type
                nameType = pos->second.scope;
                if (pos->second.scope != "::" && name != "::")
                    nameType += "::";
                nameType += name;
                return;
            }
        }
    }

    std::set<std::string>::iterator posNameSp;
    for (posNameSp = m_namespaces.begin(); posNameSp != m_namespaces.end(); ++posNameSp)
    {
        if (!namesp.empty() && namesp != *posNameSp)
            continue;

        string                                       typeFound;
        char                                         localLevelFound = 0;
        std::multimap<std::string, DbType>::iterator pos;
        for (pos = dbTypes.lower_bound((*posNameSp).c_str()); pos != dbTypes.upper_bound((*posNameSp).c_str()); ++pos)
        {
            for (list<DbVar>::iterator itv = pos->second.vars.begin(); itv != pos->second.vars.end(); ++itv)
            {
                if (itv->name == name && itv->declared)
                {
                    if (scope.empty() || itv->scope == scope || m_namespaces.find(itv->scope) != m_namespaces.end())
                    {
                        // requested name is a namespace variable or local variable
                        typeFound = itv->typeInfo;
                        if (currLocalLevel && itv->localLevel > localLevelFound && itv->localLevel <= currLocalLevel)
                        {
                            localLevelFound = itv->localLevel;
                        }
                        else
                        {
                            break;
                        }
                    }
                }
            }

            if (localLevelFound > 0) // var found
            {
                GetNameTypeImpl(typeFound, scope, nameType); // Call recursively to get full path for type
                return;
            }

            // Call recursively for base classes and typedefs/defines
            if (!namesp.empty() && !pos->second.implements.empty())
                GetNameTypeImpl(pos->second.implements + "::" + name, scope, nameType);
        }
    }

    for (std::multimap<std::string, DbType>::iterator pos = dbTypes.begin(); pos != dbTypes.end(); ++pos)
    {
        for (list<DbVar>::iterator itv = pos->second.vars.begin(); itv != pos->second.vars.end(); ++itv)
        {
            if (itv->name == name && itv->declared)
            {
                if (scope.empty() || itv->scope == scope || m_namespaces.find(itv->scope) != m_namespaces.end())
                {
                    // requested name is a type internal variable
                    GetNameTypeImpl(itv->typeInfo, scope, nameType); // Call recursively to get full path for type
                    return;
                }
            }
        }
    }
}

void stgcore::LSP::GpDbManagerImpl::GetNameInfo(
    const std::string& requestName,
    const std::string& scope,
    const std::string  currFileName,
    int                currPos,
    char               currLocalLevel,
    std::string&       fileNameDecl,
    int&               lineNumDecl,
    int&               posDecl,
    std::string&       fileNameDef,
    int&               lineNumDef,
    int&               posDef,
    std::string&       helpLink,
    std::string&       toolTip,
    bool&              inStaticDb,
    bool&              shift)
{
    m_currGuardRecursive = 0;

    GetNameInfoImpl(requestName,
                    scope,
                    currFileName,
                    currPos,
                    currLocalLevel,
                    fileNameDecl,
                    lineNumDecl,
                    posDecl,
                    fileNameDef,
                    lineNumDef,
                    posDef,
                    helpLink,
                    toolTip,
                    inStaticDb,
                    shift);
}

// locationNum is line number for doxygen generated static DB, but it is position in the file for dynamic DB
void stgcore::LSP::GpDbManagerImpl::GetNameInfoImpl(
    const std::string& requestName,
    const std::string& scope,
    const std::string  currFileName,
    int                currPos,
    char               currLocalLevel,
    std::string&       fileNameDecl,
    int&               lineNumDecl,
    int&               posDecl,
    std::string&       fileNameDef,
    int&               lineNumDef,
    int&               posDef,
    std::string&       helpLink,
    std::string&       toolTip,
    bool&              inStaticDb,
    bool&              shift)
{
    bool bTryInDB = true;
    helpLink      = "";

    //try to find in local DB  i.e. in current scope
    inStaticDb = false;
    GetNameInfoImpl(requestName,
                    scope,
                    currFileName,
                    currPos,
                    currLocalLevel,
                    fileNameDecl,
                    posDecl,
                    fileNameDef,
                    posDef,
                    helpLink,
                    toolTip,
                    m_dbTypesLocal);

    //try to find in Unison and std DB
    if (fileNameDecl.empty() && fileNameDef.empty())
    {
        inStaticDb = true;
        GetNameInfoImpl(requestName,
                        scope,
                        currFileName,
                        currPos,
                        0,
                        fileNameDecl,
                        lineNumDecl,
                        fileNameDef,
                        lineNumDef,
                        helpLink,
                        toolTip,
                        m_dbTypesLoaded);

        //try to find in user lib static DB
        if (helpLink.empty())
        {
            inStaticDb = true;
            GetNameInfoImpl(requestName,
                            scope,
                            currFileName,
                            currPos,
                            0,
                            fileNameDecl,
                            lineNumDecl,
                            fileNameDef,
                            lineNumDef,
                            helpLink,
                            toolTip,
                            m_dbTypesUser);
        }

        //try to find in parsed DB
        if (helpLink.empty())
        {
            inStaticDb = false;
            GetNameInfoImpl(requestName,
                            scope,
                            currFileName,
                            currPos,
                            0,
                            fileNameDecl,
                            posDecl,
                            fileNameDef,
                            posDef,
                            helpLink,
                            toolTip,
                            m_dbTypesParsed);
        }
    }

    if (fileNameDecl.empty() && fileNameDef.empty())
        inStaticDb = false;
}

void stgcore::LSP::GpDbManagerImpl::GetNameInfoImpl(
    const std::string&     requestName,
    const std::string&     scope,
    const std::string      currFileName,
    int                    currPos,
    char                   currLocalLevel,
    std::string&           fileNameDecl,
    int&                   locationNumDecl,
    std::string&           fileNameDef,
    int&                   locationNumDef,
    std::string&           helpLink,
    std::string&           toolTip,
    std::multimap<std::string,
                  DbType>& dbTypes)
{
    InitializeProcessingUsingNamespacesList(currPos);

    m_currGuardRecursive++;
    if (m_currGuardRecursive > m_cMaxGuardRecursive)
        return;

    if (requestName.empty())
    {
        return;
    }

    string namesp, name, scopeOnly;
    ParseScope(scope, namesp, scopeOnly);
    namesp = "";
    ParseScope(requestName, namesp, name);
    ParseTemplate(name);

    for (std::multimap<std::string, DbType>::iterator pos = dbTypes.lower_bound(name); pos != dbTypes.upper_bound(name); ++pos)
    {
        // if(!namesp.empty() && namesp!=pos->second.scope)
        if (!namesp.empty() && (pos->second.scope.find(namesp) == std::string::npos))
            continue;

        if (pos->second.name == name && pos->second.declared)
        {
            std::string strCurrScope = pos->second.scope;
            if (strCurrScope.substr(0, 2) == "::")
                strCurrScope = strCurrScope.substr(2, strCurrScope.size() - 2);
            std::list<std::string>::iterator usingNmFoundIt = std::find(m_processedUsingNamespacesList.begin(), m_processedUsingNamespacesList.end(), strCurrScope);
            if (scope.empty() || pos->second.scope == scope || m_namespaces.find(pos->second.scope) != m_namespaces.end() || usingNmFoundIt != m_processedUsingNamespacesList.end())
            {
                if (scopeOnly != name) // Probably type constructor
                {
                    if (isInFileScopeType(pos, currFileName, currPos))
                    {
                        // requested name is a type
                        helpLink        = pos->second.helpLink;
                        fileNameDecl    = pos->second.fileName;
                        locationNumDecl = (pos->second.locationStart == -1) ? pos->second.locationNum : pos->second.locationStart;

                        ComposeToolipForType(toolTip, name, pos->second.scope, pos->second.implements, pos->second.dbTypeInfo);
                        return;
                    }
                }
            }
        }
    }

    std::set<std::string>::iterator posNameSp;
    for (posNameSp = m_namespaces.begin(); posNameSp != m_namespaces.end(); ++posNameSp)
    {
        if (!namesp.empty() && namesp != *posNameSp)
            continue;

        std::multimap<std::string, DbType>::iterator pos;
        for (pos = dbTypes.lower_bound((*posNameSp).c_str()); pos != dbTypes.upper_bound((*posNameSp).c_str()); ++pos)
        {
            for (list<DbFunc>::iterator itf = pos->second.funcs.begin(); itf != pos->second.funcs.end(); ++itf)
            {
                if (itf->name == name && itf->declared)
                {
                    if (isInFileScopeFunc(itf, currFileName, currPos))
                    {
                        // requested name is a namespace function
                        helpLink        = itf->helpLink;
                        fileNameDecl    = itf->fileName;
                        locationNumDecl = (itf->locationStart == -1) ? itf->locationNum : itf->locationStart;
                        fileNameDef     = itf->fileNameDefinition;
                        locationNumDef  = (itf->locationStartDefinition == -1) ? itf->locationNumDefinition : itf->locationStartDefinition;

                        ComposeToolipForFunction(toolTip, name, *posNameSp);
                        return;
                    }
                }
            }

            char localLevelFound = 0;
            for (list<DbVar>::iterator itv = pos->second.vars.begin(); itv != pos->second.vars.end(); ++itv)
            {
                string varName(itv->name);
                ParseArray(varName);
                if (varName == name && itv->declared)
                {
                    if (scope.empty() || itv->scope == scope || m_namespaces.find(itv->scope) != m_namespaces.end())
                    {
                        if (isInFileScopeVar(itv, currFileName, currPos))
                        {
                            // requested name is a namespace variable
                            fileNameDecl    = itv->fileName;
                            locationNumDecl = (itv->locationStart == -1) ? itv->locationNum : itv->locationStart;
                            fileNameDef     = itv->fileNameDefinition;
                            locationNumDef  = (itv->locationStartDefinition == -1) ? itv->locationNumDefinition : itv->locationStartDefinition;

                            ComposeToolipForVariable(toolTip, itv->name, itv->scope, itv->typeInfoFull);

                            for (std::multimap<std::string, DbType>::iterator pos = dbTypes.lower_bound(itv->typeInfo); pos != dbTypes.upper_bound(itv->typeInfo); ++pos)
                            {
                                helpLink = pos->second.helpLink; // Use type help page for variables
                            }
                            if (currLocalLevel && itv->localLevel > localLevelFound && itv->localLevel <= currLocalLevel)
                            {
                                localLevelFound = itv->localLevel;
                            }
                            else
                            {
                                break;
                            }
                        }
                    }
                }
            }
            if (localLevelFound > 0) // var found
            {
                return;
            }

            for (list<DbName>::iterator itn = pos->second.names.begin(); itn != pos->second.names.end(); ++itn)
            {
                if (itn->name == name && itn->declared)
                {
                    if (scope.empty() || pos->second.name == scope)
                    {
                        if (isInFileScopeName(itn, pos, currFileName, currPos))
                        {
                            // requested name is a namespace name
                            helpLink        = pos->second.helpLink;
                            fileNameDecl    = pos->second.fileName;
                            locationNumDecl = (pos->second.locationStart == -1) ? pos->second.locationNum : pos->second.locationStart;

                            ComposeToolipForEnum(toolTip, name, pos->second.name, pos->second.scope);
                            return;
                        }
                    }
                }
            }
        }
    }

    for (std::multimap<std::string, DbType>::iterator pos = dbTypes.begin(); pos != dbTypes.end(); ++pos)
    {
        for (list<DbFunc>::iterator itf = pos->second.funcs.begin(); itf != pos->second.funcs.end(); ++itf)
        {
            if (itf->name == name && itf->declared)
            {
                string fullType;
                GetNameType(pos->second.name, pos->second.scope, fullType);

                if (scope.empty() || fullType == scope)
                {
                    if (isInFileScopeFunc(itf, currFileName, currPos))
                    {
                        // requested name is a type internal function
                        if (helpLink.empty())
                            helpLink = itf->helpLink;
                        if (fileNameDecl.empty())
                            fileNameDecl = itf->fileName;
                        locationNumDecl = (itf->locationStart == -1) ? itf->locationNum : itf->locationStart;
                        if (fileNameDef.empty())
                            fileNameDef = itf->fileNameDefinition;
                        locationNumDef = (itf->locationStartDefinition == -1) ? itf->locationNumDefinition : itf->locationStartDefinition;

                        ComposeToolipForFunction(toolTip, name, fullType);
                        return;
                    }
                }
            }
        }

        for (list<DbVar>::iterator itv = pos->second.vars.begin(); itv != pos->second.vars.end(); ++itv)
        {
            string varName(itv->name);
            ParseArray(varName);
            if (varName == name && itv->declared)
            {
                if (scope.empty() || itv->scope == scope || m_namespaces.find(itv->scope) != m_namespaces.end())
                {
                    if (isInFileScopeVar(itv, currFileName, currPos))
                    {
                        // requested name is a type internal variable
                        fileNameDecl    = itv->fileName;
                        locationNumDecl = (itv->locationStart == -1) ? itv->locationNum : itv->locationStart;
                        fileNameDef     = itv->fileNameDefinition;
                        locationNumDef  = (itv->locationStartDefinition == -1) ? itv->locationNumDefinition : itv->locationStartDefinition;

                        ComposeToolipForVariable(toolTip, itv->name, itv->scope, itv->typeInfoFull);

                        for (std::multimap<std::string, DbType>::iterator pos = dbTypes.lower_bound(itv->typeInfo); pos != dbTypes.upper_bound(itv->typeInfo); ++pos)
                        {
                            helpLink = pos->second.helpLink; // Use type help page for variables
                        }
                        return;
                    }
                }
            }
        }

        for (list<DbName>::iterator itn = pos->second.names.begin(); itn != pos->second.names.end(); ++itn)
        {
            if (itn->name == name && itn->declared)
            {
                if (scope.empty() || pos->second.name == scopeOnly)
                {
                    if (isInFileScopeName(itn, pos, currFileName, currPos))
                    {
                        // requested name is a type internal name
                        helpLink        = pos->second.helpLink;
                        fileNameDecl    = pos->second.fileName;
                        locationNumDecl = (pos->second.locationStart == -1) ? pos->second.locationNum : pos->second.locationStart;

                        ComposeToolipForEnum(toolTip, name, pos->second.name, pos->second.scope);
                        return;
                    }
                }
            }
        }
    }

    // If we are here, we have not found element. Try to find in the base class recursively.
    ParseScope(scope, namesp, name);
    ParseTemplate(name);
    for (std::multimap<std::string, DbType>::iterator pos = dbTypes.lower_bound(name); pos != dbTypes.upper_bound(name); ++pos)
    {
        if (!pos->second.implements.empty())
        {
            string implementsName(pos->second.implements);
            GetNameType(pos->second.implements, pos->second.scope, implementsName);

            GetNameInfoImpl(requestName, implementsName, currFileName, currPos, currLocalLevel, fileNameDecl, locationNumDecl, fileNameDef, locationNumDef, helpLink, toolTip, dbTypes);
        }
    }
}

void stgcore::LSP::GpDbManagerImpl::ComposeToolipScope(const string& name, const string& scope, string& fullName)
{
    // Compose full path
    fullName = scope;
    if (!scope.empty() && scope != "::" && name != "::")
        fullName += "::";
    fullName += name;

    // Trim namespace name
    size_t idx = fullName.find("::");
    if (idx != string::npos)
    {
        string namespaceName(fullName.substr(0, idx));
        if (idx == 0 || m_namespaces.find(namespaceName) != m_namespaces.end())
            if (fullName.length() > idx + 2)
                fullName = fullName.substr(idx + 2);
    }
}

void stgcore::LSP::GpDbManagerImpl::ComposeToolipForType(std::string& toolTip, const std::string& name, const std::string& scope, std::string& implements, unsigned int dbTypeInfo)
{
    unsigned int bmType = GET_TYPE(dbTypeInfo);
    if (bmType & TYPE_CLASS)
        toolTip = "class ";
    else if (bmType & TYPE_ENUM)
        toolTip = "enum ";
    else if (bmType & TYPE_STRUCT)
        toolTip = "struct ";
    else if (bmType & TYPE_UNION)
        toolTip = "union ";
    else if (bmType & TYPE_TYPEDEF)
        toolTip = "typedef ";
    else if (bmType & TYPE_DEFINE)
        toolTip = "#define ";
    else if (bmType & TYPE_NAMESPACE)
        toolTip = "namespace ";
    else
        toolTip = "type ";

    string fullScope;
    ComposeToolipScope(name, scope, fullScope);
    toolTip += fullScope;
    if (!implements.empty() && !(bmType & TYPE_NAMESPACE))
    {
        string delim(" : ");
        if ((bmType & TYPE_TYPEDEF) || (bmType & TYPE_DEFINE))
            delim = " ";

        string implementsNameFull(implements), implementsNameTooltip;
        GetNameType(implements, scope, implementsNameFull);
        if (implementsNameFull.find(implements) == string::npos) // something lost in GetNameType()
            implementsNameFull = implements;
        ComposeToolipScope(implementsNameFull, "", implementsNameTooltip);
        if (!(bmType & TYPE_TYPEDEF))
        {
            toolTip += delim;
            toolTip += implementsNameTooltip;
        }
        else
        {
            implementsNameTooltip += delim;
            toolTip.insert(strlen("typedef "), implementsNameTooltip);
        }
    }
}

void stgcore::LSP::GpDbManagerImpl::ComposeToolipForFunction(std::string& toolTip, const std::string& name, const std::string& scope)
{
    toolTip = "";

    string fullScope;
    ComposeToolipScope(name, scope, fullScope);

    list<FuncDesc> funcLst;
    m_usePrivate = true;
    GetTypeFunctionList(scope, "", name, funcLst);
    m_usePrivate = false;

    for (list<FuncDesc>::iterator itfl = funcLst.begin(); itfl != funcLst.end(); ++itfl)
    {
        if (!toolTip.empty())
            toolTip += "\r\r";
        toolTip += itfl->retval;
        toolTip += " ";
        toolTip += fullScope;
        toolTip += "(";
        for (list<string>::iterator itfpl = itfl->params.begin(); itfpl != itfl->params.end(); ++itfpl)
        {
            if (itfpl != itfl->params.begin())
                toolTip += ", ";
            toolTip += *itfpl;
        }
        toolTip += ")";
    }
}

void stgcore::LSP::GpDbManagerImpl::ComposeToolipForVariable(std::string& toolTip, const std::string& name, const std::string& scope, std::string& typeInfo)
{
    string varType(typeInfo); // initialize for standard types
    GetNameType(typeInfo, scope, varType);
    if (varType.find(typeInfo) == string::npos) // something lost in GetNameType()
        varType = typeInfo;
    ComposeToolipScope(varType, "", toolTip);
    toolTip += " ";
    ComposeToolipScope(name, scope, varType);
    toolTip += varType;
}

void stgcore::LSP::GpDbManagerImpl::ComposeToolipForEnum(std::string& toolTip, const std::string& name, const std::string& enumName, const std::string& scope)
{
    string enumType(enumName);
    ComposeToolipScope(enumName, scope, enumType);
    toolTip = "enum ";
    toolTip += enumType;
    toolTip += "::";
    toolTip += name;
}

void stgcore::LSP::GpDbManagerImpl::ParseScope(const string& fullName, string& namesp, string& name)
{
    if (fullName == "::")
    {
        namesp = "";
        name   = "::";
        return;
    }

    size_t idx = fullName.rfind("::");
    if (idx != string::npos)
    {
        name   = fullName.substr(idx + 2);
        namesp = fullName.substr(0, idx);
    }
    else
    {
        name   = fullName;
        namesp = "";
    }
}

std::string stgcore::LSP::GpDbManagerImpl::ParseTemplate(std::string& name)
{
    size_t idxs = name.find("<");
    size_t idxe = name.rfind(">");
    string templename;
    if (idxs != string::npos && idxe != string::npos)
    {
        templename = name.substr(idxs + 1, idxe - idxs - 1);
        name       = name.substr(0, idxs);

        if (templename[0] == ' ')
            templename.erase(0, 1);

        if (templename[templename.size() - 1] == ' ')
            templename.erase(templename.size() - 1, 1);
    }

    return templename;
}

void stgcore::LSP::GpDbManagerImpl::ParseArray(std::string& name)
{
    size_t idxs = name.find("[");
    if (idxs != string::npos)
    {
        name = name.substr(0, idxs);
    }
}

void stgcore::LSP::GpDbManagerImpl::ParseImplements(std::string& name, INHERITANCE_ACCESS& access)
{
    size_t idxs = name.find("public");
    if (idxs != string::npos)
    {
        name   = name.substr(idxs + strlen("public") + 1);
        access = INHERITANCE_PUBLIC;
    }
    else if ((idxs = name.find("private")) != string::npos)
    {
        name   = name.substr(idxs + strlen("private") + 1);
        access = INHERITANCE_PRIVATE;
    }
    else if ((idxs = name.find("protected")) != string::npos)
    {
        name   = name.substr(idxs + strlen("protected") + 1);
        access = INHERITANCE_PROTECTED;
    }
}

bool stgcore::LSP::GpDbManagerImpl::SplitList(const std::string& str, std::list<std::string>& lst, const std::string& delim)
{
    if (str.empty())
    {
        lst.clear();
        return false;
    }

    size_t idxs = 0;
    size_t idxe = 0;
    do
    {
        idxe        = str.find(delim, idxs);
        string item = str.substr(idxs, idxe - idxs);
        lst.push_back(item);
        idxs = idxe + 1;
    } while (string::npos != idxe);

    return true;
}


void stgcore::LSP::GpDbManagerImpl::AddType(const std::string& name,
                                            const std::string& scope,
                                            const std::string& implements, // Base class for classes or actual type for typedefs, defines
                                            const std::string& fileName,
                                            int                filePos,
                                            int                startPos,
                                            int                endPos,
                                            TYPE_KIND          typeKind)
{
    if (name.empty())
        return;

    string fullScope(scope);
    GetNameTypeImpl(scope, "", fullScope, 0, m_dbTypesParsed);

    std::multimap<std::string, DbType>::iterator pos = m_dbTypesParsed.find(name);
    if (pos == m_dbTypesParsed.end())
    {
        DbType type;
        type.name          = name;
        type.fileName      = fileName;
        type.locationNum   = filePos;
        type.locationStart = startPos;
        type.locationEnd   = endPos;
        type.scope         = fullScope;
        type.implements    = implements;
        if (typeKind >= TYPE_NONE && typeKind < TYPE_LAST)
            SET_TYPE(type.dbTypeInfo, type_mask[typeKind]);
        if (type.fileName.empty())
            type.declared = false;

        m_dbTypesParsed.insert(make_pair(name, type));

        string scopeScope, scopeName;
        ParseScope(fullScope, scopeScope, scopeName);
        AddType(scopeName, scopeScope, "", "", 0); // recursively add scope class

        std::multimap<std::string, DbType>::iterator posp;
        for (posp = m_dbTypesParsed.lower_bound(scopeName); posp != m_dbTypesParsed.upper_bound(scopeName); ++posp)
        {
            posp->second.names.push_back(type);
        }
    }
    else
    {
        if (!fileName.empty())
        {
            pos->second.declared      = true;
            pos->second.fileName      = fileName;
            pos->second.locationNum   = filePos;
            pos->second.locationStart = startPos;
            pos->second.locationEnd   = endPos;
        }
        if (!scope.empty())
            pos->second.scope = fullScope;
        if (!implements.empty())
            pos->second.implements = implements;
        if (typeKind != TYPE_NONE) // this case special
            if (typeKind >= TYPE_NONE && typeKind < TYPE_LAST)
                SET_TYPE(pos->second.dbTypeInfo, type_mask[typeKind]);

        string scopeScope, scopeName;
        ParseScope(fullScope, scopeScope, scopeName);
        AddType(scopeName, scopeScope, "", "", 0); // recursively add scope class

        std::multimap<std::string, DbType>::iterator posp;
        for (posp = m_dbTypesParsed.lower_bound(scopeName); posp != m_dbTypesParsed.upper_bound(scopeName); ++posp)
        {
            posp->second.names.push_back(pos->second);
        }
    }
}

void stgcore::LSP::GpDbManagerImpl::AddFunction(const std::string& retval,
                                                const std::string& name,
                                                const std::string& params,
                                                INHERITANCE_ACCESS access,
                                                const std::string& scope,
                                                const std::string& fileName,
                                                int                filePos,
                                                int                startPos,
                                                int                endPos,
                                                POSITION_KIND      posKind)
{
    string fullScope(scope);
    GetNameTypeImpl(scope, "", fullScope, 0, m_dbTypesParsed);

    DbFunc func;
    func.name   = name;
    func.params = params;
    ConvertParameters2Stamp(params, func.paramsStumped);

    string namesp, scopeType;
    ParseScope(fullScope, namesp, scopeType);
    string templname = ParseTemplate(scopeType);

    AddType(scopeType, "", "", "", 0);

    std::multimap<std::string, DbType>::iterator pos;
    for (pos = m_dbTypesParsed.lower_bound(scopeType); pos != m_dbTypesParsed.upper_bound(scopeType); ++pos)
    {
        // if(!namesp.empty() && namesp!=pos->second.scope)
        if (!namesp.empty() && (pos->second.scope.find(namesp) == std::string::npos))
            continue;

        std::list<DbFunc>::iterator itf = std::find(pos->second.funcs.begin(), pos->second.funcs.end(), func);
        if (itf == pos->second.funcs.end())
        {
            if (posKind == POSITION_DECLARATION)
            {
                func.declared      = true;
                func.fileName      = fileName;
                func.locationNum   = filePos;
                func.locationStart = startPos;
                func.locationEnd   = endPos;
            }
            else if (posKind == POSITION_DEFINITION)
            {
                func.fileNameDefinition      = fileName;
                func.locationNumDefinition   = filePos;
                func.locationStartDefinition = startPos;
                func.locationEndDefinition   = endPos;
            }
            func.retval = retval;
            if (access >= INHERITANCE_NONE && access < INHERITANCE_LAST)
                SET_ACCESS(func.dbTypeInfo, access_mask[access]);

            pos->second.funcs.push_back(func);
        }
        else
        {
            if (posKind == POSITION_DECLARATION)
            {
                itf->declared      = true;
                itf->fileName      = fileName;
                itf->locationNum   = filePos;
                itf->locationStart = startPos;
                itf->locationEnd   = endPos;
            }
            else if (posKind == POSITION_DEFINITION)
            {
                itf->fileNameDefinition      = fileName;
                itf->locationNumDefinition   = filePos;
                itf->locationStartDefinition = startPos;
                itf->locationEndDefinition   = endPos;
                itf->params                  = params;
            }
            itf->retval = retval;
            if (access >= INHERITANCE_NONE && access < INHERITANCE_LAST)
                SET_ACCESS(itf->dbTypeInfo, access_mask[access]);
        }
    }
}

void stgcore::LSP::GpDbManagerImpl::AddVariable(const std::string& fullType,
                                                const std::string& pureType,
                                                const std::string& name,
                                                INHERITANCE_ACCESS access,
                                                const std::string& scope,
                                                const std::string& fileName,
                                                int                filePos,
                                                int                startPos,
                                                int                endPos,
                                                POSITION_KIND      posType)
{
    string fullScope(scope);
    GetNameTypeImpl(scope, "", fullScope, 0, m_dbTypesParsed);

    DbVar var;
    var.name         = name;
    var.typeInfo     = pureType;
    var.typeInfoFull = fullType;

    string namesp, scopeType;
    ParseScope(fullScope, namesp, scopeType);
    string templname = ParseTemplate(scopeType);

    AddType(scopeType, "", "", "", 0);

    std::multimap<std::string, DbType>::iterator pos;
    for (pos = m_dbTypesParsed.lower_bound(scopeType); pos != m_dbTypesParsed.upper_bound(scopeType); ++pos)
    {
        // if(!namesp.empty() && namesp!=pos->second.scope)
        if (!namesp.empty() && (pos->second.scope.find(namesp) == std::string::npos))
            continue;

        std::list<DbVar>::iterator itv = std::find(pos->second.vars.begin(), pos->second.vars.end(), var);
        if (itv == pos->second.vars.end())
        {
            if (posType == POSITION_DECLARATION)
            {
                var.declared      = true;
                var.fileName      = fileName;
                var.locationNum   = filePos;
                var.locationStart = startPos;
                var.locationEnd   = endPos;
            }
            else if (posType == POSITION_DEFINITION)
            {
                var.fileNameDefinition      = fileName;
                var.locationNumDefinition   = filePos;
                var.locationStartDefinition = startPos;
                var.locationEndDefinition   = endPos;
            }
            var.scope = fullScope;
            if (access >= INHERITANCE_NONE && access < INHERITANCE_LAST)
                SET_ACCESS(var.dbTypeInfo, access_mask[access]);

            pos->second.vars.push_back(var);
        }
        else
        {
            if (posType == POSITION_DECLARATION)
            {
                itv->declared      = true;
                itv->fileName      = fileName;
                itv->locationNum   = filePos;
                itv->locationStart = startPos;
                itv->locationEnd   = endPos;
            }
            else if (posType == POSITION_DEFINITION)
            {
                itv->fileNameDefinition      = fileName;
                itv->locationNumDefinition   = filePos;
                itv->locationStartDefinition = startPos;
                itv->locationEndDefinition   = endPos;
            }
            itv->scope = fullScope;
            if (access >= INHERITANCE_NONE && access < INHERITANCE_LAST)
                SET_ACCESS(itv->dbTypeInfo, access_mask[access]);
        }
    }
}

void stgcore::LSP::GpDbManagerImpl::AddVariableLocal(const std::string& fullType,
                                                     const std::string& pureType,
                                                     const std::string& name,
                                                     char               localLevel,
                                                     const std::string& fileName,
                                                     int                filePos,
                                                     int                startPos,
                                                     int                endPos)
{

    std::multimap<std::string, DbType>::iterator pos;
    for (pos = m_dbTypesLocal.lower_bound("::"); pos != m_dbTypesLocal.upper_bound("::"); ++pos)
    {
        DbVar var;
        var.name          = name;
        var.typeInfo      = pureType;
        var.typeInfoFull  = fullType;
        var.declared      = true;
        var.fileName      = fileName;
        var.locationNum   = filePos;
        var.locationStart = startPos;
        var.locationEnd   = endPos;
        var.localLevel    = localLevel;
        var.scope         = "::";

        pos->second.vars.push_back(var);
    }
}

void stgcore::LSP::GpDbManagerImpl::AddEnum(const std::string&            name,
                                            const std::list<std::string>& enumerators,
                                            const std::string&            scope,
                                            const std::string&            fileName,
                                            int                           filePos,
                                            int                           startPos,
                                            int                           endPos)
{
    string fullScope(scope);
    GetNameTypeImpl(scope, "", fullScope, 0, m_dbTypesParsed);

    DbType type;
    type.name          = name;
    type.fileName      = fileName;
    type.locationNum   = filePos;
    type.locationStart = startPos;
    type.locationEnd   = endPos;
    type.scope         = fullScope;
    SET_TYPE(type.dbTypeInfo, TYPE_ENUM);

    DbName enumerator;
    SET_TYPE(enumerator.dbTypeInfo, TYPE_ENUMERATOR);
    std::list<std::string>::const_iterator it;
    for (it = enumerators.begin(); it != enumerators.end(); ++it)
    {
        enumerator.name = *it;
        type.names.push_back(enumerator);
    }

    std::multimap<std::string, DbType>::iterator pos = m_dbTypesParsed.find(name);
    if (pos == m_dbTypesParsed.end())
    {
        m_dbTypesParsed.insert(make_pair(name, type));

        string scopeScope, scopeName;
        ParseScope(fullScope, scopeScope, scopeName);
        AddType(scopeName, scopeScope, "", "", 0); // recursively add scope class

        std::multimap<std::string, DbType>::iterator pos;
        for (pos = m_dbTypesParsed.lower_bound(scopeName); pos != m_dbTypesParsed.upper_bound(scopeName); ++pos)
        {
            pos->second.names.push_back(type);
        }
    }
    else
    {
        pos->second = type;

        string scopeScope, scopeName;
        ParseScope(fullScope, scopeScope, scopeName);
        AddType(scopeName, scopeScope, "", "", 0); // recursively add scope class

        std::multimap<std::string, DbType>::iterator pos;
        for (pos = m_dbTypesParsed.lower_bound(scopeName); pos != m_dbTypesParsed.upper_bound(scopeName); ++pos)
        {
            pos->second.names.push_back(type);
        }
    }
}

void stgcore::LSP::GpDbManagerImpl::AddUsingNamespace(std::string namespaceName, int pos)
{
    m_allUsingNamespaceMap.insert(make_pair(pos, namespaceName));
}

void stgcore::LSP::GpDbManagerImpl::RemoveDynamicDb(bool onlyDeclarations, const std::string& fileName, int removeStartPos)
{
    m_allUsingNamespaceMap.clear();
    m_processedUsingNamespacesList.clear();


    /*if(fileName.empty())
      {
      m_dbTypesParsed.clear();
      return;
      }*/

    std::multimap<std::string, DbType>::iterator pos;
    for (pos = m_dbTypesParsed.begin(); pos != m_dbTypesParsed.end();)
    {
        if ((fileName.empty() || pos->second.fileName == fileName) && pos->second.locationNum >= removeStartPos)
        {
            //m_dbTypesParsed.erase(pos++);
            pos->second.declared = false;
        }
        //else
        {
            for (list<DbFunc>::iterator itf = pos->second.funcs.begin(); itf != pos->second.funcs.end();)
            {
                if ((fileName.empty() || itf->fileName == fileName) && itf->locationNum >= removeStartPos)
                {
                    if (itf->fileNameDefinition == "") // no definition
                    {
                        itf = pos->second.funcs.erase(itf);
                        continue;
                    }
                    else
                    {
                        itf->declared    = false;
                        itf->fileName    = "";
                        itf->locationNum = 0;
                    }
                }

                if (!onlyDeclarations && (fileName.empty() || itf->fileNameDefinition == fileName) && itf->locationNumDefinition >= removeStartPos)
                {
                    if (itf->fileName == "") // no declaration
                    {
                        itf = pos->second.funcs.erase(itf);
                        continue;
                    }
                    else
                    {
                        itf->fileNameDefinition    = "";
                        itf->locationNumDefinition = 0;
                    }
                }

                ++itf;
            }
            for (list<DbVar>::iterator itv = pos->second.vars.begin(); itv != pos->second.vars.end();)
            {
                if ((fileName.empty() || itv->fileName == fileName) && itv->locationNum >= removeStartPos)
                    itv = pos->second.vars.erase(itv);
                else
                    ++itv;
            }
            for (list<DbName>::iterator itn = pos->second.names.begin(); itn != pos->second.names.end();)
            {
                if ((fileName.empty() || itn->fileName == fileName) && itn->locationNum >= removeStartPos)
                {
                    if (!onlyDeclarations)
                    {
                        itn = pos->second.names.erase(itn);
                    }
                    else
                    {
                        itn->declared = false;
                        ++itn;
                    }
                }
                else
                    ++itn;
            }

            ++pos;
        }
    }
}

void stgcore::LSP::GpDbManagerImpl::RemoveLocalDb()
{
    m_dbTypesLocal.clear();

    DbType type;
    type.name = "::";
    SET_TYPE(type.dbTypeInfo, TYPE_NAMESPACE);
    m_dbTypesLocal.insert(make_pair("::", type));
    m_namespaces.insert("::");
}

// Converts input parameter to stamp suitable for comparision for overloading
// Removes parameter names, default values, additional whitespaces
void stgcore::LSP::GpDbManagerImpl::ConvertParameters2Stamp(const std::string& input, std::string& output)
{
    size_t size = input.size();
    output.clear();
    output.reserve(size);

    bool   inType  = false;
    bool   gotType = false;
    size_t idx     = 0;
    while (idx < size)
    {
        char idxChar = input[idx];
        if (isspace(idxChar))
        {
            if (inType)
            {
                inType  = false;
                gotType = true;
            }
        }
        else if ('c' == idxChar)
        {
            if (input.substr(idx, 5) == "const")
            {
                idx += 4;
                output += "const ";
            }
        }
        else if ('*' == idxChar)
        {
            output += "* ";
        }
        else if ('&' == idxChar)
        {
            output += "& ";
        }
        else if ('|' == idxChar)
        {
            output += "| ";
            inType  = false;
            gotType = false;
        }
        else
        {
            if (!gotType)
            {
                inType = true;
                output += idxChar;
            }
        }

        idx++;
    }
}

void stgcore::LSP::GpDbManagerImpl::GetGccVersionDirs()
{
    string cmd("echo | gcc4 -v -x c++ -E - > /dev/null");
    string errLog;
    RunCmdGetErrLog(cmd, errLog);

    list<string> lst;
    if (SplitList(errLog, lst, "\n"))
    {
        for (list<string>::iterator it = lst.begin(); it != lst.end(); ++it)
        {
            string dir(*it);

            if (dir[0] == ' ')
                dir.erase(0, 1); // erase space at start

            dir += "/";

            struct stat st;
            if (stat(dir.c_str(), &st) == 0) // Dir exists
            {
                m_includeDirList.insert(dir); // list of dirs to look for include
            }
        }
    }
}

void stgcore::LSP::GpDbManagerImpl::RunCmdGetErrLog(const std::string& cmd, std::string& errLog)
{
#ifndef _WINDOWS
    int  stderr_backup, pipefd[2];
    char buf[4096];

    if (pipe(pipefd) == -1)
        return;

    if ((stderr_backup = dup(STDERR_FILENO)) == -1)
        return;

    if (dup2(pipefd[1], STDERR_FILENO) == -1)
        return;

    system(cmd.c_str());

    int size = read(pipefd[0], buf, sizeof(buf) - 1);
    if (size < 0)
        return;

    buf[size] = 0;
    errLog    = buf;

    close(pipefd[0]);
    close(pipefd[1]);

    if (dup2(stderr_backup, STDERR_FILENO) == -1)
        return;
#endif
}

void stgcore::LSP::GpDbManagerImpl::GetFileInDbLoadPath(const std::string& fileName, std::string& fullName)
{
    std::set<std::string>::iterator it;
    for (it = m_includeDirList.begin(); it != m_includeDirList.end(); ++it)
    {
        string name(*it);
        name += fileName;
        struct stat st;
        if (stat(name.c_str(), &st) == 0) // File exists
        {
            fullName = name;
            break;
        }
    }
}

bool stgcore::LSP::GpDbManagerImpl::OpenWebDocument(const std::string& name, const std::string& container, const std::string& file)
{
    if (name.empty())
        return false;

    // remove trailing ::
    std::string scope = container;
    if (!scope.empty() && scope.rfind("::") == scope.size() - 2)
        scope.erase(scope.size() - 2);

    std::string fileNameDecl;
    int         lineNumDecl = -1;
    int         posDecl     = -1;
    std::string fileNameDef;
    int         lineNumDef = -1;
    int         posDef     = -1;
    std::string helpLink;
    std::string toolTip;
    bool        inStaticDb = false;
    bool        shift      = false;

    string strNameScopeFull;
    GetNameType(scope, "", strNameScopeFull);

    GetNameInfo(name,
                strNameScopeFull,
                file,
                0, // object is valid after end+1 ?
                0, // chPosLevel ?
                fileNameDecl,
                lineNumDecl,
                posDecl,
                fileNameDef,
                lineNumDef,
                posDef,
                helpLink,
                toolTip,
                inStaticDb,
                shift);
    if (inStaticDb && !helpLink.empty())
    {
        return RunHelpViewer(helpLink);
    }
    return false;
}

namespace {
    bool isLinkValid(const std::string& helpLink)
    {
        string fileNameOnly(helpLink);

        size_t idx = helpLink.find("#");
        if (idx != string::npos)
            fileNameOnly = helpLink.substr(0, idx);

        return wxFileName::FileExists(fileNameOnly);
    }

    bool RunHelpViewerFirefox(const std::string& helpLink)
    {
        if (helpLink.empty())
            return false;

        string cmd("firefox -new-tab ");
        cmd += "file://";
        cmd += helpLink;
        cmd += " &";
        system(cmd.c_str());

        return true;
    }
}

bool stgcore::LSP::GpDbManagerImpl::RunHelpViewer(const std::string& helpLink)
{
    string fullLink;
    bool   found = true;

    // Try in Unison help dir
    char* targetName = getenv("TARGET_NAME");
    if (targetName)
    {
        fullLink = "/opt/ltx/releases/";
        fullLink += targetName;
        fullLink += "/common/unison_doc/UnisonAPI/html/";
        fullLink += helpLink;
    }

    if (!isLinkValid(fullLink)) // If not valid, try in AppLib help dirs
    {
        found = false;

        // try in AppLib help dirs
        for (auto& helpPath : appLibHelpPaths)
        {
            if (appLibIncludePaths.count(helpPath.first) == 0) // not in the include paths
                continue;

            for (auto& path : helpPath.second)
            {
                fullLink = path + "/" + helpLink;
                if (isLinkValid(fullLink))
                {
                    found = true;
                    break;
                }
            }
            if (found)
                break;
        }

        if (!found) // try in AppLib include dirs
        {
            for (auto& incPath : appLibIncludePaths)
            {
                fullLink = incPath + "/" + helpLink;
                if (isLinkValid(fullLink))
                {
                    found = true;
                    break;
                }
            }
        }
    }

    if (!found)
        return false;

    return RunHelpViewerFirefox(fullLink);
}

// TODO: what to do when new applib is added/deleted?
void stgcore::LSP::GpDbManagerImpl::BuildAppLibIncludePaths()
{
    appLibIncludePaths.clear();

    std::vector<BaseSymbol*> appLibs = EV_GetObjectPtrVector(EV_APPL_LIB);
    for (auto symb : appLibs)
    {
        if (!symb)
            continue;

        // Add plugin paths
        std::vector<std::string> pluginPaths = UTL::Plugin::GetRequiredGenericPluginPaths();
        for (auto pluginPath : pluginPaths)
        {
            boost::system::error_code accessErr; // likely permissions disallowing us access
            bool pathExists = bfs::exists(pluginPath, accessErr);
            if (!pathExists || accessErr)
                continue;
            appLibIncludePaths.insert(pluginPath);
        }

        // Add user application library paths
        UTL_ApplicationLibrary* applib = static_cast<UTL_ApplicationLibrary*>(symb);
        unsigned                num    = applib->getNumIncludePaths();
        for (int idx = 0; idx < num; ++idx)
        {
            boost::system::error_code accessErr; // likely permissions disallowing us access
            std::string path = (const char*)applib->getIncludePathFullname(idx);
            bool pathExists = bfs::exists(path, accessErr);
            if (!pathExists || accessErr)
                continue;

            appLibIncludePaths.insert(path);
        }

        // Search paths for gpdb files
        for (auto path : appLibIncludePaths)
        {
            boost::system::error_code accessErr; // likely permissions disallowing us access
            if (appLibProcessedPaths.count(path) > 0) // already processed
                continue;
            appLibProcessedPaths.insert(path);

            if (path.find("/vobs") == 0)
                continue;

            bool pathExists = bfs::exists(path + "/.gpdb_search_exclude", accessErr);
            if (pathExists)
                continue;

            pathExists = bfs::exists(path + "/.gpdb_search_exclude_subdirs", accessErr);
            if (pathExists) // no recursion into subdirs
            {
                bfs::directory_iterator endIter;
                for (bfs::directory_iterator itr(path, accessErr); itr != endIter; itr.increment(accessErr))
                {
                    if (accessErr || itr->path().extension() != ".gpdb")
                        continue;

                    bfs::file_status status = itr->status(accessErr);
                    if (!accessErr)
                        LoadUserFile(status, itr->path(), path);
                }
            }
            else
            {
                bfs::recursive_directory_iterator endItr;
                for (bfs::recursive_directory_iterator itr(path, accessErr); itr != endItr; itr.increment(accessErr))
                {
                    if (accessErr || itr->path().extension() != ".gpdb")
                        continue;
                    bfs::file_status status = itr->status(accessErr);
                    if (!accessErr)
                        LoadUserFile(status, itr->path(), path);
                }
            }
        }
    }
}

void stgcore::LSP::GpDbManagerImpl::LoadUserFile(const bfs::file_status& status, bfs::path file, const std::string& path)
{
    if (!bfs::is_regular_file(status) || file.extension() != ".gpdb")
        return;
    // :TODO: Remove after fixing this in Bronze LSP/GP refactor to deal with encrypted GPDB files
    if (stgcore::Encryption::IsEncryptedFile(file.string()))
        return;

    auto& helpPaths = appLibHelpPaths[path]; // add path
    LoadUserDatabase(file.string().c_str());

    std::string strHelpPath;
    headerGetHelpPath(strHelpPath);
    if (!strHelpPath.empty())
        helpPaths.insert(strHelpPath);
}
