#ifndef CmdInterface_h_included
#define CmdInterface_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       CmdInterface.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        16/01/03 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    interface for the CICmdCollection class..
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           16/01/2003
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include <afxtempl.h>

class CIPrm
{
public:
	virtual BOOL		GetValue(int nIndex, CString& sValue) = 0;
	virtual int			GetValueCount(void) = 0;
	virtual BOOL		GetDesc(CString& sInfo) = 0;
	virtual BOOL		GetType(CString& sType) = 0;
	virtual BOOL		GetDefault(CString& sValue) = 0;
};

typedef	CArray<CIPrm*, CIPrm*>	CIPrmList;

class CICmd
{
public:
	virtual BOOL		GetName(CString& str) = 0;
    virtual BOOL		GetAbbreviation(CString& str) = 0;
	virtual BOOL		GetDesc(CString& str) = 0;
	virtual BOOL		GetHelp(CString& str) = 0;
	virtual CIPrm*	    GetParam(int nIndex) = 0;
	virtual BOOL		GetParams(CIPrmList* pList) = 0;
	virtual CICmd*	    Clone(void) = 0;
};

#define HCMD		DWORD

typedef	CArray<CICmd*, CICmd*>	CICmdList;

class CICmdCollection  
{
public:
	virtual CICmd*	FindByID(HCMD cmd) = 0;
	virtual CICmd*	FindByName(const char* szName) = 0;
	virtual void		GetCommandsLike(CICmdList* pList,
                                        const char* szName,
                                        BOOL bExact) = 0;
	virtual void		GetAllCommands(CICmdList* pList) = 0;
	virtual void		DeleteObject(CIPrm* pObj) = 0;
	virtual void		DeleteObject(CICmd* pObj) = 0;
	
    virtual void		DeleteObjects(CICmdList* pList)
		{
            for (int i = 0; i < pList->GetSize(); i++) 
                DeleteObject(pList->GetAt(i)); pList->RemoveAll();
        }
	virtual void		DeleteObjects(CIPrmList* pList) 
		{
            for (int i = 0; i < pList->GetSize(); i++)
                DeleteObject(pList->GetAt(i)); pList->RemoveAll();
        }
};

#endif // #ifndef CmdInterface_h_included