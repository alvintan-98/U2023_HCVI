// RegCommand.h: interface for the CSCRegCommand class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_REGCOMMAND_H__7F30E60B_360E_46D3_9F3C_91D5840D51A8__INCLUDED_)
#define AFX_REGCOMMAND_H__7F30E60B_360E_46D3_9F3C_91D5840D51A8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef _MSC_VER
#pragma warning ( disable : 4786)
#endif

#include <wx/string.h>

#include "keywords.h"
#include "BuCommon.h"
#include "wx/string.h"

class CSCInstDpin96;
class CSCDpin96Write;
class CSCDpin96Read;

//-------------------------------------------------------------------------------
//              CSCDpin96RegCmd 
//-------------------------------------------------------------------------------

class CSCDpin96RegCmd
{
  public:
    enum ECommand
    {
        READ_CMD,
        WRITE_CMD
    };

    enum EFunction
    {
        UNCHANGED = -1,
        INCREMENT = OPER_PLUS,
        DECREMENT = OPER_MINUS,
        ROTATE_LEFT = OPER_LEFT_SHIFT,
        ROTATE_RIGHT = OPER_RIGHT_SHIFT,
    };

    static EFunction m_arrInt2EFunction[5];

      CSCDpin96RegCmd();
      CSCDpin96RegCmd(ECommand eCmd, CSCInstDpin96 * pInstDpin96);
      virtual ~ CSCDpin96RegCmd();


    ECommand GetCommand() const
    {
        return m_eCmd;
    };
    void SetCommand(ECommand eCmd)
    {
        m_eCmd = eCmd;
    };

    int GetSectionIndex() const
    {
        return m_iSectInd;
    };
    void SetSectionIndex(int iSectInd)
    {
        m_iSectInd = iSectInd;
    };

    int GetRegIndex() const
    {
        return m_iRegIndex;
    };
    void SetRegIndex(int uiRegIndex)
    {
        m_iRegIndex = uiRegIndex;
    };

    unsigned int GetRegAddr() const
    {
        return m_uiRegAddr;
    };
    void SetRegAddr(unsigned int uiRegAddr)
    {
        m_uiRegAddr = uiRegAddr;
    };

    unsigned int GetOffset() const
    {
        return m_uiOffset;
    };
    void SetOffset(unsigned int uiOffset)
    {
        m_uiOffset = uiOffset;
    };

    unsigned int GetMask() const
    {
        return m_uiMask;
    };
    bool SetMask(unsigned int uiMask);

    CSCInstDpin96 *GetInstDpin96()
    {
        return m_pInstDpin96;
    };
    void SetInstDpin96(CSCInstDpin96 * pInstDpin96)
    {
        m_pInstDpin96 = pInstDpin96;
    };

    wxString GetRegLastData(int iSectInd, int iRegIndex,
                            unsigned int uiOffset, unsigned int iChannel,
                            CSCBuCommon::EDataRadix eRadix);

    unsigned int GetData() const
    {
        return m_uiData;
    };
    void SetData(unsigned int uiData)
    {
        m_uiData = uiData;
    };

    wxString GetLastRunData()
    {
        return m_sLastRunData;
    };
    void SetLastRunData(const char *pchLastRunData)
    {
        m_sLastRunData = pchLastRunData;
    };

    EFunction GetAddrFunc() const
    {
        return m_eAddrFunc;
    };
    void SetAddrFunc(EFunction eAddrFunc)
    {
        m_eAddrFunc = eAddrFunc;
    };

    unsigned int GetAddrFuncArg() const
    {
        return m_iAddrFuncArg;
    };
    void SetAddrFuncArg(unsigned int iAddrFuncArg)
    {
        m_iAddrFuncArg = iAddrFuncArg;
    };

    unsigned int GetRepeat()
    {
        return m_uiRepeat;
    };
    void SetRepeat(unsigned int uiRepeat)
    {
        m_uiRepeat = uiRepeat;
    };

    void Init();

    wxString GenerateScript(int &iValidRepCount);

    CSCDpin96Read *m_pDpin96Rd;
    CSCDpin96Write *m_pDpin96Wr;

  protected:
    CSCInstDpin96 * m_pInstDpin96;

    ECommand m_eCmd;
    int m_iSectInd;
    int m_iRegIndex;

    unsigned int m_uiRegAddr;
    unsigned int m_uiOffset;
    unsigned int m_uiMask;
    unsigned int m_uiData;
    wxString m_sLastRunData;

    unsigned int m_uiRepeat;
    EFunction m_eAddrFunc;
    unsigned int m_iAddrFuncArg;

};

//-------------------------------------------------------------------------------
//              CSCDpin96Read 
//-------------------------------------------------------------------------------

class CSCDpin96Read
{
    friend class CSCDpin96RegCmd;

  public:
      CSCDpin96Read();
      CSCDpin96Read(CSCBuCommon::EDataRadix iDefautRadix);
      virtual ~ CSCDpin96Read();


    enum ETestCondition
    {
        RANGE = 0x10,
        NOT_EQUAL = 0x80,

        DELTA = 0x0,
        MATCH = 0x1,
        NO_MATCH = NOT_EQUAL | 0x2,
        INSIDE = RANGE | 0x3,
        OUTSIDE = NOT_EQUAL | RANGE | 0x4,
        NONE = 0x5,
        PREVIOUS = 0x6
    };

    unsigned int GetChannel() const
    {
        return m_iChannel;
    };
    void SetChannel(unsigned int iChannel)
    {
        m_iChannel = iChannel;
    };

    CSCBuCommon::EDataRadix GetRadix()const
    {
        return m_eRadix;
    };
    void SetRadix(CSCBuCommon::EDataRadix eRadix)
    {
        m_eRadix = eRadix;
    };

    ETestCondition GetTestCmd() const
    {
        return m_eTestCmd;
    };
    void SetTestCmd(ETestCondition eTestCmd)
    {
        m_eTestCmd = eTestCmd;
    };

    wxString GetExpectMinStr() const
    {
        return m_strExpectMin;
    };
    void SetExpectMinStr(wxString strExpectMin)
    {
        m_strExpectMin = strExpectMin;
    };

    unsigned int GetExpectMin() const
    {
        return m_uiExpectMin;
    };
    void SetExpectMin(unsigned int uiExpectMin)
    {
        m_uiExpectMin = uiExpectMin;
    };

    wxString GetExpectMaxStr() const
    {
        return m_strExpectMax;
    };
    void SetExpectMaxStr(wxString strExpectMax)
    {
        m_strExpectMax = strExpectMax;
    };

    unsigned int GetExpectMax() const
    {
        return m_uiExpectMax;
    };
    void SetExpectMax(unsigned int uiExpectMax)
    {
        m_uiExpectMax = uiExpectMax;
    };

    CSCBuCommon::EExpect GetMeetExpect() {
        return m_eExpect;
    };
    void SetMeetExpect(CSCBuCommon::EExpect eExpect)
    {
        m_eExpect = eExpect;
    };
    void SetMeetExpect(bool bExpect)
    {
        m_eExpect = bExpect ?
            CSCBuCommon::MEET_EXPECT : CSCBuCommon::NOT_MEET_EXPECT;
    };

    void DefautRadix(CSCBuCommon::EDataRadix iDefautRadix)
    {
        m_eDefautRadix = iDefautRadix;
    };
    wxString GenerateScript(const char *pchRegName, const char *pchMask,
                            bool bChannel, CSCDpin96RegCmd * pCmd,
                            int &iValidRepCount);

    void Reset();

  private:
    unsigned int m_iChannel;

    CSCBuCommon::EDataRadix m_eRadix;
    ETestCondition m_eTestCmd;

    wxString m_strExpectMin;
    unsigned int m_uiExpectMin;
    wxString m_strExpectMax;
    unsigned int m_uiExpectMax;

    CSCBuCommon::EExpect m_eExpect;
    CSCBuCommon::EDataRadix m_eDefautRadix;
};

//-------------------------------------------------------------------------------
//              CSCDpin96Write 
//-------------------------------------------------------------------------------

class CSCDpin96Write
{
  public:
    CSCDpin96Write();
    CSCDpin96Write(CSCInstDpin96 * pInstDpin96);
    virtual ~ CSCDpin96Write();

  public:

    unsigned int GetChannelFrom() const
    {
        return m_iChannelFrom;
    };
    void SetChannelFrom(unsigned int iChannel)
    {
        m_iChannelFrom = iChannel;
    };

    unsigned int GetChannelTo() const
    {
        return m_iChannelTo;
    };
    void SetChannelTo(unsigned int iChannel)
    {
        m_iChannelTo = iChannel;
    };

    CSCDpin96RegCmd::EFunction GetDataFunc()const
    {
        return m_eDataFunc;
    };
    void SetDataFunc(CSCDpin96RegCmd::EFunction eDataFunc)
    {
        m_eDataFunc = eDataFunc;
    };

    unsigned int GetDataFuncArg() const
    {
        return m_iDataFuncArg;
    };
    void SetDataFuncArg(unsigned int iDataFuncArg)
    {
        m_iDataFuncArg = iDataFuncArg;
    };

    wxString GetStrData() const
    {
        return m_strData;
    };
    void SetStrData(wxString strData)
    {
        m_strData = strData;
    };

    void Reset();

    wxString GenerateScript(const char *pchRegName, const char *pchOffset,
                            const char *pchMask, bool bChannel,
                            CSCDpin96RegCmd * pCmd);


    typedef void (CSCDpin96Write::*SetFuncType) (CSCDpin96RegCmd::EFunction);
    typedef void (CSCDpin96Write::*SetFuncArgType) (unsigned int);


  private:
    wxString m_strData;
    unsigned int m_iChannelFrom;
    unsigned int m_iChannelTo;

// unsigned int m_uiRepeat;
// EFunction m_eAddrFunc;
// unsigned int m_iAddrFuncArg;
    CSCDpin96RegCmd::EFunction m_eDataFunc;
    unsigned int m_iDataFuncArg;
};

//-------------------------------------------------------------------------------
//              CSCRegCommand 
//-------------------------------------------------------------------------------

class CSCRegCommand
{
  public:
    enum ERdWrType
    {
        RL_WL,
        READ_WRITE,
		RD_WR_PLX
    };

    unsigned int m_uiRegData;
    long lPosFrom;
    long lPosTo;
    bool bChanged;

    ERdWrType m_eRdWrType;

    CSCDpin96RegCmd m_Dpin96RegCmd;

      CSCRegCommand();
     ~CSCRegCommand();
};
#endif // !defined(AFX_REGCOMMAND_H__7F30E60B_360E_46D3_9F3C_91D5840D51A8__INCLUDED_)
