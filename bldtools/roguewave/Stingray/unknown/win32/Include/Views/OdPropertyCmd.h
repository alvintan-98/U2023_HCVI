/////////////////////////////////////////////////////////////////////////////
//@doc CODPropertyCommand
//@module OdPropertyCmd.h | Interface of the <c CODPropertyCommand> class.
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
#ifndef __ODPROPERTYCMD_H__
#define __ODPROPERTYCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODPropertyCommand

//@class Changes a property for a set of components.
//@base public | CODCommand
class CODPropertyCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODPropertyCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODPropertyCommand();

// Attributes
protected:

	//@cmember
	/* The property to be changed. */
	CODProperty* m_pProperty;
	//@cmember
	/* Change flags determining which aspects of the property will be changed. */
	DWORD m_dwChangeFlags;
	//@cmember
	/* Maps components to their old properties. */
	CMap<CODComponent*,CODComponent*,CODPropPtr,CODPropPtr> m_mapOldProperties;

public:
	//@cmember
	/* Gets the property the command is changing. */
	CODProperty* GetProperty() const;
	//@cmember
	/* Sets the property the command is changing. */
	void SetProperty(CODProperty* pProperty);

	//@cmember
	/* Gets the property change flags. */
	DWORD GetChangeFlags() const;
	//@cmember
	/* Sets the property change flags. */
	void SetChangeFlags(DWORD dwChangeFlags);

	//@cmember
	/* Clears the list of old properties. */
	void ClearOldProperties();
	//@cmember
	/* Gets an old property given a component. */
	BOOL GetOldProperty(CODComponent* pComp, CODPropPtr& pProp) const;
	//@cmember
	/* Sets an old property given a component. */
	void SetOldProperty(CODComponent* pComp, CODPropPtr pProp);

// Operations
public:
	//@cmember
	/* Changes the property of the components. */
	virtual BOOL Execute();

	//@cmember
	/* Restores the old properties of the changed components. */
	virtual BOOL Unexecute();

	//@cmember
	/* Make a copy of this property command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Print information on this command for logging purposes. */
	virtual void Sprint(CString& strCmd);

// Implementation
protected:
	//@cmember
	/* Recursively stores the current properties. */
	void SaveProperties(CODComponent* pComp);

	//@cmember
	/* Recursively restores the saved properties. */
	void RestoreProperties(CODComponent* pComp);
};

/////////////////////////////////////////////////////////////////////////////
// CODPropertyCommand inline methods

//@mfunc Returns the property to be changed by the command.
//@rdesc A pointer to the property object.
inline CODProperty* CODPropertyCommand::GetProperty() const
{
	return m_pProperty;
}

//@mfunc Sets the property to be changed by the command.
//@rdesc void
//@parm A pointer to the property object.
inline void CODPropertyCommand::SetProperty(CODProperty* pProperty)
{
	m_pProperty = pProperty;
}

//@mfunc Gets the change flags for the property.
//@rdesc The change flags.
//@comm The change flags determine how the new property object's
//    attributes will be merged with components' existing properties.
inline DWORD CODPropertyCommand::GetChangeFlags() const
{
	return m_dwChangeFlags;
}

//@mfunc Sets the change flags for the property.
//@rdesc void
//@parm The change flags.
//@comm The change flags determine how the new property object's
//    attributes will be merged with components' existing properties.
inline void CODPropertyCommand::SetChangeFlags(DWORD dwChangeFlags)
{
	m_dwChangeFlags = dwChangeFlags;
}

//@mfunc Removes all entries from the map of saved properties.
//@rdesc void
//@xref <md CODPropertyCommand::m_mapOldProperties>
inline void CODPropertyCommand::ClearOldProperties()
{
	m_mapOldProperties.RemoveAll();
}

//@mfunc Gets the old property for a particular component.
//@rdesc Non-zero if an old property could not be found.
//@parm A pointer to the component.
//@parm A reference where the corresponding old property value is placed.
inline BOOL CODPropertyCommand::GetOldProperty(CODComponent* pComp, CODPropPtr& pProp) const
{
	return m_mapOldProperties.Lookup(pComp, pProp);
}

//@mfunc Saves a property as the old property for a particular component.
//@rdesc void
//@parm A pointer to the component in question.
//@parm The old property.
inline void CODPropertyCommand::SetOldProperty(CODComponent* pComp, CODPropPtr pProp)
{
	m_mapOldProperties.SetAt(pComp, pProp);
}

/////////////////////////////////////////////////////////////////////////////
// CODPropertyCommand member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODPROPERTYCMD_H__

/////////////////////////////////////////////////////////////////////////////
