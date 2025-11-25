// ChannelMemory.h: interface for the CSCChannelMemory class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CHANNELMEMORY_H__E2BE6886_72B5_4574_A4B9_3A9C5297E1A4__INCLUDED_)
#define AFX_CHANNELMEMORY_H__E2BE6886_72B5_4574_A4B9_3A9C5297E1A4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "wx/string.h"
#include "Memory.h"

class CSCInstDpin96;
class CSCMemChnlRawGridTable;
class CSCRegChnlRawGridTable;

//-------------------------------------------------------------------------------
//              CSCChannelMemory 
//-------------------------------------------------------------------------------

class CSCChannelMemory:public CSCChnlMem
{
  public:

    CSCChannelMemory(CSCInstDpin96 * pInstDpin96, int iRegInd,
                     const ChanRangeList * pChanRangeList,
                     CSCBuCommon::EDataRadix eDataRadix, int iSectInd,
                     bool bBurstRW, unsigned int uiRegAddrBeg,
                     unsigned int uiRegAddrEnd);
      virtual ~ CSCChannelMemory();
    void WriteChnlsGrp(int iRow, unsigned int uiChnlGrp, bool bTblToHw =
                       false);

    void InitMemGrid(wxGrid * pMemGrid);

  private:
    void ReadGroup(int iRow, unsigned int uiChnlGrp, bool bInit = false);
    void UpdateMem(int iRow, unsigned int uiChnlGrp);

    void BurstReadGroup(unsigned int uiChnlGrp);

    virtual void HwToChnlTable();
    virtual void TableToHw();

    void SetCellData(unsigned int uiRow, unsigned int uiCol,
                     unsigned int uiData, EDataState eDataState);

  private:
    int m_iRegInd;
    bool m_bBurstRW;
      CSCBuCommon::EDataRadix m_eDataRadix;
    CSCMemChnlRawGridTable *m_pGridTable;
};

//-------------------------------------------------------------------------------
//              CSCChnlReg 
//-------------------------------------------------------------------------------
class CSCChnlReg:public CSCChnlMem
{
  public:

    CSCChnlReg(CSCInstrument * pInst, int iRegInd,
               const ChanRangeList * pChanRangeList, int iSectInd);
      virtual ~ CSCChnlReg();
    void WriteChnlsGrp(unsigned int uiChnlGrp, bool bTblToHw = false);

    void InitMemGrid(wxGrid * pMemGrid);

  private:
    void ReadGroup(unsigned int uiChnlGrp, bool bInit = false);
    void UpdateMem(unsigned int uiChnlGrp);

    virtual void HwToChnlTable();
    virtual void TableToHw();

    void SetCellData(unsigned int uiRow, unsigned int uiData,
                     EDataState eDataState);

  private:
    int m_iRegInd;
    CSCRegChnlRawGridTable *m_pGridTable;
};

#endif // !defined(AFX_CHANNELMEMORY_H__E2BE6886_72B5_4574_A4B9_3A9C5297E1A4__INCLUDED_)
