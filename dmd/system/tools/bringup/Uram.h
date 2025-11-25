// Uram.h: interface for the CSCUram class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_URAM_H__E8007315_3FF3_4C17_B7FF_2E139CE05597__INCLUDED_)
#define AFX_URAM_H__E8007315_3FF3_4C17_B7FF_2E139CE05597__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Memory.h"

class CSCUramLvmGridTable;

class CSCUram:public CSCMemory
{
  public:
    CSCUram(CSCInstDpin96 * pInstDpin96, int iSectInd);
      virtual ~ CSCUram();

    unsigned int GetRegValue(int iRegInd, unsigned int uiOffset);
    void SetRegValue(int iRegInd, unsigned int uiOffset,
                     unsigned int iEnable);

};

class CSCUramBra:public CSCUram
{
  public:
    CSCUramBra(CSCInstDpin96 * pInstDpin96, int iSectInd,
               unsigned int uiOffset);
      virtual ~ CSCUramBra();

    void SetFlgReg(int iRegInd, int iEnable);
    int GetFlgReg(int iRegInd);

    void SetAddrOff(unsigned int uiOffset)
    {
        m_uiOffset = uiOffset;
    };

  private:
    unsigned int m_uiOffset;
};

class CSCUramLvm:public CSCUram
{
  public:
    CSCUramLvm(CSCInstDpin96 * pInstDpin96, int iSectInd,
               unsigned int iAddrBeg, unsigned int iAddrEnd);
      virtual ~ CSCUramLvm();
    void InitMemGrid(wxGrid * pMemGrid);

    void HwToTable();
    void TableToHw();

    void WriteMem(int iRow, int iCol);

    void ReadMemOffset(ULLONG & ullRdData, int iRow, int iCol);
    void ReadMemOffset(unsigned int &uiRdData, int iRow, int iCol);
    void WriteMemOffset(ULLONG ullWrData, int iRow, int iCol);
    void WriteMemOffset(unsigned int uiWrData, int iRow, int iCol);

    void Enable_PF_EN(int iRow);

  private:
    unsigned int m_iAddrBeg;
    unsigned int m_iAddrEnd;

    int m_iRows;
    const int m_iCols;
    CSCUramLvmGridTable *m_pGridTable;

    static int *m_ColRegs[];
};

#endif // !defined(AFX_URAM_H__E8007315_3FF3_4C17_B7FF_2E139CE05597__INCLUDED_)
