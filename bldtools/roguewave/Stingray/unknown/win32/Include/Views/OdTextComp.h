/////////////////////////////////////////////////////////////////////////////
//@doc CODTextComponent
//@module OdTextComp.h | Interface of the <c CODTextComponent> class.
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
// <nl>Created: 11/97
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODTEXTCOMP_H__
#define __ODTEXTCOMP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

#include <Foundation\Patterns\MFC\Collect.h>
#include <foundation\mvc\mfc\mvcviewport.h>


class CODTextCompEdit; // forward reference
class CODLineBreakSet; // forward reference


/////////////////////////////////////////////////////////////////////////////
// CODTextComponent
//
//@class The text component supports single and multiple lines of text,
// horizontal and vertical alignment, rotation, and editing. The following
// properties can be used to configure its behavior.
//
// OD_PROP_FONT - Determines the font to use for the text.
//
// OD_PROP_MULTILINE - Boolean property that toggles between single and
// muliple line text.
//
// OD_PROP_WORDBREAK - Boolean property that enables and disables automatic
// word wrap.
//
// OD_PROP_VERT_ALIGNMENT - Integer property that can have the following
// values (DT_TOP, DT_VCENTER, DT_BOTTOM).
//
// OD_PROP_HORZ_ALIGNMENT  - Integer property that can have the following
// values (DT_LEFT, DT_CENTER, DT_RIGHT).
//
// Like most other components, the text component also supports edit, line,
// and fill properties (OD_PROP_EDIT, OD_PROP_LINE, OD_PROP_FILL).
//
// The <mf CODTextComponent::GetFormat> method examines the properties and
// returns a flag value compatible with the Windows GDI function DrawText.
// The <mf CODTextComponent::DrawText> method is similar in behavior to the
// Windows GDI DrawText function.
//
// When <mf CODTextComponent::BeginEdit> is called to the edit the text, an
// edit control is created and the component is rotated back to zero degrees
// for the duration of the edit action. The m_nSaveAngle member variable saves
// the rotation value so that when editing is complete, the component can be
// rotated back to the original angle.
//
// The <mf CODTextComponent::CalcLineBreaks> method is used to determine
// where line breaks occur in the text buffer. It populates a <c CODLineBreakSet>
// object that describes the position and size of each line. The text buffer may
// contain hard line breaks (carriage returns). If the OD_PROP_WORDBREAK
// property is TRUE, then CalcLineBreaks will determine where lines wrap as
// well.
//
// The following properties are added to the component by this class:
//
// OD_PROP_LINE, OD_PROP_FILL, OD_PROP_FONT, OD_PROP_WORDBREAK,
// OD_PROP_MULTILINE, OD_PROP_HORZ_ALIGNMENT, OD_PROP_VERT_ALIGNMENT, OD_PROP_AUTOSIZE
//
//@base public | CODPointComponent
//
//@xref <t Component Property Identifiers>
//
//@xref <t Component Property Identifiers>
//
class CODTextComponent : public CODPointComponent
{
	DECLARE_SERIAL(CODTextComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODTextComponent();

	//@cmember
	/* Copy constructor. */
	CODTextComponent(const CODTextComponent& src);

	//@cmember
	/* Destructor. */
	virtual ~CODTextComponent();

	//@cmember
	/* Creates the text component given a bounding box. */
	BOOL Create(CRect& rcBox, CDC* pDC);

	//@cmember
	/* Creates the text component given a center point. */
	BOOL Create(CPoint ptLog, CDC* pDC);

	//@cmember
	/* Assignment operator. */
	CODTextComponent& operator=(const CODTextComponent& src);

	//@cmember
	/* Create a duplicate copy of this object. */
	virtual CODComponent* Dup() const;

// Attributes
protected:
	//@cmember
	/* The text to draw. */
	CString m_strText;

	//@cmember
	/* Edit control for modifying text. */
	CODTextCompEdit* m_pEdit;

	//@cmember
	/* Edit font used for modifying the text. */
	CFont* m_pEditFont;

	//@cmember
	/* Saves the angle of rotation while text component is in edit mode. */
	int m_nSaveAngle;

// Operations
public:

	/////////////////////////////////////////////////////////////////////////
	// Property access

	//@cmember
	/* Gets the text that is drawn. */
	const CString& GetText() const;

	//@cmember
	/* Sets the text to be drawn. */
	virtual void SetText(const LPCTSTR lpszText);

	//@cmember
	/* Returns the format properties as a bit field. */
	UINT GetFormat() const;

	/////////////////////////////////////////////////////////////////////////
	// Size and bounds

	//@cmember
	/* Calculate the size occupied by the text in logical units. */
	virtual CSize CalcTextSize(CDC* pDC);

	//@cmember
	/* Calculate the margins in logical units. */
	virtual CRect CalcTextMargins(CDC* pDC);

	//@cmember
	/* Calculate the size of the text border in logical units. */
	virtual CSize CalcTextBorder(CDC* pDC);

	//@cmember
	/* Calculate the bounding points so that they match the dimensions of the text.*/
	virtual void SizeToText(const OD_CONTROL_POINT ctlPt = OD_CENTER, CDC* pDC = 0);

	//@cmember
	/* Calculate the bounding points so that the width/height are greater than or equal to the size of the text.*/
	virtual void GrowToText(const OD_CONTROL_POINT ctlPt = OD_CENTER, CDC* pDC = 0);

	//@cmember
	/* Gets the dimensions of the text box. */
	CRect GetTextBox() const;

	//@cmember
	/* Sets the dimensions of the text box. */
	void SetTextBox(CRect rcBox);

	//@cmember
	/* Returns the current angle of rotation for the text. */
	int GetAngle() const;

	//@cmember
	/* Return handle points (none for edit mode). */
	virtual void GetHandles(CODPointArray* pHandleArray, BOOL bVertexHandles = FALSE);

	/////////////////////////////////////////////////////////////////////////
	// Multi-line operations

	//@cmember
	/* Calculates the line breaks for the text buffer. */
	int CalcLineBreaks(CDC* pDC, CODLineBreakSet& setBreaks);

	/////////////////////////////////////////////////////////////////////////
	// Editing

	//@cmember
	/* Indicates whether text component in edit mode or not. */
	BOOL IsEditing() const;

	//@cmember
	/* Puts the text component into edit mode. */
	virtual BOOL BeginEdit(sfl::MvcViewport* pContainer);

	//@cmember
	/* Returns the text in the edit control. */
	CString GetEditText() const;
	
	//@cmember
	/* Sets the text in the edit control. */
	virtual void SetEditText(const LPCTSTR lpszText);
	
	//@cmember
	/* Transfers the text from the edit control to the text component. */
	virtual void SaveEdit();
	
	//@cmember
	/* Closes the edit control and ends edit mode. */
	virtual void CancelEdit();
	
	//@cmember
	/* Updates the edit control to reflect change in text component properties. */
	virtual void UpdateEdit(const sfl::MvcViewport* pContainer);

	//@cmember
	/* Gets a pointer to the edit control. */
	CEdit* GetEditControl();

	//@cmember
	/* Return a brush that can be used to paint the edit control. */
	virtual HBRUSH GetCtlBrush(CDC* pDC);

// Implementation
public:
	//@cmember
	/* Adjust other vertices to stay synchronized with the move of the given vertex.*/
	virtual OD_MOVEVERTEX_RC CalculateMovedVertices(int nIndex, int nOffsetX, int nOffsetY);

	//@cmember
	/* Draws the text. */
	virtual void OnDraw(CDC* pDC);

	//@cmember
	/* Serializes the text component. */
	virtual void Serialize(CArchive& ar);

protected:
	//@cmember
	/* Draws the text. */
	void DrawText(CDC* pDC);

	//@cmember
	/* Positions the edit control and makes it visible. */
	void DrawEdit(CDC* pDC);

	/////////////////////////////////////////////////////////////////////////
	// Property Map
	SFL_PROPERTY_MAP(CODTextComponent)

	/////////////////////////////////////////////////////////////////////////
	// Internal Helper functions.
private:
	bool RegisterProperties();

public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////
// CODTextComponent inline methods

//@mfunc Gets the text drawn.
//@rdesc The text.
inline const CString& CODTextComponent::GetText() const 
{ 
	return m_strText; 
}

//@mfunc Sets the text to be drawn.
//@rdesc void
//@parm The new text.
inline void CODTextComponent::SetText(const LPCTSTR lpszText) 
{ 
	m_strText = lpszText;
}

//@mfunc Indicates whether text component in edit mode or not.
//@rdesc Non-zero if in edit mode; otherwize zero.
inline BOOL CODTextComponent::IsEditing() const
{
	return (m_pEdit != NULL);
}

/////////////////////////////////////////////////////////////////////////////
// CODLineBreakSet
//
//@class This class encapsulates an array of DWORD integers that represent
// the position and length lines in a text buffer. Each element in the
// array is a DWORD, where the LOWORD is the position of the line and the
// HIWORD is the length of the line.
//
//@base public | CCArray_T
//
class CODLineBreakSet : public sfl::CCArray_T<DWORD, DWORD>
{
public:
	//@cmember
	/* Get the position of a given line. */
	int GetLinePos(const int nLineIdx) const;
	//@cmember
	/* Get the length of a given line. */
	int GetLineLen(const int nLineIdx) const;
	//@cmember
	/* Set the position of a given line. */
	void SetLinePos(const int nLineIdx, const int nPos);
	//@cmember
	/* Set the length of a given line. */
	void SetLineLen(const int nLineIdx, const int nLen);
	//@cmember
	/* Retrieve a line from the given buffer. */
	CString GetLine(const CString& strBuf, const int nLineIdx);
};

/////////////////////////////////////////////////////////////////////////////
// CODTextCompEdit
//
//@class Text component edit control
//
//@base public | CEdit
//
class CODTextCompEdit : public CEdit
{
public:
	CODTextCompEdit(CODTextComponent* pTextComp = NULL);

	//@cmember
	/* Pre-translate message override. */
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	//@cmember,menum
	/* Key down notification. */
	enum {
		IDN_ONRETURN = 100,  //@@emem Notify code when edit control notifies parent.
	};

protected:
	CODTextComponent* m_pTextComp;
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODTEXTCOMP_H__

/////////////////////////////////////////////////////////////////////////////
