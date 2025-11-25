/*************************************************************
** This is a part of the Objective Edit C++ class library.  **
** Copyright (C) 1999, 2002 Rogue Wave Software Inc.        **
** All rights reserved.                                     **
**                                                          **
** This source code is only intended as a supplement to the **
** Objective Edit Class Reference and related               **
** electronic documentation provided with the library.      **
** See these sources for detailed information regarding the **
** Objective Edit class library.                            **
*************************************************************/

#ifndef __SECEDITCOMPOSITECOMMAND_H__
#define __SECEDITCOMPOSITECOMMAND_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL



// SECEditCompositeCommand.h: interface for the SECEditCompositeCommand class.
//
//////////////////////////////////////////////////////////////////////

/////////////////////////////
// AutoDuck tag block block for SECEditCompositeCommand 

//@doc SECEditCompositeCommand
//@mdata CTypedPtrList | SECEditCompositeCommand | m_CmdList | The list of commands.
// When the composite command is executed, each individual command is executed in order.
//@xref <c SECEditCompositeCommand> <mf SECEditCompositeCommand::Execute>

// adinsert AutoDuck insertion point for SECEditCompositeCommand 
//@doc SECEditCompositeCommand 
//@class SECEditCompositeCommand represents an ordered group of <c SECEditCommand>s.
// Although this class derives from <c MvcCommand>,
// executing or unexecuting an SECEditCompositeCommand causes all referenced
// commands held in its list of commands to be executed or unexecuted as a group
// and in the proper order.
//@base public | MvcCommand
class SECEditCompositeCommand : public sfl::MvcCommand
{
public:

//@access Construction / destruction
	
	//@cmember
	/* Constructor. */
	SECEditCompositeCommand();
	
	virtual ~SECEditCompositeCommand();

//@access Attributes
	
	//@cmember
	/* Retrieves the number of command objects in this composite command. */
	virtual int GetCmdCount() const;

	//@cmember
	/* Retrieves the type id for this command. */
	virtual unsigned int GetTypeID() const;

	//@cmember
	/* Queries the undo state for this composite command. */
	virtual BOOL IsUndoable();

//@access Operations
	
	//@cmember
	/* Called to Dispatch all of its commands to the OnUpdate handlers. */
	virtual void DispatchCmds(sfl::IMvcSubject* pSubject, sfl::IMvcObserver* pObserver);	
	
	//@cmember
	/* Formats descriptive information about this command to a CString.  */
	virtual void Sprint(CString& strCmd);
	
	//@cmember
	/* Unexecutes all commands. */
	virtual BOOL Unexecute();
	
	//@cmember
	/* Executes all commands. */
	virtual BOOL Execute();
	
	//@cmember
	/* Adds a command to the list of commands. */
	virtual BOOL AddCommand(sfl::MvcCommand* pCommand);

//@access Implementation
protected:
	
	//@cmember
	/* Queries whether a command is unique to all other commands in the composite command. */
	virtual BOOL IsCommandUnique(sfl::MvcCommand* pCommand);

//@access Protected data members
	
	//@cmember
	/* The list of commands in this composite command. */
	CTypedPtrList<CPtrList, sfl::MvcCommand*> m_CmdList;

};

/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITCOMPOSITECOMMAND_H__
