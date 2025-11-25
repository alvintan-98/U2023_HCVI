// Dpin96ScanData.h: interface for the CSCDpin96ScanData class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(DPIN96_SCAN_DATA_MEM)
#define DPIN96_SCAN_DATA_MEM

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Memory.h"
class CSCDpin96ScanDataGridTable;

//-------------------------------------------------------------------------------
//              CSCDpin96ScanData 
//-------------------------------------------------------------------------------

class CSCDpin96ScanData:public CSCMemory
{

  public:
    CSCDpin96ScanData(CSCInstDpin96 * pInstDpin96, int iSectInd,
               unsigned int uiRegAddrBeg, unsigned int uiRegAddrEnd,
               int iDataWidth = 7);
      virtual ~ CSCDpin96ScanData();

    virtual void InitMemGrid(wxGrid * pMemGrid);
    virtual void WriteMem(int iRow, int iCol, bool bCellData = true);

    virtual void HwToTable();
    virtual void TableToHw();

    virtual CSCDpin96ScanDataGridTable *GridTable()
    {
        return (CSCDpin96ScanDataGridTable *) m_wxMemGrid->GetTable();
    };

  protected:
    virtual void ReadMem(unsigned int *pRdData, unsigned int uiAddr);
    virtual void WriteInst(unsigned int *pWrData, unsigned int uiAddr);

    void ReadRow(unsigned int uiRow);
    void SetCellClr(int iRow, int iCol, wxColour clr);//EDataState eDataState);
    void SetRowClr(int iRow);

	void SetBufBit(int iBitNum, int iBitVal);

  protected:
    unsigned int m_uiRows;
    unsigned int *m_pBuf;
    int m_iDataWidth;
};

#endif //DPIN96_SCAN_DATA_MEM
