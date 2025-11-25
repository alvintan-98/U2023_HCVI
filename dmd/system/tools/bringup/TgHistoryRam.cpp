// TgHistoryRam.cpp: implementation of the CSCTgHistoryRam class.
//
//////////////////////////////////////////////////////////////////////

#include "TgHistoryRam.h"

using namespace std;
using namespace ngrid;

#include "TgHistoryRamView.h"
#include "InstDpin96.h"

int
    CSCTgHistoryRam::m_iEdges = 4;
int
    CSCTgHistoryRam::m_iEdgeBits = 6;   //Edge bits in TG_HST_RAM
int
    CSCTgHistoryRam::m_iDataWidth = 2;  //Data (Expect/Observed) bits in TG_HST_RAM
int
    CSCTgHistoryRam::m_iFailOffset = 4;
int
    CSCTgHistoryRam::m_iStrobOffset = 5;


#define Fail_bit(x) (((x) >> m_iFailOffset) & 0x1)
#define Strob_bit(x) (((x) >> m_iStrobOffset) & 0x1)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCTgHistoryRam::CSCTgHistoryRam(CSCInstDpin96 * pInstDpin96, int iSectInd,
                                 int iBegAddr, int iEndAddr):
CSCMemory(pInstDpin96, iSectInd, iBegAddr, iEndAddr),
m_uiChnl(0)
{
    m_uiRows = m_iRegAddrEnd - m_iRegAddrBeg + 1;
}

CSCTgHistoryRam::~CSCTgHistoryRam()
{

}

//////////////////////////////////////////////////////////////////////

void
CSCTgHistoryRam::InitMemGrid(wxGrid * pMemGrid)
{
    m_wxMemGrid = pMemGrid;
    m_pGridTable = (CSCTgHistoryRamGridTable *) m_wxMemGrid->GetTable();

    RdBoard();
}

void
CSCTgHistoryRam::HwToTable()
{
    RdBoard(true);
}

void
CSCTgHistoryRam::RdBoard(bool bInit)
{
    m_uiChnl = ((CSCTgHistoryRamGrid *) m_wxMemGrid)->GetTGChannel();

    for (unsigned int iRow = 0; iRow < m_uiRows; iRow++) {
        unsigned int uiRdData =
            InstDpin96Prt()->ReadChnlMem(m_iSectInd, RegInd::m_TG_HST_RAM,
                                       iRow + m_iRegAddrBeg, m_uiChnl);

        for (int iEdge = 0; iEdge < m_iEdges; iEdge++) {
            unsigned int uiEdgeData =
                (uiRdData >> (m_iEdgeBits * iEdge)) & 0x3f;
            SetTblEdgeData(iRow, iEdge, uiEdgeData, EXPECT);
            SetTblEdgeData(iRow, iEdge, uiEdgeData, OBSERVED);

            m_pGridTable->SetValueAsLong(iRow,
                                         (iEdge << 3) +
                                         CSCTgHistoryRamGridTable::
                                         m_iFailColOffset,
                                         Fail_bit(uiEdgeData));
            m_pGridTable->SetValueAsLong(iRow,
                                         (iEdge << 3) +
                                         CSCTgHistoryRamGridTable::
                                         m_iStrobColOffset,
                                         Strob_bit(uiEdgeData));
        }
    }
}

void
CSCTgHistoryRam::SetTblEdgeData(int iRow, int iEdge, unsigned int uiData,
                                EDataType eType)
{
    int iCol = (iEdge << 3) + (eType ? 3 : 0);

    uiData = (uiData >> (m_iDataWidth * eType)) & 0x3;

    m_pGridTable->SetValueAsLong(iRow, iCol, uiData & 0x1);     // Hi
    m_pGridTable->SetValueAsLong(iRow, iCol + 1, (uiData >> 1) & 0x1);  // Lo 
}

void
CSCTgHistoryRam::TableToHw()
{
    for (unsigned int iRow = 0; iRow < m_uiRows; iRow++) {
        unsigned int uiWrData = 0;

        for (int iEdge = 0; iEdge < m_iEdges; iEdge++) {
            unsigned int uiEdgeDt = 0;
            int iEdgeStCol = iEdge << 3;

            for (int iDt = 0; iDt < 2; iDt++) {
                unsigned int uiData = 0;
                int iCol = iEdgeStCol + iDt * 3;

                uiData |= m_pGridTable->GetValueAsLong(iRow, iCol);
                uiData |= m_pGridTable->GetValueAsLong(iRow, iCol + 1) << 1;

                uiEdgeDt |= uiData << (iDt * m_iDataWidth);
            }

            uiEdgeDt |=
                m_pGridTable->GetValueAsLong(iRow,
                                             iEdgeStCol +
                                             CSCTgHistoryRamGridTable::
                                             m_iFailColOffset) <<
                m_iFailOffset;
            uiEdgeDt |=
                m_pGridTable->GetValueAsLong(iRow,
                                             iEdgeStCol +
                                             CSCTgHistoryRamGridTable::
                                             m_iStrobColOffset) <<
                m_iStrobOffset;

            uiWrData |= uiEdgeDt << (iEdge * m_iEdgeBits);
        }
        InstDpin96Prt()->WriteChnlMem(uiWrData, m_iSectInd,
                                    RegInd::m_TG_HST_RAM,
                                    iRow + m_iRegAddrBeg, m_uiChnl);
    }
}

void
CSCTgHistoryRam::WriteMem(int iRow, int iCol, bool bCellData)
{
    static int ColToRegOff[] = { 0, 1, -1, 2, 3, -1, 4, 5 };

    unsigned int uiWrData = m_pGridTable->GetValueAsLong(iRow, iCol);
    int iEdgeCol = iCol % CSCTgHistoryRamGridTable::m_iEdgeCols;

    assert(iEdgeCol != 2 || iEdgeCol != 5);

    int iRegInd = RegInd::m_TG_HST_RAM + 1 +
        ((iCol / CSCTgHistoryRamGridTable::m_iEdgeCols) * m_iEdgeBits) +
        ColToRegOff[iEdgeCol];

    InstDpin96Prt()->WriteChnlMem(uiWrData, m_iSectInd, iRegInd,
                                iRow + m_iRegAddrBeg, m_uiChnl);
}
