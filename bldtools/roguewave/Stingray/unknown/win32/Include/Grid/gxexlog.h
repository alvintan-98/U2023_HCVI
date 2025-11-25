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

#ifndef _GX_EX_LOG_H__
#define _GX_EX_LOG_H__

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

#ifndef _GX_EX_HLP_H__
#include "grid\gxexhlp.h"
#endif //_GX_EX_HLP_H__

///////////////////////////////////////////
// CGXExcelLogger /////////////////////////
// Logging support for Excel Read/Write ///

class CGXExcelLogger
{
public:
	// construction
	CGXExcelLogger();
	
	CGXExcelLogger(const TCHAR* pszFileName);

	virtual ~CGXExcelLogger();

	// operations
	void InitLogFile(const TCHAR* pszFileName);
	void CloseLogFile();
	
	// log text
	void LogText(const TCHAR* pszText);
	void LogNumber(int nNum, BOOL bNewLine = FALSE);
	void LogXNumber(int nNum, BOOL bNewLine = FALSE);

	// access
	void SetNoLogging(BOOL b);
	BOOL GetNoLogging() const;

protected:
	// data
	CStdioFile fileLog;
	BOOL m_bIsLogFileOpen;
	BOOL m_bNoLogging;
};

typedef CGXCaptiveManagerNoRef<CGXExcelLogger> CGXLoggerManager;

struct CGXExcelLoggerFactory
{
	static CGXExcelLogger* CreateInstance()
	{
		CGXExcelLogger* pLogger = s_loggerMan.CreateObject();
		return pLogger;
	};

	static CGXLoggerManager* GetLoggerManager()
	{return &s_loggerMan;};

	static CGXLoggerManager s_loggerMan;
};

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


#endif //_GX_EX_LOG_H__
