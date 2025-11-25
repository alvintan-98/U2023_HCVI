// Dpin96FailCounterMem.cpp: implementation of the CSCDpin96FailCounterMem class.
//
//////////////////////////////////////////////////////////////////////

#include "Dpin96FailCounterMem.h"
using namespace std;

#include "InstDpin96.h"
#include "Dpin96FailCounterView.h"
#include <wx/colour.h>


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDpin96FailCounterMem::CSCDpin96FailCounterMem(CSCInstrument * pInst,
												 const ChanRangeList * pChanRangeList, int iSectInd):
CSCChnlMem(pInst, iSectInd, pChanRangeList)
{
	m_iRegIndFailCntrA = InstDpin96Prt()->FindRegInd("TG_FP_FC_A");
	m_iRegIndFailCntrB = InstDpin96Prt()->FindRegInd("TG_FP_FC_B");
}


CSCDpin96FailCounterMem::~CSCDpin96FailCounterMem()
{
}

//////////////////////////////////////////////////////////////////////

void
CSCDpin96FailCounterMem::InitMemGrid(wxGrid * pMemGrid)
{
    m_wxMemGrid = pMemGrid;
    m_pGridTable = (CSCDpin96FailCounterGridTable *) m_wxMemGrid->GetTable();
	
    HwToTable();
    //m_wxMemGrid->SetDefaultColSize(100, true);
}



void
CSCDpin96FailCounterMem::HwToChnlTable()
{
    for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) {
        ReadGroup(iGrp, true);
    }
}

void
CSCDpin96FailCounterMem::ReadGroupA(unsigned int uiChnlGrp, bool bInit, unsigned int uiCol)
{
	unsigned int uiChnlFrom, uiChnlTo;
    int iK, iNum;
	
    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);
	
    unsigned int uiGrpDataA(0);
    int i;
	
    for (i = 0; i < iNum; i++) {
        unsigned int uiRdDataA =
            m_pInst->ReadChnlReg(m_iSectInd, m_iRegIndFailCntrA, uiChnlFrom);
		
		if (i) {
            if (uiGrpDataA != uiRdDataA) {
				if(uiCol == ~0U)
				{
					SetCellData(uiChnlGrp, A_Over, uiGrpDataA, DATA_DIFFER);
					SetCellData(uiChnlGrp, A_Value, uiGrpDataA, DATA_DIFFER);
				}
				else
					SetCellData(uiChnlGrp, uiCol, uiGrpDataA, DATA_DIFFER);
                break;
            }
        } else {
            uiGrpDataA = uiRdDataA;
        }
		
        uiChnlFrom += iK;
    }
    if (i == iNum) {
        if(uiCol == ~0U)
		{
			SetCellData(uiChnlGrp, A_Over, uiGrpDataA, bInit ? DATA_INIT : DATA_CHANGED);
			SetCellData(uiChnlGrp, A_Value, uiGrpDataA, bInit ? DATA_INIT : DATA_CHANGED);
		}
		else
			SetCellData(uiChnlGrp, uiCol, uiGrpDataA, bInit ? DATA_INIT : DATA_CHANGED);		
	}
	
}

void
CSCDpin96FailCounterMem::ReadGroupB(unsigned int uiChnlGrp, bool bInit, unsigned int uiCol)
{
	unsigned int uiChnlFrom, uiChnlTo;
    int iK, iNum;
	
    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);
	
    unsigned int uiGrpDataB(0);
    int i;
	
    for (i = 0; i < iNum; i++) {
        unsigned int uiRdDataB =
            m_pInst->ReadChnlReg(m_iSectInd, m_iRegIndFailCntrB, uiChnlFrom);
		
		if (i) {
            if (uiGrpDataB != uiRdDataB) {
				if(uiCol == ~0U)
				{
					SetCellData(uiChnlGrp, B_Over, uiGrpDataB, DATA_DIFFER);
					SetCellData(uiChnlGrp, B_Value, uiGrpDataB, DATA_DIFFER);
				}
				else
					SetCellData(uiChnlGrp, uiCol, uiGrpDataB, DATA_DIFFER);
                break;
            }
        } else {
            uiGrpDataB = uiRdDataB;
        }
		
        uiChnlFrom += iK;
    }
    if (i == iNum) {
        if(uiCol == ~0U)
		{
			SetCellData(uiChnlGrp, B_Over, uiGrpDataB, bInit ? DATA_INIT : DATA_CHANGED);
			SetCellData(uiChnlGrp, B_Value, uiGrpDataB, bInit ? DATA_INIT : DATA_CHANGED);
		}
		else
			SetCellData(uiChnlGrp, uiCol, uiGrpDataB, bInit ? DATA_INIT : DATA_CHANGED);		
	}
	
}

void
CSCDpin96FailCounterMem::ReadGroup(unsigned int uiChnlGrp, bool bInit, unsigned int uiCol)
{
	if(uiCol == ~0U){
		ReadGroupA(uiChnlGrp, bInit, uiCol);
		ReadGroupB(uiChnlGrp, bInit, uiCol);
	} else if(uiCol == A_Over || uiCol == A_Value){
		ReadGroupA(uiChnlGrp, bInit, uiCol);
	} else if(uiCol == B_Over || uiCol == B_Value){
		ReadGroupB(uiChnlGrp, bInit, uiCol);
	}
}

void
CSCDpin96FailCounterMem::WriteChnlsGrpA(unsigned int uiChnlGrp, bool bTblToHw, unsigned int uiCol)
{
	unsigned int uiDataOver = m_pGridTable->GetValueAsLong(uiChnlGrp, A_Over);
	unsigned int uiDataValue = m_pGridTable->GetValueAsLong(uiChnlGrp, A_Value) & 0xFFFF;
    unsigned int uiData = ( uiDataOver << 0x10 ) | uiDataValue;
	unsigned int uiWrData(0);
	unsigned int uiChnlFrom(0), uiChnlTo(0);
	int iK(0), iNum(0);
	
	ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);
	
    for (int i = 0; i < iNum; i++) {
		uiWrData =
			m_pInst->WriteChnlReg(uiData, m_iSectInd, m_iRegIndFailCntrA,
			uiChnlFrom);
		uiChnlFrom += iK;
    }
	
	if (!bTblToHw) {
        if(m_pInst->RegBitfield(m_iRegIndFailCntrA))   
            uiWrData=m_pInst->BitfieldData(uiWrData, m_iRegIndFailCntrA); 
		
		if(uiCol == ~0U)
		{
			SetCellData(uiChnlGrp, A_Over, uiWrData, DATA_CHANGED);
			SetCellData(uiChnlGrp, A_Value, uiWrData, DATA_CHANGED);
		}
		else
			SetCellData(uiChnlGrp, uiCol, uiWrData, DATA_CHANGED);
		
        UpdateMem(uiChnlGrp, uiCol);
        m_wxMemGrid->ForceRefresh();
	}
}

void
CSCDpin96FailCounterMem::WriteChnlsGrpB(unsigned int uiChnlGrp, bool bTblToHw, unsigned int uiCol)
{
	unsigned int uiDataOver = m_pGridTable->GetValueAsLong(uiChnlGrp, B_Over);
	unsigned int uiDataValue = m_pGridTable->GetValueAsLong(uiChnlGrp, B_Value) & 0xFFFF;
    unsigned int uiData = ( uiDataOver << 0x10 ) | uiDataValue;
	unsigned int uiWrData(0);
	unsigned int uiChnlFrom(0), uiChnlTo(0);
	int iK(0), iNum(0);
	
	ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);
	
    for (int i = 0; i < iNum; i++) {
		uiWrData =
			m_pInst->WriteChnlReg(uiData, m_iSectInd, m_iRegIndFailCntrB,
			uiChnlFrom);
		uiChnlFrom += iK;
    }
	
	if (!bTblToHw) {
        if(InstDpin96Prt()->RegBitfield(m_iRegIndFailCntrB))
            uiWrData=InstDpin96Prt()->BitfieldData(uiWrData, m_iRegIndFailCntrB); 
		
		if(uiCol == ~0U)
		{
			SetCellData(uiChnlGrp, B_Over, uiWrData, DATA_CHANGED);
			SetCellData(uiChnlGrp, B_Value, uiWrData, DATA_CHANGED);
		}
		else
			SetCellData(uiChnlGrp, uiCol, uiWrData, DATA_CHANGED);
		
        UpdateMem(uiChnlGrp, uiCol);
        m_wxMemGrid->ForceRefresh();
	}
}
void
CSCDpin96FailCounterMem::WriteChnlsGrp(unsigned int uiChnlGrp, bool bTblToHw, unsigned int uiCol)
{
	if(uiCol == ~0U){
		WriteChnlsGrpA(uiChnlGrp, bTblToHw, uiCol);
		WriteChnlsGrpB(uiChnlGrp, bTblToHw, uiCol);
	} else if(uiCol == A_Over || uiCol == A_Value){
		WriteChnlsGrpA(uiChnlGrp, bTblToHw, uiCol);
	} else if(uiCol == B_Over || uiCol == B_Value){
		WriteChnlsGrpB(uiChnlGrp, bTblToHw, uiCol);
	}
}

void
CSCDpin96FailCounterMem::UpdateMem(unsigned int uiChnlGrp, unsigned int uiCol)
{
    unsigned int uiSrcFrom = m_arrChnlGrps[uiChnlGrp][0];
    unsigned int uiSrcTo = m_arrChnlGrps[uiChnlGrp][1];
	
    if (uiSrcFrom > uiSrcTo) {
        unsigned int tmp = uiSrcFrom;
		
        uiSrcFrom = uiSrcTo;
        uiSrcTo = tmp;
    }
	
    for (int n = 0; n < m_iChnlGrps; n++) {
        if (n == (int) uiChnlGrp)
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
        ReadGroup(n, false, uiCol);
    }
}

void
CSCDpin96FailCounterMem::TableToHw()
{
    for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) {
        WriteChnlsGrp(iGrp, true);
    }
}

void
CSCDpin96FailCounterMem::SetCellData(unsigned int uiRow, unsigned int uiCol,
									 unsigned int uiData, EDataState eDataState)
{
	switch(uiCol) {
	case A_Over:
	case B_Over:
		if (eDataState != DATA_INIT)
			m_wxMemGrid->SetCellTextColour(uiRow, uiCol, wxColour(0, 175, 0));
		
		m_pGridTable->SetValueAsLong(uiRow, uiCol, !!(uiData&0x10000));
		break;
	case A_Value:
	case B_Value:
		if (eDataState != DATA_INIT)
			m_wxMemGrid->SetCellTextColour(uiRow, uiCol,  wxColour(0, 128, 0));
		
		m_pGridTable->SetValueAsLong(uiRow, uiCol, uiData&0xFFFF);
		break;
	default:
		break;
	};
}
