/////////////////////////////////////////////////////////////////////////////
//@doc CODGroupCommand
//@module OdGroupCmd.h | Declaration of the <c CODGroupCommand> object.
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
// <nl>Created: 12/97
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODGROUPCMD_H__
#define __ODGROUPCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODGroupCommand

//@class Groups a set of components together into one composite object.
//@base public | CODIndexedCommand
class CODGroupCommand : public CODIndexedCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODGroupCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODGroupCommand();

// Attributes
protected:
	//@cmember
	/* A pointer to the composite object created to group the components.*/
	CODComponent* m_pGroup;

// Operations
public:
	//@cmember
	/* Group the components into one composite object. */
	virtual BOOL Execute();

	//@cmember
	/* Split the group up into its original components. */
	virtual BOOL Unexecute();

	//@cmember
	/* Make a copy of this group command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Get a pointer to the group created by the command. */
	CODComponent* GetGroup();

	//@cmember
	/* Set the group component used by the command. */
	void SetGroup(CODComponent* pGroup);

	//@cmember
	/* Print information on the group command for logging purposes */
	virtual void Sprint(CString& strCmd);
};

/////////////////////////////////////////////////////////////////////////////
// CODGroupCommand inline methods

//@mfunc Get a pointer to the group created by the command.
//@rdesc Pointer to the group created by the command; NULL if the command
// has not yet been executed.
inline CODComponent* CODGroupCommand::GetGroup()
{
	return m_pGroup;
}

//@mfunc Set the group component used by the command.
//@rdesc void
//@parm Pointer to component to use as group container.
inline void CODGroupCommand::SetGroup(CODComponent* pGroup)
{
	if (pGroup != NULL)
		pGroup->AddRef();
	if (m_pGroup != NULL)
		m_pGroup->Release();
	m_pGroup = pGroup;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODGROUPCMD_H__

/////////////////////////////////////////////////////////////////////////////
