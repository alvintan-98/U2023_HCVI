// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//
#if !defined(AFX_STDAFX_H__1BE33BC5_FA7C_11D3_BB84_00D0B71CA8E6__INCLUDED_)
#define AFX_STDAFX_H__1BE33BC5_FA7C_11D3_BB84_00D0B71CA8E6__INCLUDED_

#ifdef WIN32

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef WINVER				// Allow use of features specific to Windows 95 and Windows NT 4 or later.
#define WINVER 0x0500		// Change this to the appropriate value to target Windows 98 and Windows 2000 or later.
#endif

// Insert your headers here
#define WIN32_LEAN_AND_MEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>
#include <afxtempl.h>

// TODO: reference additional headers your program requires here

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // WIN32

#include "TestExecApi.h"
#include "/vobs/ltx_libs/include/memory.h"
#include "/vobs/testscape/Source/IDrivers/Inventory/MSVSDefs.h"
#include "/vobs/ltx_libs/include/memory.h"
#include "SsbaChecker.h"
#include "/vobs/testscape/Source/Core/StepDll/resource.h"
#include "Sba/SbaIDriver.h"
#include "/vobs/testscape/Source/IDrivers/Inventory/InventoryEntry.h"
#include "/vobs/testscape/Source/IDrivers/Inventory/MSVSDefs.h"
#include "/vobs/testscape/Source/IDrivers/Inventory/GOemTester.h"
#include "/vobs/ltx_libs/include/memory.h"
#include "/vobs/ltx_libs/include/memory.h"
#include "Ovi/OviIDriver.h"
#ifdef WIN32 /* Pocket mux is not available in Envision */
#include "Pmux/pmux.h"
#endif
#include "Inventory/GOemTester.h"
#include "InitTester.h"            // For GetIDriverPointer

#include "LbSupport.h"
#include "/vobs/ltx_libs/include/memory.h"
#include "/vobs/testscape/Source/IDrivers/Inventory/MSVSDefs.h"
#include "/vobs/testscape/Source/IDrivers/IDrivers.h"
#include "/vobs/ltx_libs/include/memory.h"
#include "/vobs/cx_test_programs/Maintenance/DutSiteCommon/dcv_loadboard/TestExecApi.h"

#endif // !defined(AFX_STDAFX_H__1BE33BC5_FA7C_11D3_BB84_00D0B71CA8E6__INCLUDED_)
