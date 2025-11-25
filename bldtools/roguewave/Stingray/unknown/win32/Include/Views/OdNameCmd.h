/////////////////////////////////////////////////////////////////////////////
//@doc CODNameCommand
//@module OdNameCmd.h | Declaration of the <c CODNameCommand> object.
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
#ifndef __ODNAMECMD_H__
#define __ODNAMECMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODNameCommand

//@class Changes the name of components.
//@base public | CODCommand
class CODNameCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODNameCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODNameCommand();

// Attributes
protected:
	//@cmember
	/* The name to change the components to. */
	CString m_strName;
	//@cmember
	/* A map containing the old names of the components. These are stored for undo purposes. */
	CMap<CODComponent*,CODComponent*,CString,CString> m_mapOldNames;

public:
	//@cmember
	/* Gets the name that the components will be switched to. */
	CString GetName() const;
	//@cmember
	/* Sets the name that the components will be switched to. */
	void SetName(LPCTSTR lpszName);

	//@cmember
	/* Removes all entries from the map of old names. */
	void ClearOldNames();
	//@cmember
	/* Gets the old name for a particular component. */
	BOOL GetOldName(CODComponent* pComp, CString& strOldName) const;
	//@cmember
	/* Sets the old name for a particular component. */
	void SetOldName(CODComponent* pComp, CString strOldName);

// Operations
public:
	//@cmember
	/* Change the name of the components. */
	virtual BOOL Execute();

	//@cmember
	/* Restore the old names of the components. */
	virtual BOOL Unexecute();

	//@cmember
	/* Make a copy of this name command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Print information on this command for logging purposes. */
	virtual void Sprint(CString& strCmd);
};

///////////////////////////////////////////////////////////////////////////
// CODNameCommand inline methods

//@mfunc Gets the name to set the components to.
//@rdesc The name.
inline CString CODNameCommand::GetName() const
{
	return m_strName;
}

//@mfunc Sets the name to set the components to.
//@rdesc void
//@parm The name to use.
inline void CODNameCommand::SetName(LPCTSTR lpszName)
{
	m_strName = lpszName;
}

//@mfunc Removes all entries from the map of old names.
//@rdesc void
inline void CODNameCommand::ClearOldNames()
{
	m_mapOldNames.RemoveAll();
}

//@mfunc Gets the old value of the name for a particular component.
//@rdesc Non-zero if the old name could be found.
//@parm A pointer to the component whose old name is being looked up.
//@parm A string reference to place the old name in.
inline BOOL CODNameCommand::GetOldName(CODComponent* pComp, CString& strOldName) const
{
	return m_mapOldNames.Lookup(pComp, strOldName);
}

//@mfunc Sets the value of the old name for a component.
//@rdesc void
//@parm A pointer to the component whose old name is being set.
//@parm The old name.
inline void CODNameCommand::SetOldName(CODComponent* pComp, CString strOldName)
{
	m_mapOldNames.SetAt(pComp, strOldName);
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODNAMECMD_H__

/////////////////////////////////////////////////////////////////////////////
