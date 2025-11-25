/////////////////////////////////////////////////////////////////////////////
//@doc CODDeleteVertexCommand
//@module OdDeleteVertexCmd.h | Declaration of the 
// <c CODDeleteVertexCommand> object.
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
#ifndef __ODDELETEVERTEXCMD_H__
#define __ODDELETEVERTEXCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODDeleteVertexCommand

//@class Deletes a vertex from components.
//@base public | CODCommand
class CODDeleteVertexCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODDeleteVertexCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODDeleteVertexCommand();

// Attributes
protected:
	//@cmember
	/* The index of the vertex to delete. */
	int m_nVertexIndex;
	//@cmember
	/* A map of components to the values of the points that were
	   deleted. This information is saved for undo purposes. */
	CMap<CODComponent*,CODComponent*,CPoint,CPoint> m_mapOldVertices;

public:
	//@cmember
	/* Gets the index of the vertex to be deleted. */
	int GetVertexIndex() const;
	//@cmember
	/* Sets the index of the vertex to be deleted. */
	void SetVertexIndex(const int nVertexIndex);

	//@cmember
	/* Removes all entries from the map of old vertices. */
	void ClearOldVertices();
	//@cmember
	/* Gets the value of the old, deleted vertex of a particular  */
	// component.
	BOOL GetOldVertex(CODComponent* pComp, CPoint& ptVertex) const;
	//@cmember
	/* Saves the value of the deleted vertex for a component. */
	void SetOldVertex(CODComponent* pComp, CPoint ptVertex);

// Operations
public:
	//@cmember
	/* Deletes the vertex from the components. */
	virtual BOOL Execute();

	//@cmember
	/* Perform the opposite action of what the command represents. */
	virtual BOOL Unexecute();

	//@cmember
	/* Make a copy of this delete vertex command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Print information on the command for logging purposes. */
	virtual void Sprint(CString& strCmd);
};

///////////////////////////////////////////////////////////////////////////
// CODDeleteVertexCommand inline methods

//@mfunc Get the index of the vertex to be deleted.
//@rdesc The zero-based index of the vertex.
inline int CODDeleteVertexCommand::GetVertexIndex() const
{
	return m_nVertexIndex;
}

//@mfunc Sets the index of the vertex to be deleted.
//@rdesc void
//@parm The zero-based index.
inline void CODDeleteVertexCommand::SetVertexIndex(const int nVertexIndex)
{
	m_nVertexIndex = nVertexIndex;
}

//@mfunc Removes all entries from the list of saved vertices.
//@rdesc void
inline void CODDeleteVertexCommand::ClearOldVertices()
{
	m_mapOldVertices.RemoveAll();
}

//@mfunc Gets the value of the deleted vertex for a component.
//@rdesc Non-zero if a saved value was found.
//@parm A pointer to the component whose vertex we are looking up.
//@parm A reference to the point to place the old value in.
inline BOOL CODDeleteVertexCommand::GetOldVertex(CODComponent* pComp, CPoint& ptVertex) const
{
	return m_mapOldVertices.Lookup(pComp, ptVertex);
}

//@mfunc Sets the old value of the deleted vertex for a component.
//@rdesc void
//@parm A pointer to the component whose vertex saving.
//@parm The point to save.
inline void CODDeleteVertexCommand::SetOldVertex(CODComponent* pComp, CPoint ptVertex)
{
	m_mapOldVertices.SetAt(pComp, ptVertex);
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODDELETEVERTEXCMD_H__

/////////////////////////////////////////////////////////////////////////////
