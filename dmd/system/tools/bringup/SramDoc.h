// SramDoc.h: interface for the CSCSramDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SRAMDOC_H__95C54F0F_B9B4_4C96_AE11_1DBAEAFBFBF2__INCLUDED_)
#define AFX_SRAMDOC_H__95C54F0F_B9B4_4C96_AE11_1DBAEAFBFBF2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "wx/docview.h"

#include "DramDoc.h"

class CSCInstDpin96;

///////////////////////////////////////////////////////////////////////////////////
//        CSCSramDoc

class CSCSramDoc:public CSCDramDoc
{
    DECLARE_DYNAMIC_CLASS(CSCSramDoc)

  public:
    CSCSramDoc()
    {
    };
    CSCSramDoc(CSCInstDpin96 * pInstDpin96, int iSramInd, int iRegAddrBeg,
               int iRegAddrEnd, wxString strAddrRadix,
               const ChanRangeList * pChanRangeList);
    virtual ~ CSCSramDoc(void);

    void Init(int iSectInd);

  private:
    int m_iSramInd;
};

///////////////////////////////////////////////////////////////////////////////////
//        CSCSramRawDoc

class CSCSramRawDoc:public CSCDramRawDoc
{
    DECLARE_DYNAMIC_CLASS(CSCSramRawDoc)

  public:
    CSCSramRawDoc()
    {
    };
    CSCSramRawDoc(CSCInstDpin96 * pInstDpin96, int iSramInd, int iRegAddrBeg,
                  int iRegAddrEnd, wxString strAddrRadix);
    virtual ~ CSCSramRawDoc(void);

    void Init(int iSectInd);

  private:
    int m_iSramInd;
};





#endif // !defined(AFX_SRAMDOC_H__95C54F0F_B9B4_4C96_AE11_1DBAEAFBFBF2__INCLUDED_)
