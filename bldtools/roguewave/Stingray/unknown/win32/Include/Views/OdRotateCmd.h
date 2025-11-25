/////////////////////////////////////////////////////////////////////////////
//@doc CODRotateCommand
//@module OdRotateCmd.h | <c Declaration of the CODRotateCommand> object.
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
#ifndef __ODROTATECMD_H__
#define __ODROTATECMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODRotateCommand

//@class Rotates a set of components.
//@base public | CODCommand
class CODRotateCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODRotateCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODRotateCommand();

// Attributes
protected:
	//@cmember
	/* The angle to rotate the components by, in tenths of a degree. */
	int m_nAngle;

	//@cmember
	/* The aspect ratio of the viewport the components are being rotated in. */
	CSize m_sizeAspectRatio;

	//@cmember
	/* The horizontal values of the origins to be used to rotate the	individual components.  */
	CMap<CODComponent*,CODComponent*,float,float> m_mapOriginX;
	//@cmember
	/* The vertical values of the origins to be used to rotate the individual components. */
	CMap<CODComponent*,CODComponent*,float,float> m_mapOriginY;

public:
	//@cmember
	/* Gets the angle of rotation. */
	int GetRotation() const;
	//@cmember
	/* Sets the angle of rotation. */
	void SetRotation(const int nAngle);

	//@cmember
	/* Gets the aspect ratio of the viewport the components are being rotated in.  */
	CSize GetAspectRatio() const;
	//@cmember
	/* Sets the aspect ratio of the viewport the components are being rotated in. */
	void SetAspectRatio(const CSize sizeAspectRatio);

	//@cmember
	/* Removes all entries from both maps of origin values. */
	void ClearOrigins();
	//@cmember
	/* Gets the origin to be used for rotation for a particular component. */
	BOOL GetOrigin(CODComponent* pComp, float& fOriginX, float& fOriginY) const;
	//@cmember
	/* Sets the origin to be used for rotation for a particular component. */
	void SetOrigin(CODComponent* pComp, float fOriginX, float fOriginY);

// Operations
public:
	//@cmember
	/* Rotates the components. */
	virtual BOOL Execute();

	//@cmember
	/* Rotate the components back to their old positions. */
	virtual BOOL Unexecute();

	//@cmember
	/* Make a copy of this rotate command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Returns a list of components that are affected by this command. */
	virtual void GetUpdateSet(CODComponentSet& setUpdate) const;

	//@cmember
	/* Print information on this command for logging purposes. */
	virtual void Sprint(CString& strCmd);
};

///////////////////////////////////////////////////////////////////////////
// CODRotateCommand inline methods

//@mfunc Gets the angle of rotation.
//@rdesc The angle in tenths of a degree.
inline int CODRotateCommand::GetRotation() const
{
	return m_nAngle;
}

//@mfunc Sets the angle of rotation.
//@rdesc void
//@parm The angle to rotate, in tenths of a degree.
inline void CODRotateCommand::SetRotation(const int nAngle)
{
	m_nAngle = nAngle;
}

//@mfunc Gets the aspect ratio of the viewport the components are 
// being rotated in.
//@rdesc A CSize object representing the x to y aspect ratio.
inline CSize CODRotateCommand::GetAspectRatio() const
{
	return m_sizeAspectRatio;
}

//@mfunc Removes all entries from both maps of origin values.
//@rdesc void
inline void CODRotateCommand::ClearOrigins()
{
	m_mapOriginX.RemoveAll();
	m_mapOriginY.RemoveAll();
}

//@mfunc Gets the origin to be used for rotation for a particular component.
//@rdesc Non-zero if an origin was found for the component.
//@parm A pointer to the component whose origin we are looking for.
//@parm A reference to place the horizontal coordinate in.
//@parm A reference to place the vertical coordinate in.
inline BOOL CODRotateCommand::GetOrigin(CODComponent* pComp, float& fOriginX, float& fOriginY) const
{
	return (m_mapOriginX.Lookup(pComp, fOriginX) && m_mapOriginY.Lookup(pComp, fOriginY));
}

//@mfunc Sets the origin to be used for rotation for a particular component.
//@rdesc void
//@parm A pointer to the component whose origin is being set.
//@parm The horizontal coordinate of the origin.
//@parm The vertical coordinate of the origin.
inline void CODRotateCommand::SetOrigin(CODComponent* pComp, float fOriginX, float fOriginY)
{
	m_mapOriginX.SetAt(pComp, fOriginX);
	m_mapOriginY.SetAt(pComp, fOriginY);
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODROTATECMD_H__

/////////////////////////////////////////////////////////////////////////////
