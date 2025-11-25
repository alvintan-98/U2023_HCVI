// Dpin96FailCounterMem.h: interface for the CSCDpin96FailCounterMem class.
//
//////////////////////////////////////////////////////////////////////

#ifndef DPIN96_FAIL_COUNTER_MEM
#define DPIN96_FAIL_COUNTER_MEM

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "string.h"
#include "Memory.h"
#include <wx/colour.h>

class CSCDpin96FailCounterDoc;
class CSCInstDpin96;
class CSCDpin96FailCounterGridTable;

//-------------------------------------------------------------------------------
//              CSCDpin96FailCounterMem 
//-------------------------------------------------------------------------------
class CSCDpin96FailCounterMem:public CSCChnlMem
{
public:
	
    CSCDpin96FailCounterMem(CSCInstrument * pInst, 
		const ChanRangeList * pChanRangeList, int iSectInd);
	virtual ~ CSCDpin96FailCounterMem();
    void WriteChnlsGrp(unsigned int uiChnlGrp, bool bTblToHw = false, unsigned int uiCol = ~0U);
	void WriteChnlsGrpA(unsigned int uiChnlGrp, bool bTblToHw = false, unsigned int uiCol = ~0U);
	void WriteChnlsGrpB(unsigned int uiChnlGrp, bool bTblToHw = false, unsigned int uiCol = ~0U);
	
    void InitMemGrid(wxGrid * pMemGrid);
	
private:
    void ReadGroup(unsigned int uiChnlGrp, bool bInit = false, unsigned int uiCol = ~0U);
	void ReadGroupA(unsigned int uiChnlGrp, bool bInit = false, unsigned int uiCol = ~0U);
	void ReadGroupB(unsigned int uiChnlGrp, bool bInit = false, unsigned int uiCol = ~0U);
    void UpdateMem(unsigned int uiChnlGrp, unsigned int uiCol = ~0U);
	
    virtual void HwToChnlTable();
    virtual void TableToHw();
	
    void SetCellData(unsigned int uiRow, unsigned int uiCol, unsigned int uiData,
		EDataState eDataState);
	
private:
    CSCDpin96FailCounterGridTable *m_pGridTable;
	
private:
	int m_iRegIndFailCntrA;
	int m_iRegIndFailCntrB;
};

#endif // DPIN96_FAIL_COUNTER_MEM
