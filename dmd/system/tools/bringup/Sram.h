// Sram.h: interface for the CSCSram class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SRAM_H__CBB65C79_FA5D_4890_B4EF_1B1D26A6DF5E__INCLUDED_)
#define AFX_SRAM_H__CBB65C79_FA5D_4890_B4EF_1B1D26A6DF5E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Dram.h"
#include <wx/colour.h>

//-------------------------------------------------------------------------------
//              CSCSram 
//-------------------------------------------------------------------------------

class CSCSram:public CSCDram
{
  public:
    CSCSram(CSCInstDpin96 * pInstDpin96, const ChanRangeList * pChanRangeList,
            int iSectInd, int iSramInd, int iBegAddr, int iEndAddr,
            int iDataWidth);
      virtual ~ CSCSram();

    void ReadRow(unsigned int *pRdData, unsigned int uiRow);

  private:
      virtual void ReadMem(unsigned int *pRdData, unsigned int uiAddr);
    virtual void WriteInst(unsigned int uiAddr);


  private:
    int m_iSramInd;
};


//-------------------------------------------------------------------------------
//              CSCSramRaw 
//-------------------------------------------------------------------------------

class CSCSramRaw:public CSCDramRaw
{

  public:
    CSCSramRaw(CSCInstDpin96 * pInstDpin96, int iSectInd, int iSramInd,
               unsigned int uiRegAddrBeg, unsigned int uiRegAddrEnd);
      virtual ~ CSCSramRaw();

  protected:
      virtual void ReadMem(unsigned int *pRdData, unsigned int uiAddr);
    virtual void WriteInst(unsigned int *pWrData, unsigned int uiAddr);

  private:
    int m_iSramInd;


};
#endif // !defined(AFX_SRAM_H__CBB65C79_FA5D_4890_B4EF_1B1D26A6DF5E__INCLUDED_)
