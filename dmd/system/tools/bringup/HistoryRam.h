// HistoryRam.h: interface for the CSCHistoryRam class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_HISTORYRAM_H__9F12D25F_489E_4798_A8A3_52487E321925__INCLUDED_)
#define AFX_HISTORYRAM_H__9F12D25F_489E_4798_A8A3_52487E321925__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Memory.h"

class CSCHistoryRamGridTable;

//-------------------------------------------------------------------------------
//              CSCHistoryRam 
//-------------------------------------------------------------------------------

class CSCHistoryRam:public CSCChnlMem
{
  public:
    CSCHistoryRam(CSCInstDpin96 * pInstDpin96,
                  const ChanRangeList * pChanRangeList, int iSectInd,
                  int iBegAddr, int iEndAddr);
      virtual ~ CSCHistoryRam();

    virtual void InitMemGrid(wxGrid * pMemGrid);
    void WriteMem(int iRow, int iCol, bool bCellData = true);

    virtual void HwToTable();
    virtual void TableToHw();


  private:

    void ReadRow(int iRow);
    void ReadMemOffset(unsigned int &uiRdData, int iRow, int iCol);
    void ReadGroup(int iRow, unsigned int uiChnlGrp, bool bInit = false);
    void ReadPg(int iRow, int iCol);

    void WriteRow(int iRow);
    void WritePg(int iRow, int iCol, bool bCellData = true);
    void WriteMemOffset(int iRow, int iCol);
    void WriteChnlsGrp(int iRow, unsigned int uiChnlGrp, bool bTblToHw =
                       false);

    void UpdateMem(int iRow, unsigned int uiChnlGrp);


    void SetCellData(int iRow, int iCol, unsigned int uiData,
                     EDataState eDataState);

  private:
    enum EColumns
    {
        uRAM_Addr = 0,
        Arm,
        Trig,
        CycleCnt,
        L_0, L_1, L_2, L_3,
        Repeat, Match,
        C_Refresh,
        Fail_Reg,
        DDUT_Reg,
        Addr,
        LVM_Cycle,
        x_1, y_1, z_1,
        x_2, y_2, z_2,
        D_1, D_2,
        Stack_Addr,
        Pg_Cols,
    };

    unsigned int m_uiRows;
    CSCHistoryRamGridTable *m_pGridTable;

    static int *m_PgRegs[];

    // 0 - Text Colour, 1 - Background Colour
    static wxColour m_clrData[3][2];
};

#endif // !defined(AFX_HISTORYRAM_H__9F12D25F_489E_4798_A8A3_52487E321925__INCLUDED_)
