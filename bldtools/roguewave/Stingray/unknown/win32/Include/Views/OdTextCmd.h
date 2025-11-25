/////////////////////////////////////////////////////////////////////////////
//@doc CODTextCommand
//@module OdTextCmd.h | Declaration of the <c CODTextCommand> object.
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

#ifndef __ODTEXTCMD_H__
#define __ODTEXTCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODTextCommand

//@class Changes the text of components.
//@base public | CODCommand
class CODTextCommand : public CODCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODTextCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODTextCommand();

// Attributes
protected:
	//@cmember
	/* The text to change the components to. */
	CString m_strText;
	//@cmember
	/* A map containing the previous text for the components. This information is stored for undo purposes. */
	CMap<CODComponent*,CODComponent*,CString,CString> m_mapOldText;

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
	/* Removes all entries for old text. */
	void ClearOldText();
	//@cmember
	/* Gets the old text value for a component. */
	BOOL GetOldText(CODComponent* pComp, CString& strText) const;
	//@cmember
	/* Sets the old text value for a component. */
	void SetOldText(CODComponent* pComp, CString strText);

	//@cmember
	/* Clears the map to old text box bounding rectangles. */
	void ClearOldTextBoxes();
	//@cmember
	/* Look up a component's old bounding rectangle. */
	BOOL GetOldTextBox(CODComponent* pComp, CRect& rcBox) const;
	//@cmember
	/* Sets a component's old bounding rectangle. */
	void SetOldTextBox(CODComponent* pComp, CRect rcBox);

	//@cmember
	/* Recursively calculates new text boxes. */
	void CalculateTextBoxes(CODComponent* pComp);

public:
	//@cmember
	/* Gets the text to change the components to. */
	CString GetText() const;
	//@cmember
	/* Sets the text to change the components to. */
	void SetText(const LPCTSTR lpszText);

// Operations
public:
	//@cmember
	/* Sets the text of the components. */
	virtual BOOL Execute();

	//@cmember
	/* Restores the old text of the components. */
	virtual BOOL Unexecute();

	//@cmember
	/* Make a copy of this text command. */
	virtual sfl::MvcCommand* Dup() const;

	//@cmember
	/* Set mapping mode and extents used to calculate text boxes. */
	void SetCoordinateMapping(CDC* pDC);

	//@cmember
	/* Print information on this command for logging purposes. */
	virtual void Sprint(CString& strCmd);
};

///////////////////////////////////////////////////////////////////////////
// CODTextCommand inline methods

//@mfunc Gets the text to change the components to.
//@rdesc The text.
inline CString CODTextCommand::GetText() const
{
	return m_strText;
}

//@mfunc Sets the text to set the components to.
//@rdesc void
//@parm The new text.
inline void CODTextCommand::SetText(const LPCTSTR lpszText)
{
	m_strText = lpszText;
}

//@mfunc Removes all old text entries.
//@rdesc void
inline void CODTextCommand::ClearOldText()
{
	m_mapOldText.RemoveAll();
}

//@mfunc Gets the old text for a particular component.
//@rdesc TRUE if an old text entry was found.
//@parm A pointer to the component to get the old text for.
//@parm A reference to place the old text into.
inline BOOL CODTextCommand::GetOldText(CODComponent* pComp, CString& strText) const
{
	return m_mapOldText.Lookup(pComp, strText);
}

//@mfunc Sets the old points for a particular component.
//@rdesc void
//@parm A pointer to the component whose information is being saved.
//@parm The old text.
inline void CODTextCommand::SetOldText(CODComponent* pComp, CString strText)
{
	m_mapOldText.SetAt(pComp, strText);
}

//@mfunc Clears all saved text box bounding rectangles.
//@rdesc void
inline void CODTextCommand::ClearOldTextBoxes()
{
	m_mapOldTextBoxes.RemoveAll();
}

//@mfunc Retrieves an old text box given its corresponding component.
//@rdesc Non-zero if the old text box was found.
//@parm A pointer to the component.
//@parm A reference to the components' bounding rectangle.
inline BOOL CODTextCommand::GetOldTextBox(CODComponent* pComp, CRect& rcBox) const
{
	return m_mapOldTextBoxes.Lookup(pComp, rcBox);
}

//@mfunc Maps a component to its old bounding rectangle.
//@rdesc void
//@parm A pointer to the component.
//@parm The components' bounding rectangle.
inline void CODTextCommand::SetOldTextBox(CODComponent* pComp, CRect rcBox)
{
	m_mapOldTextBoxes.SetAt(pComp, rcBox);
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODTEXTCMD_H__

/////////////////////////////////////////////////////////////////////////////
