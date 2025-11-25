// FACmdCollection.h: interface for the CFACmdCollection class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_FACMDCOLLECTION_H__FE43722A_7833_49AF_AA24_BDEBA94F4EC6__INCLUDED_)
#define AFX_FACMDCOLLECTION_H__FE43722A_7833_49AF_AA24_BDEBA94F4EC6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CmdInterface.h"
#include "Commands.h"


class CFAPrm : public CIPrm
{
protected:
	CParam*	m_pPrm;
public:
	CFAPrm(CParam* pPrm);
	virtual ~CFAPrm();
	virtual BOOL		GetValue(int nIndex, CString& sValue);
	virtual int			GetValueCount();
	virtual BOOL		GetType(CString& sType);
	virtual BOOL		GetDesc(CString& sInfo);
	virtual BOOL		GetDefault(CString& sValue);
};


class CFACmd : public CICmd
{
protected:
	CCommand*	m_pCmd;
public:
	CFACmd(CCommand* pCmd);
	virtual ~CFACmd();
	virtual BOOL		GetName(CString& str);
virtual BOOL		GetAbbreviation(CString& str);
	virtual BOOL		GetDesc(CString& str);
	virtual BOOL		GetHelp(CString& str);
	virtual CIPrm*	GetParam(int nIndex);
	virtual BOOL		GetParams(CIPrmList* pList);
	virtual CICmd*	Clone(void)
                        { return new CFACmd(m_pCmd); }
};

class CFACmdCollection : public CICmdCollection  
{
protected:
	CCommands*	m_pCommands;
public:
	CFACmdCollection(CCommands* pCommands);
	virtual ~CFACmdCollection();

	virtual CICmd*	FindByID(HCMD cmd);
	virtual CICmd*	FindByName(const char* szName);
	virtual void		GetCommandsLike(CICmdList* pList,
                                        const char* szName,
                                        BOOL bExact);
	virtual void		GetAllCommands(CICmdList* pList);
	virtual void		DeleteObject(CIPrm* pObj)
                            { delete (CFAPrm*)pObj; }
	virtual void		DeleteObject(CICmd* pObj)
                            { delete (CFACmd*)pObj; }

};

#endif // !defined(AFX_FACMDCOLLECTION_H__FE43722A_7833_49AF_AA24_BDEBA94F4EC6__INCLUDED_)
