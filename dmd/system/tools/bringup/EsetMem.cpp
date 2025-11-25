// EsetMem.cpp: implementation of the CSCEsetMem class.
//
//////////////////////////////////////////////////////////////////////

#include "EsetMem.h"
using namespace std;

#include "InstDpin96.h"
#include "EsetView.h"
#include <wx/colour.h>

#include "EsetDoc.h"

#define TimeCl(x) ((x) << 2)
#define FrmCl(x)  (((x) << 2) + 3)
#define Tg_Dis(x) ((x) & 0x40)
wxColour
    CSCEsetMem::m_clrData[3][2] = {
//Foregraung            Backgraund
    {wxColour(31, 31, 31), wxColour(0xFF, 0xFF, 0xE7)}
    ,                           //default
//  {wxColour(0,0,0),      wxColour(212,234,243)},    // all changed 
    {wxColour(0, 175, 0), wxColour(0xFF, 0xFF, 0xE8)}
    ,                           // all changed 
    //{wxColour(0,175,0),    wxColour(255,0, 0)}        // not all changed
    {wxColour(0, 175, 0), wxColour(255, 207, 207)}      // not all changed
};
wxColour
CSCEsetMem::m_clrDisable(192, 192, 192);


#define FIRST_EXPECT_FORMAT 0x1E
#define ESET_STROBE_BIT 0x80

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCEsetMem::CSCEsetMem(CSCEsetDoc* pEsetDoc, int iSectInd, const ChanRangeList * pChanRangeList, int iTset, int iFset):
CSCChnlMem(pEsetDoc->DocInstDpin96(), iSectInd, pChanRangeList),
m_iTimeSet(iTset), m_iFormatSet(iFset), m_pEsetDoc(pEsetDoc)
{
    m_iTmSRegInd = InstDpin96Prt()->FindRegInd("TG_TS_RAM_A");
    m_riTgCalRam = InstDpin96Prt()->FindRegInd("TG_CAL_RAM0");
    m_iFrmSRegInd = InstDpin96Prt()->FindRegInd("TG_FS_RAM_A");
    m_iUrTsRegInd = InstDpin96Prt()->FindRegInd("UR_TS");
    m_iUrFsRegInd = InstDpin96Prt()->FindRegInd("UR_FS");
}

CSCEsetMem::~CSCEsetMem()
{
}

void
CSCEsetMem::InitMemGrid(wxGrid * pMemGrid)
{
    m_wxMemGrid = pMemGrid;
    m_pGridTable = (CSCESetGridTable *) m_wxMemGrid->GetTable();

    HwToTable();
}

void
CSCEsetMem::HwToChnlTable()
{
  m_pEsetDoc->InitDfltPeriod(m_iTimeSet);

    for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) {
        for (int iEdge = 0; iEdge < 4; iEdge++) {
            ReadGrpFormat(iGrp, FrmCl(iEdge), true);
            ReadGrpTime(iGrp, iEdge, true);
            ReadTsetCal(iGrp, iEdge, 0, true);
            ReadTsetCal(iGrp, iEdge, 1, true);
        }
    }
}

bool
CSCEsetMem::ReadGrpFormat(int iChnlGrp, int iCol, bool bInit)
{
    unsigned int uiChnlFrom(0), uiChnlTo(0);
    int iK(0), iNum(0);

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, iChnlGrp);

    int iRagInd = m_iFrmSRegInd + iCol - 3;
    unsigned int uiGrpData(0);

    int i;

    for (i = 0; i < iNum; i++) {
        unsigned int uiRdData =
            InstDpin96Prt()->ReadChnlMem(m_iSectInd, iRagInd, m_iFormatSet,
                                       uiChnlFrom);
        if (i) {
            if (uiGrpData != uiRdData) {
                SetFormatCellData(iChnlGrp, iCol, uiGrpData, DATA_DIFFER);
                return !(uiGrpData & 0x40);
            }
        } else {
            uiGrpData = uiRdData;
        }
        uiChnlFrom += iK;
    }
    SetFormatCellData(iChnlGrp, iCol, uiGrpData,
                      bInit ? DATA_INIT : DATA_CHANGED);
    return !(uiGrpData & 0x40);
}

void
CSCEsetMem::ReadGrpTime(int iChnlGrp, int iEdge, bool bInit)
{
    unsigned int uiChnlFrom, uiChnlTo;
    int iK, iNum;

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, iChnlGrp);

    //int iRagInd = m_iTmSRegInd + iEdge;
    unsigned int uiGrpData(0);

    int iCol = TimeCl(iEdge);

    int i;

    for (i = 0; i < iNum; i++) {
        unsigned int uiRdData =
            InstDpin96Prt()->ReadChnlMem(m_iSectInd, m_iTmSRegInd + iEdge,
                                       m_iTimeSet, uiChnlFrom);
        if (i) {
            if (uiGrpData != uiRdData) {
                SetTimeCellData(iChnlGrp, iCol, uiGrpData, DATA_DIFFER);
                return;
            }
        } else
            uiGrpData = uiRdData;

        uiChnlFrom += iK;
    }
    SetTimeCellData(iChnlGrp, iCol, uiGrpData,
                    bInit ? DATA_INIT : DATA_CHANGED);
}

void
CSCEsetMem::ReadTsetCal(int iChnlGrp, int iEdge, int iDrv, bool bInit)
{
    unsigned int uiChnlFrom, uiChnlTo;
    int iK, iNum;

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, iChnlGrp);

    //int iRagInd = m_iTmSRegInd + iEdge;
    unsigned int uiGrpData(0);
    unsigned int uiGrpViewData(0);

    int iCol = TimeCl(iEdge);

    unsigned int uiCalRamOff =
        m_pGridTable->GetValueAsLong(iChnlGrp, iCol + 3);

    int i;

    for (i = 0; i < iNum; i++) {
        unsigned int uiRdData =
            InstDpin96Prt()->ReadChnlMem(m_iSectInd, m_riTgCalRam + iEdge,
                                       (uiCalRamOff & 0x3f) + iDrv * 0x40,
                                       uiChnlFrom);
        unsigned int uiTsetData =
            InstDpin96Prt()->ReadChnlMem(m_iSectInd, m_iTmSRegInd + iEdge,
                                       m_iTimeSet, uiChnlFrom);
        if (i) {
            if (uiGrpViewData != uiTsetData + uiRdData) {
                SetTimeCellData(iChnlGrp, iCol + iDrv + 1, uiGrpData,
                                DATA_DIFFER);
                return;
            }
        } else {
            uiGrpData = uiRdData;
            uiGrpViewData = uiTsetData + uiRdData;
        }
        uiChnlFrom += iK;
    }
    SetTimeCellData(iChnlGrp, iCol + iDrv + 1, uiGrpData,
                    bInit ? DATA_INIT : DATA_CHANGED);
}


void
CSCEsetMem::WriteGrpTime(int iChnlGrp, int iTsetCol, bool bTblToHw)
{
    unsigned int uiWrData = m_pGridTable->GetValueAsLong(iChnlGrp, iTsetCol);
    unsigned int uiChnlFrom, uiChnlTo;
    int iK, iNum;

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, iChnlGrp);
    for (int i = 0; i < iNum; i++) {
        InstDpin96Prt()->WriteChnlMem(uiWrData, m_iSectInd,
                                    m_iTmSRegInd + (iTsetCol >> 2),
                                    m_iTimeSet, uiChnlFrom);
        uiChnlFrom += iK;
    }

    if (!bTblToHw) {
        SetTimeCellData(iChnlGrp, iTsetCol, uiWrData, DATA_CHANGED);
        ReadTsetCal(iChnlGrp, iTsetCol / 4, 0);
        ReadTsetCal(iChnlGrp, iTsetCol / 4, 1);
        UpdateMem(iChnlGrp, iTsetCol);
    }
}


void
CSCEsetMem::WriteGrpFormat(int iChnlGrp, int iFsetCol, bool bTblToHw)
{
    int iRagInd = m_iFrmSRegInd + (iFsetCol - 3);
    unsigned int uiWrData = m_pGridTable->GetValueAsLong(iChnlGrp, iFsetCol);
    unsigned int uiChnlFrom, uiChnlTo;
    int iK, iNum;


    if(uiWrData >= FIRST_EXPECT_FORMAT)
    {
        uiWrData |= ESET_STROBE_BIT;
    }

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, iChnlGrp);


    for (int i = 0; i < iNum; i++) {
        uiWrData =
            InstDpin96Prt()->WriteChnlMem(uiWrData, m_iSectInd, iRagInd,
                                        m_iFormatSet, uiChnlFrom);
        uiChnlFrom += iK;
    }

    if (!bTblToHw) {
        bool bEnable = !(uiWrData & 0x40);

        m_wxMemGrid->SetCellTextColour(iChnlGrp, iFsetCol,
                                       bEnable ? m_clrData[DATA_CHANGED][0] :
                                       m_clrDisable);
        m_wxMemGrid->SetCellBackgroundColour(iChnlGrp, iFsetCol,
                                             m_clrData[DATA_CHANGED][1]);

        ReadTsetCal(iChnlGrp, iFsetCol / 4, 0);
        ReadTsetCal(iChnlGrp, iFsetCol / 4, 1);

        RefreshTimeCell(iChnlGrp, iFsetCol - 1, bEnable);
        RefreshTimeCell(iChnlGrp, iFsetCol - 2, bEnable);
        RefreshTimeCell(iChnlGrp, iFsetCol - 3, bEnable);
        UpdateMem(iChnlGrp, iFsetCol);
        m_wxMemGrid->ForceRefresh();
    }
}

void
CSCEsetMem::UpdateMem(int iChnlGrp, int iCol)
{
    unsigned int uiSrcFrom = m_arrChnlGrps[iChnlGrp][0];
    unsigned int uiSrcTo = m_arrChnlGrps[iChnlGrp][1];

    if (uiSrcFrom > uiSrcTo) {
        unsigned int tmp = uiSrcFrom;

        uiSrcFrom = uiSrcTo;
        uiSrcTo = tmp;
    }

    for (int n = 0; n < m_iChnlGrps; n++) {
        if (n == iChnlGrp) {
            continue;
        }

        unsigned int uiChnlFrom = m_arrChnlGrps[n][0];
        unsigned int uiChnlTo = m_arrChnlGrps[n][1];

        if (uiChnlFrom <= uiChnlTo ?
            (uiSrcTo < uiChnlFrom || uiSrcFrom > uiChnlTo) :
            (uiSrcFrom > uiChnlFrom || uiSrcTo < uiChnlTo)) {
            continue;
        }
        int iEdge = iCol / 4;

        if (iCol % 4) {
            ReadGrpFormat(n, iCol);
            ReadTsetCal(n, iEdge, 0);
            ReadTsetCal(n, iEdge, 1);

            bool bEnable = !(m_pGridTable->GetValueAsLong(n, iCol) & 0x40);

            RefreshTimeCell(n, iCol - 1, bEnable);
            RefreshTimeCell(n, iCol - 2, bEnable);
            RefreshTimeCell(n, iCol - 3, bEnable);
        } else {
            //ReadGrpTime(n, iCol);
            ReadGrpTime(n, iEdge);
            ReadTsetCal(n, iEdge, 0);
            ReadTsetCal(n, iEdge, 1);
        }
    }
}

void
CSCEsetMem::RefreshTimeCell(int iRow, int iCol, bool bEnable)
{
    if (bEnable) {
        wxColor clrBack = m_wxMemGrid->GetCellBackgroundColour(iRow, iCol);

        for (int i = 0; i < 3; i++) {
            if (clrBack == m_clrData[i][1]) {
                m_wxMemGrid->SetCellTextColour(iRow, iCol, m_clrData[i][0]);
                break;
            }
        }
    } else {
        m_wxMemGrid->SetCellTextColour(iRow, iCol, m_clrDisable);
    }
    m_wxMemGrid->SetReadOnly(iRow, iCol, !bEnable);
}

void
CSCEsetMem::SetTimeCellData(unsigned int uiRow, unsigned int uiCol,
                            unsigned int uiData, EDataState eDataState)
{
    unsigned int uiFset =
        m_pGridTable->GetValueAsLong(uiRow, (uiCol / 4) * 4 + 3);

    bool bEnable = !(uiFset & 0x40);

    m_pGridTable->SetValueAsLong(uiRow, uiCol, uiData);
    if (uiCol % 4 == 0)
        SetCellAttr(uiRow, uiCol,
                    bEnable ? m_clrData[eDataState][0] : m_clrDisable,
                    m_clrData[eDataState][1], !bEnable);
    else
        SetCellAttr(uiRow, uiCol,
                    bEnable ? m_clrData[eDataState][0] : m_clrDisable,
                    m_clrData[eDataState][1]);
}


void
CSCEsetMem::SetFormatCellData(unsigned int uiRow, unsigned int uiCol,
                              unsigned int uiData, EDataState eDataState)
{
    bool bEnable = !(uiData & 0x40);

    m_pGridTable->SetValueAsLong(uiRow, uiCol, uiData);
    SetCellAttr(uiRow, uiCol,
                bEnable ? m_clrData[eDataState][0] : m_clrDisable,
                m_clrData[eDataState][1], false);
}

void
CSCEsetMem::TsetChanged(int iTset)
{
    m_iTimeSet = iTset;
    for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) {
        for (int iEdge = 0; iEdge < 4; iEdge++) {
            ReadGrpTime(iGrp, iEdge);
            ReadTsetCal(iGrp, iEdge, 0);
            ReadTsetCal(iGrp, iEdge, 1);
        }
    }
}

void
CSCEsetMem::FsetChanged(int iFset)
{
    m_iFormatSet = iFset;

    for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) {
        for (int iEdge = 0; iEdge < 4; iEdge++) {
            bool bEnable = ReadGrpFormat(iGrp, FrmCl(iEdge));
            int iCol = TimeCl(iEdge);

            ReadTsetCal(iGrp, iEdge, 0);
            ReadTsetCal(iGrp, iEdge, 1);

            RefreshTimeCell(iGrp, iCol, bEnable);
            RefreshTimeCell(iGrp, iCol + 1, bEnable);
            RefreshTimeCell(iGrp, iCol + 2, bEnable);
        }
    }
}

void
CSCEsetMem::UramAddrChanged(int iUramAddr, int& iTset, int& iFset)
{
    unsigned int uiRdData = 0;

    InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd, m_iUrTsRegInd, iUramAddr);
    iTset = m_iTimeSet = uiRdData;

    InstDpin96Prt()->BrdRead(uiRdData, m_iSectInd, m_iUrFsRegInd, iUramAddr);
    iFset = m_iFormatSet = uiRdData;

    for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) {
        for (int iEdge = 0; iEdge < 4; iEdge++) {
            ReadGrpFormat(iGrp, FrmCl(iEdge));
            ReadGrpTime(iGrp, iEdge);
            ReadTsetCal(iGrp, iEdge, 0);
            ReadTsetCal(iGrp, iEdge, 1);
        }
    }
}

void
CSCEsetMem::TableToHw()
{
  
  m_pEsetDoc->WritePeriod();

    for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) {
        for (int iEdge = 0; iEdge < 4; iEdge++) {
            WriteGrpTime(iGrp, TimeCl(iEdge), true);
            WriteGrpFormat(iGrp, FrmCl(iEdge), true);
        }
    }
}
