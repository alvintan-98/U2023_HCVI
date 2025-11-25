//////////////////////////////////////////////////////////////////////////
//
//  dcInterface.cpp file
//
//  Provides a routine work and correct interface between
//  tasks in task library and the Diagnostic Controller.
//  Include this file in any dc task library AS IS! WITHOUT ANY CHANGES!!!
//  Not to be changed by task writer enigeers.
///////////////////////////////////////////////////////////////////////////

#include <time.h>
#include <string>
#include "dcTaskBase.h"
#include "system/include/services/DPIN96CardImp.h"

#ifdef WIN32

#include <windows.h>


    BOOL APIENTRY DllMain( HANDLE /*hModule*/,
                        DWORD  /*ul_reason_for_call*/,
                        LPVOID /*lpReserved*/
                        )
    {
        return TRUE;
    }

    #define TE_EXPORT

    #define  strcasecmp  stricmp

#else   // WIN32

    #include <stdio.h>
    #include <unistd.h>

    #define TE_EXPORT extern "C"

    #ifndef TRUE
        #define TRUE true
    #endif
    #ifndef FALSE
        #define FALSE false
    #endif
    #ifndef NULL
        #define NULL ((void*)0)
    #endif // #ifndef NULL
    #ifndef BOOL
        #define BOOL int
    #endif

#endif  // WIN32 #else

#include <malloc.h>

IDCDataGeneral g_IDCDataGeneral = { sizeof(IDCDataGeneral),
				    NULL, NULL, NULL, NULL, NULL,
				    NULL, NULL, NULL, NULL, NULL,
				    NULL, NULL, NULL, NULL, NULL };

class CTaskContainer
{
    const char**        m_pTakNamesList;
    CTaskBase**         m_pTaskBuffer;
    int                 m_nMaxSize;
    int                 m_nTasks;

public:
    CTaskContainer() { m_pTaskBuffer = NULL; m_pTakNamesList = NULL; m_nMaxSize = 0; m_nTasks = 0; }
    ~CTaskContainer() { Clear(); }

    void Clear();
    int GetTaskCount() { return m_nTasks; }
    int AddTask(CTaskBase* pTask);
    CTaskBase* GetTask(int ndxTask) { return (0<=ndxTask && ndxTask<m_nTasks ? m_pTaskBuffer[ndxTask] : NULL); }
};

static CTaskContainer* g_pTaskContainer = NULL;


bool OnLibraryLoad();
void OnLibraryUnload();
/*
TE_EXPORT const char* dcGetTextProperty(void* pTask, const char* szPropertyName)
{
    return ((CTaskBase*)pTask)->GetTextProperty(szPropertyName);
}
*/

/*
TE_EXPORT int GetIntProperty(void* pTask, const char* szPropertyName)
{
    return ((CTaskBase*)pTask)->GetIntProperty(szPropertyName);
}
*/
extern const char* dcexport_szLibName;
extern const char* dcexport_szLibVersion;
