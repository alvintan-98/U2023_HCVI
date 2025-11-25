/////////////////////////////////////////////////////////////////////////////
//@doc CODInsertVertexCommand
//@module OdInsertVertexCmd.h | Declaration of the <c CODInsertVertexCommand>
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
#ifndef __ODINSERTVERTEXCMD_H__
#define __ODINSERTVERTEXCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODInsertVertexCommand

//@class Inserts a vertex into components.
//@base public | CODCommand
class CODInsertVertexCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODInsertVertexCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODInsertVertexCommand();

// Attributes
protected:
	//@cmember
	/* The index of the inserted vertex. */
	int m_nVertexIndex;
	//@cmember
	/* The position value of the inserted vertex. */
	CPoint m_ptVertex;

public:
	//@cmember
	/* Gets the index to insert the vertex at. */
	int GetVertexIndex() const;
	//@cmember
	/* Sets the index to insert the vertex at. */
	void SetVertexIndex(const int nVertexIndex);

	//@cmember
	/* Gets the value of the vertex to insert. */
	CPoint GetVertexPoint() const;
	//@cmember
	/* Sets the value of the vertex to insert. */
	void SetVertexPoint(CPoint ptVertex);

// Operations
public:
	//@cmember
	/* Inserts the vertex. */
	virtual BOOL Execute();

	//@cmember
	/* Create a command which performs the inverse of this command. */
	virtual sfl::MvcCommand* Inverse() const;

	//@cmember
	/* Make a copy of this command */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Print information on this command for logging purposes. */
	virtual void Sprint(CString& strCmd);
};

///////////////////////////////////////////////////////////////////////////
// CODInsertVertexCommand inline methods

//@mfunc Gets the index to insert the vertex at.
//@rdesc The zero-based index.
inline int CODInsertVertexCommand::GetVertexIndex() const
{
	return m_nVertexIndex;
}

//@mfunc Sets the index to insert the vertex at.
//@rdesc void
//@parm The zero-based index.
inline void CODInsertVertexCommand::SetVertexIndex(const int nVertexIndex)
{
	m_nVertexIndex = nVertexIndex;
}

//@mfunc Gets the value of the vertex to insert.
//@rdesc The vertex value.
inline CPoint CODInsertVertexCommand::GetVertexPoint() const
{
	return m_ptVertex;
}

//@mfunc Sets the value of the vertex to insert.
//@rdesc void
//@parm The vertex value.
inline void CODInsertVertexCommand::SetVertexPoint(CPoint ptVertex)
{
	m_ptVertex = ptVertex;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODINSERTVERTEXCMD_H__

/////////////////////////////////////////////////////////////////////////////
