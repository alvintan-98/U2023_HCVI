/////////////////////////////////////////////////////////////////////////////
//@doc CODAnchorSymbol 
//@module OdAnchorSymbol.h | Interface of the <c CODAnchorSymbol> class.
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
// <nl>Created: 7/98
//
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODANCHORSYMBOL_H__
#define __ODANCHORSYMBOL_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODAnchorSymbol
//
//@class The anchor symbol is used to provide a hyperlink to other objects.
//
// An anchor symbol is just a symbol that responds to a double-click by
// opening or jumping to another object. The virtual method
// <mf CODAnchorSymbol::Open> defines how the symbol behaves when a jump
// occurs.
//
//@base public | CODSymbolComponent
//@xref <c CODDocViewAnchor>
//
class CODAnchorSymbol : public CODSymbolComponent
{
	DECLARE_SERIAL(CODAnchorSymbol)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODAnchorSymbol();
	//@cmember
	/* Copy constructor. */
	CODAnchorSymbol(const CODAnchorSymbol& src);
	//@cmember
	/* Destructor. */
	virtual ~CODAnchorSymbol();

	//@cmember
	/* Assignment operator. */
	CODAnchorSymbol& operator=(const CODAnchorSymbol& src);

	//@cmember
	/* Create a duplicate copy of this object. */
	virtual CODComponent* Dup() const;

// Operations
public:
	//@cmember
	/* Called by the framework when the component is double-clicked. */
	virtual BOOL OnDoubleClick();

	//@cmember
	/* Opens the object linked to this anchor. */
	virtual BOOL Open();

	//@cmember
	/* Serialize the component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODAnchorSymbol)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

///////////////////////////////////////////////////////////////////////////
// CODAnchorSymbol inline methods

//@mfunc Called by the framework when the component is double-clicked.
//@rdesc void
inline BOOL CODAnchorSymbol::OnDoubleClick()
{
	return Open();
}

/////////////////////////////////////////////////////////////////////////////
// CODDocViewAnchor
//
//@class Provides a hyperlink to an MFC document.
//
// This type of anchor symbol encapsulates an MFC document template and
// a document name. When the link is opened, the document template is
// used to open a document and view.
//
//@base public | CODAnchorSymbol
//
class CODDocViewAnchor : public CODAnchorSymbol
{
	DECLARE_SERIAL(CODDocViewAnchor)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODDocViewAnchor(CDocTemplate* pDocTemplate = NULL);
	//@cmember
	/* Copy constructor. */
	CODDocViewAnchor(const CODDocViewAnchor& src);
	//@cmember
	/* Destructor. */
	virtual ~CODDocViewAnchor();

	//@cmember
	/* Assignment operator. */
	CODDocViewAnchor& operator=(const CODDocViewAnchor& src);

	//@cmember
	/* Create a duplicate copy of this object. */
	virtual CODComponent* Dup() const;

// Attributes
protected:
	//@cmember
	/* Pointer to the document template to link to. */
	CDocTemplate* m_pDocTemplate;
	//@cmember
	/* Name of document to link to. */
	CString m_strPathName;
	//@cmember
	/* Document title. */
	CString m_strTitle;

// Operations
public:
	//@cmember
	/* Get the document template attached to this anchor. */
	virtual CDocTemplate* GetDocTemplate();

	//@cmember
	/* Set the document template to use for opening linked documents.*/
	virtual void SetDocTemplate(CDocTemplate* pDocTemplate);

	//@cmember
	/* Set the path and file name. */
	virtual void SetPathName(LPCTSTR lpszPathName);

	//@cmember
	/* Return the path and file name. */
	const CString& GetPathName() const;

	//@cmember
	/* Set the document title. */
	virtual void SetTitle(LPCTSTR lpszTitle);

	//@cmember
	/* Return the document title. */
	const CString& GetTitle() const;

	//@cmember
	/* Open the named document using the given document template. */
	virtual BOOL Open();

	//@cmember
	/* Return a pointer to the most recently opened document. */
	virtual CDocument* GetDocument();

	//@cmember
	/* Serialize the component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODDocViewAnchor)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();
};

///////////////////////////////////////////////////////////////////////////
// CODDocViewAnchor inline methods

//@mfunc Get the document template attached to this anchor.
//@rdesc Pointer to an MFC document template. 
inline CDocTemplate* CODDocViewAnchor::GetDocTemplate()
{
	return m_pDocTemplate;
}

//@mfunc Set the document template to use for opening linked documents.
//@rdesc void
//@parm Pointer to an MFC document template.
inline void CODDocViewAnchor::SetDocTemplate(CDocTemplate* pDocTemplate)
{
	m_pDocTemplate = pDocTemplate;
}

//@mfunc Return the path and file name.
//@rdesc Reference to the path name string.
inline const CString& CODDocViewAnchor::GetPathName() const
{
	return m_strPathName;
}

//@mfunc Return the document title.
//@rdesc Reference to the title string.
inline const CString& CODDocViewAnchor::GetTitle() const
{
	return m_strTitle;
}

///////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODANCHORSYMBOL_H__

///////////////////////////////////////////////////////////////////////////
