// Uram.cpp: implementation of the CSCUram class.
//
//////////////////////////////////////////////////////////////////////

#include "Uram.h"

using namespace std;
using namespace ngrid;

#include "InstDpin96.h"
#include "UramLvmView.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCUram::CSCUram(CSCInstDpin96 * pInstDpin96, int iSectInd):
CSCMemory(pInstDpin96, iSectInd)
{

}

CSCUram::~CSCUram()
{

}

void
CSCUram::SetRegValue(int iRegInd, unsigned int uiOffset, unsigned int iEnable)
{
    InstDpin96Prt()->BrdWrite(iEnable, m_iSectInd, iRegInd, uiOffset);
}

unsigned int
CSCUram::GetRegValue(int iRegInd, unsigned int uiOffset)
{
    unsigned int uiRdData;

    InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd, iRegInd, uiOffset);
    return uiRdData;
}

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCUramBra::CSCUramBra(CSCInstDpin96 * pInstDpin96, int iSectInd, unsigned int uiOffset):
CSCUram(pInstDpin96, iSectInd), m_uiOffset(uiOffset)
{

}

CSCUramBra::~CSCUramBra()
{

}

int
CSCUramBra::GetFlgReg(int iRegInd)
{
    return CSCUram::GetRegValue(iRegInd,
                                CSCInstDpin96::RegSize(iRegInd) >
                                1 ? m_uiOffset : 0);
}

void
CSCUramBra::SetFlgReg(int iRegInd, int iEnable)
{
    CSCUram::SetRegValue(iRegInd,
                         CSCInstDpin96::RegSize(iRegInd) > 1 ? m_uiOffset : 0,
                         iEnable);
}

//========================================================
//       CSCUramLvm
//========================================================

int *
    CSCUramLvm::m_ColRegs[GRID_COLUMNS] = {
//PG_URAM_0
    &RegInd::m_UR_OPC,

//PG_URAM_7
    &RegInd::m_UR_TS,
    &RegInd::m_UR_FS,           //PG_URAM_13
    &RegInd::m_UR_SS,
    &RegInd::m_UR_RPT,
//PG_URAM_6
    &RegInd::m_UR_LD_DAT0,
//PG_URAM_7
    &RegInd::m_UR_STOP,

//PG_URAM_8
    &RegInd::m_UR_STOP_FAIL,
    &RegInd::m_UR_STOP_MAT,
    &RegInd::m_UR_PF_EN,
    &RegInd::m_UR_BRA_NO_PF,
    &RegInd::m_UR_BRA_PF,       //PG_URAM_11
    &RegInd::m_UR_SCOP,
    &RegInd::m_UR_STV,
    &RegInd::m_UR_IGNF,
    &RegInd::m_UR_LVM_EN,
    &RegInd::m_UR_FC_A_EN,
    &RegInd::m_UR_FC_A_RST,
    &RegInd::m_UR_FC_B_EN,
    &RegInd::m_UR_FC_B_RST,

    &RegInd::m_PG_URAM9,
    &RegInd::m_PG_URAM10,

//PG_URAM_11
    &RegInd::m_UR_LVM_CNTR_EN,
    &RegInd::m_UR_DBM_EN,
    &RegInd::m_UR_ECR_EN,

//PG_URAM_12
    &RegInd::m_UR_MAT,
    &RegInd::m_UR_LD_OPC,
    &RegInd::m_UR_EM_CFG_SEL,
    &RegInd::m_UR_REF_LD_EN,
    &RegInd::m_UR_REF_CNT_EN,
    &RegInd::m_UR_RST_LC0,
    &RegInd::m_UR_RST_LC1,
    &RegInd::m_UR_RST_LC2,
    &RegInd::m_UR_RST_LC3,
    &RegInd::m_UR_RST_MAT,
    &RegInd::m_UR_EMU_MEM_SEL,
    &RegInd::m_UR_MD_MDF_SEL,
    &RegInd::m_UR_MD_SET_SEL,
    &RegInd::m_UR_MD_SET_EN,
    &RegInd::m_UR_CYC_CNT_EN
};

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCUramLvm::CSCUramLvm(CSCInstDpin96 * pInstDpin96, int iSectInd,
                       unsigned int iAddrBeg, unsigned int iAddrEnd):
CSCUram(pInstDpin96, iSectInd),
m_iAddrBeg(iAddrBeg),
m_iAddrEnd(iAddrEnd),
m_iRows(iAddrEnd - iAddrBeg + 1),
m_iCols(GRID_COLUMNS)
{
}

CSCUramLvm::~CSCUramLvm()
{
}

void
CSCUramLvm::InitMemGrid(wxGrid * pMemGrid)
{
    m_wxMemGrid = pMemGrid;
    m_pGridTable = (CSCUramLvmGridTable *) m_wxMemGrid->GetTable();

    wxGridCellAttr *attr = new wxGridCellAttr;

    attr->SetReadOnly();
    attr->SetBackgroundColour(CSCUramLvmView::m_DisBackClr);
    m_wxMemGrid->SetColAttr(CSCUramLvmGridTable::PF_EN, attr);

    HwToTable();
}

void
CSCUramLvm::HwToTable()
{
    unsigned int uiRdData;

    for (int iCol = 0; iCol < m_iCols; iCol++) {
        for (int iRow = 0; iRow < m_iRows; iRow++) {
            if (iCol == CSCUramLvmGridTable::LD_DAT) {
                ULLONG ullRdData;

                ReadMemOffset(ullRdData, iRow, iCol);
                m_pGridTable->SetValueAsLongLong(iRow, iCol, ullRdData);
            } else {
                ReadMemOffset(uiRdData, iRow, iCol);
                m_pGridTable->SetValueAsLong(iRow, iCol, uiRdData);
            }

            switch (iCol) {
             case CSCUramLvmGridTable::RPT:
                 m_wxMemGrid->SetReadOnly(iRow, CSCUramLvmGridTable::LD_DAT,
                                          !uiRdData);
                 m_wxMemGrid->SetCellTextColour(iRow,
                                                CSCUramLvmGridTable::LD_DAT,
                                                uiRdData ? *wxBLACK :
                                                CSCUramLvmView::m_clrDisable);
                 break;
             case CSCUramLvmGridTable::EM_CFG_SEL:
                 m_wxMemGrid->SetCellTextColour(iRow, iCol,
                                                uiRdData ? *wxRED : *wxBLACK);
                 break;
             case CSCUramLvmGridTable::MD_SET_EN:
                 m_wxMemGrid->SetReadOnly(iRow,
                                          CSCUramLvmGridTable::MD_SET_SEL,
                                          !uiRdData);
                 m_wxMemGrid->SetCellTextColour(iRow,
                                                CSCUramLvmGridTable::
                                                MD_SET_SEL,
                                                uiRdData ? *wxBLACK :
                                                CSCUramLvmView::m_clrDisable);
                 break;
            }
        }
    }

    for (int iRow = 0; iRow < m_iRows; iRow++) {
        Enable_PF_EN(iRow);
    }
}

void
CSCUramLvm::Enable_PF_EN(int iRow)
{
    ULLONG iEnable =
        m_pGridTable->GetValueAsLong(iRow, CSCUramLvmGridTable::PF_EN)
        || m_pGridTable->GetValueAsLong(iRow, CSCUramLvmGridTable::BRA_NO_PF)
        || m_pGridTable->GetValueAsLong(iRow, CSCUramLvmGridTable::BRA_PF);

    m_wxMemGrid->SetReadOnly(iRow, CSCUramLvmGridTable::PF_EN, !iEnable);
    m_wxMemGrid->SetCellBackgroundColour(iRow, CSCUramLvmGridTable::PF_EN,
                                         iEnable ? CSCUramLvmView::
                                         m_BackClr : CSCUramLvmView::
                                         m_DisBackClr);
}

void
CSCUramLvm::ReadMemOffset(ULLONG & ullRdData, int iRow, int iCol)
{
    int iRegInd = *m_ColRegs[iCol];
    unsigned int uiOffset = m_iAddrBeg + iRow;
    unsigned int uiRdData = 0;

    InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd, iRegInd, uiOffset);
    ullRdData = uiRdData;

    InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd, RegInd::m_UR_LD_DAT1,
                           uiOffset);
    ULLONG ullTmp = uiRdData;

    ullRdData |= ullTmp << 32;
}

void
CSCUramLvm::ReadMemOffset(unsigned int &uiRdData, int iRow, int iCol)
{
    int iRegInd = *m_ColRegs[iCol];
    unsigned int uiOffset = m_iAddrBeg + iRow;

    InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd, iRegInd, uiOffset);
}


void
CSCUramLvm::TableToHw()
{
    for (int iCol = 0; iCol < m_iCols; iCol++) {
        for (int iRow = 0; iRow < m_iRows; iRow++) {
            WriteMem(iRow, iCol);
        }
    }
}

void
CSCUramLvm::WriteMem(int iRow, int iCol)
{
    if (iCol == CSCUramLvmGridTable::LD_DAT) {
        ULLONG ullWrData;

        ullWrData = m_pGridTable->GetValueAsLongLong(iRow, iCol);
        WriteMemOffset(ullWrData, iRow, iCol);
    } else {
        unsigned int uiWrData;

        uiWrData = m_pGridTable->GetValueAsLong(iRow, iCol);
        WriteMemOffset(uiWrData, iRow, iCol);
    }
}


void
CSCUramLvm::WriteMemOffset(unsigned int uiWrData, int iRow, int iCol)
{
    int iRegInd = *m_ColRegs[iCol];
    unsigned int uiOffset = m_iAddrBeg + iRow;

    InstDpin96Prt()->BrdWrite(uiWrData, m_iSectInd, iRegInd, uiOffset);
}

void
CSCUramLvm::WriteMemOffset(ULLONG ullWrData, int iRow, int iCol)
{
    int iRegInd = *m_ColRegs[iCol];
    unsigned int uiOffset = m_iAddrBeg + iRow;

    InstDpin96Prt()->BrdWrite(ullWrData, m_iSectInd, iRegInd, uiOffset);
    InstDpin96Prt()->BrdWrite(ullWrData >> 32, m_iSectInd, RegInd::m_UR_LD_DAT1,
                            uiOffset);
}
