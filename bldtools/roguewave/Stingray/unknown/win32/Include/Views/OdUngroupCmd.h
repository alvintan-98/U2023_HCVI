/////////////////////////////////////////////////////////////////////////////
//@doc CODUngroupCommand
//@module OdUngroupCmd.h | Declaration of the <c CODUngroupCommand> object.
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

#ifndef __ODUNGROUPCMD_H__
#define __ODUNGROUPCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODUngroupCommand

//@class Ungroups composite objects into their individual components
//    (<c CODSymbolComponent> objects can not be ungrouped).
//@base public | CODIndexedCommand
class CODUngroupCommand : public CODIndexedCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODUngroupCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODUngroupCommand();
// Attributes
protected:
	//@cmember
	/* Maps components to their old groups. */
	CMap<CODComponent*,CODComponent*,CODComponentSet*,CODComponentSet*> m_mapOldGroups;

public:
	//@cmember
	/* Clears the list of old groups. */
	void ClearOldGroups();
	//@cmember
	/* Gets the old subcomponents of a group. */
	BOOL GetOldGroup(CODComponent* pGroup, CODComponentSet*& pSubComps) const;
	//@cmember
	/* Sets the old subcomponents of a group. */
	void SetOldGroup(CODComponent* pGroup, CODComponentSet* pSubComps);
	//@cmember
	/* Saves the old subcomponents of a group given an existing group. */
	void SaveGroup(CODComponent* pGroup);

// Operations
public:
	//@cmember
	/* Ungroup the composite components. */
	virtual BOOL Execute();

	//@cmember
	/* Regroup the components back into their composite objects. */
	virtual BOOL Unexecute();

	//@cmember
	/* Make a copy of this ungroup command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Print information on this command for logging purposes. */
	virtual void Sprint(CString& strCmd);
};

/////////////////////////////////////////////////////////////////////////////
// CODPropertyCommand inline methods

//@mfunc Gets the old subcomponents given a particular group.
//@rdesc Non-zero if an old subcomponents could be found.
//@parm A pointer to the group (composite component) in question.
//@parm A reference to where the old components will be placed.
inline BOOL CODUngroupCommand::GetOldGroup(CODComponent* pGroup, CODComponentSet*& pSubComps) const
{
	return m_mapOldGroups.Lookup(pGroup, pSubComps);
}

//@mfunc Saves a set of subcomponents as the old one for a particular group.
//@rdesc void
//@parm A pointer to the group in question.
//@parm The set of old subcomponents.
inline void CODUngroupCommand::SetOldGroup(CODComponent* pGroup, CODComponentSet* pSubComps)
{
	m_mapOldGroups.SetAt(pGroup, pSubComps);
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODUNGROUPCMD_H__


/////////////////////////////////////////////////////////////////////////////
