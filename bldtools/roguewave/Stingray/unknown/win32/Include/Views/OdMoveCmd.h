/////////////////////////////////////////////////////////////////////////////
//@doc CODMoveCommand
//@module OdMoveCmd.h | Declaration of the <c CODMoveCommand> object.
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
#ifndef __ODMOVECMD_H__
#define __ODMOVECMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODMoveCommand

//@class Moves components by an offset.
//@base public | CODCommand
class CODMoveCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODMoveCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODMoveCommand();

// Attributes
protected:
	//@cmember
	/* The horizontal offset to move the components. */
	int m_nOffsetX;
	//@cmember
	/* The vertical offset to move the components. */
	int m_nOffsetY;

public:
	//@cmember
	/* Gets the movement offset values. */
	void GetMovement(int& nOffsetX, int& nOffsetY) const;
	//@cmember
	/* Sets the movement offset values. */
	void SetMovement(const int nOffsetX, const int nOffsetY);

// Operations
public:
	//@cmember
	/* Move the components, updating the position of the any affected links. */
	virtual BOOL Execute();

	//@cmember
	/* Create a command which performs the inverse of this command. */
	virtual sfl::MvcCommand* Inverse() const;

	//@cmember
	/* Make a copy of this move command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Returns a list of components that are affected by this command. */
	virtual void GetUpdateSet(CODComponentSet& setUpdate) const;

	//@cmember
	/* Print information on the command for logging purposes. */
	virtual void Sprint(CString& strCmd);
};

///////////////////////////////////////////////////////////////////////////
// CODMoveCommand inline methods

//@mfunc Gets the offsets by which to move the components.
//@rdesc void
//@parm A reference to place the horizontal offset in.
//@parm A reference to place the vertical offset in.
inline void CODMoveCommand::GetMovement(int& nOffsetX, int& nOffsetY) const
{
	nOffsetX = m_nOffsetX;
	nOffsetY = m_nOffsetY;
}

//@mfunc Sets the offsets by which to move the components.
//@rdesc void
//@parm The horizontal offset.
//@parm The vertical offset.
inline void CODMoveCommand::SetMovement(const int nOffsetX, const int nOffsetY)
{
	m_nOffsetX = nOffsetX;
	m_nOffsetY = nOffsetY;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODMOVECMD_H__

/////////////////////////////////////////////////////////////////////////////
