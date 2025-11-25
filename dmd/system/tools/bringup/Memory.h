// Memory.h: interface for the CSCMemory class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MEMORY_H__4532C443_29E3_4320_BB57_7B3726B9BD5A__INCLUDED_)
#define AFX_MEMORY_H__4532C443_29E3_4320_BB57_7B3726B9BD5A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "BuCommon.h"
#include "wx/string.h"
#include "Grid.h"
#include <list>
#include "wx/defs.h"
using ngrid::wxGrid;

class CSCInstrument;
class CSCInstDpin96;

#include "ChanSelCombo.h"

class CSCMemory
{
  public:
    CSCMemory(CSCInstrument* pInst, int iSectInd);
    CSCMemory(CSCInstrument* pInst, int iSectInd, unsigned int uiRegAddrBeg, unsigned int uiRegAddrEnd);
    virtual ~
    CSCMemory();

  public:
    enum EDataState
    {
        DATA_INIT,
        DATA_CHANGED,
        DATA_DIFFER,
        DATA_DISABLED
    };

  public:
    virtual void
    InitMemGrid(wxGrid * pMemGrid);
    void
    SetCellIntData(unsigned int uiRow, unsigned int uiCol,
                   unsigned int uiData, CSCBuCommon::EDataRadix eDataRadix,
                   EDataState eDataState);
    void
    SetCellAttr(unsigned int uiRow, unsigned int uiCol, wxColor & clrText,
                wxColor & clrBack, bool bReadOnly);
    void
    SetCellAttr(unsigned int uiRow, unsigned int uiCol, wxColor & clrText,
                wxColor & clrBack);
    virtual void
    HwToTable();
    virtual void
    TableToHw();

    unsigned int
    ReadReg(int iRegInd, unsigned int uiOffset = 0);

  protected:
	CSCInstDpin96*  InstDpin96Prt(){return (CSCInstDpin96*) m_pInst;};

  protected:
	CSCInstrument * m_pInst;
    int
        m_iSectInd;
    wxGrid *
        m_wxMemGrid;
    int
        m_iRegAddrBeg;
    int
        m_iRegAddrEnd;
};

class CSCChnlMem : public CSCMemory
{
  public:
	CSCChnlMem(CSCInstrument * pInst, int iSectInd,
               const ChanRangeList * pChanRangeList);
    CSCChnlMem(CSCInstrument * pInst, int iSectInd,
               const ChanRangeList * pChanRangeList,
               unsigned int uiRegAddrBeg, unsigned int uiRegAddrEnd);
    virtual ~
    CSCChnlMem();

  public:
    void
    ChnlFromTo(int &iK, int &iNum, unsigned int &uiChnlFrom,
               unsigned int &uiChnlTo, int iChnlGrp);

    virtual void
    HwToTable();
    virtual void
    HwToChnlTable();

    virtual void
    StoreChnlReg();
    virtual void
    ReStoreChnlReg();

  protected:

    void
    ChnlRngLst2ChnlGrps(const ChanRangeList * pChanRangeList);

  protected:
    typedef unsigned int (*Arr2IntPtr)[2];

    Arr2IntPtr
        m_arrChnlGrps;
    int
        m_iChnlGrps;

    unsigned int
        m_ChnlRegData;
};

#endif // !defined(AFX_MEMORY_H__4532C443_29E3_4320_BB57_7B3726B9BD5A__INCLUDED_)
