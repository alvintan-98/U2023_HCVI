// Dram.h: interface for the CSCDram class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DRAM_H__A4A5D0DF_6C6F_4FC6_A136_401EFC688B19__INCLUDED_)
#define AFX_DRAM_H__A4A5D0DF_6C6F_4FC6_A136_401EFC688B19__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Memory.h"

class CSCDramGridTable;
class CSCDramRawGridTable;
class CSCDramFailCapGridTable;

//-------------------------------------------------------------------------------
//              CSCDram 
//-------------------------------------------------------------------------------

class CSCDram:public CSCChnlMem
{
  public:
    CSCDram(CSCInstDpin96 * pInstDpin96, const ChanRangeList * pChanRangeList,
            int iSectInd, int iBegAddr, int iEndAddr, int iDataWidth);
      virtual ~ CSCDram();

    virtual void InitMemGrid(wxGrid * pMemGrid);
    virtual void WriteMem(int iRow, int iCol, bool bCellData = true);

    virtual void HwToTable();
    virtual void TableToHw();


    enum EDataABC
    {
        DATA_A = 0,
        DATA_B = 1,
        DATA_C = 2
    };

    enum ECtrlCol
    {
        CLN_FSET = 0,
        CLN_TSET = 1,
        CLN_REPEAT = 2,
        CLN_ICS = 3,
        CLN_FC_START = 4,
        CLN_FC_END = 5,
        CLN_STIL_TAG = 6,
        CTRLS = 7
    };

    void ReadRow(unsigned int uiRow);

  private:
      virtual void CtrlMsbLsb(unsigned int uiCtrl, unsigned int &uiMsb,
                              unsigned int &uiLsb)
    {
        uiLsb = sm_arrCtrlStartBit[uiCtrl];
        uiMsb = sm_arrCtrlStartBit[uiCtrl + 1] - 1;
    };

  private:

    virtual void ReadMem(unsigned int *pRdData, unsigned int uiAddr);
    virtual void WriteInst(unsigned int uiAddr);

    void SetCellData(unsigned int uiRow, unsigned int uiCol,
                     EDataState eDataState);

    void ChnlToBit(int &iIntOff, int &iBitOff, int iChnl);

    void BitPos(int &iIntOff, int &iBitOff, int iChln, int iDataABC);

    unsigned int GetChnlDataBit(unsigned int *pAddrData, int chnl, int bit);
    unsigned int SetChnlDataBit(unsigned int *pAddrData, int chnl, int bit);

    void SetGrpData(unsigned int *pHwData, unsigned int uiRow,
                    unsigned int uiChnlGrp, int iWrBit = -1);

    void SetChnlBitData(int row, int iChnlGrp, int bit, int iBitData,
                        EDataState eDataState);

    void SetAddrChnlBitValue(unsigned int *pAddrData, int Chnl, int iBit,
                             long value);

    void WriteChnlsGrp(unsigned int *pWrData, unsigned int uiWrData, int iRow,
                       int iCol, bool bTblToHw = false);
    void UpdateMem(unsigned int *pNewData, unsigned int uiRow,
                   unsigned int uiChnlGrp, int iBit);

    virtual CSCDramGridTable *GridTable()
    {
        return (CSCDramGridTable *) m_wxMemGrid->GetTable();
    };


//#define DRAM_TEST
#if defined(__WXDEBUG__) && defined(DRAM_TEST)
    void test();
#endif

  public:
    virtual int CtrlBytes()
    {
        return m_iCtrlBytes;
    };
    virtual int CtrlCols()
    {
        return CTRLS;
    };
    virtual int ChnlDataBits()
    {
        return m_iChnlDataBits;
    };
    virtual int CtrlBits()
    {
        return m_iCtrlBits;
    };
    virtual int ChnlDataStartBit()
    {
        return 48;
    };

  public:
    static const int m_iAddrDataBits;
    static const int m_iCtrlBits;
    static const int m_iCtrlBytes;
    static const int m_iChnls;
    static const int m_iChnlDataBits;

  public:
    static unsigned int sm_arrCtrlStartBit[];

  protected:
    unsigned int m_uiRows;

  protected:
    unsigned int *m_pRdBuf;
    unsigned int *m_pWrBuf;
    int m_iDataWidth;
};


//-------------------------------------------------------------------------------
//              CSCDramRaw 
//-------------------------------------------------------------------------------

class CSCDramRaw:public CSCMemory
{

  public:
    CSCDramRaw(CSCInstDpin96 * pInstDpin96, int iSectInd,
               unsigned int uiRegAddrBeg, unsigned int uiRegAddrEnd,
               int iDataWidth);
      virtual ~ CSCDramRaw();

    virtual void InitMemGrid(wxGrid * pMemGrid);
    virtual void WriteMem(int iRow, int iCol, bool bCellData = true);

    virtual void HwToTable();
    virtual void TableToHw();

    virtual CSCDramRawGridTable *GridTable()
    {
        return (CSCDramRawGridTable *) m_wxMemGrid->GetTable();
    };

  protected:
    virtual void ReadMem(unsigned int *pRdData, unsigned int uiAddr);
    virtual void WriteInst(unsigned int *pWrData, unsigned int uiAddr);

    void ReadRow(unsigned int uiRow);
    void SetCellClr(int iRow, int iCol, EDataState eDataState);
    void SetRowClr(int iRow);

  protected:
    unsigned int m_uiRows;
    unsigned int *m_pBuf;
    int m_iDataWidth;
};

//-------------------------------------------------------------------------------
//              CSCDramRawFailCap 
//-------------------------------------------------------------------------------

class CSCDramRawFailCap:public CSCDramRaw
{

  public:
    CSCDramRawFailCap(CSCInstDpin96 * pInstDpin96, int iSectInd,
                      unsigned int uiRegAddrBeg, unsigned int uiRegAddrEnd,
                      int iDataWidth);
      virtual ~ CSCDramRawFailCap();

  protected:
      virtual void ReadMem(unsigned int *pRdData, unsigned int uiAddr);
    virtual void WriteInst(unsigned int *pWrData, unsigned int uiAddr);
};

//-------------------------------------------------------------------------------
//              CSCDramFailCap 
//-------------------------------------------------------------------------------

class CSCDramFailCap:public CSCChnlMem
{
  public:
    CSCDramFailCap(CSCInstDpin96 * pInstDpin96,
                   const ChanRangeList * pChanRangeList, int iSectInd,
                   int iBegAddr, int iEndAddr, int iDataWidth);
      virtual ~ CSCDramFailCap();

    enum ECtrlCol
    {
        CLN_STIL = 0,
        CTRLS = 1
    };
    virtual int CtrlBytes()
    {
        return sm_iCtrlBytes;
    };
    virtual int CtrlCols()
    {
        return CTRLS;
    };

    virtual void InitMemGrid(wxGrid * pMemGrid);
    virtual void WriteMem(int iRow, int iCol, bool bCellData = true);

    virtual void HwToTable();
    virtual void TableToHw();

    void ReadRow(unsigned int uiRow);
    void WriteRow(int iRow);
    virtual CSCDramFailCapGridTable *GridTable()
    {
        return (CSCDramFailCapGridTable *) m_wxMemGrid->GetTable();
    };


  private:
    virtual void CtrlMsbLsb(unsigned int uiCtrl, unsigned int &uiMsb,
                            unsigned int &uiLsb)
    {
        uiLsb = sm_arrCtrlStartBit[uiCtrl];
        uiMsb = sm_arrCtrlStartBit[uiCtrl + 1] - 1;
    };

  private:

    virtual void ReadMem(unsigned int *pRdData, unsigned int uiAddr);
    virtual void WriteInst(unsigned int uiAddr);

    void SetCellData(unsigned int uiRow, unsigned int uiCol,
                     EDataState eDataState);

    void BitPos(int &iIntOff, int &iBitOff, int iChln);

    unsigned int GetChnlDataBit(unsigned int *pAddrData, int chnl);
    unsigned int SetChnlDataBit(unsigned int *pAddrData, int chnl, int bit);

    void SetGrpData(unsigned int *pHwData, unsigned int uiRow,
                    unsigned int uiChnlGrp, int iWrBit = -1);

    void SetChnlBitData(int row, int iChnlGrp, int iBitData,
                        EDataState eDataState);

    void SetAddrChnlBitValue(unsigned int *pAddrData, int Chnl, long value);

    void WriteChnlsGrp(unsigned int *pWrData, unsigned int uiWrData, int iRow,
                       int iCol, bool bTblToHw = false);
    void UpdateMem(unsigned int *pNewData, unsigned int uiRow,
                   unsigned int uiChnlGrp);

  public:
    static unsigned int sm_arrCtrlStartBit[];
    static const int sm_iCtrlBytes;
    static const int sm_iCtrlBits;

    static const int sm_iChnlDataBits;

  private:
    unsigned int m_uiRows;

  protected:
    unsigned int *m_pRdBuf;
    unsigned int *m_pWrBuf;
    int m_iDataWidth;
};

class CSCDramCGridTable;

//-------------------------------------------------------------------------------
//              CSCDramC 
//-------------------------------------------------------------------------------

class CSCDramC:public CSCDram
{
  public:
    CSCDramC(CSCInstDpin96 * pInstDpin96,
             const ChanRangeList * pChanRangeList, int iSectInd, int iBegAddr,
             int iEndAddr);
      virtual ~ CSCDramC();

    virtual void HwToTable();
    virtual void TableToHw();


    virtual CSCDramGridTable *GridTable()
    {
        return (CSCDramGridTable *) m_wxMemGrid->GetTable();
    };

    virtual void WriteMem(int iRow, int iCol, bool bCellData = true);

    enum ECtrlCol
    {
        CLN_FSET = 0,           //D7:0
        CLN_TSET = 1,           //D15:8
        CLN_STIL = 2,           //D16:31
        CLN_OPERAND = 3,        //D32:63
        CLN_STORE_VECTOR = 4,   //D64
        CLN_SCOPE = 5,          //D65
        CLN_IGNORE_FAIL = 6,    //D66
        CLN_CYCLE_TYPE_ERROR = 7,       //D67
        CLN_CYCLE_TYPE_DATA = 8,        //D68
        CLN_FC_START = 9,       //D69
        CLN_FC_END = 10,        //D70
        CLN_ASSERT_SCAN_DATA = 11,      //D71
        CLN_OP_CODE,       //D75:72 || D76:72
        CTRLS
    };

    virtual int CtrlCols();

    virtual int CtrlBytes()
    {
        return sm_iCtrlBytes;
    };
    virtual int CtrlBits();

    virtual int ChnlDataStartBit()
    {
        return 80;
    };

  public:
    static unsigned int sm_arrCtrlStartBit_[];
    static unsigned int sm_arrCtrlStartBit_v[];
    static unsigned int sm_arrCtrlBits_[];
    static unsigned int sm_arrCtrlBits_v[];
    static const int sm_iCtrlBits_;
    static const int sm_iCtrlBits_v;

  private:
    virtual void CtrlMsbLsb(unsigned int uiCtrl, unsigned int &uiMsb,
                            unsigned int &uiLsb);

  private:
    static const int sm_iCtrlBytes;
   
  private:
   int m_firmwareLevel;  // CSCInstDpin96::teFirmwareLevel

};

//-------------------------------------------------------------------------------
//              CSCDramRawC 
//-------------------------------------------------------------------------------

class CSCDramRawC:public CSCDramRaw
{

  public:
    CSCDramRawC(CSCInstDpin96 * pInstDpin96, int iSectInd,
                unsigned int uiRegAddrBeg, unsigned int uiRegAddrEnd,
                int iDataWidth);
      virtual ~ CSCDramRawC();

    virtual void InitMemGrid(wxGrid * pMemGrid);

    virtual void WriteMem(int iRow, int iCol, bool bCellData = true);

    virtual void HwToTable();
    virtual void TableToHw();

 private:
   int m_firmwareLevel;  // CSCInstDpin96::teFirmwareLevel
};

//-------------------------------------------------------------------------------
//              CSCDramFailCapC
//-------------------------------------------------------------------------------

class CSCDramFailCapC:public CSCDramFailCap
{
  public:
    CSCDramFailCapC(CSCInstDpin96 * pInstDpin96,
                    const ChanRangeList * pChanRangeList, int iSectInd,
                    int iBegAddr, int iEndAddr);
      virtual ~ CSCDramFailCapC();

    enum ECtrlCol
    {
        CLN_STIL = 0,
        CLN_DUT_P_F = 1,
        CLN_DUT_DATA = 2,
        CLN_CYCLE = 3,
        CTRLS = 4
    };

    virtual int CtrlCols()
    {
        if(m_ContextMode == 1)
            return  CTRLS+1;
        else 
            return CTRLS;
    };
    virtual int CtrlBytes()
    {
        return sm_iCtrlBytes;
    };

    virtual void WriteMem(int iRow, int iCol, bool bCellData = true);

    virtual void HwToTable();
    virtual void TableToHw();

    virtual void CtrlMsbLsb(unsigned int uiCtrl, unsigned int &uiMsb,
                            unsigned int &uiLsb);  

    int GetContextMode(){ return m_ContextMode;};
    int FixContextMode();

  public:
    static unsigned int sm_arrCtrlStartBit_0[];
    static unsigned int sm_arrCtrlStartBit_1[];
    static unsigned int sm_arrCtrlStartBit_2[];
    static const int sm_iLastCtrlBit;
    int m_ContextMode;
    static const int sm_iCtrlBytes;
    static const int sm_iCtrlBits;
};

//-------------------------------------------------------------------------------
//              CSCDramRawFailCapC 
//-------------------------------------------------------------------------------

class CSCDramRawFailCapC:public CSCDramRawFailCap
{

  public:
    CSCDramRawFailCapC(CSCInstDpin96 * pInstDpin96, int iSectInd,
                       unsigned int uiRegAddrBeg, unsigned int uiRegAddrEnd,
                       int iDataWidth);
      virtual ~ CSCDramRawFailCapC();

    virtual void InitMemGrid(wxGrid * pMemGrid);

    virtual void WriteMem(int iRow, int iCol, bool bCellData = true);

    virtual void HwToTable();
    virtual void TableToHw();
};


#endif // !defined(AFX_DRAM_H__A4A5D0DF_6C6F_4FC6_A136_401EFC688B19__INCLUDED_)
