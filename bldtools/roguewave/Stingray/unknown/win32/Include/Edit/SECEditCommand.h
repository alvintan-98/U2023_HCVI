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

#ifndef __SECEDITCOMMAND_H__
#define __SECEDITCOMMAND_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL

using stingray::foundation::IMessage;

// SECEditCommand.h: interface for the SECEditCommand class.
//
//////////////////////////////////////////////////////////////////////
#include "SECEditAll.h"

/////////////////////////////
// AutoDuck tag block block for SECEditCommand 

// adinsert AutoDuck insertion point for SECEditCommand 

//@doc SECEditCommand
//@mdata CString  | SECEditCommand | m_strText | 
// The text data for this command.

//@doc SECEditCommand
//@mdata SECEdit*  | SECEditCommand | m_pEdit | 
// Points to the <c SECEdit> model on which to execute the command.
//@xref <c SECEditCommand> <mf SECEditCommand::Execute> <c SECEdit>

//@doc SECEditCommand
//@mdata BOOL  | SECEditCommand | m_bAddCmd | Indicates whether this
// is an insert or delete command.  For an insert command, the value
// is non-zero.  For delete commands, the value is 0.
//@xref <c SECEditCommand> <mf SECEditCommand::Execute> 

//@doc SECEditCommand
//@mdata BOOL  | SECEditCommand | m_bIsAdding | Holds the current 
// state of the command when it is executing.
//@xref <c SECEditCommand> <mf SECEditCommand::Execute> 

//@doc SECEditCommand
//@mdata BOOL  | SECEditCommand | m_bUndoable | Indicates whether the
// command can be undone.  Commands are by default undoable unless
// (and until) an error occurs during the execution of the command.
//@xref <c SECEditCommand> <mf SECEditCommand::Execute> 

//@doc SECEditCommand 
//@class The SECEditCommand class represents the command signalling an 
// either an insert or a delete to the text in the text buffer.
//
// This class derives from SECEditLineColPair and so has a starting and
// an ending Line/Col. When creating an Insert command, specify the
// starting line/column indices and the text. When the command executes, it will
// populate the ending line/column indices (needed to do a delete)
// When creating a delete command, specify the starting and ending
// indices.  When the command executes, it will store the text to restore.
//
// Note that you can directly call the SECEdit functions Insert and ClearTextBlock
// and a command will be created automatically and put on the undo stack.
//
//@base public | MvcCommand
//@base public | SECEditLineColPair
//@xref <c SECEdit>
class SECEditCommand : public sfl::MvcCommand , public SECEditLineColPair
{
public:
//@access Construction
	
	//@cmember
	/* Constructor. */
	SECEditCommand(SECEdit* pEdit, BOOL bAddCmd = TRUE);
	
	virtual ~SECEditCommand();

//@access Attributes

	//@cmember
	/* Casts this object to its SECEditLineColPair base class. */
	SECEditLineColPair GetCmdTextRange() const;
	
	//@cmember
	/*  Queries the id of the command. */
	virtual unsigned int GetTypeID() const;
	
	//@cmember
	/* Queries whether the command is an insert or delete command. */
	BOOL IsAddCmd();
	
	//@cmember
	/* Queries whether the command is executing. */
	BOOL IsAdding();
	
	//@cmember
	/* Queries whether the command can be undone. */
	virtual BOOL IsUndoable() const;

//@access Operations
	
	//@cmember
	/* Executes the command. */
	virtual BOOL Execute();
	
	//@cmember
	/* Unexecutes the command. */
	BOOL Unexecute();
	
	//@cmember
	/* Formats descriptive information about this command to a CString. */
	virtual void Sprint(CString& strCmd);

protected:
//@access Implementation
	
	//@cmember
	/* Performs a deletion of text using the data from the command. */
	virtual BOOL DoDelete();
	
	//@cmember
	/* Performs an insertion of text using the data from the command. */
	virtual BOOL DoInsert();

public:
//@access Public data members
	
	//@cmember
	/* The text for this command. */
	CString m_strText;
	
protected:
//@access Protected data members
	
	//@cmember
	/* Points to the SECEdit model on which to execute the command. */
	SECEdit* m_pEdit;
	
	//@cmember
	/* Indicates whether this is an insert or delete command. */
	BOOL m_bAddCmd;
	
	//@cmember
	/* Holds the current state of the command when it is executing. */
	BOOL m_bIsAdding;
	
	//@cmember
	/* Indicates whether the command can be undone. */
	BOOL m_bUndoable;

};


/////////////////////////////
// AutoDuck tag block block for SECEditMsg 
// adinsert AutoDuck insertion point for SECEditMsg 

//@doc SECEditMsg 
//@mfunc | SECEditMsg | SECEditMsg | Constructs a SECEditMsg object.
//@parm unsigned int | nMsgID | The identifier for this message.
//@xref <c SECEditMsg> <mf SECEditMsg::GetTypeID>

//@doc SECEditMsg 
//@mfunc unsigned int | SECEditMsg | GetTypeID | 
// Returns the identifier for this message.
//@xref <c SECEditMsg>

//@doc SECEditMsg 
//@mfunc void | SECEditMsg | Sprint | Prints a description of the message
// for logging purposes.
//@parm CString& | strCmd | String object to receive descriptive text.
//@xref <c SECEditMsg>

//@doc SECEditMsg 
//@class This is an abstraction for sending command
// messages.  Each command message contains an identifier
// which specifies the type of command being performed.
//@base public | IUnkownImpl_T\<Message\>
class SECEditMsg : public sfl::CRefCountImpl<sfl::IMessage>
{
public:
	//@cmember
	/* Constructor. */
	SECEditMsg(unsigned int nMsgID)
	{
		m_nMsgID = nMsgID;
	}

	//@cmember
	/* Returns the id of the message. */
	virtual unsigned int GetTypeID() const
	{
		return m_nMsgID;
	}

	//@cmember
	/* Prints a description of the message for logging purposes. */
	virtual void Sprint(CString& strCmd)
	{
		VERIFY(strCmd.LoadString(m_nMsgID));
	}

	BEGIN_GUID_MAP(SECEditMsg)
		GUID_ENTRY(IMessage)
	END_GUID_MAP

private:
	unsigned int m_nMsgID;
};

//@doc SECEditPaintMsg 
//@mfunc | SECEditPaintMsg | SECEditPaintMsg | Constructs a SECEditPaintMsg object.
//@parm unsigned int | nMsgID | The identifier for this message.
//@xref <c SECEditPaintMsg> <mf SECEditPaintMsg::GetTypeID>

//@doc SECEditPaintMsg 
//@mfunc unsigned int | SECEditPaintMsg | GetTypeID | 
// Returns the identifier for this message.
//@xref <c SECEditPaintMsg>

//@doc SECEditPaintMsg 
//@mfunc void | SECEditPaintMsg | Sprint | Prints a description of the message
// for logging purposes.
//@parm CString& | strCmd | String object to receive descriptive text.
//@xref <c SECEditPaintMsg>

//@doc SECEditPaintMsg
//@mdata int  | SECEditPaintMsg | m_nStartLine | The starting line for this paint message

//@doc SECEditPaintMsg
//@mdata int  | SECEditPaintMsg | m_nEndLine | The ending line for this paint message.

//@doc SECEditPaintMsg 
//@class This is an abstraction for sending command
// messages.  Each command message contains an identifier
// which specifies the type of command being performed.
//@base public | IUnkownImpl_T\<Message\>
class SECEditPaintMsg : public sfl::CRefCountImpl<IMessage>
{
public:
	//@cmember
	/* Constructor. */
	SECEditPaintMsg(int nStartLine, int nEndLine)
	{
		m_nStartLine = nStartLine;
		m_nEndLine = nEndLine;
	}

	//@cmember
	/* Returns the id of the message. */
	virtual unsigned int GetTypeID() const
	{
		return ID_SECEDIT_PAINT_COMMAND;
	}

	//@cmember
	/* Prints a description of the message for logging purposes. */
	virtual void Sprint(CString& strCmd)
	{
		CString strFormat;
		VERIFY(strFormat.LoadString(ID_SECEDIT_PAINT_COMMAND));
		strCmd.Format(strFormat, m_nStartLine, m_nEndLine);
	}

	//@cmember
	/* Starting line to draw */
	int m_nStartLine;

	//@cmember
	/* Ending line to draw */
	int m_nEndLine;

	BEGIN_GUID_MAP(SECEditMsg)
		GUID_ENTRY(IMessage)
	END_GUID_MAP
};

/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITCOMMAND_H__
