/////////////////////////////////////////////////////////////////////////////
//@doc CODInsertCommand
//@module OdInsertCmd.h | Declaration of the <c CODInsertCommand> object.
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
// <nl>Created: 01/98
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODINSERTCMD_H__
#define __ODINSERTCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODInsertCommand

//@class Inserts components into a model.
//@base public | CODIndexedCommand
class CODInsertCommand : public CODIndexedCommand
{
	MVC_DECLARE_COMMAND()
public:
	//@cmember
	/* Constructor. */
	CODInsertCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODInsertCommand();

// Attributes
protected:
	//@cmember
	/* Indicates if insert command will check for duplicate components. */
	BOOL m_bAllowDuplicates;

// Operations
public:
	//@cmember
	/* Set to command to either allow or disallow duplicate components. */
	void AllowDuplicates(const BOOL bFlag);

	//@cmember
	/* Inserts the components into the model. */
	virtual BOOL Execute();

	//@cmember
	/* Creates a command which performs the inverse of this command. */
	virtual sfl::MvcCommand* Inverse() const;

	//@cmember
	/* Make a copy of this insert command */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Print information on the insert command for logging purposes. */
	virtual void Sprint(CString& strCmd);
protected:
	virtual void AutoName();
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODINSERTCMD_H__

/////////////////////////////////////////////////////////////////////////////
