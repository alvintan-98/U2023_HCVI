//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2011 by LTX-Credence.                                               //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module : Guided Programming module for TestTool
// Created: 07 28 2011
// Description:
//             
//
// History:
//            2011/07/28  vsaghate Created.
//
//////////////////////////////////////////////////////////////////////////////////////
#ifndef GP_DB_MANAGER_IMPL
#define GP_DB_MANAGER_IMPL

#include "GpDbManager.h"

#include <vector>
#include <string>
#include <map>
#include <set>
#include <fstream>


class GpDbManagerImpl : public GpDbManager {
public:
    GpDbManagerImpl(GpInterface *interf);
    ~GpDbManagerImpl();

    virtual bool CheckNameType(const std::string& requestName, const std::string& nameType);
    virtual void GetNameType(const std::string& requestName, const std::string& scope, std::string& nameType, char currLocalLevel = 0);
    virtual void GetNameInfo(const std::string& requestName, const std::string& scope, const std::string currFileName, int currPos, char currLocalLevel, std::string& fileNameDecl, int& lineNumDecl, int& posDecl, std::string& fileNameDef, int& lineNumDef, int& posDef, std::string& helpLink, std::string& toolTip, bool& inStaticDb, bool& shift);
    virtual void GetTypeSelectionList(const std::string& requestType, const std::string& scope, std::set<GPListElem>& selLst, bool onlyEnum = false, const std::string currFileName = "", int currPos = -1 );
    virtual void GetTypeFunctionList(const std::string& requestType, const std::string& scope, const std::string& requestFunc, std::list<FuncDesc>& funcLst, const std::string currFileName = "", int currPos = -1 );

    virtual void AddType( const std::string& name,
                          const std::string& scope,
                          const std::string& implements = "", // Base class for classes or actual type for typedefs, defines
                          const std::string& fileName = "",
                          int filePos = -1,
                          int startPos = -1,
                          int endPos = -1,
                          TYPE_KIND typeKind = TYPE_NONE ); 
    virtual void AddFunction( const std::string& retval,
                              const std::string& name,  
                              const std::string& params,
                              INHERITANCE_ACCESS access = INHERITANCE_NONE,
                              const std::string& scope = "::",
                              const std::string& fileName = "", 
                              int filePos = -1,
                              int startPos = -1,
                              int endPos = -1,
                              POSITION_KIND posKind = POSITION_NONE );
    virtual void AddVariable( const std::string& fullType,
                              const std::string& pureType, 
                              const std::string& name, 
                              INHERITANCE_ACCESS access = INHERITANCE_NONE,
                              const std::string& scope = "::",
                              const std::string& fileName = "", 
                              int filePos = -1, 
                              int startPos = -1,
                              int endPos = -1,
                              POSITION_KIND posKind = POSITION_NONE );
    virtual void AddVariableLocal( const std::string& fullType,
                                   const std::string& pureType, 
                                   const std::string& name, 
                                   char localLevel,
                                   const std::string& fileName = "", 
                                   int filePos = -1, 
                                   int startPos = -1,
                                   int endPos = -1 );
    virtual void AddEnum( const std::string& name, 
                          const std::list<std::string>& enumerators,
                          const std::string& scope = "::",
                          const std::string& fileName = "", 
                          int filePos = -1,
                          int startPos = -1,
                          int endPos = -1 );
    virtual void AddUsingNamespace( std::string namespaceName, int pos = -1 );
    virtual void RemoveDynamicDb( bool onlyDeclarations, const std::string& fileName = "", int removeStartPos = 0 );
    virtual void RemoveLocalDb();

    void GetFileInDbLoadPath(const std::string &fileName, std::string &fullName);

    bool LoadUserDatabase(const char* pathname);

protected:
    void ReloadStaticGpDatabase();
    void ParseScope(const std::string& fullName, std::string& namesp, std::string& name);
    std::string ParseTemplate(std::string& name );
    void ParseArray( std::string& name );
    void ParseImplements( std::string& name, INHERITANCE_ACCESS& access );
    bool SplitList(const std::string& str, std::list<std::string>& lst, const std::string &delim = "|");
    void ConvertParameters2Stamp(const std::string& input, std::string& output);

private:
    std::set<std::string> m_namespaces;
    std::set<std::string> m_gpdbFileListLoaded;// list of gpdb files, which are already loaded

protected:
    struct DbName
    {// for namespaces (in other namespaces), enumerations, enumerators, typedefs, #defines
        bool declared;// If set to false in dynamic DB, this item should not appear in DB search results, but need to keep definitions for later
        unsigned int dbTypeInfo;
        std::string name;
        std::string helpLink;
        std::string fileName;
        int locationNum; // it is line number for doxygen generated static DB, but it is position in the file for dynamic DB
        int locationStart;// starts position (for dynamic DB only)
        int locationEnd;// end position (for dynamic DB only)
        DbName(): declared(true), dbTypeInfo(0), locationNum(-1), locationStart(-1), locationEnd(-1) {}
    };

    struct DbFunc: public DbName
    {
        std::string retval;
        std::string params;
        std::string paramsStumped;// params normalized stump for overload comparision
        std::string prompt;
        std::string parprompts;
        std::string fileNameDefinition;
        int locationNumDefinition; // it is line number for doxygen generated static DB, but it is position in the file for dynamic DB
        int locationStartDefinition;// starts position (for dynamic DB only)
        int locationEndDefinition;// end position (for dynamic DB only)
        DbFunc(): locationNumDefinition(-1), locationStartDefinition(-1), locationEndDefinition(-1) {}
        bool operator==(const DbFunc& other)
        {
            return this->name == other.name && this->paramsStumped == other.paramsStumped;
        }
    };

    struct DbVar: public DbName
    {
        std::string scope;
        std::string typeInfo;
        std::string typeInfoFull;
        std::string fileNameDefinition;
        int locationNumDefinition;
        int locationStartDefinition;// starts position (for dynamic DB only)
        int locationEndDefinition;// end position (for dynamic DB only)
        char localLevel; 
        DbVar(): locationNumDefinition(-1), locationStartDefinition(-1), locationEndDefinition(-1), localLevel(2) {} //use '2' as valid local level for all non local objects
        bool operator==(const DbVar& other)
        {
            return this->name == other.name && this->typeInfo == other.typeInfo;
        }
    };

    struct DbType: public DbName
    {
        std::string scope;
        std::string implements;
        std::list<DbFunc> funcs;
        std::list<DbVar> vars;
        std::list<DbName> names;// for Namespaces, enumerations, typedefs...
    };

    private:

    std::unique_ptr<std::istream> m_dbFile;
    std::string   m_gpdbPath;

    std::multimap<std::string, DbType> m_dbTypesLoaded; // Static database for Unison, C++ STD
    std::multimap<std::string, DbType> m_dbTypesUser; // Static database for AppLibs etc.
    std::multimap<std::string, DbType> m_dbTypesParsed; // Dynamic database, created runtime
    std::multimap<std::string, DbType> m_dbTypesLocal; // Dynamic database for local scope, deleted at scope change

    virtual bool CheckNameTypeImpl(const std::string& requestName, const std::string& nameType);
    virtual void GetNameTypeImpl(const std::string& requestName, const std::string& scope, std::string& nameType, char currLocalLevel = 0);
    virtual void GetNameInfoImpl(const std::string& requestName, const std::string& scope, const std::string currFileName, int currPos, char currLocalLevel, std::string& fileNameDecl, int& lineNumDecl, int& posDecl, std::string& fileNameDef, int& lineNumDef, int& posDef, std::string& helpLink, std::string& toolTip, bool& inStaticDb, bool &shift);
    virtual void GetTypeSelectionListImpl(const std::string& requestType, const std::string& scope, std::set<GPListElem>& selLst, bool onlyEnum = false, const std::string currFileName = "", int currPos = -1 );
    virtual void GetTypeFunctionListImpl(const std::string& requestType, const std::string& scope, const std::string& requestFunc, std::list<FuncDesc>& funcLst, const std::string currFileName = "", int currPos = -1 );

    bool CheckNameTypeImpl(const std::string& requestName, const std::string& nameType, std::multimap<std::string, DbType>& dbTypes);
    void GetNameTypeImpl(const std::string& requestName, const std::string& scope, std::string& nameType, char currLocalLevel, std::multimap<std::string, DbType>& dbTypes);
    void GetNameInfoImpl(const std::string& requestName, const std::string& scope, const std::string currFileName, int currPos, char currLocalLevel, std::string& fileNameDecl, int& locationNumDecl, std::string& fileNameDef, int& locationNumDef, std::string& helpLink, std::string& toolTip, std::multimap<std::string, DbType>& dbTypes);
    void GetTypeSelectionListImpl(const std::string& requestType, const std::string& scope, std::set<GPListElem>& selLst, bool onlyEnum, bool requestTypeIsScope, const std::string currFileName, int currPos, std::multimap<std::string, DbType>& dbTypes );
    void GetTypeFunctionListImpl(const std::string& requestType, const std::string& scope, const std::string& requestFunc, std::list<FuncDesc>& funcLst, bool requestTypeIsScope, const std::string currFileName, int currPos, std::multimap<std::string, DbType>& dbTypes );

    bool isInFileScopeType(std::multimap<std::string, DbType>::iterator type, const std::string &currFileName, int currPos);
    bool isInFileScopeFunc(std::list<DbFunc>::iterator itf, const std::string &currFileName, int currPos);
    bool isInFileScopeVar(std::list<DbVar>::iterator itv, const std::string &currFileName, int currPos);
    bool isInFileScopeName(std::list<DbName>::iterator itn, std::multimap<std::string, DbType>::iterator pos, const std::string &currFileName, int currPos);

    void ComposeToolipScope(const std::string& name, const std::string& scope, std::string& fullName);
    void ComposeToolipForType(std::string& toolTip, const std::string& name, const std::string& scope, std::string& implements, unsigned int dbTypeInfo);
    void ComposeToolipForFunction(std::string& toolTip, const std::string& name, const std::string& scope);
    void ComposeToolipForVariable(std::string& toolTip, const std::string& name, const std::string& scope, std::string& typeInfo);
    void ComposeToolipForEnum(std::string& toolTip, const std::string& name, const std::string& enumName, const std::string& scope);
    
    void GetGccVersionDirs();
    void RunCmdGetErrLog(const std::string &cmd, std::string &errLog);
    void AddUnisonFileName(std::string &fileName);
    
    bool LoadGpDatabase(const char* pathname);
    bool readDbRecord(DbType& type, bool bUserDB = false);
    bool readDbRecord(DbVar& var, bool bUserDB = false);
    bool readDbRecord(DbFunc& func, bool bUserDB = false);
    bool readDbString(std::string& str);
    bool readDbNum(unsigned int& num);
    bool readDbNum(int& num);
    template <class DbList>
    bool readDbList(DbList& lst, bool bUserDB = false);
    void InitializeProcessingUsingNamespacesList( int pos );
    template <class T>
    bool readDbMap(std::multimap<std::string, T>& dbLoaded, bool bUserDB = false);
    // gpdb header--------
    bool readHeader();
    std::string m_strHelpPath;
    void headerGetHelpPath(std::string &path);
    void SetOpenFileFactory(std::unique_ptr<GpOpenFileFactory> fileFactory);

    //--------------------

    friend bool GpDbManUnitTest();

    static const int m_cMaxGuardRecursive = 100;
    int m_currGuardRecursive;

    std::string m_customerDir;
	std::set<std::string> m_includeDirList;// list of dirs to look for include
    
    bool m_usePrivate;
    
    std::map<int, std::string> m_allUsingNamespaceMap;
    std::list<std::string> m_processedUsingNamespacesList;
    std::unique_ptr<GpOpenFileFactory> fileFactory;
};

#endif// GP_DB_MANAGER_IMPL
