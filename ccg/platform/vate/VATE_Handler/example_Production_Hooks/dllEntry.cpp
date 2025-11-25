#include "dllEntry.h"
#include "example_production_hooks.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// Declare the register and deregister funcitons here,
// they will be implemented once dllEntry.cpp as the should not change.
// See comment below on when changes are needed.


ISG_VATE_REGISTER_USER_HOOKS register_user_hooks(isg::vate::production::CUserInterface& cCtrl, std::string& errStr, long& errCode);
ISG_VATE_DEREGISTER_USER_HOOKS deregister_user_hooks(isg::vate::production::CUserHooks *theseHooks);

// These functions assume that the user hook class is named CUserModifiedHooks as
// defined in vate_production_hooks.h
// If this class name is modified, then these functions should be updated to reflect the
// modification.

ISG_VATE_REGISTER_USER_HOOKS register_user_hooks(isg::vate::production::CUserInterface& cCtrl, std::string& errStr, long& errCode)
{
	CUserModifiedHooks *theseHooks = new CUserModifiedHooks(cCtrl, errStr, errCode, UH_NAME, UH_VERSION_STRING, UH_VERSION_NUMBER);

	// We do not need to check if the new worked as the calling function will perform a NULL test to see
	// if they loaded correctly.

	return theseHooks;
}

ISG_VATE_DEREGISTER_USER_HOOKS deregister_user_hooks(isg::vate::production::CUserHooks *theseHooks)
{
    if (NULL == theseHooks) return false;
    delete (CUserModifiedHooks *) theseHooks;
    return true;
}


// **********************************************************************
//
//	Note!
//
//		If this DLL is dynamically linked against the MFC
//		DLLs, any functions exported from this DLL which
//		call into MFC must have the AFX_MANAGE_STATE macro
//		added at the very beginning of the function.
//
//		For example:
//
//		extern "C" BOOL PASCAL EXPORT ExportedFunction()
//		{
//			AFX_MANAGE_STATE(AfxGetStaticModuleState());
//			// normal function body here
//		}
//
//		It is very important that this macro appear in each
//		function, prior to any calls into MFC.  This means that
//		it must appear as the first statement within the 
//		function, even before any object variable declarations
//		as their constructors may generate calls into the MFC
//		DLL.
//
//		Please see MFC Technical Notes 33 and 58 for additional
//		details.
//

// Ccuri_ni_gpibApp

BEGIN_MESSAGE_MAP(CUserHooksMFCApp, CWinApp)
END_MESSAGE_MAP()


// Ccuri_ni_gpibApp construction

CUserHooksMFCApp::CUserHooksMFCApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}


// The one and only Ccuri_ni_gpibApp object

CUserHooksMFCApp theApp;


// Ccuri_ni_gpibApp initialization

BOOL CUserHooksMFCApp::InitInstance()
{
	CWinApp::InitInstance();

	return TRUE;
}
