/////////////////////////////////////////////////////////////////////////////
//@doc OdDll
//@module OdDll.h | Extension DLL initialization.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: William Loeb
// <nl>Created: 11/97
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODDLL_H__
#define __ODDLL_H__

#ifdef _OVDLL

#ifndef OV_DATAEXT
	#define OV_DATAEXT     AFX_DATA_IMPORT
	#define OV_DATADEF
#endif

#endif // _OVDLL

#endif // __ODDLL_H__

/////////////////////////////////////////////////////////////////////////////
