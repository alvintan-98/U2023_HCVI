// UramLvmDoc.h: interface for the CSCUramLvmDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_URAMLVMDOC_H__7CF3BE5A_AC01_4F75_A42D_DFB5AD0A62B8__INCLUDED_)
#define AFX_URAMLVMDOC_H__7CF3BE5A_AC01_4F75_A42D_DFB5AD0A62B8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "InteractDoc.h"

class CSCInstDpin96;

class CSCUramLvmDoc:public CSCInteractDoc
{
    DECLARE_DYNAMIC_CLASS(CSCUramLvmDoc);

  public:
    CSCUramLvmDoc()
    {
    };
    CSCUramLvmDoc(CSCInstDpin96 * pInstDpin96, int iAddrBeg, int iAddrEnd,
                  wxString strAddrRadix);
    virtual ~ CSCUramLvmDoc();

    void Init(int iSectInd);
};

#endif // !defined(AFX_URAMLVMDOC_H__7CF3BE5A_AC01_4F75_A42D_DFB5AD0A62B8__INCLUDED_)
