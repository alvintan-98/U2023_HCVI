/////////////////////////////////////////////////////////////////////////////
//@doc CODScaleCommand
//@module OdScaleCmd.h | Declaration of the <c CODScaleCommand> object.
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

#ifndef __ODSCALECMD_H__
#define __ODSCALECMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODScaleCommand

//@class Scales components to a percentage of their size.
//@base public | CODCommand
class CODScaleCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODScaleCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODScaleCommand();

// Attributes
protected:
	//@cmember
	/* The horizontal scaling factor. */
	float m_fScaleX;
	//@cmember
	/* The vertical scaling factor. */
	float m_fScaleY;
	//@cmember
	/* The control point of the component to use as the origin for the scaling operation.*/
	OD_CONTROL_POINT m_nControlPoint;

public:
	//@cmember
	/* Gets the scaling factors and the control point. */
	void GetScaling(float& fScaleX, float& fScaleY, OD_CONTROL_POINT& nControlPoint) const;
	//@cmember
	/* Sets the scaling factor and the control point. */
	void SetScaling(const float fScaleX, const float fScaleY, const OD_CONTROL_POINT nControlPoint = OD_CENTER);

// Operations
public:
	//@cmember
	/* Scales the components. */
	virtual BOOL Execute();

	//@cmember
	/* Creates a command which performs the inverse of this command. */
	virtual sfl::MvcCommand* Inverse() const;

	//@cmember
	/* Make a copy of this scale command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Returns a list of components that are affected by this command. */
	virtual void GetUpdateSet(CODComponentSet& setUpdate) const;

	//@cmember
	/* Print information on this command for logging purposes. */
	virtual void Sprint(CString& strCmd);
};

///////////////////////////////////////////////////////////////////////////
// CODScaleCommand inline methods

//@mfunc Gets the scaling factors and the control point.
//@rdesc void
//@parm A reference to place the horizontal scaling factor in.
//@parm A reference to place the vertical scaling factor in.
//@parm A reference to place the control point in.
inline void CODScaleCommand::GetScaling(float& fScaleX, float& fScaleY, OD_CONTROL_POINT& nControlPoint) const
{
	fScaleX = m_fScaleX;
	fScaleY = m_fScaleY;
	nControlPoint = m_nControlPoint;
}

//@mfunc Sets the scaling factors and the control point.
//@rdesc void
//@parm The horizontal scaling factor.
//@parm The vertical scaling factor.
//@parm The control point to be used as the origin for the scaling operation.
inline void CODScaleCommand::SetScaling(const float fScaleX, const float fScaleY, const OD_CONTROL_POINT nControlPoint)
{
	m_fScaleX = fScaleX;
	m_fScaleY = fScaleY;
	m_nControlPoint = nControlPoint;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODSCALECMD_H__

/////////////////////////////////////////////////////////////////////////////
