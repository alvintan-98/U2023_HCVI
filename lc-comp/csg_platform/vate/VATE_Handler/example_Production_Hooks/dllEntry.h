#ifndef _DLL_ENTRY_HEADER_INCLUDED_

// Standard includes so as to only have one header include.

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// Some CURI headers that already setup basic defines and classes.

#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_types.h>


// The following class is to allow user hooks to access standard MFC components
// such as generatering user defined dialog boxes.
// Note, any user hook function that is going to use an MFC component must have:
// 	AFX_MANAGE_STATE(AfxGetStaticModuleState());
// as the first call in the user hook function.
// This class is implemented in dllEntry.cpp and should not need to be changed.
#include "resource.h" // main symbols

class CUserHooksMFCApp : public CWinApp
{
public:
	CUserHooksMFCApp();

public:
	virtual BOOL InitInstance();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CUserHooksMFCApp)
	//}}AFX_VIRTUAL

	//{{AFX_MSG(CUserHooksMFCApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.



#define _DLL_ENTRY_HEADER_INCLUDED_
#endif // _DLL_ENTRY_HEADER_INCLUDED_
