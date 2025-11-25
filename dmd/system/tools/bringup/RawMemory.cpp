// RawMemory.cpp: implementation of the CSCRawMemory class.
//
//////////////////////////////////////////////////////////////////////

#include "RawMemory.h"
#include "InstDpin96.h"
#include "MemRawView.h"
using namespace std;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCRawMemory::CSCRawMemory(CSCInstrument * pInst,
                           int iRegInd,
                           int iBegAddr,
                           int iEndAddr, int iSectInd, bool bBurstRW):
CSCMemory(pInst, iSectInd, iBegAddr, iEndAddr),
m_iRegInd(iRegInd),
m_bBurstRW(bBurstRW)
{

}

CSCRawMemory::~CSCRawMemory()
{

}

void
CSCRawMemory::InitMemGrid(wxGrid * pMemGrid)
{
    m_wxMemGrid = pMemGrid;
    m_pGridTable = (CSCMemRawGridTable *) m_wxMemGrid->GetTable();
    HwToTable();

    m_wxMemGrid->SetDefaultColSize(100, true);

    bool rdOnly = m_pInst->RegRdOnly(m_iRegInd);

    if (rdOnly)
        m_wxMemGrid->EnableEditing(!rdOnly);
}


void
CSCRawMemory::ReadMem(int iRow, bool bInit)
{
    unsigned int uiRdData = 0;

    m_pInst->MemRead(uiRdData, m_iSectInd, m_iRegInd,
                           iRow + m_iRegAddrBeg);
    SetCellData(iRow, 0, uiRdData, bInit ? DATA_INIT : DATA_CHANGED);
}


#ifndef EMULATOR
void
CSCRawMemory::BurstReadMem()
{
    unsigned int mask = InstDpin96Prt()->RegMask(m_iRegInd);
    unsigned char lsb = InstDpin96Prt()->RegLsb(m_iRegInd);

    int iMemSize = m_iRegAddrEnd - m_iRegAddrBeg + 1;
    csc::UINT32 *puiMemory = new csc::UINT32[iMemSize];

    InstDpin96Prt()->BurstReadChnlMem(puiMemory, m_iSectInd, m_iRegInd,
                                    m_iRegAddrBeg, iMemSize);

    int iRows = m_wxMemGrid->GetNumberRows();

    for (int iRow = 0; iRow < iRows; iRow++) {
        SetCellData(iRows, 0, (puiMemory[iRow] & mask) >> lsb, DATA_INIT);
    }

    delete[]puiMemory;
}
#endif //EMULATOR


void
CSCRawMemory::WriteMem(int iRow, int iCol)
{
    unsigned int uiWrData = m_pGridTable->GetValueAsLong(iRow, iCol);

    unsigned int uiWrittenData =
        m_pInst->MemWrite(uiWrData, m_iSectInd, m_iRegInd,
                                iRow + m_iRegAddrBeg);
    SetCellData(iRow, 0, uiWrittenData, DATA_CHANGED);
}


void
CSCRawMemory::SetCellData(unsigned int uiRow, unsigned int uiCol,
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

void
CSCRawMemory::HwToTable()
{
#ifndef EMULATOR
    if (m_bBurstRW) {
        BurstReadMem();
    } else
#endif
    {
        int iRows = m_wxMemGrid->GetNumberRows();

        for (int iRow = 0; iRow < iRows; iRow++) {
            ReadMem(iRow, true);
        }
    }
}

void
CSCRawMemory::TableToHw()
{
    int iRows = m_wxMemGrid->GetNumberRows();

    for (int iRow = 0; iRow < iRows; iRow++) {
        unsigned int uiWrData = m_pGridTable->GetValueAsLong(iRow, 0);

        m_pInst->MemWrite(uiWrData, m_iSectInd, m_iRegInd,
                                iRow + m_iRegAddrBeg);
    }
}
