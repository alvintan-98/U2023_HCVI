// Tester.h: interface for the CSCBuTester class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_TESTER_H__CD86949C_1F15_4622_9817_C17C1BBABD9D__INCLUDED_)
#define AFX_TESTER_H__CD86949C_1F15_4622_9817_C17C1BBABD9D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "BuCommon.h"
#include "wx/string.h"

#define OFFSET_SHIFT 2

#define MAX_INSTRUMENT     60
#define MAX_INST_INFO_CHAR 25

class CSCInstrument;
class CSCInstDpin96;
class CSCDpin96Read;
class CSCDpin96Write;
class CSCBringupFrame;

#ifdef STATUS_MAILBOX
class CSCStatusMailboxMonitor;
class CSCBoardStatusServer;
#endif //STATUS_MAILBOX

class CSCBuTester
{
  public:
    CSCBuTester(CSCBringupFrame * pMainFrame);
    virtual ~ CSCBuTester();

    int InitTester();
    char *InstInfoList()
    {
        return &m_InstInfoList[0][0];
    };
    int InstrumentCount();
    int InstDpin96Count();
    int InstDps16Count();
    int InstVIS16Count();
    int InstDIBUCount();

    CSCInstrument *GetSelectedInstrument();
    CSCInstrument *GetInstrument(int iInstIndex);

    bool GetBroadcast()
    {
        return m_bBroadcast;
    };
    void SetBroadcast(bool bBroadcast)
    {
        m_bBroadcast = bBroadcast;
    };


    void BurstRdDp96Reg(unsigned int *&puiBurstRd, CSCInstDpin96 * pInst,
                        int iSectInd, int iRegInd, unsigned int uiOffset,
                        unsigned int uiSize);
    void RdDp96Reg(unsigned int &uiRdData, CSCInstDpin96 * pInst,
                   int iSectInd, int iRegInd, unsigned int uiOffset,
                   unsigned int &uiPrevData, unsigned char ucVpin = 0xFF);
    bool RdDp96Addr(unsigned int &uiRdData, CSCInstDpin96 * pInst,
                    int iSectInd, unsigned int uiAddr,
                    unsigned int &uiPrevData, unsigned char ucVpin = 0xFF);

    bool ReadInst(unsigned int &uiRdData, CSCInstrument * pInst,
                  unsigned int uiAddr, unsigned int &uiPrevData);
    bool WriteInst(CSCInstrument * pInst, unsigned int uiAddr,
                   unsigned int uiOffset, unsigned int uiData);

    bool WrDp96Addr(unsigned int uiWrData, CSCInstDpin96 * pInst,
                    int iSectInd, unsigned int uiAddr, unsigned int mask,
                    unsigned char lsb, unsigned char bitfield,
                    unsigned char ucVpin = 0xFF);
    unsigned int WrDp96Reg(unsigned int uiWrData, CSCInstDpin96 * pInst,
                           int iSectInd, int iRegInd, unsigned int uiOffset =
                           0, unsigned char ucVpin = 0xFF);

    CSCInstrument *FindModuleSlotBoard(int iModule, int iSlot);

	CSCInstDpin96* FirstDpin96Inst();

  public:
    typedef bool(CSCBuTester::*FuncVoidType) (void);
    typedef bool(CSCBuTester::*FuncIntType) (const int);

    typedef struct _SSysFunc
    {
        int iFuncTypeInd;
        const char *strFunc;
        FuncVoidType pFuncPtr;
    } SSysFunc;

    static const int m_iSysFuncs;
    static SSysFunc m_arrSysFuncs[];
    static int FindSysFunc(const char *strFuncName);
    bool FuncCall(int iFuncInd, UArgType * parrFuncArgs);

    void usleep(unsigned int usec);
    wxString BoardInfo(int iBoardInd)
    {
        return m_InstInfoList[iBoardInd];
    };
    wxString BoardModuleSlot(int iBoardInd);

  private:
    CSCBringupFrame * m_pMainFrame;
    bool m_bBroadcast;
    char m_InstInfoList[MAX_INSTRUMENT + 1][MAX_INST_INFO_CHAR];
    CSCInstrument *m_Instruments[MAX_INSTRUMENT];

#if defined(DEVICE_DRIVER)
  public:

#ifdef STATUS_MAILBOX
 public:
    static void ShowStatusFlag(wxString & strStatusFlag);

//    static void *StatusCallback(unsigned int uiBoardIndex,
//                                unsigned int uiStatus,
//                                unsigned int uiSuppData);

    void InitStatusMailBox();

// void ChangeMailboxStatus();

  private:
    CSCStatusMailboxMonitor * m_pSmb;
    CSCBoardStatusServer **m_arrBoardStatusServer;
#endif //STATUS_MAILBOX

#endif
};

#endif // !defined(AFX_TESTER_H__CD86949C_1F15_4622_9817_C17C1BBABD9D__INCLUDED_)
