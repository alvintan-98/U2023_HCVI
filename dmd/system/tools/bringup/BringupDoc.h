// BringupDoc.h: interface for the CSCBringupDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BRINGUPDOC_H__8D492D3C_AA32_4C22_B874_0C67D2E51460__INCLUDED_)
#define AFX_BRINGUPDOC_H__8D492D3C_AA32_4C22_B874_0C67D2E51460__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "wx/docview.h"
//#include "wx/cmdproc.h"


class CSCBringupDoc:public wxDocument
{
    DECLARE_DYNAMIC_CLASS(CSCBringupDoc)
  private:
  public:
    virtual bool OnSaveDocument(const wxString & sFilename);
    virtual bool OnOpenDocument(const wxString & sFilename);
    virtual bool IsModified(void) const;
    virtual void Modify(bool bMod);

    virtual bool SaveAs();

      CSCBringupDoc(void)
    {
    }
     ~CSCBringupDoc(void)
    {
    }

  private:
    static wxString m_strLastSaveAsDir;
};

#endif // !defined(AFX_BRINGUPDOC_H__8D492D3C_AA32_4C22_B874_0C67D2E51460__INCLUDED_)
