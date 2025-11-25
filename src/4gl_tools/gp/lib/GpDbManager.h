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
#ifndef GP_DB_MANAGER
#define GP_DB_MANAGER

#include <string>
#include <set>
#include <list>
#include "GpSharedObjects.h"
#include <cctype>
#include <algorithm>

class GpInterface;

class GpDbManager{
public:
    virtual ~GpDbManager() {}

    virtual bool CheckNameType(const std::string& requestName, const std::string& nameType) = 0;
    virtual void GetNameType(const std::string& requestName, const std::string& scope, std::string& nameType, char currLocalLevel = 0) = 0;
    virtual void GetNameInfo(const std::string& requestName, const std::string& scope, const std::string currFileName, int currPos, char currLocalLevel, std::string& fileNameDecl, int& lineNumDecl, int& posDecl, std::string& fileNameDef, int& lineNumDef, int& posDef, std::string& helpLink, std::string& toolTip, bool& inStaticDb, bool& shift) = 0;
    virtual void GetTypeSelectionList(const std::string& requestType, const std::string& scope, std::set<GPListElem>& selLst, bool onlyEnum = false, const std::string currFileName = "", int currPos = -1 ) = 0;
    virtual void GetTypeFunctionList(const std::string& requestType, const std::string& scope, const std::string& requestFunc, std::list<FuncDesc>& funcLst, const std::string currFileName = "", int currPos = -1 ) = 0;

    enum INHERITANCE_ACCESS
    {
        INHERITANCE_NONE = 0, // if change order, update 'access_mask' in .cpp
        INHERITANCE_PUBLIC = 1,
        INHERITANCE_PROTECTED = 2,
        INHERITANCE_PRIVATE = 3,
        INHERITANCE_LAST = 4  // Keep this last
    };

    enum POSITION_KIND
    {
        POSITION_NONE = 0,
        POSITION_DECLARATION = 1,
        POSITION_DEFINITION = 2,
        POSITION_LAST = 3 // Keep this last
    };

    enum TYPE_KIND
    {
        TYPE_NONE = 0,// if change order, update 'type_mask' in .cpp
        TYPE_UNION = 1,
        TYPE_STRUCT = 2,
        TYPE_CLASS = 3,
        TYPE_DEFINE = 4,
        TYPE_TYPEDEF = 5,
        TYPE_ENUM = 6,
        TYPE_ENUMERATOR = 7,
        TYPE_NAMESPACE = 8,
        TYPE_LAST = 9 // Keep this last
    };

    virtual void AddType( const std::string& name,
                          const std::string& scope,
                          const std::string& implements = "", // Base class for classes or actual type for typedefs, defines
                          const std::string& fileName = "",
                          int filePos = -1,
                          int startPos = -1,
                          int endPos = -1,
                          TYPE_KIND typeKind = TYPE_NONE) = 0; 
    virtual void AddFunction( const std::string& retval,
                              const std::string& name,  
                              const std::string& params,
                              INHERITANCE_ACCESS access = INHERITANCE_NONE,
                              const std::string& scope = "::",
                              const std::string& fileName = "", 
                              int filePos = -1,
                              int startPos = -1,
                              int endPos = -1,
                              POSITION_KIND posKind = POSITION_NONE ) = 0;
    virtual void AddVariable( const std::string& fullType,
                              const std::string& pureType, 
                              const std::string& name, 
                              INHERITANCE_ACCESS access = INHERITANCE_NONE,
                              const std::string& scope = "::",
                              const std::string& fileName = "", 
                              int filePos = -1, 
                              int startPos = -1,
                              int endPos = -1,
                              POSITION_KIND posKind = POSITION_NONE ) = 0;
    virtual void AddVariableLocal( const std::string& fullType,
                                   const std::string& pureType, 
                                   const std::string& name, 
                                   char localLevel,
                                   const std::string& fileName = "", 
                                   int filePos = -1, 
                                   int startPos = -1,
                                   int endPos = -1 ) = 0;
    virtual void AddEnum( const std::string& name, 
                          const std::list<std::string>& enumerators,
                          const std::string& scope = "::",
                          const std::string& fileName = "", 
                          int filePos = -1,
                          int startPos = -1,
                          int endPos = -1 ) = 0;
    virtual void AddUsingNamespace( std::string namespaceName, int pos = -1 ) = 0;
    virtual void RemoveDynamicDb( bool onlyDeclarations, const std::string& fileName = "", int removeStartPos = 0 ) = 0;
    virtual void RemoveLocalDb() = 0;

    virtual void GetFileInDbLoadPath(const std::string &fileName, std::string &fullName) = 0;
    
    virtual bool LoadUserDatabase(const char* pathname) = 0;
    virtual void headerGetHelpPath(std::string &path) = 0;
    virtual void SetOpenFileFactory(std::unique_ptr<GpOpenFileFactory> fileFactory) = 0;
protected:
    GpInterface *m_interface;
};

#endif// GP_DB_MANAGER
