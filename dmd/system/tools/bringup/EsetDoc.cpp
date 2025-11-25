// EsetDoc.cpp: implementation of the CSCEsetDoc class.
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

#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "EsetDoc.h"
#include "EsetView.h"
#include "EsetMem.h"

IMPLEMENT_DYNAMIC_CLASS(CSCEsetDoc, CSCInteractChnlDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCEsetDoc::CSCEsetDoc(void):
m_iUramAddr(0),
m_iTimeSet(0),
m_iFormatSet(0)
{
    m_iTgPerRam = DocInstDpin96()->FindRegInd("TG_PER_RAM");      //TG_DFLT_PER_VAL
};

CSCEsetDoc::CSCEsetDoc(CSCInstDpin96 * pInstDpin96,
                       const ChanRangeList * pChanRangeList):
CSCInteractChnlDoc(pInstDpin96, pChanRangeList),
m_iUramAddr(0),
m_iTimeSet(0),
m_iFormatSet(0)
{
    m_iTgPerRam = DocInstDpin96()->FindRegInd("TG_PER_RAM");      //TG_DFLT_PER_VAL
};

CSCEsetDoc::~CSCEsetDoc(void)
{
}

//////////////////////////////////////////////////////////////////////

void
CSCEsetDoc::Init(int iSectInd)
{
    m_iSectInd = iSectInd;

    CSCBringupFrame *pFrame = wxGetApp().GetFrame();

    m_pMemory = new CSCEsetMem(this, m_iSectInd,
                               m_pChanRangeList, m_iTimeSet, m_iFormatSet);

    pFrame->EnableDebug(false);
    m_pMemory->InitMemGrid(((CSCEsetView *) GetFirstView())->GetGrid());
    //InitDfltPeriod(m_iTimeSet);
    pFrame->EnableDebug(true);
}

void
CSCEsetDoc::InitDfltPeriod(int iTset)
{
    unsigned int uiRdData = 0;

    DocInstDpin96()->BrdRead(uiRdData, m_iSectInd, m_iTgPerRam, iTset);
    m_strPeriod = CSCBuCommon::IntToTime(uiRdData);
    ((CSCEsetView *) GetFirstView())->m_pPeriod->SetValue(m_strPeriod);
}

bool
CSCEsetDoc::TgPerRamChanged(wxString & srtPeriod)
{
    char *strUnit;
    double dTime, dUnit;

    if (!CSCBuCommon::StrToTime(srtPeriod.c_str(), dTime, dUnit, strUnit))
        return false;

    unsigned int uiWrData = CSCBuCommon::RealToTimeReg(dTime * dUnit);

    DocInstDpin96()->BrdWrite(uiWrData, m_iSectInd, m_iTgPerRam, m_iTimeSet);
    srtPeriod = CSCBuCommon::IntToTime(uiWrData);
    return true;
}

void
CSCEsetDoc::WritePeriod()
{
  CSCEsetView * pEsetView = (CSCEsetView *) GetFirstView();
  
  wxString strData = pEsetView->m_pPeriod->GetValue();
  pEsetView->WritePeriod(strData);

}
