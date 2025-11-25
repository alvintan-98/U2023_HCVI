/////////////////////////////////////////////////////////////////////////////
//@doc CODScriptLangCommand
//@module OdScripLangCmd.h | Declaration of the <c CODScriptLangCommand> object.
// 
// Objective Views<tm>
// <nl>Copyright <cp> 1998 Stingray Software, Inc. All rights reserved.
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// <nl>Created: 01/98
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODSCRIPTLANGCMD_H__
#define __ODSCRIPTLANGCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODScriptLangCommand

//@class Sets the scripting language.
//@base public | CODCommand
class CODScriptLangCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()
public:
	//@cmember
	/* Constructor. */
	CODScriptLangCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODScriptLangCommand();

// Operations
public:
	//@cmember
	/* Changes the scripting language */
	virtual BOOL Execute();

	//@cmember
	/* Restores the previous scripting language */
	virtual BOOL Unexecute();

	//@cmember
	/* Make a copy of this language change command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Changes the scripting language */
	virtual void SetLanguage(DWORD dwLang){ m_dwLang = dwLang; };

	//@cmember
	/* Print information on the command for logging purposes. */
	virtual void Sprint(CString& strCmd);
protected:
	DWORD m_dwLang;
	DWORD m_dwOldLang;
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODSCRIPTLANGCMD_H__

/////////////////////////////////////////////////////////////////////////////
