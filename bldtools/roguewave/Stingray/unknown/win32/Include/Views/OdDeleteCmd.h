/////////////////////////////////////////////////////////////////////////////
//@doc CODDeleteCommand
//@module OdDeleteCmd.h | Declaration of the <c CODDeleteCommand> object.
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
#ifndef __ODDELETECMD_H__
#define __ODDELETECMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODDeleteCommand

//@class Deletes components from a diagram model.
//@base public | CODIndexedCommand
class CODDeleteCommand : public CODIndexedCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODDeleteCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODDeleteCommand();

// Operations
public:
	//@cmember
	/* Deletes the components from the model. */
	virtual BOOL Execute();

	//@cmember
	/* Creates a command which performs the inverse of the delete command */
	virtual sfl::MvcCommand* Inverse() const;

	//@cmember
	/* Make a copy of this delete command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Print information on this delete command for logging purposes. */
	virtual void Sprint(CString& strCmd);
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODDELETECMD_H__

/////////////////////////////////////////////////////////////////////////////
