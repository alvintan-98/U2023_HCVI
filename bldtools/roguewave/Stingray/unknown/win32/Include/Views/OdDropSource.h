/////////////////////////////////////////////////////////////////////////////
//@doc CODDropSource
//@module OdDropSource.h | Interface of the <c CODDropSource> class.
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
// <nl>Created: 02/98
//
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODDROPSOURCE_H__
#define __ODDROPSOURCE_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODDropSource

//@class OLE drop source.
//@base public | COleDropSource
class CODDropSource : public COleDropSource
{
public:
	//@cmember
	/* Constructor. */
	CODDropSource();
	//@cmember
	/* Destructor. */
	virtual ~CODDropSource();

// Overrides
public:
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(COleTestView)
	//}}AFX_VIRTUAL

// Implementation
public:
	//@cmember
	/* Provides feedback to the user about the drag and drop action. */
	virtual SCODE GiveFeedback(DROPEFFECT dropEffect);

#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

// Generated message map functions
protected:
	//{{AFX_MSG(CODDropSource)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CODDropSource inline methods

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODDROPSOURCE_H__

/////////////////////////////////////////////////////////////////////////////
