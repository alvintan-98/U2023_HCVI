// Dpin96ScanData.cpp: implementation of the CSCDpin96ScanData class.
//
//////////////////////////////////////////////////////////////////////

#include "Dpin96ScanData.h"

#include "Dpin96ScanDataView.h"
#include "InstDpin96.h"
#include <wx/colour.h>

//===============================================================================
//      CSCDpin96ScanData
//===============================================================================

CSCDpin96ScanData::CSCDpin96ScanData(CSCInstDpin96 * pInstDpin96, int iSectInd,
									 unsigned int uiRegAddrBeg, unsigned int uiRegAddrEnd,
									 int iDataWidth):
CSCMemory(pInstDpin96, iSectInd, uiRegAddrBeg, uiRegAddrEnd),
m_iDataWidth(iDataWidth)
{
    m_uiRows = m_iRegAddrEnd - m_iRegAddrBeg + 1;
    m_pBuf = new unsigned int[m_iDataWidth];
	
    memset(m_pBuf, 0, m_iDataWidth * sizeof(int));
}

CSCDpin96ScanData::~CSCDpin96ScanData()
{
    delete[]m_pBuf;
}

void
CSCDpin96ScanData::InitMemGrid(wxGrid * pMemGrid)
{
	InstDpin96Prt()->EnableDramAccess(m_iSectInd);
	
    m_wxMemGrid = pMemGrid;
	
    for (unsigned int uiRow = 0; uiRow < m_uiRows; uiRow++)
        ReadRow(uiRow);
	
//    m_wxMemGrid->SetDefaultColSize(100, true);
}

void
CSCDpin96ScanData::HwToTable()
{
	InstDpin96Prt()->EnableDramAccess(m_iSectInd);
	
    for (unsigned int uiRow = 0; uiRow < m_uiRows; uiRow++) {
        ReadRow(uiRow);
        SetRowClr(uiRow);
    }
}

void
CSCDpin96ScanData::ReadRow(unsigned int uiRow)
{
    ReadMem(m_pBuf, m_iRegAddrBeg + uiRow);
    memcpy(GridTable()->TableRowData(uiRow), m_pBuf,
		m_iDataWidth * sizeof(int));
}

void
CSCDpin96ScanData::ReadMem(unsigned int *pRdData, unsigned int uiAddr)
{
    InstDpin96Prt()->ReadDram(m_iSectInd, uiAddr, pRdData,
                            m_iDataWidth,
                            InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
                            m_iDataWidth ==
                            DRAM_3BIT_DATA_WIDTH ? InstDpin96Prt()->
                            m_MC_VEC_WIDTH_3BIT : InstDpin96Prt()->
                            m_MC_VEC_WIDTH_4BIT);
}


void
CSCDpin96ScanData::TableToHw()
{
	InstDpin96Prt()->EnableDramAccess(m_iSectInd);
	
	InstDpin96Prt()->WriteDram(	m_iSectInd, 
								m_iRegAddrBeg, 
								GridTable()->TableRowData(0), 
								m_uiRows * NUM_WORDS_PER_VECT,
								InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
								m_iDataWidth == DRAM_3BIT_DATA_WIDTH ? 
								InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT : 
								InstDpin96Prt()->m_MC_VEC_WIDTH_4BIT );
}

void
CSCDpin96ScanData::WriteInst(unsigned int *pWrData, unsigned int uiAddr)
{
    InstDpin96Prt()->WriteDram(m_iSectInd, uiAddr, pWrData,
                             m_iDataWidth,
                             InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
                             m_iDataWidth == DRAM_3BIT_DATA_WIDTH ? 
							 InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT : 
							 InstDpin96Prt()->m_MC_VEC_WIDTH_4BIT);
}

void
CSCDpin96ScanData::WriteMem(int iRow, int iCol, bool bCellData)
{
	InstDpin96Prt()->EnableDramAccess(m_iSectInd);

    unsigned int uiWrData = GridTable()->GetValueAsLong(iRow, iCol);
    unsigned int uiAddr = iRow + m_iRegAddrBeg;

	ReadMem(m_pBuf, uiAddr);

	int iColNew = SCAN_DATA_COL_COUNT - iCol - 1;

	if(iColNew == 0 || iColNew == SCAN_DATA_COL_COUNT_HALF)
	{
		for(int i = 0; i < 4; i++)
			SetBufBit( iColNew * 3 + i + ( iColNew ? 1 : 0 ), !!( uiWrData & ( 1 << i ) ) );
	}
	else
	{
		for(int i = 0; i < 3; i++)
			SetBufBit( iColNew * 3 + i + (  ( iColNew < SCAN_DATA_COL_COUNT_HALF ) ? 1 : 2 ), !!( uiWrData & ( 1 << i ) ) );
	}
	
    WriteInst(m_pBuf, iRow + m_iRegAddrBeg);
    SetCellClr(iRow, iCol, wxColour(255, 0, 0));
}

void
CSCDpin96ScanData::SetCellClr(int iRow, int iCol, wxColour clr)//, EDataState eDataState)
{
    m_wxMemGrid->SetCellTextColour(iRow, iCol, clr);
}

void
CSCDpin96ScanData::SetRowClr(int iRow)
{
    for (int iCol = 0; iCol < m_wxMemGrid->GetNumberCols(); iCol++) {
        if (m_wxMemGrid->GetCellTextColour(iRow, iCol) !=
            CSCBuCommon::m_clrData[DATA_INIT][0])
            SetCellClr(iRow, iCol, wxColour(0, 0, 0));
    }
}

void
CSCDpin96ScanData::SetBufBit(int iBitNum, int iBitVal)
{
	int iBufDataWidth = iBitNum / ( sizeof(int) * 8 );	
	int iShiftCount = iBitNum % ( sizeof(int) * 8 );

	m_pBuf[iBufDataWidth] &= ( ~ ( 1 << iShiftCount ) );
	m_pBuf[iBufDataWidth] |= ( iBitVal << iShiftCount );
}
