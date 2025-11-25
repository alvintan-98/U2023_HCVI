// ApgDcmMux.cpp: implementation of the CSCUram class.
//
//////////////////////////////////////////////////////////////////////

#include "ApgDcmMux.h"

using namespace std;
using namespace ngrid;

#include "InstDpin96.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCCounterGroupToDcm::CSCCounterGroupToDcm(CSCInstDpin96 * pInstDpin96, int iRegInd, int iSectInd):
CSCMemory(pInstDpin96, iSectInd),
m_iRegInd(iRegInd)
{

}

CSCCounterGroupToDcm::~CSCCounterGroupToDcm()
{

}

void
CSCCounterGroupToDcm::InitMemGrid(wxGrid * pMemGrid)
{
    m_wxMemGrid = pMemGrid;
    m_pGridTable = (CSCCounterGroupToDcmGridTable *) m_wxMemGrid->GetTable();
    HwToTable();
}

void
CSCCounterGroupToDcm::HwToTable()
{
	int iRows = m_wxMemGrid->GetNumberRows();

	for (int iRow = 0; iRow < iRows; iRow++) {
		ReadMem(iRow, true);
	}
}

void
CSCCounterGroupToDcm::ReadMem(int iRow, bool bInit)
{
    unsigned int uiRdData = 0;

    m_pInst->MemRead(uiRdData, m_iSectInd, m_iRegInd, iRow);

//	if(uiRdData >= CS_SOURCE_COUNT)
//		uiRdData = CS_SOURCE_COUNT-1;

    SetCellData(iRow, 0, uiRdData, bInit ? DATA_INIT : DATA_CHANGED);
}

void
CSCCounterGroupToDcm::SetCellData(unsigned int uiRow, unsigned int uiCol,
                          unsigned int uiData, EDataState eDataState)
{
    if (eDataState != DATA_INIT) {
        m_wxMemGrid->SetCellTextColour(uiRow, uiCol,*wxRED);
        m_wxMemGrid->SetCellBackgroundColour(uiRow, uiCol, wxColour(186,241,255));
    }
    m_pGridTable->SetValueAsLong(uiRow, uiCol, uiData);
}

void
CSCCounterGroupToDcm::TableToHw()
{
    int iRows = m_wxMemGrid->GetNumberRows();

    for (int iRow = 0; iRow < iRows; iRow++) {
        unsigned int uiWrData = m_pGridTable->GetValueAsLong(iRow, 0);

        m_pInst->MemWrite(uiWrData, m_iSectInd, m_iRegInd, iRow);
    }
}

void
CSCCounterGroupToDcm::WriteMem(int iRow, int iCol)
{
    unsigned int uiWrData = m_pGridTable->GetValueAsLong(iRow, iCol);

    unsigned int uiWrittenData = m_pInst->MemWrite(uiWrData, m_iSectInd, m_iRegInd, iRow);
    SetCellData(iRow, 0, uiWrittenData, DATA_CHANGED);
}
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDcmMux::CSCDcmMux(CSCInstDpin96 * pInstDpin96, int iDcmScramPsbEn, int iDcmScramRemapVal):
CSCMemory(pInstDpin96, pInstDpin96->FindSectInd("IC0")),
m_iDcmScramPsbEn(iDcmScramPsbEn),
m_iDcmScramRemapVal(iDcmScramRemapVal)
{

}

CSCDcmMux::~CSCDcmMux()
{

}

void
CSCDcmMux::InitMemGrid(wxGrid * pMemGrid)
{
    m_wxMemGrid = pMemGrid;
    m_pGridTable = (CSCDcmMuxGridTable *) m_wxMemGrid->GetTable();
    HwToTable();
}

void
CSCDcmMux::HwToTable()
{
	int iRows = m_wxMemGrid->GetNumberRows();
    unsigned int uiRdData = 0;
	unsigned int uiData = 0;

    m_pInst->MemRead(uiRdData, m_iSectInd, m_iDcmScramPsbEn);

	int iRow;
	for (iRow = 0; iRow < iRows; iRow++) 
	{
		uiData = (uiRdData >> iRow) & 1;
		SetCellData(iRow, 0, uiData, DATA_INIT);
	}

	for (iRow = 0; iRow < iRows; iRow++) {
		ReadMem(iRow, true);
	}
}

void
CSCDcmMux::ReadMem(int iRow, bool bInit)
{
	unsigned int uiRdData = 0;

    m_pInst->MemRead(uiRdData, m_iSectInd, m_iDcmScramRemapVal, iRow);

	SetCellData(iRow, 1, uiRdData & 0x3F, bInit ? DATA_INIT : DATA_CHANGED);
}

void
CSCDcmMux::SetCellData(unsigned int uiRow, unsigned int uiCol,
                          unsigned int uiData, EDataState eDataState)
{
    if (eDataState != DATA_INIT) {
        m_wxMemGrid->SetCellTextColour(uiRow, uiCol,*wxRED);
        m_wxMemGrid->SetCellBackgroundColour(uiRow, uiCol, wxColour(0xFF, 0xFF, 0xE7));
    }
    m_pGridTable->SetValueAsLong(uiRow, uiCol, uiData);
}

void
CSCDcmMux::TableToHw()
{
	int iRows = m_wxMemGrid->GetNumberRows();
	unsigned int uiWrData=0;

	int iRow;
	for (iRow = 0; iRow < iRows; iRow++)
	{ 
		uiWrData |= m_pGridTable->GetValueAsLong(iRow, 0) << iRow;
	}
	m_pInst->MemWrite(uiWrData, m_iSectInd, m_iDcmScramPsbEn);

	for (iRow = 0; iRow < iRows; iRow++) 
	{
		uiWrData = m_pGridTable->GetValueAsLong(iRow, 1);
		m_pInst->MemWrite(uiWrData, m_iSectInd, m_iDcmScramRemapVal, iRow);
	}
}

void
CSCDcmMux::WriteMem(int iRow, int iCol)
{
    unsigned int uiWrData = m_pGridTable->GetValueAsLong(iRow, iCol);
	unsigned int uiRdData = 0;

	if(iCol==0) 
	{
		m_pInst->MemRead(uiRdData, m_iSectInd, m_iDcmScramPsbEn);
		uiWrData = (uiRdData & ~(1<<iRow)) | (uiWrData << iRow);
		m_pInst->MemWrite(uiWrData, m_iSectInd, m_iDcmScramPsbEn);
	}
	else
	{
		m_pInst->MemWrite(uiWrData, m_iSectInd, m_iDcmScramRemapVal, iRow);
	}

	m_wxMemGrid->SetCellTextColour(iRow, iCol,*wxRED);
	m_wxMemGrid->SetCellBackgroundColour(iRow, iCol, wxColour(0xFF, 0xFF, 0xE7));
}




