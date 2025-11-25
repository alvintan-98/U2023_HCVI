// ApgDcmMux.h: interface for the CSCApgDcmMuxDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(_APGDCMMUX_H_)
#define _APGDCMMUX_H_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Memory.h"
#include "ApgDcmMuxView.h"

class CSCCounterGroupToDcm : public CSCMemory
{
  public:
    CSCCounterGroupToDcm(CSCInstDpin96 * pInstDpin96, int iRegInd, int iSectInd);
    virtual ~CSCCounterGroupToDcm();

  public:

	void WriteMem(int iRow, int iCol);
	void InitMemGrid(wxGrid * pMemGrid);
	virtual void HwToTable();
	virtual void TableToHw();

  private:
	void ReadMem(int iRow, bool bInit = false);

	void SetCellData(unsigned int uiRow, unsigned int uiCol,
					 unsigned int uiData, EDataState eDataState);

  private:
	int m_iRegInd;
	CSCCounterGroupToDcmGridTable* m_pGridTable;
};

class CSCDcmMux : public CSCMemory
{
  public:
    CSCDcmMux(CSCInstDpin96 * pInstDpin96, int iDcmScramPsbEn, int iDcmScramRemapVal);
    virtual ~CSCDcmMux();

  public:

	void WriteMem(int iRow, int iCol);
	void InitMemGrid(wxGrid * pMemGrid);
	virtual void HwToTable();
	virtual void TableToHw();

  private:
	void ReadMem(int iRow, bool bInit = false);

	void SetCellData(unsigned int uiRow, unsigned int uiCol,
					 unsigned int uiData, EDataState eDataState);

  private:
	int m_iDcmScramPsbEn;
	int m_iDcmScramRemapVal;

	CSCDcmMuxGridTable* m_pGridTable;
};


#endif //_APGDCMMUX_H_


