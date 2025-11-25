// InteractDoc.cpp: implementation of the CSCInteractDoc class.
//
//////////////////////////////////////////////////////////////////////

#include "InteractDoc.h"
#include "InteractView.h"
#include "Memory.h"
#include "InstDpin96.h"

using namespace std;


//===============================================================================
//      CSCInteractDocBase          
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCInteractDocBase, wxDocument)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCInteractDocBase::CSCInteractDocBase()
{
}

CSCInteractDocBase::CSCInteractDocBase(CSCInstrument * pInst):
m_pInst(pInst)
{
}

CSCInteractDocBase::~CSCInteractDocBase()
{
}

bool
CSCInteractDocBase::CompareDocParams(wxString & strViewTitle,
                                     CSCInstrument * pInst)
{
    return ((CSCView *) GetFirstView())->GetToolTip() == strViewTitle &&
        m_pInst == pInst;
}

CSCBringupFrame *
CSCInteractDocBase::GetMainFrame()
{
    return ((CSCView *) GetFirstView())->GetMainFrame();
}

//===============================================================================
//      CSCInteractDoc          
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCInteractDoc, CSCInteractDocBase)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSCInteractDoc::CSCInteractDoc():
m_pMemory(NULL)
{

}

CSCInteractDoc::CSCInteractDoc(CSCInstrument * pInst):
CSCInteractDocBase(pInst),
m_pMemory(NULL), m_iRegAddrBeg(0), m_iRegAddrEnd(0), m_strAddrRadix("")
{
}

CSCInteractDoc::CSCInteractDoc(CSCInstrument * pInst, int iRegAddrBeg, int iRegAddrEnd, wxString strAddrRadix):
CSCInteractDocBase(pInst),
m_pMemory(NULL),
m_iRegAddrBeg(iRegAddrBeg),
m_iRegAddrEnd(iRegAddrEnd), m_strAddrRadix(strAddrRadix)
{
}


CSCInteractDoc::~CSCInteractDoc()
{
    delete m_pMemory;
}

bool
CSCInteractDoc::CompareDocParams(wxString & strViewTitle,
                                 CSCInstrument * pInst, int iAddrBeg,
                                 int iAddrEnd)
{
    return CSCInteractDocBase::CompareDocParams(strViewTitle, pInst) &&
        iAddrBeg == m_iRegAddrBeg && iAddrEnd == m_iRegAddrEnd;
};


//////////////////////////////////////////////////////////////////////
// Since text windows have their own method for saving to/loading from files,
// we override OnSave/OpenDocument instead of Save/LoadObject
bool
CSCInteractDoc::OnSaveDocument(const wxString & sFilename)
{
    Modify(FALSE);
    return TRUE;
}

bool
CSCInteractDoc::OnOpenDocument(const wxString & sFilename)
{
    Modify(FALSE);
    UpdateAllViews();
    return TRUE;
}

bool
CSCInteractDoc::IsModified(void) const
{
    return wxDocument::IsModified();
}

void
CSCInteractDoc::Modify(bool bMod)
{
    wxDocument::Modify(bMod);
}


void
CSCInteractDoc::HwToTable()
{
    GetMemory()->HwToTable();
    ((CSCInteractView *) GetFirstView())->GetGrid()->ForceRefresh();
}

void
CSCInteractDoc::TableToHw()
{
    GetMemory()->TableToHw();
}


//===============================================================================
//      CSCInteractChnlDoc          
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCInteractChnlDoc, CSCInteractDoc)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCInteractChnlDoc::CSCInteractChnlDoc()
{

}

CSCInteractChnlDoc::CSCInteractChnlDoc(CSCInstrument * pInst,
                                       const ChanRangeList * pChanRangeList):
CSCInteractDoc(pInst, -1, -1, ""),
m_pChanRangeList(pChanRangeList),
m_arrChnlGrps(NULL),
m_iChnlGrps(0)
{

}

CSCInteractChnlDoc::CSCInteractChnlDoc(CSCInstDpin96 * pInstDpin96,
                                       int iRegAddrBeg, int iRegAddrEnd,
                                       wxString strAddrRadix,
                                       const ChanRangeList * pChanRangeList):
CSCInteractDoc(pInstDpin96, iRegAddrBeg, iRegAddrEnd, strAddrRadix),
m_pChanRangeList(pChanRangeList),
m_arrChnlGrps(NULL),
m_iChnlGrps(0)
{

}

CSCInteractChnlDoc::~CSCInteractChnlDoc()
{
	if(m_arrChnlGrps)
		delete [] m_arrChnlGrps;
}


bool
CSCInteractChnlDoc::CompareDocParams(wxString & strViewTitle,
                                     CSCInstrument * pInst,
                                     int iAddrBeg, int iAddrEnd,
                                     const ChanRangeList * pChanRangeList)
{
    return CSCInteractDoc::CompareDocParams(strViewTitle, pInst,
                                            iAddrBeg, iAddrEnd)
        && m_pChanRangeList == pChanRangeList;
};

bool
CSCInteractChnlDoc::CompareDocParams(wxString & strViewTitle,
                                     CSCInstrument * pInst,
                                     const ChanRangeList * pChanRangeList)
{
    return CSCInteractDocBase::CompareDocParams(strViewTitle, pInst) &&
        m_pChanRangeList == pChanRangeList;
};

void
CSCInteractChnlDoc::ChnlRngLst2ChnlGrps(const ChanRangeList * pChanRangeList)
{
    m_iChnlGrps = pChanRangeList->size();

    m_arrChnlGrps = new unsigned int[m_iChnlGrps][2];

    ChanRangeList::const_iterator i;
    int k = 0;

    for (i = pChanRangeList->begin(); i != pChanRangeList->end(); ++i) {
        m_arrChnlGrps[k][0] = i->m_iFrom;
        m_arrChnlGrps[k++][1] = i->m_iTo;
    }
}

void
CSCInteractChnlDoc::ChnlFromTo(int &iK, int &iNum, unsigned int &uiChnlFrom,
                       unsigned int &uiChnlTo, int iChnlGrp)
{
    uiChnlFrom = m_arrChnlGrps[iChnlGrp][0];
    uiChnlTo = m_arrChnlGrps[iChnlGrp][1];

    if (uiChnlFrom <= uiChnlTo) {
        iK = 1;
        iNum = uiChnlTo - uiChnlFrom + 1;
    } else {
        iK = -1;
        iNum = uiChnlFrom - uiChnlTo + 1;
    }
}

