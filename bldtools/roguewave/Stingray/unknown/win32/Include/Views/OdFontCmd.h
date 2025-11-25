/////////////////////////////////////////////////////////////////////////////
//@doc CODFontCommand
//@module OdFontCmd.h | Interface of the <c CODFontCommand> class.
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
#ifndef __ODFONTCMD_H__
#define __ODFONTCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODFontCommand

//@class Set the font property of a component.
//@base public | CODPropertyCommand
class CODFontCommand : public CODPropertyCommand
{
	MVC_DECLARE_COMMAND()

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODFontCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODFontCommand();

// Attributes
protected:
	//@cmember
	/* Maps components to their old bounding rectangles (kept for undo purposes). */
	CMap<CODComponent*,CODComponent*,CRect,CRect> m_mapOldTextBoxes;

	//@cmember
	/* Mapping mode for DC used to calculate text boxes. */
	int m_nMapMode;
	//@cmember
	/* Window extents for DC used to calculate text boxes. */
	CSize m_szWndExt;
	//@cmember
	/* Viewport extents for DC used to calculate text boxes. */
	CSize m_szVpExt;

	//@cmember
	/* Clears the map to old text box bounding rectangles. */
	void ClearOldTextBoxes();
	//@cmember
	/* Look up a component's old bounding rectangle. */
	BOOL GetOldTextBox(CODComponent* pComp, CRect& rcBox) const;
	//@cmember
	/* Sets a component's old bounding rectangle. */
	void SetOldTextBox(CODComponent* pComp, const CRect& rcBox);

// Operations
public:
	//@cmember
	/* Executes the font change. */
	virtual BOOL Execute();

	//@cmember
	/* Undoes the font change. */
	virtual BOOL Unexecute();

	//@cmember
	/* Make a copy of this font command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Set mapping mode and extents used to calculate text boxes. */
	void SetCoordinateMapping(CDC* pDC);

	//@cmember
	/* Print information on this font command for logging/debugging purposes. */
	virtual void Sprint(CString& strCmd);

// Implementation
protected:
	//@cmember
	/* Recursively stores components' text boxes. */
	void SaveTextBoxes(CODComponent* pComp);
	//@cmember
	/* Recursively calculates new text boxes. */
	void CalculateTextBoxes(CODComponent* pComp);
	//@cmember
	/* Recursively restores components' text boxes. */
	void RestoreTextBoxes(CODComponent* pComp);
};

/////////////////////////////////////////////////////////////////////////////
// CODFontCommand inline methods

//@mfunc Clears all saved text box bounding rectangles.
//@rdesc void
inline void CODFontCommand::ClearOldTextBoxes()
{
	m_mapOldTextBoxes.RemoveAll();
}

//@mfunc Retrieves an old text box given its corresponding component.
//@rdesc Non-zero if the old text box was found.
//@parm A pointer to the component.
//@parm A reference to the components' bounding rectangle.
inline BOOL CODFontCommand::GetOldTextBox(CODComponent* pComp, CRect& rcBox) const
{
	return m_mapOldTextBoxes.Lookup(pComp, rcBox);
}

//@mfunc Maps a component to its old bounding rectangle.
//@rdesc void
//@parm A pointer to the component.
//@parm The components' bounding rectangle.
inline void CODFontCommand::SetOldTextBox(CODComponent* pComp, const CRect& rcBox)
{
	m_mapOldTextBoxes.SetAt(pComp, rcBox);
}

/////////////////////////////////////////////////////////////////////////////
// CODFontCommand member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODFONTCMD_H__

/////////////////////////////////////////////////////////////////////////////
