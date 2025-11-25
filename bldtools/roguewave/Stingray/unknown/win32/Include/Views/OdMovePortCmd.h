/////////////////////////////////////////////////////////////////////////////
//@doc CODMovePortCommand
//@module OdMovePortCmd.h | Declaration of the <c CODMovePortCommand>
// object.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Jeff Boenig
// <nl>Created: 05/98
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODMOVEPORTCMD_H__
#define __ODMOVEPORTCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODMovePortCommand

//@class Moves a port belonging to a symbol. Only one port can
// be moved at a time with this command. This command can also
// be used to connect the port being moved to another port. The
// port to be moved should be added to the command object using
// <mf CODCommand::AddComponent>.
//@base public | CODCommand
class CODMovePortCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODMovePortCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODMovePortCommand();

// Attributes
protected:
	//@cmember
	/* Horizontal offset to move the port by. */
	int m_nOffsetX;
	//@cmember
	/* Vertical offset to move the port by. */
	int m_nOffsetY;
	//@cmember
	/* Pointer to port to connect to. */
	CODPortComponent* m_pPortConnect;
	//@cmember
	/* Pointer to dependent ports that have been disconnected 
	   as a result of the move.*/
	CODPortSet m_setOldConnections;

public:
	//@cmember
	/* Gets the offsets to move the port by. */
	void GetMovement(int& nOffsetX, int& nOffsetY);
	//@cmember
	/* Sets the offsets to move the port by. */
	void SetMovement(int nOffsetX, int nOffsetY);

	//@cmember
	/* Gets the port to connect to. */
	CODPortComponent* GetConnectPort() const;
	//@cmember
	/* Sets the port to connect to. */
	void SetConnectPort(CODPortComponent* pPortConnect);

// Operations
public:
	//@cmember
	/* Move the port. */
	virtual BOOL Execute();
	//@cmember
	/* Undo the command. */
	virtual BOOL Unexecute();
	//@cmember
	/* Make a copy of this move port command. */
	virtual sfl::MvcCommand* Dup() const;
	//@cmember
	/* Print information on the command for logging purposes. */
	virtual void Sprint(CString& strCmd);
	//@cmember
	/* Returns a list of components that are affected by this command. */
	virtual void GetUpdateSet(CODComponentSet& setUpdate) const;

// Implementation
protected:
	//@cmember
	/* Clear old connections. */
	void ClearOldConnections();
	//@cmember
	/* Save old connections. */
	int SaveOldConnections(CODPortComponent* pPort);
	//@cmember
	/* Restore old connections. */
	void RestoreOldConnections(CODPortComponent* pPort);
};

///////////////////////////////////////////////////////////////////////////
// CODMovePortCommand inline methods

//@mfunc Gets the port to connect to.
//@rdesc Pointer to a port to connect to.
inline CODPortComponent* CODMovePortCommand::GetConnectPort() const
{
	return m_pPortConnect;
}

//@mfunc Sets the port to connect to.
//@rdesc void
//@parm Pointer to a port to connect to.
inline void CODMovePortCommand::SetConnectPort(CODPortComponent* pPortConnect)
{
	m_pPortConnect = pPortConnect;
}

//@mfunc Gets the offsets by which the vertex is to be moved.
//@rdesc void
//@parm A reference to place the horizontal offset in.
//@parm A reference to place the vertical offset in.
inline void CODMovePortCommand::GetMovement(int& nOffsetX, int& nOffsetY)
{
	nOffsetX = m_nOffsetX;
	nOffsetY = m_nOffsetY;
}

//@mfunc Sets the offsets by which the vertex is to be moved.
//@rdesc void
//@parm The horizontal offset.
//@parm The vertical offset.
inline void CODMovePortCommand::SetMovement(int nOffsetX, int nOffsetY)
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

#endif // __ODMOVEPORTCMD_H__

/////////////////////////////////////////////////////////////////////////////
