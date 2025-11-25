/////////////////////////////////////////////////////////////////////////////
//@doc CODSizeCommand
//@module OdSizeCmd.h | Declaration of the <c CODSizeCommand> class.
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
// <nl>Created: 10/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODSIZECMD_H__
#define __ODSIZECMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODSizeCommand
//
//@class The size command sets the size of one or more components. The size
// command can be used to set the width, height, or both width and height of
// the components to a given size. Sizing occurs about a fixed control point
// on the components. The command saves the position of each component in a
// map prior to execution, so that <mf CODComponent::SetPosition> can be used
// by <mf CODSizeCommand::Unexecute> to restore the position and size of the
// components.
//
//@base public | CODCommand
//
//@xref <mf CODModel::SetComponentWidth>,<mf CODModel::SetComponentHeight>,<mf CODModel::SetComponentSize>
//
class CODSizeCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODSizeCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODSizeCommand();

// Attributes
protected:
	//@cmember
	/* Size for all components. */
	CSize m_szAll;
	//@cmember
	/* The control point to use as the origin for the size operation.*/
	OD_CONTROL_POINT m_nControlPoint;
	//@cmember
	/* Maps components to their old position and size. */
	CMap<CODComponent*,CODComponent*,CODComponentPosition*,CODComponentPosition*> m_mapOldPositions;

public:
	//@cmember
	/* Sets the width for all components. */
	void SetWidth(const int nWidth);

	//@cmember
	/* Sets the height for all components. */
	void SetHeight(const int nHeight);

	//@cmember
	/* Sets the size for all components. */
	void SetSize(const CSize& szAll);

	//@cmember
	/* Sets the control point to use as the origin for the size operation. */
	void SetControlPoint(const OD_CONTROL_POINT nControlPoint);

// Operations
public:
	//@cmember
	/* Sizes the components. */
	virtual BOOL Execute();

	//@cmember
	/* Restores the previous sizes of the changed components. */
	virtual BOOL Unexecute();

	//@cmember
	/* Make a copy of this size command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Print information on this command for logging purposes. */
	virtual void Sprint(CString& strCmd);

// Implementation
public:
	//@cmember
	/* Adds a component to the list of affected components. */
	virtual void AddComponent(CODComponent* pComp);
	//@cmember
	/* Removes a component to the list of affected components. */
	virtual void RemoveComponent(CODComponent* pComp);

protected:
	//@cmember
	/*  Save the position of a component. */
	void SavePosition(CODComponent* pComp);
	//@cmember
	/*  Get the saved position of a component. */
	CODComponentPosition* GetPosition(CODComponent* pComp) const;
	//@cmember
	/* Clears all saved component positions. */
	void ClearPositions();
};

///////////////////////////////////////////////////////////////////////////
// CODSizeCommand inline methods

//@mfunc Sets the width for all components.
//@rdesc void
//@parm Width to set all components to.
inline void CODSizeCommand::SetWidth(const int nWidth)
{
	m_szAll.cx = nWidth;
}

//@mfunc Sets the height for all components.
//@rdesc void
//@parm Height to set all components to.
inline void CODSizeCommand::SetHeight(const int nHeight)
{
	m_szAll.cy = nHeight;
}

//@mfunc Sets the size for all components.
//@rdesc void
//@parm Size to set all components to.
inline void CODSizeCommand::SetSize(const CSize& szAll)
{
	m_szAll = szAll;
}

//@mfunc Sets the control point to use as the origin for the size operation.
//@rdesc void
//@parm Control point for sizing.
inline void CODSizeCommand::SetControlPoint(const OD_CONTROL_POINT nControlPoint)
{
	m_nControlPoint = nControlPoint;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODSIZECMD_H__

/////////////////////////////////////////////////////////////////////////////
