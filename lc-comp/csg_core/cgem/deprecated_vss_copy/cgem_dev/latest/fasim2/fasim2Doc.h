// fasim2Doc.h : interface of the CFasim2Doc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_FASIM2DOC_H__84E125A1_8015_4474_9851_521BB0E97BF8__INCLUDED_)
#define AFX_FASIM2DOC_H__84E125A1_8015_4474_9851_521BB0E97BF8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EqCfgData.h"

#include "HostCfgItem.h"

class CFasim2Doc : public CDocument
{
protected: // create from serialization only
	CFasim2Doc();
	DECLARE_DYNCREATE(CFasim2Doc)

// Attributes
public:
    CEqCfgData*     m_pEqCfgData;
    bool            m_bLoaded;
    
private:

public:
    fah::HostCfgItem*    m_pHostCfgItem;

// Operations
public:
    fah::HostCfgItem* CreateNewHostCfgItem();

    void AddToTitle(const char* pAdded);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFasim2Doc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CFasim2Doc();
#ifdef DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif


// Generated message map functions
protected:
	//{{AFX_MSG(CFasim2Doc)
	afx_msg void OnFileSaveAs();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FASIM2DOC_H__84E125A1_8015_4474_9851_521BB0E97BF8__INCLUDED_)
