// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//
#ifdef WIN32

#if !defined(AFX_STDAFX_H__1BE33BC5_FA7C_11D3_BB84_00D0B71CA8E6__INCLUDED_)
#define AFX_STDAFX_H__1BE33BC5_FA7C_11D3_BB84_00D0B71CA8E6__INCLUDED_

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

#endif // !defined(AFX_STDAFX_H__1BE33BC5_FA7C_11D3_BB84_00D0B71CA8E6__INCLUDED_)

#endif // WIN32

#include <math.h>
#include "TestExecApi.h"
#include "/vobs/ltx_libs/include/memory.h"
#include "/vobs/testscape/Source/IDrivers/Inventory/MSVSDefs.h"
#include "/vobs/ltx_libs/include/memory.h"
#include "LbSupport.h"
#include "/vobs/ltx_libs/include/memory.h"
#include "/vobs/testscape/Source/IDrivers/Inventory/MSVSDefs.h"
#include "/vobs/testscape/Source/IDrivers/IDrivers.h"
#include "/vobs/ltx_libs/include/memory.h"
#include "/vobs/cx_test_programs/Maintenance/DutSiteCommon/dcv_loadboard/TestExecApi.h"
#include "AwgHrCk.h"
#include "/vobs/ltx_drivers/msd/Core/Include/MSVSDefs.h"
#include "DspHr/AwgHrIDriver.h"
#include "/vobs/testscape/Source/IDrivers/DspHr/GDspHr.h"
#include "UilbDutSiteChecker.h"
#include "/vobs/ltx_libs/include/memory.h"
#include "/vobs/testscape/Source/IDrivers/Inventory/MSVSDefs.h"
#include "/vobs/testscape/Source/IDrivers/IDrivers.h"
#include "/vobs/ltx_libs/include/memory.h"
#include "/vobs/cx_test_programs/Maintenance/DutSiteCommon/dcv_loadboard/TestExecApi.h"
#include "/vobs/cx_test_programs/Maintenance/DutSiteCommon/dcv_loadboard/Chicklet.h"
#include "/vobs/ltx_libs/include/memory.h"

#include "DcvPmu.h"

