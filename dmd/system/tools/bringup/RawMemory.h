// RawMemory.h: interface for the CSCRawMemory class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_RAWMEMORY_H__0B029E79_7B1B_4B5D_9D5A_9453BFDA8FA6__INCLUDED_)
#define AFX_RAWMEMORY_H__0B029E79_7B1B_4B5D_9D5A_9453BFDA8FA6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Memory.h"

class CSCMemRawGridTable;

class CSCRawMemory:public CSCMemory
{
  public:

    CSCRawMemory(CSCInstrument * pInst, int iRegInd, int iBegAddr,
                 int iEndAddr, int iSectInd, bool bBurstRW);
    virtual ~ CSCRawMemory();
    void WriteMem(int iRow, int iCol);
    void InitMemGrid(wxGrid * pMemGrid);
    virtual void HwToTable();
    virtual void TableToHw();

  private:
    void ReadMem(int iRow, bool bInit = false);
    void BurstReadMem();

    void SetCellData(unsigned int uiRow, unsigned int uiCol,
                     unsigned int uiData, EDataState eDataState);

  private:
    int m_iRegInd;
    bool m_bBurstRW;
    CSCMemRawGridTable *m_pGridTable;
};

#endif // !defined(AFX_RAWMEMORY_H__0B029E79_7B1B_4B5D_9D5A_9453BFDA8FA6__INCLUDED_)
