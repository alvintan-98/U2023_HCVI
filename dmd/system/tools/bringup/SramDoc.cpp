// SramDoc.cpp: implementation of the CSCSramDoc class.
//
//////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif
#include "wx/txtstrm.h"

#if !wxUSE_DOC_VIEW_ARCHITECTURE
#error You must set wxUSE_DOC_VIEW_ARCHITECTURE to 1 in setup.h!
#endif

#include "SramDoc.h"

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>

using namespace std;

///////////////////////////////////////////////////////////////////////////////////
//        CSCSramDoc


IMPLEMENT_DYNAMIC_CLASS(CSCSramDoc, CSCInteractChnlDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCSramDoc::CSCSramDoc(CSCInstDpin96 * pInstDpin96, int iSramInd,
                           int iAddrBeg, int iAddrEnd, wxString strAddrRadix,
                           const ChanRangeList * pChanRangeList):
CSCDramDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix, pChanRangeList),
m_iSramInd(iSramInd)
{
};


CSCSramDoc::~CSCSramDoc(void)
{
}

//////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////
//        CSCSramRawDoc

IMPLEMENT_DYNAMIC_CLASS(CSCSramRawDoc, CSCInteractDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCSramRawDoc::CSCSramRawDoc(CSCInstDpin96 * pInstDpin96, int iSramInd,
                                 int iAddrBeg, int iAddrEnd,
                                 wxString strAddrRadix):
CSCDramRawDoc(pInstDpin96, iAddrBeg, iAddrEnd, strAddrRadix, false),
m_iSramInd(iSramInd)
{
};


CSCSramRawDoc::~CSCSramRawDoc(void)
{
}

//////////////////////////////////////////////////////////////////////
