// oicDoc.h : interface of the CoicDoc class
//

#pragma once

class CoicDoc : public CDocument
{
protected: // create from serialization only
	CoicDoc();
	DECLARE_DYNCREATE(CoicDoc)

// Attributes
public:

// Operations
public:

// Overrides
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);

// Implementation
public:
	virtual ~CoicDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
};


