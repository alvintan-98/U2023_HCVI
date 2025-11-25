/////////////////////////////////////////////////////////////////////////////
//@doc CODMacroCommand
//@module OdMacroCmd.h | Declaration of the <c CODMacroCommand> object.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Matthew Mead
// <nl>Created: 03/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODMACROCMD_H__
#define __ODMACROCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODMacroCommand

//@class A single command which performs multiple CODCommand-derived
//    subcommands in one step.
//@base public | CODCommand
class CODMacroCommand : public CODCommand
{

	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODMacroCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODMacroCommand();

// Attributes
protected:

	//@cmember
	/* Set of contained sub-commands. */
	CODCommandSet m_setCommands;

// Operations
public:

	//@cmember
	/* Executes the subcommands. */
	virtual BOOL Execute();

	//@cmember
	/* Unexecutes the subcommands. */
	virtual BOOL Unexecute();

	//@cmember
	/* Adds a command to the subcommand list. */
	virtual void AddCommand(CODCommand* pCmd);
	//@cmember
	/* Adds multiple commands to the subcommand list. */
	virtual void AddCommands(CODCommandSet* pCmdSet);
	//@cmember
	/* Removes all of the commands from the subcommand list. */
	virtual void RemoveAllCommands();

	//@cmember
	/* Retrieves a command from the subcommand list. */
	virtual CODCommand* GetCommand(const int& nIndex);
	//@cmember
	/* Retrieves a reference to a command in the subcommand list. */
	//@comm The CODMacroCommand's list of affected components must be changed
	//    whenever a subcommand's component list is changed and the net list
	//    of affected components is changed.
	virtual CODCommand*& operator[](const int& nIndex);

	//@cmember
	/* Creates an informative string used for logging/debugging purposes. */
	//CWangVC7 Need to revise the Sprint function to fix the CString problem. 
	//	Removing "class" from the argument
	virtual void Sprint(CString &);

protected:

	//@cmember
	/* Returns a pointer to the list of commands. */
	virtual CODCommandSet* GetCommands();
		
};

///////////////////////////////////////////////////////////////////////////
// CODMacroCommand inline methods

//@mfunc Adds a command to the subcommand list.
//@rdesc void
//@parm A pointer to the command to be added.
inline void CODMacroCommand::AddCommand(CODCommand* pCmd)
{
	m_setCommands.Add(pCmd);
	AddComponents(pCmd->GetComponents());
}

//@mfunc Returns a pointer to the list of subcommands.
//@rdesc The list of subcommands.
inline CODCommandSet* CODMacroCommand::GetCommands()
{
	return &m_setCommands;
}

//@mfunc Gets a command from the list of subcommands.
//@rdesc A pointer to the command.
//@parm The index of the command.
inline CODCommand* CODMacroCommand::GetCommand(const int& nIndex)
{
	return GetCommands()->GetAt(nIndex);
}

//@mfunc Gets a reference to a command in the list of subcommands.
//@rdesc A reference to the command's pointer in the subcommand list.
//@parm The index of the command.
inline CODCommand*& CODMacroCommand::operator[](const int& nIndex)
{
	return GetCommands()->ElementAt(nIndex);
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODMACROCMD_H__

/////////////////////////////////////////////////////////////////////////////
