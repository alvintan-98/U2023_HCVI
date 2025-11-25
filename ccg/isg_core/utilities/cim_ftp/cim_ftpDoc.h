// cim_ftpDoc.h : interface of the CCim_ftpDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_CIM_FTPDOC_H__D64CDF14_9BD2_4D28_A01A_8BD3E67ACF05__INCLUDED_)
#define AFX_CIM_FTPDOC_H__D64CDF14_9BD2_4D28_A01A_8BD3E67ACF05__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CCim_ftpDoc : public CDocument
{
protected: // create from serialization only
	CCim_ftpDoc();
	DECLARE_DYNCREATE(CCim_ftpDoc)

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCim_ftpDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CCim_ftpDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CCim_ftpDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CIM_FTPDOC_H__D64CDF14_9BD2_4D28_A01A_8BD3E67ACF05__INCLUDED_)
