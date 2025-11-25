#ifndef __ITESTLIB_INTERFACE_H__
#define __ITESTLIB_INTERFACE_H__

#include "dcInterfaceDef.h"

class wxString;

#ifdef WIN32
    #define dcDllType          HMODULE
    #define dcLoadLibrary(H)   ::LoadLibrary(H)
    #define dcGetSymbol(H, F)  ((void*) ::GetProcAddress(H, F))
    #define dcUnloadLibrary(H) ::FreeLibrary(H)

    // dcGetErr() function is implemented in IDCDataGeneral.cpp for WIN32
#else
    #define dcDllType          void*
    #define dcLoadLibrary(H)   dlopen(H, RTLD_LAZY)
    #define dcGetSymbol(H, F)  dlsym(H, F)
    #define dcUnloadLibrary(H) dlclose(H)
    #define dcGetErr()         dlerror()
#endif

struct ITaskLib
{
    void*                     ptr;
    dcDllType                 m_pDllHandle;

    Bool_Func_pVoid           fpInitEnvironment;
    Void_Func                 fpUnloadLib;
    Void_Func                 fpRegisterTasks;
    cpCharBuf_Func_pInt       fpGetTaskNames;
    Int_Func_pVoid_pVoid      fpRunTask;
//    cpChar_Func_pVoid_cpChar  GetTextProperty;
protected:
    cpChar_Func               fpGetLibName;
    cpChar_Func               fpGetLibVersion;

public:
    wxString                  m_strFileName;
    wxString                  m_strName;
    wxString                  m_strVersion;

    const char* GetLibName();
    const char* GetLibVersion();

    ITaskLib();
    virtual ~ITaskLib()   { Close(); }

    void Reset();
    bool Init(const char* szTaskLib, wxString* pStrErr);
    void RegisterTasks();
    void Close();
    bool IsOk();
};

// extern ITaskLib* g_pITaskLib;

typedef int (*int_fnc_int_int_pStdStr)(int, int, std::string*);

struct IDiagsCommon
{
    dcDllType               pDllHandle;

    Void_Func               fpCSC_SMC_OnApplicationExit;
    int_fnc_int_int_pStdStr fpProcessModuleChange;
};

#endif  //  __ITESTLIB_INTERFACE_H__

