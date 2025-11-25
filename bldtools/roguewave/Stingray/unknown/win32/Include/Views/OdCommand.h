/////////////////////////////////////////////////////////////////////////////
//@doc CODCommand
//@module OdCommand.h | Declaration of the <c CODCommand> object.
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
#ifndef __ODCOMMAND_H__
#define __ODCOMMAND_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

class CODModel;      // forward reference
class CODCommand;    // forward reference

///////////////////////////////////////////////////////////////////////////
// Set definitions
//using namespace sfl;
//@type CODCommandSet | An <c CCArray_T> of <c CODCommand> pointers.
typedef sfl::CCArray_T<CODCommand*,CODCommand*> CODCommandSet;

//@type CODCommandIterator | An <c Iterator_T> for <c CODCommand> collections.
typedef sfl::Iterator_T<CODCommand*> CODCommandIterator;


/////////////////////////////////////////////////////////////////////////////
// CODCommand
//
//@class This is the base class for all command objects in Objective Views.
// A command encapsulates an action that is performed on a set of components
// in a <c CODModel> object. Commands are implemented in derived classes
// that override the Execute and Unexecute methods. A pointer to the CODModel
// object is passed into the constructor <mf CODCommand::CODCommand>. Command
// objects support several methods for adding and removing components.
// Pointers to the components affected by the command are stored in the
// <md CODCommand::m_setComponents> member.
//
//@base public | MvcCommand
//
//@xref <c CODModel>
//

class CODCommand : public sfl::MvcCommand
{
public:
	//@cmember
	/* Constructor. */
	CODCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODCommand();

// Attributes
protected:
	//@cmember
	/* The model the components are in. */
	CODModel* m_pModel;
	//@cmember
	/* The components to perform the command on. */
	CODComponentSet m_setComponents;
	//@cmember
	/* The type of update to be performed. */
	int m_nUpdateType;

public:
	//@cmember
	/* Undo the command. */
	virtual BOOL Unexecute();
	//@cmember
	/* Create a command that is the inverse of this command. */
	virtual sfl::MvcCommand* Inverse() const;

	//@cmember
	/* Gets the type of update to be performed. */
	virtual int GetUpdateType() const;
	//@cmember
	/* Sets the type of update to be performed. */
	virtual void SetUpdateType(const int nUpdateType);
	//@cmember
	/* Returns a list of components that are affected by this command. */
	virtual void GetUpdateSet(CODComponentSet& setUpdate) const;

	//@cmember
	/* Returns a pointer to the list of components directly acted upon by this command */
	CODComponentSet* GetComponents();

	//@cmember
	/* Adds a component to the list of affected components. */
	virtual void AddComponent(CODComponent* pComp);
	//@cmember
	/* Adds multiple components to the list of affected components. */
	virtual void AddComponents(CODComponentSet* pCompSet);
	//@cmember
	/* Removes a component to the list of affected components. */
	virtual void RemoveComponent(CODComponent* pComp);
	//@cmember
	/* Removes all of the components from the list of affected components. */
	virtual void RemoveAllComponents();

	//@cmember
	/* Returns a pointer to the model the components are in. */
	CODModel* GetModel();
};

/////////////////////////////////////////////////////////////////////////////
// CODCommand member variable descriptions

//@mdata CODModel* | CODCommand | m_pModel | Pointer to the model upon which
// the command acts. Commands typically call methods in the model when they
// execute and unexecute.
//@xref <mf CODCommand::CODCommand>, <mf CODCommand::GetModel>

//@mdata CODComponentSet | CODCommand | m_setComponents | Set of components
// that are affected by the command. Components in the set are reference
// counted, so components are AddRef'd when added to the set and Release'd
// when removed. When the command object is destroyed, all components in the
// set are Release'dd in order to decrement their reference count.
//@xref <mf CODCommand::AddComponent>, <mf CODCommand::AddComponents>,
// <mf CODCommand::RemoveComponent>, <mf CODCommand::RemoveAllComponents>

///////////////////////////////////////////////////////////////////////////
// CODCommand inline methods

//@mfunc Gets the model that the components are in.
//@rdesc A pointer to the model.
inline CODModel* CODCommand::GetModel()
{
	return m_pModel;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODCOMMAND_H__

/////////////////////////////////////////////////////////////////////////////
