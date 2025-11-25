// HistoryRam.cpp: implementation of the CSCHistoryRam class.
//
//////////////////////////////////////////////////////////////////////

#include "HistoryRam.h"
using namespace std;
using namespace ngrid;

#include "HistoryRamView.h"
#include "wx/string.h"
#include "InstDpin96.h"


//===============================================================================
//      CSCHistoryRam          
//===============================================================================

int *
    CSCHistoryRam::m_PgRegs[Pg_Cols] = {
    &RegInd::m_PG_HST_URAM,

    &RegInd::m_PG_HST_ARM_YES,
    &RegInd::m_PG_HST_TRIG_YES,

    &RegInd::m_PG_HST_CYC_CNTR,

    &RegInd::m_PG_HST_LC0,
    &RegInd::m_PG_HST_LC1,
    &RegInd::m_PG_HST_LC2,
    &RegInd::m_PG_HST_LC3,
    &RegInd::m_PG_HST_RPT,
    &RegInd::m_PG_HST_MAT,
    &RegInd::m_PG_HST_REF,

    &RegInd::m_PG_HST_DUT_FAIL,
    &RegInd::m_PG_HST_DEAD_DUT,

    &RegInd::m_PG_HST_LVM_ADD,
    &RegInd::m_PG_HST_LVM_CYC,

    &RegInd::m_NULL,            //Address - One - X
    &RegInd::m_NULL,            //Address - One - Y

    &RegInd::m_NULL,            //Address - One - Z
    &RegInd::m_NULL,            //Address - Two - X
    &RegInd::m_NULL,            //Address - Two - Y
    &RegInd::m_NULL,            //Address - Two - Z

    &RegInd::m_NULL,            //Data - 1
    &RegInd::m_NULL,            //Data - 2

    &RegInd::m_PG_HST_STK
};


wxColour
    CSCHistoryRam::m_clrData[3][2] = {
    // 0 - Text Colour,     1 - Background Colour
    {wxColour(0, 0, 0), wxColour(0x99, 0xFF, 0xFF)},    //default
    {wxColour(255, 0, 0), wxColour(0x99, 0xFF, 0xFF)},  // all changed 
    {wxColour(0, 0, 0), wxColour(255, 0, 0)}    // not all changed
};

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCHistoryRam::CSCHistoryRam(CSCInstDpin96 * pInstDpin96,
                             const ChanRangeList * pChanRangeList,
                             int iSectInd, int iBegAddr, int iEndAddr):
CSCChnlMem(pInstDpin96, iSectInd, pChanRangeList, iBegAddr, iEndAddr)
{
    m_uiRows = m_iRegAddrEnd - m_iRegAddrBeg + 1;
}

CSCHistoryRam::~CSCHistoryRam()
{

}

///////////////////////////////////////////////////////////////////////////////////

void
CSCHistoryRam::InitMemGrid(wxGrid * pMemGrid)
{
    m_wxMemGrid = pMemGrid;
    m_pGridTable = (CSCHistoryRamGridTable *) m_wxMemGrid->GetTable();

    HwToTable();
}

void
CSCHistoryRam::HwToTable()
{
    ((CSCHistoryRamGrid *) m_wxMemGrid)->
        SetPgHstAdd(ReadReg(RegInd::m_PG_HST_ADD, 0));

    for (unsigned int iRow = 0; iRow < m_uiRows; iRow++)
        ReadRow(iRow);
}


void
CSCHistoryRam::TableToHw()
{
    for (unsigned int iRow = 0; iRow < m_uiRows; iRow++)
        WriteRow(iRow);
}

void
CSCHistoryRam::WriteRow(int iRow)
{
    int iCols = m_wxMemGrid->GetNumberCols();

    for (int iCol = 0; iCol < iCols; iCol++)
        WriteMem(iRow, iCol, false);
}

void
CSCHistoryRam::ReadRow(int iRow)
{
    int iCols = m_wxMemGrid->GetNumberCols();

    for (int iCol = 0; iCol < iCols; iCol++) {
        if (iCol < Pg_Cols)
            ReadPg(iRow, iCol);
        else
            ReadGroup(iRow, iCol, true);
    }
}

void
CSCHistoryRam::ReadGroup(int iRow, unsigned int uiChnlGrp, bool bInit)
{
    unsigned int uiChnlFrom, uiChnlTo;
    int iK, iNum;

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp - Pg_Cols);

    unsigned int uiGrpData(0);
    int i;

    for (i = 0; i < iNum; i++) {
        unsigned int uiRdData =
            InstDpin96Prt()->ReadChnlMem(m_iSectInd, RegInd::m_TG_HST_RAM,
                                       iRow + m_iRegAddrBeg, uiChnlFrom);
        uiRdData = ((uiRdData >> 4) | (uiRdData >> 10) | (uiRdData >> 16) | (uiRdData >> 22)) & 0x1;    //0xFFBEFBEF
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

void
CSCHistoryRam::ReadPg(int iRow, int iCol)
{
    unsigned int uiRdData = 0;
    ULLONG setValue = 0;

    if (iCol < x_1 || iCol > D_2) {
        ReadMemOffset(uiRdData, iRow, iCol);
        setValue = uiRdData;
    } else {
        unsigned int uiOffset = m_iRegAddrBeg + iRow;

        unsigned int uiRdData1 = 0;

        //ULLONG llData = 0;

        switch (iCol) {
             //Addr M0 = 32 Addr M1 = 8
         case x_1:
             InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd,
                                    RegInd::m_PG_HST_ADD_M0, uiOffset);
             setValue = uiRdData & 0xffff;
             break;
         case y_1:
             InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd,
                                    RegInd::m_PG_HST_ADD_M0, uiOffset);
             setValue = (uiRdData & 0xffff0000) >> 16;
             break;
         case z_1:
             InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd,
                                    RegInd::m_PG_HST_ADD_M1, uiOffset);
             setValue = uiRdData;
             break;

             //Addr N0 = 24 Addr N1 = 16
         case x_2:
             InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd,
                                    RegInd::m_PG_HST_ADD_N0, uiOffset);
             setValue = uiRdData & 0xffff;
             break;
         case y_2:
             InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd,
                                    RegInd::m_PG_HST_ADD_N0, uiOffset);
             InstDpin96Prt()->BrdRead(uiRdData1, m_iSectInd,
                                    RegInd::m_PG_HST_ADD_N1, uiOffset);
             setValue =
                 ((uiRdData & 0xff0000) >> 16) | ((uiRdData1 & 0xff) << 8);
             break;
         case z_2:
             InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd,
                                    RegInd::m_PG_HST_ADD_N1, uiOffset);
             setValue = (uiRdData & 0xff00) >> 8;
             break;

             //Data M0 = 16 Data M1 = 20
         case D_1:
             InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd,
                                    RegInd::m_PG_HST_DAT_M0, uiOffset);
             InstDpin96Prt()->BrdRead(uiRdData1, m_iSectInd,
                                    RegInd::m_PG_HST_DAT_M1, uiOffset);
             setValue = uiRdData1;
             setValue = (setValue << 16) | uiRdData;
             break;
             //Data N0 = 12 Data N1 = 24
         case D_2:
             InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd,
                                    RegInd::m_PG_HST_DAT_N0, uiOffset);
             InstDpin96Prt()->BrdRead(uiRdData1, m_iSectInd,
                                    RegInd::m_PG_HST_DAT_N1, uiOffset);
             setValue = uiRdData1;
             setValue = (setValue << 12) | uiRdData;
             break;
        }
    }
    m_pGridTable->SetValueAsULLong(iRow, iCol, setValue);
}

void
CSCHistoryRam::ReadMemOffset(unsigned int &uiRdData, int iRow, int iCol)
{
    int iRegInd = *m_PgRegs[iCol];

    assert(iRegInd != -1);

    unsigned int uiOffset = m_iRegAddrBeg + iRow;

    InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd, iRegInd, uiOffset);
}



void
CSCHistoryRam::WriteMem(int iRow, int iCol, bool bCellData)
{
    if (iCol < Pg_Cols)
        WritePg(iRow, iCol, bCellData);
    else
        WriteChnlsGrp(iRow, iCol, !bCellData);
}

void
CSCHistoryRam::WritePg(int iRow, int iCol, bool bCellData)
{
    //unsigned int uiRdData = 0;

    if (iCol < x_1 || iCol > D_2) {
        WriteMemOffset(iRow, iCol);
    } else {
        ULLONG ullWrData = m_pGridTable->GetValueAsULLong(iRow, iCol);
        unsigned int uiWrData = ullWrData;

        unsigned int uiOffset = m_iRegAddrBeg + iRow;

        unsigned int uiRdData = 0;
        unsigned int uiRdData1 = 0;

        //ULLONG llData = 0;

        switch (iCol) {
             //Addr M0 = 32 Addr M1 = 8
         case x_1:
             InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd,
                                    RegInd::m_PG_HST_ADD_M0, uiOffset);
             InstDpin96Prt()->BrdWrite((uiRdData & 0xffff0000) | uiWrData,
                                     m_iSectInd, RegInd::m_PG_HST_ADD_M0,
                                     uiOffset);
             break;
         case y_1:
             InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd,
                                    RegInd::m_PG_HST_ADD_M0, uiOffset);
             InstDpin96Prt()->BrdWrite((uiRdData & 0xffff) | uiWrData << 16,
                                     m_iSectInd, RegInd::m_PG_HST_ADD_M0,
                                     uiOffset);
             break;
         case z_1:
             InstDpin96Prt()->BrdWrite(uiWrData, m_iSectInd,
                                     RegInd::m_PG_HST_ADD_M1, uiOffset);
             break;

             //Addr N0 = 24 Addr N1 = 16
         case x_2:
             InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd,
                                    RegInd::m_PG_HST_ADD_N0, uiOffset);
             InstDpin96Prt()->BrdWrite((uiRdData & 0xffff0000) | uiWrData,
                                     m_iSectInd, RegInd::m_PG_HST_ADD_N0,
                                     uiOffset);
             break;
         case y_2:
             InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd,
                                    RegInd::m_PG_HST_ADD_N0, uiOffset);
             InstDpin96Prt()->BrdRead(uiRdData1, m_iSectInd,
                                    RegInd::m_PG_HST_ADD_N1, uiOffset);
             InstDpin96Prt()->
                 BrdWrite((uiRdData & 0xffff) | ((uiWrData & 0xff) << 16),
                          m_iSectInd, RegInd::m_PG_HST_ADD_N0, uiOffset);
             InstDpin96Prt()->
                 BrdWrite((uiRdData1 & 0xffffff00) |
                          ((uiWrData & 0xff00) >> 8), m_iSectInd,
                          RegInd::m_PG_HST_ADD_N1, uiOffset);
             break;
         case z_2:
             InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd,
                                    RegInd::m_PG_HST_ADD_N1, uiOffset);
             InstDpin96Prt()->
                 BrdWrite((uiRdData & 0xffff00ff) | (uiWrData << 8),
                          m_iSectInd, RegInd::m_PG_HST_ADD_N1, uiOffset);
             break;

             //Data M0 = 16 Data M1 = 20
         case D_1:
             InstDpin96Prt()->BrdWrite(ullWrData & 0xffff, m_iSectInd,
                                     RegInd::m_PG_HST_DAT_M0, uiOffset);
             InstDpin96Prt()->BrdWrite((ullWrData & ULL(0xfffff0000)) >> 16,
                                     m_iSectInd, RegInd::m_PG_HST_DAT_M1,
                                     uiOffset);
             break;

             //Data N0 = 12 Data N1 = 24
         case D_2:
             InstDpin96Prt()->BrdWrite(ullWrData & 0xfff, m_iSectInd,
                                     RegInd::m_PG_HST_DAT_N0, uiOffset);
             InstDpin96Prt()->BrdWrite((ullWrData & ULL(0xffffff000)) >> 12,
                                     m_iSectInd, RegInd::m_PG_HST_DAT_N1,
                                     uiOffset);
             break;
        }
    }
    if (bCellData)
        m_wxMemGrid->SetCellTextColour(iRow, iCol, wxColor(255, 0, 0));
}

void
CSCHistoryRam::WriteMemOffset(int iRow, int iCol)
{
    int iRegInd = *m_PgRegs[iCol];

    assert(iRegInd != -1);

    unsigned int uiOffset = m_iRegAddrBeg + iRow;
    unsigned int uiWrData = m_pGridTable->GetValueAsULLong(iRow, iCol);

    InstDpin96Prt()->BrdWrite(uiWrData, m_iSectInd, iRegInd, uiOffset);
}

void
CSCHistoryRam::WriteChnlsGrp(int iRow, unsigned int uiChnlGrp, bool bTblToHw)
{
    unsigned int uiData = m_pGridTable->GetValueAsULLong(iRow, uiChnlGrp);
    unsigned int uiWrData = (uiData << 4) | (uiData << 10) | (uiData << 16) | (uiData << 22);   //0x00410410
    unsigned int uiChnlFrom, uiChnlTo;
    int iK, iNum;

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp - Pg_Cols);

    for (int i = 0; i < iNum; i++) {
        uiWrData =
            InstDpin96Prt()->WriteChnlMem(uiWrData, m_iSectInd,
                                        RegInd::m_TG_HST_RAM,
                                        iRow + m_iRegAddrBeg, uiChnlFrom);
        uiChnlFrom += iK;
    }

    if (!bTblToHw) {
        SetCellData(iRow, uiChnlGrp, uiData, DATA_CHANGED);
        UpdateMem(iRow, uiChnlGrp);
    }
}

void
CSCHistoryRam::UpdateMem(int iRow, unsigned int uiChnlGrp)
{
    unsigned int uiChGr = uiChnlGrp - Pg_Cols;
    unsigned int uiSrcFrom = m_arrChnlGrps[uiChGr][0];
    unsigned int uiSrcTo = m_arrChnlGrps[uiChGr][1];

    if (uiSrcFrom > uiSrcTo) {
        unsigned int tmp = uiSrcFrom;

        uiSrcFrom = uiSrcTo;
        uiSrcTo = tmp;
    }

    for (int n = 0; n < m_iChnlGrps; n++) {
        if (n == (int) uiChGr)  //bs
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
        ReadGroup(iRow, n + Pg_Cols);
    }
}

void
CSCHistoryRam::SetCellData(int iRow, int iCol, unsigned int uiData,
                           EDataState eDataState)
{
    if (eDataState != DATA_INIT) {
        m_wxMemGrid->SetCellTextColour(iRow, iCol, m_clrData[eDataState][0]);
        m_wxMemGrid->SetCellBackgroundColour(iRow, iCol,
                                             m_clrData[eDataState][1]);
    }
    m_pGridTable->SetValueAsULLong(iRow, iCol, uiData);
}
