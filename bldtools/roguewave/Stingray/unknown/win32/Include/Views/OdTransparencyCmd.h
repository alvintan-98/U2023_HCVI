/////////////////////////////////////////////////////////////////////////////
//@doc CODTransparencyCommand
//@module OdTransparencyCmd.h | Declaration of the <c CODTransparencyCommand> object.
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
#pragma once
#ifndef __ODTRANSPARENCYCMD_H__
#define __ODTRANSPARENCYCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODTransparencyCommand

//@class Changes the Transparency of components.
//@base public | CODCommand
class CODTransparencyCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODTransparencyCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODTransparencyCommand();

// Attributes
protected:
	//@cmember
	/* The transparent value to change the components to. */
	BOOL m_bTransparent;

	//@cmember
	/* The transparent color to use for the components. */
	COLORREF m_clrTransparent;

	//@cmember
	/* Non-zero indicates the transparency flag should be set. */
	BOOL m_bSetTransparent;

	//@cmember
	/* Non-zero indicates the transparency color should be set. */
	BOOL m_bSetTransparentColor;

	//@cmember
	/* A map containing the old transparent values of the components. 
	   These are stored for undo purposes. */
	CMap<CODComponent*,CODComponent*,BOOL,BOOL> m_mapOldTransparent;

	//@cmember
	/* A map containing the old transparent colors of the components. 
	   These are stored for undo purposes.*/
	CMap<CODComponent*,CODComponent*,COLORREF,COLORREF> m_mapOldTransparentClr;

public:
	//@cmember
	/* Gets the transparent value that the components will be switched to. */
	BOOL GetTransparent() const;

	//@cmember
	/* Sets the transparent value that the components will be switched to. */
	void SetTransparent(BOOL bTransparent);

	//@cmember
	/* Gets the transparent color that the components will be switched to. */
	COLORREF GetTransparentColor() const;

	//@cmember
	/* Sets the transparent color that the components will be switched to. */
	void SetTransparentColor(COLORREF clrTransparent);

	//@cmember
	/* Gets whether the command is set to alter the transparency flag. */
	BOOL CmdGetTransparent() const;

	//@cmember
	/* Sets whether the command should alter the transparency flag. */
	void CmdSetTransparent(BOOL bSetTransparent);

	//@cmember
	/* Gets whether the command is set to alter the transparency color. */
	BOOL CmdGetTransparentColor() const;

	//@cmember
	/* Sets whether the command should alter the transparency color. */
	void CmdSetTransparentColor(BOOL bSetTransparentColor);

	//@cmember
	/* Removes all entries from the map of old transparency values. */
	void ClearOldTransparentValues();

	//@cmember
	/* Removes all entries from the map of old transparency color values. */
	void ClearOldTransparentColorValues();

	//@cmember
	/* Gets the old transparency for a particular component. */
	BOOL GetOldTransparent(CODComponent* pComp, BOOL& bTransparent) const;

	//@cmember
	/* Sets the old transparency for a particular component. */
	void SetOldTransparent(CODComponent* pComp, BOOL bTransparent);

	//@cmember
	/* Gets the old transparency for a particular component. */
	COLORREF GetOldTransparentColor(CODComponent* pComp, COLORREF& clrTransparent) const;

	//@cmember
	/* Gets the old transparency for a particular component. */
	void SetOldTransparentColor(CODComponent* pComp, COLORREF clrTransparent);

	//@cmember
	/* Clears all old transparency flag values. */
	void ClearOldTranspValues();

	//@cmember
	/* Clears all old transparency color values. */
	void ClearOldTranspColorValues();

// Operations
public:
	//@cmember
	/* Change the transparency state of the components. */
	virtual BOOL Execute();

	//@cmember
	/* Restores the old transparency values of the components. */
	virtual BOOL Unexecute();

	//@cmember
	/* Make a copy of this transparency command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Print information on this command for logging purposes. */
	virtual void Sprint(CString& strCmd);
};

///////////////////////////////////////////////////////////////////////////
// CODTransparencyCommand inline methods

//@mfunc Gets the transparency value to set the components to.
//@rdesc The transparency value.
inline BOOL CODTransparencyCommand::GetTransparent() const
{
	return m_bTransparent;
}

//@mfunc Sets the transparency value to set the components to.
//@rdesc void
//@parm The new transparency value.
inline void CODTransparencyCommand::SetTransparent(BOOL bTransparent)
{
	m_bTransparent = bTransparent;
	m_bSetTransparent = TRUE;
}

//@mfunc Gets the transparency color value to set the components to.
//@rdesc The transparency color value.
inline COLORREF CODTransparencyCommand::GetTransparentColor() const
{
	return m_clrTransparent;
}

//@mfunc Sets the transparency color value to set the components to.
//@rdesc void
//@parm The new transparency value.
inline void CODTransparencyCommand::SetTransparentColor(COLORREF clrTransparent)
{
	m_clrTransparent = clrTransparent;
	m_bSetTransparentColor = TRUE;
}

//@mfunc Gets whether the transparency flag is set by the command.
//@rdesc Non-zero indicates the transparency flag is being set.
inline BOOL CODTransparencyCommand::CmdGetTransparent() const
{
	return m_bSetTransparent;
}

//@mfunc Sets whether the transparency flag is to be changed by the command.
//@rdesc void
//@parm Non-zero indicates the transparency flag is to be set.
inline void CODTransparencyCommand::CmdSetTransparent(BOOL bSetTransparent)
{
	m_bSetTransparent = bSetTransparent;
}

//@mfunc Gets whether the transparency color is set by the command.
//@rdesc Non-zero indicates the transparency color is being set.
inline BOOL CODTransparencyCommand::CmdGetTransparentColor() const
{
	return m_bSetTransparentColor;
}

//@mfunc Gets whether the transparency color is to be changed by the command.
//@rdesc void
//@parm Non-zero indicates the transparency color is to be set.
inline void CODTransparencyCommand::CmdSetTransparentColor(BOOL bSetTransparentColor)
{
	m_bSetTransparentColor = bSetTransparentColor;
}

//@mfunc Removes all entries from the map of old transparency values.
//@rdesc void
inline void CODTransparencyCommand::ClearOldTransparentValues()
{
	m_mapOldTransparent.RemoveAll();
}

//@mfunc Removes all entries from the map of old transparency color values.
//@rdesc void
inline void CODTransparencyCommand::ClearOldTransparentColorValues()
{
	m_mapOldTransparentClr.RemoveAll();
}

//@mfunc Gets the old transparency flag value for a particular component.
//@rdesc Non-zero if the old transparency flag value could be found.
//@parm A pointer to the component whose old transparency flag value is being looked up.
//@parm A reference to place the old transparency flag value in.
inline BOOL CODTransparencyCommand::GetOldTransparent(CODComponent* pComp, BOOL& bOldTransparent) const
{
	return m_mapOldTransparent.Lookup(pComp, bOldTransparent);
}

//@mfunc Sets the old transparency flag value for a particular component.
//@rdesc void
//@parm A pointer to the component whose old transparency flag value is being looked up.
//@parm The new value for the old transparency flag.
inline void CODTransparencyCommand::SetOldTransparent(CODComponent* pComp, BOOL bOldTransparent)
{
	m_mapOldTransparent.SetAt(pComp, bOldTransparent);
}

//@mfunc Gets the old value of the transparency color value for a particular component.
//@rdesc Non-zero if the old transparency color value could be found.
//@parm A pointer to the component whose old transparency color value is being looked up.
//@parm A reference to place the old transparency color value in.
inline COLORREF CODTransparencyCommand::GetOldTransparentColor(CODComponent* pComp, COLORREF& clrOldTransparent) const
{
	return m_mapOldTransparentClr.Lookup(pComp, clrOldTransparent);
}
//@mfunc Sets the old value of the transparency color value for a particular component.
//@rdesc void
//@parm A pointer to the component whose old transparency color value is being looked up.
//@parm The new color value for the old transparency.
inline void CODTransparencyCommand::SetOldTransparentColor(CODComponent* pComp, COLORREF clrOldTransparent)
{
	m_mapOldTransparentClr.SetAt(pComp, clrOldTransparent);
}

//@mfunc Clears all old transparency flag values.
inline void CODTransparencyCommand::ClearOldTranspValues()
{
	m_mapOldTransparent.RemoveAll();
}

//@mfunc Clears all old transparency color values.
inline void CODTransparencyCommand::ClearOldTranspColorValues()
{
	m_mapOldTransparentClr.RemoveAll();
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODTRANSPARENCYCMD_H__

/////////////////////////////////////////////////////////////////////////////
