// ChannelMemory.cpp: implementation of the CSCChannelMemory class.
//
//////////////////////////////////////////////////////////////////////
#include "ChannelMemory.h"
using namespace std;

#include "MemChnlRawView.h"
#include "InstDpin96.h"

//===============================================================================
//      CSCChannelMemory          
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCChannelMemory::CSCChannelMemory(CSCInstDpin96 * pInstDpin96, int iRegInd, const ChanRangeList * pChanRangeList, CSCBuCommon::EDataRadix eDataRadix, int iSectInd, bool bBurstRW, unsigned int uiRegAddrBeg, unsigned int uiRegAddrEnd):
CSCChnlMem(pInstDpin96, iSectInd, pChanRangeList, uiRegAddrBeg, uiRegAddrEnd),
m_iRegInd(iRegInd), m_bBurstRW(bBurstRW), m_eDataRadix(eDataRadix)
{
}


CSCChannelMemory::~CSCChannelMemory()
{
}

void
CSCChannelMemory::InitMemGrid(wxGrid * pMemGrid)
{
    m_wxMemGrid = pMemGrid;
    m_pGridTable = (CSCMemChnlRawGridTable *) m_wxMemGrid->GetTable();

    HwToTable();
    m_wxMemGrid->SetDefaultColSize(100, true);
}

void
CSCChannelMemory::WriteChnlsGrp(int iRow, unsigned int uiChnlGrp,
                                bool bTblToHw)
{
    unsigned int uiData = m_pGridTable->GetValueAsLong(iRow, uiChnlGrp);
    unsigned int uiWrData(0);
    unsigned int uiChnlFrom(0), uiChnlTo(0);
    int iK(0), iNum(0);

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);

    for (int i = 0; i < iNum; i++) {
        uiWrData = m_pInst->WriteChnlMem(uiData, m_iSectInd, m_iRegInd,
                                        iRow + m_iRegAddrBeg, uiChnlFrom);
        uiChnlFrom += iK;
    }

    if (!bTblToHw) {
        if(m_pInst->RegBitfield(m_iRegInd))
            uiWrData=m_pInst->BitfieldData(uiWrData, m_iRegInd); 

        SetCellData(iRow, uiChnlGrp, uiWrData, DATA_CHANGED);
        UpdateMem(iRow, uiChnlGrp);
    }
}

void
CSCChannelMemory::UpdateMem(int iRow, unsigned int uiChnlGrp)
{
    unsigned int uiSrcFrom = m_arrChnlGrps[uiChnlGrp][0];
    unsigned int uiSrcTo = m_arrChnlGrps[uiChnlGrp][1];

    if (uiSrcFrom > uiSrcTo) {
        unsigned int tmp = uiSrcFrom;

        uiSrcFrom = uiSrcTo;
        uiSrcTo = tmp;
    }

    for (int n = 0; n < m_iChnlGrps; n++) {
        if (n == (int) uiChnlGrp)       //bs
        {
            continue;
        }

        unsigned int uiChnlFrom = m_arrChnlGrps[n][0];
        unsigned int uiChnlTo = m_arrChnlGrps[n][1];

        if (uiChnlFrom <= uiChnlTo ?
            (uiSrcTo < uiChnlFrom || uiSrcFrom > uiChnlTo) :
            (uiSrcFrom > uiChnlFrom || uiSrcTo < uiChnlTo)) {
            continue;
        }
        ReadGroup(iRow, n);
    }
}

void
CSCChannelMemory::ReadGroup(int iRow, unsigned int uiChnlGrp, bool bInit)
{
    unsigned int uiChnlFrom, uiChnlTo;
    int iK, iNum;

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);

    unsigned int uiGrpData(0);
    int i;

    for (i = 0; i < iNum; i++) {
        unsigned int uiRdData =
            m_pInst->ReadChnlMem(m_iSectInd, m_iRegInd,
                                       iRow + m_iRegAddrBeg, uiChnlFrom);
        if (i) {
            if (uiGrpData != uiRdData) {
                SetCellData(iRow, uiChnlGrp, uiGrpData, DATA_DIFFER);
                break;
            }
        } else {
            uiGrpData = uiRdData;
        }
        uiChnlFrom += iK;
    }
    if (i == iNum) {
        SetCellData(iRow, uiChnlGrp, uiGrpData,
                    bInit ? DATA_INIT : DATA_CHANGED);
    }
}

#ifndef EMULATOR
void
CSCChannelMemory::BurstReadGroup(unsigned int uiChnlGrp)
{
    int iMemSize = m_iRegAddrEnd - m_iRegAddrBeg + 1;
    csc::UINT32 *puiFirstChnlMem = NULL;
    csc::UINT32 *puiMemory = NULL;
    EDataState *puiCellState = new EDataState[iMemSize];

    memset(puiCellState, DATA_INIT, iMemSize * sizeof(EDataState));

    unsigned int uiChnlFrom, uiChnlTo;
    int iK, iNum;

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);

    int i;

    for (i = 0; i < iNum; i++) {
        if (i == 0) {
            puiFirstChnlMem = puiMemory;
        } else if (i > 1) {
            delete[]puiMemory;
        }

        puiMemory = new csc::UINT32[iMemSize];

        InstDpin96Prt()->BurstReadChnlMem(puiMemory, m_iSectInd, m_iRegInd,
                                        m_iRegAddrBeg, iMemSize, uiChnlFrom);

        if (i) {
            for (int iOff = 0; iOff < iMemSize; iOff++) {
                if (puiCellState[iOff] == DATA_INIT) {
                    puiCellState[iOff] =
                        puiFirstChnlMem[iOff] ==
                        puiMemory[iOff] ? DATA_INIT : DATA_DIFFER;
                }
            }
        }
        uiChnlFrom += iK;
    }
    // SPR 161384 Klocwork memory leak
    if (puiMemory)
    {
      delete[] puiMemory;
    }

    unsigned int mask = InstDpin96Prt()->RegMask(m_iRegInd);
    unsigned char lsb = InstDpin96Prt()->RegLsb(m_iRegInd);

    for (int iOff = 0; iOff < iMemSize; iOff++) {
        SetCellIntData(iOff, uiChnlGrp, (puiFirstChnlMem[iOff] & mask) >> lsb,
                       m_eDataRadix, puiCellState[iOff]);
    }
    if (puiFirstChnlMem != puiMemory) {
        delete[]puiFirstChnlMem;
    }
    delete[]puiMemory;
    // SPR 161384 Klocwork memory leak
    delete [] puiCellState;
}
#endif //EMULATOR

void
CSCChannelMemory::HwToChnlTable()
{
#ifndef EMULATOR
    if (m_bBurstRW) {
        for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) {
            BurstReadGroup(iGrp);
        }
    } else
#endif
    {
        int iRows = m_wxMemGrid->GetNumberRows();

        for (int iRow = 0; iRow < iRows; iRow++) {
            for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) {
                ReadGroup(iRow, iGrp, true);
            }
        }
    }
}

void
CSCChannelMemory::TableToHw()
{
    int iRows = m_wxMemGrid->GetNumberRows();

    for (int iRow = 0; iRow < iRows; iRow++) {
        for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) {
            WriteChnlsGrp(iRow, iGrp, true);
        }
    }
}

void
CSCChannelMemory::SetCellData(unsigned int uiRow, unsigned int uiCol,
                              unsigned int uiData, EDataState eDataState)
{
    if (eDataState != DATA_INIT) {
        m_wxMemGrid->SetCellTextColour(uiRow, uiCol,
                                       CSCBuCommon::m_clrData[eDataState][0]);
        m_wxMemGrid->SetCellBackgroundColour(uiRow, uiCol,
                                             CSCBuCommon::
                                             m_clrData[eDataState][1]);
    }
    m_pGridTable->SetValueAsLong(uiRow, uiCol, uiData);
}

//===============================================================================
//      CSCChnlReg          
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCChnlReg::CSCChnlReg(CSCInstrument * pInst,
                       int iRegInd,
                       const ChanRangeList * pChanRangeList, int iSectInd):
CSCChnlMem(pInst, iSectInd, pChanRangeList),
m_iRegInd(iRegInd)
{
}


CSCChnlReg::~CSCChnlReg()
{
}

//////////////////////////////////////////////////////////////////////

void
CSCChnlReg::InitMemGrid(wxGrid * pMemGrid)
{
    m_wxMemGrid = pMemGrid;
    m_pGridTable = (CSCRegChnlRawGridTable *) m_wxMemGrid->GetTable();

    bool rdOnly = m_pInst->RegRdOnly(m_iRegInd);

    if (rdOnly)
        m_wxMemGrid->EnableEditing(!rdOnly);


    HwToTable();
    m_wxMemGrid->SetDefaultColSize(100, true);
}



void
CSCChnlReg::HwToChnlTable()
{
    for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) {
        ReadGroup(iGrp, true);
    }
}

void
CSCChnlReg::ReadGroup(unsigned int uiChnlGrp, bool bInit)
{
    unsigned int uiChnlFrom, uiChnlTo;
    int iK, iNum;

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);

    unsigned int uiGrpData(0);
    int i;

    for (i = 0; i < iNum; i++) {
        unsigned int uiRdData =
            m_pInst->ReadChnlReg(m_iSectInd, m_iRegInd, uiChnlFrom);
        if (i) {
            if (uiGrpData != uiRdData) {
                SetCellData(uiChnlGrp, uiGrpData, DATA_DIFFER);
                break;
            }
        } else {
            uiGrpData = uiRdData;
        }
        uiChnlFrom += iK;
    }
    if (i == iNum) {
        SetCellData(uiChnlGrp, uiGrpData, bInit ? DATA_INIT : DATA_CHANGED);
    }
}

void
CSCChnlReg::WriteChnlsGrp(unsigned int uiChnlGrp, bool bTblToHw)
{
    unsigned int uiData = m_pGridTable->GetValueAsLong(uiChnlGrp, 0);
    unsigned int uiWrData(0);
    unsigned int uiChnlFrom(0), uiChnlTo(0);
    int iK(0), iNum(0);

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);

    for (int i = 0; i < iNum; i++) {
        uiWrData =
            m_pInst->WriteChnlReg(uiData, m_iSectInd, m_iRegInd,
                                        uiChnlFrom);
        uiChnlFrom += iK;
    }

    if (!bTblToHw) {
        if(m_pInst->RegBitfield(m_iRegInd))
            uiWrData=m_pInst->BitfieldData(uiWrData, m_iRegInd); 

        SetCellData(uiChnlGrp, uiWrData, DATA_CHANGED);
        UpdateMem(uiChnlGrp);
        m_wxMemGrid->ForceRefresh();
    }
}

void
CSCChnlReg::UpdateMem(unsigned int uiChnlGrp)
{
    unsigned int uiSrcFrom = m_arrChnlGrps[uiChnlGrp][0];
    unsigned int uiSrcTo = m_arrChnlGrps[uiChnlGrp][1];

    if (uiSrcFrom > uiSrcTo) {
        unsigned int tmp = uiSrcFrom;

        uiSrcFrom = uiSrcTo;
        uiSrcTo = tmp;
    }

    for (int n = 0; n < m_iChnlGrps; n++) {
        if (n == (int) uiChnlGrp)       //bs
        {
            continue;
        }

        unsigned int uiChnlFrom = m_arrChnlGrps[n][0];
        unsigned int uiChnlTo = m_arrChnlGrps[n][1];

        if (uiChnlFrom <= uiChnlTo ?
            (uiSrcTo < uiChnlFrom || uiSrcFrom > uiChnlTo) :
            (uiSrcFrom > uiChnlFrom || uiSrcTo < uiChnlTo)) {
            continue;
        }
        ReadGroup(n);
    }
}

void
CSCChnlReg::TableToHw()
{
    for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) {
        WriteChnlsGrp(iGrp, true);
    }
}

void
CSCChnlReg::SetCellData(unsigned int uiRow, unsigned int uiData,
                        EDataState eDataState)
{
    if (eDataState != DATA_INIT) {
        m_wxMemGrid->SetCellTextColour(uiRow, 0,
                                       CSCBuCommon::m_clrData[eDataState][0]);
        m_wxMemGrid->SetCellBackgroundColour(uiRow, 0,
                                             CSCBuCommon::
                                             m_clrData[eDataState][1]);
    }
    m_pGridTable->SetValueAsLong(uiRow, 0, uiData);
}
