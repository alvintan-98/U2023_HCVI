#ifndef HDrvMgr_h_included
#define HDrvMgr_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       HDrvMgr.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "HostAPI.h"
#include "Logger.h"

namespace cgem
{
class HDrvMgr : public HDrv  
{
public:
	HDrvMgr(Logger& logger);
	virtual ~HDrvMgr();
	
	virtual void onError(const char* pszFrom, const char* pszMsg)
    {
		m_logger.add(PrgError,"%s", pszMsg);
        
    }

private:
	Logger& m_logger;

};
}

#endif // #ifndef HDrvMgr_h_included
