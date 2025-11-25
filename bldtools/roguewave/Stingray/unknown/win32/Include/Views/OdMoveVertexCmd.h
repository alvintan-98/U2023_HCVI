/////////////////////////////////////////////////////////////////////////////
//@doc CODMoveVertexCommand
//@module OdMoveVertexCmd.h | Declaration of the <c CODMoveVertexCommand>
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
// Author: William Loeb
// <nl>Created: 01/98
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODMOVEVERTEXCMD_H__
#define __ODMOVEVERTEXCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODMoveVertexCommand

//@class Moves a vertex in a components.
//@base public | CODCommand
class CODMoveVertexCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODMoveVertexCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODMoveVertexCommand();

// Attributes
protected:
	//@cmember
	/* Index of the vertex to be moved. */
	int m_nVertexIndex;
	//@cmember
	/* Horizontal offset to move the vertex by. */
	int m_nOffsetX;
	//@cmember
	/* Vertical offset to move the vertex by. */
	int m_nOffsetY;

public:
	//@cmember
	/* Gets the index of the vertex to be moved. */
	int GetVertexIndex() const;
	//@cmember
	/* Sets the index of the vertex to be moved. */
	void SetVertexIndex(const int nVertexIndex);

	//@cmember
	/* Gets the offsets to move the vertex by. */
	void GetMovement(int& nOffsetX, int& nOffsetY);
	//@cmember
	/* Sets the offsets to move the vertex by. */
	void SetMovement(int nOffsetX, int nOffsetY);

// Operations
public:
	//@cmember
	/* Move the vertex in the components. */
	virtual BOOL Execute();

	//@cmember
	/* Create a command to perform the inverse of this move-vertex command.*/
	virtual sfl::MvcCommand* Inverse() const;

	//@cmember
	/* Make a copy of this move vertex command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Print information on the command for logging purposes. */
	virtual void Sprint(CString& strCmd);
};

///////////////////////////////////////////////////////////////////////////
// CODMoveVertexCommand inline methods

//@mfunc Gets the index of the vertex to be moved.
//@rdesc The zero-based index.
inline int CODMoveVertexCommand::GetVertexIndex() const
{
	return m_nVertexIndex;
}

//@mfunc Sets the index of the vertex to be moved.
//@rdesc void
//@parm The zero-based index.
inline void CODMoveVertexCommand::SetVertexIndex(const int nVertexIndex)
{
	m_nVertexIndex = nVertexIndex;
}

//@mfunc Gets the offsets by which the vertex is to be moved.
//@rdesc void
//@parm A reference to place the horizontal offset in.
//@parm A reference to place the vertical offset in.
inline void CODMoveVertexCommand::GetMovement(int& nOffsetX, int& nOffsetY)
{
	nOffsetX = m_nOffsetX;
	nOffsetY = m_nOffsetY;
}

//@mfunc Sets the offsets by which the vertex is to be moved.
//@rdesc void
//@parm The horizontal offset.
//@parm The vertical offset.
inline void CODMoveVertexCommand::SetMovement(int nOffsetX, int nOffsetY)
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

#endif // __ODMOVEVERTEXCMD_H__

/////////////////////////////////////////////////////////////////////////////
