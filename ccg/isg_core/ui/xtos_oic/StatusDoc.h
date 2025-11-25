// StatusDoc.h : interface of the StatusDoc class
//

#pragma once

// CStatusDoc document

class CStatusDoc : public CDocument
{
protected:
	DECLARE_DYNCREATE(CStatusDoc)
	CStatusDoc();

public:	
	virtual ~CStatusDoc();
	virtual void Serialize(CArchive& ar);   // overridden for document i/o
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	virtual BOOL OnNewDocument();

	DECLARE_MESSAGE_MAP()
};
