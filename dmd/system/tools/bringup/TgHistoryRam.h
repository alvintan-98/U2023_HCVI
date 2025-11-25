// TgHistoryRam.h: interface for the CSCTgHistoryRam class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TGHISTORYRAM_H__9F382B95_2D11_446D_9931_F3CBA2BA686D__INCLUDED_)
#define AFX_TGHISTORYRAM_H__9F382B95_2D11_446D_9931_F3CBA2BA686D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Memory.h"
class CSCTgHistoryRamGridTable;

class CSCTgHistoryRam:public CSCMemory
{
  public:
    CSCTgHistoryRam(CSCInstDpin96 * pInstDpin96, int iSectInd, int iBegAddr,
                    int iEndAddr);
      virtual ~ CSCTgHistoryRam();

    virtual void InitMemGrid(wxGrid * pMemGrid);
    void WriteMem(int iRow, int iCol, bool bCellData = true);

    virtual void HwToTable();
    virtual void TableToHw();

    void RdBoard(bool bInit = false);

    enum EDataType
    {
        EXPECT,
        OBSERVED
    };

    void SetTblEdgeData(int iRow, int iEdge, unsigned int uiData,
                        EDataType eType);

    static int m_iEdges;
    static int m_iEdgeBits;
    static int m_iDataWidth;
    static int m_iFailOffset;
    static int m_iStrobOffset;



  private:
    unsigned int m_uiRows;
    CSCTgHistoryRamGridTable *m_pGridTable;

    unsigned int m_uiChnl;

};

#endif // !defined(AFX_TGHISTORYRAM_H__9F382B95_2D11_446D_9931_F3CBA2BA686D__INCLUDED_)
