/////////////////////////////////////////////////////////////////////////////
// @doc CMNDll
// @module OCDLL.h | Extension DLL initialization.
// 
// Objective Studio<tm>
// <nl>Copyright © 1999, 2002 Rogue Wave Software Inc.                 
// 
// This source code is only intended as a supplement to the Objective 
// Studio User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Studio product.
// 
// Author: Stephen A. Danielson
// <nl>Created: 06/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __OCDLL_H__
#define __OCDLL_H__

#ifdef _OBJCHART_DLL
extern "C" void WINAPI OCInitDll();

#ifndef CMN_DATAEXT
	#define CMN_DATAEXT     AFX_DATA_IMPORT
	#define CMN_DATADEF
#endif


#endif // _OBJCHART_DLL

#endif // __OCDLL_H__

/////////////////////////////////////////////////////////////////////////////

