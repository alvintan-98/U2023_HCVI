// Memory.cpp: implementation of the CSCMemory class.
//
//////////////////////////////////////////////////////////////////////

#include "Memory.h"
#include "Instrument.h"
#include "string.h"
using namespace std;

#include <wx/colour.h>



//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCMemory::CSCMemory(CSCInstrument* pInst, int iSectInd):
m_pInst(pInst),
m_iSectInd(iSectInd), m_iRegAddrBeg(0), m_iRegAddrEnd(0)
{
}

CSCMemory::CSCMemory(CSCInstrument* pInst, int iSectInd,
                     unsigned int uiRegAddrBeg, unsigned int uiRegAddrEnd):
m_pInst(pInst),
m_iSectInd(iSectInd),
m_iRegAddrBeg(uiRegAddrBeg),
m_iRegAddrEnd(uiRegAddrEnd)
{
}

CSCMemory::~CSCMemory()
{

}

void
CSCMemory::InitMemGrid(wxGrid * pMemGrid)
{
}

void
CSCMemory::SetCellAttr(unsigned int uiRow, unsigned int uiCol,
                       wxColor & clrText, wxColor & clrBack, bool bReadOnly)
{
    m_wxMemGrid->SetCellTextColour(uiRow, uiCol, clrText);
    m_wxMemGrid->SetCellBackgroundColour(uiRow, uiCol, clrBack);
    m_wxMemGrid->SetReadOnly(uiRow, uiCol, bReadOnly);
}

void
CSCMemory::SetCellAttr(unsigned int uiRow, unsigned int uiCol,
                       wxColor & clrText, wxColor & clrBack)
{
    m_wxMemGrid->SetCellTextColour(uiRow, uiCol, clrText);
    m_wxMemGrid->SetCellBackgroundColour(uiRow, uiCol, clrBack);
}


void
CSCMemory::SetCellIntData(unsigned int uiRow, unsigned int uiCol,
                          unsigned int uiData,
                          CSCBuCommon::EDataRadix eDataRadix,
                          EDataState eDataState)
{
    m_wxMemGrid->SetCellTextColour(uiRow, uiCol,
                                   CSCBuCommon::m_clrData[eDataState][0]);
    m_wxMemGrid->SetCellBackgroundColour(uiRow, uiCol,
                                         CSCBuCommon::
                                         m_clrData[eDataState][1]);
    m_wxMemGrid->SetCellValue(uiRow, uiCol,
                              CSCBuCommon::Uint2Str(uiData, eDataRadix));
}

void
CSCMemory::HwToTable()
{
}
void
CSCMemory::TableToHw()
{

}

unsigned int
CSCMemory::ReadReg(int iRegInd, unsigned int uiOffset)
{
    unsigned int uiRdData;

    m_pInst->MemRead(uiRdData, m_iSectInd, iRegInd, uiOffset);
    return uiRdData;
}

//=======================================================================
//       CSCChnlMem
//=======================================================================
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCChnlMem::CSCChnlMem(CSCInstrument * pInst, int iSectInd,
                       const ChanRangeList * pChanRangeList):
CSCMemory(pInst, iSectInd)
{
    ChnlRngLst2ChnlGrps(pChanRangeList);
}

CSCChnlMem::CSCChnlMem(CSCInstrument * pInst, int iSectInd,
                       const ChanRangeList * pChanRangeList,
                       unsigned int uiRegAddrBeg, unsigned int uiRegAddrEnd):
CSCMemory(pInst, iSectInd, uiRegAddrBeg, uiRegAddrEnd)
{
    ChnlRngLst2ChnlGrps(pChanRangeList);
}

CSCChnlMem::~CSCChnlMem()
{
    delete[]m_arrChnlGrps;
}


void
CSCChnlMem::ChnlFromTo(int &iK, int &iNum, unsigned int &uiChnlFrom,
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

void
CSCChnlMem::HwToTable()
{
    StoreChnlReg();
    HwToChnlTable();
    ReStoreChnlReg();
}

void
CSCChnlMem::HwToChnlTable()
{

}

void
CSCChnlMem::StoreChnlReg()
{
    m_ChnlRegData = m_pInst->ChnlRegRd(m_iSectInd);
}

void
CSCChnlMem::ReStoreChnlReg()
{
	m_pInst->ChnlRegWr(m_ChnlRegData, m_iSectInd);
}


void
CSCChnlMem::ChnlRngLst2ChnlGrps(const ChanRangeList * pChanRangeList)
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
