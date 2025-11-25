// This is a part of the Objective Grid Pro C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.
//
// Author: Daniel Jebaraj
//

#ifndef _GX_EX_FMRD_H__
#define _GX_EX_FMRD_H__

//
// GridMFC Extension DLL
// initialize declaration context
//

#if	defined(_GXDLL) && !defined(_GXNOEXTSTATE) 
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    GX_DATAEXT
#endif


void gx_xls_do_formula (formulaStruct* pFormulaStruct, CGXGridCore* pCore);

#define	XLS_MAX_REC_LEN		2084

int	gx_xls_build_formula (formulaStruct* pFormulaStruct, gxCell *cp, BYTE *fbuf);

char* gx_xls_make_formula_val (formulaStruct* pFormulaStruct, gxCell *cp, BYTE* buf);

//
// GridMFC extension DLL
// reset declaration context
//

#if !defined(_GXNOEXTSTATE) 
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
#endif

#endif // _GX_EX_FMRD_H__
