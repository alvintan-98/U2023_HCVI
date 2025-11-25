// Parser.h: interface for the CSCParser class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PARSER_H__A4C9A376_8140_47D8_95EB_56049149F448__INCLUDED_)
#define AFX_PARSER_H__A4C9A376_8140_47D8_95EB_56049149F448__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef _MSC_VER
#pragma warning ( disable : 4786)
#endif

#include <string>
using
    std::string;

#include "Lexer.h"
#include "RegCommand.h"
#include "wx/string.h"

class
    CSCBuTester;
class
    CSCInstrument;
class
    CSCInstMessage;
class
    CSCSrciptBase;

class
    CSCParser
{
  public:
    enum EOperation
    {
        NOOP,
        BREAK,
    };


    enum eExitValue
    {
        PARSE_SUCCESS,
        PARSE_ERROR,
        PARSE_FATAL
    };
    bool
    Token();
    char *
    TokenStr()
    {
        return m_pLx->m_pchTokenBeg;
    };
    unsigned int
    TokenLine()
    {
        return m_pLx->m_dwTokenLine;
    };
    void
    ReadDataPos();

    CSCLexer::ELexicalToken TokenType() {
        return m_pLx->m_enTokenType;
    };
    void
    IdentifierType();
    void
    CalcNumber();
    bool
    IsNewLine()
    {
        return m_pLx->m_bNewLine;
    };
    void
    ResetNewLine()
    {
        m_pLx->m_bNewLine = false;
    };
    bool
    IsBlankLine()
    {
        return m_pLx->m_bBlankLine;
    };
    void
    ResetBlankLine()
    {
        m_pLx->m_bBlankLine = false;
    };

    int
    Parse(CSCSrciptBase ** pScripCmd, unsigned int &ulSrcBufOff,
          CSCRegCommand & rReg, string & strMessage, long lParseLine);

    void
    SetLexer(CSCLexer * pLexer)
    {
        m_pLx = pLexer;
    };

    bool
    ParseDscr();
    typedef
    bool(CSCParser::*CmdFuncType) (void);
    typedef
    bool(CSCParser::*EnableCmdFuncType) (bool);

    typedef struct _SInstCmds
    {
        const char *
            strCmd;
        CmdFuncType
            pCmdParse;
    } SInstCmds;

    typedef struct _SShortCmd
    {
        const char *
            strCmd;
        int
            iMinChars;
        CmdFuncType
            pCmdParse;
    } SShortCmd;

    typedef struct _SEnableCmd
    {
        const char *
            strCmd;
        int
            iMinChars;
        EnableCmdFuncType
            pCmdParse;
    } SEnableCmd;


  private:
    bool DscrRL();
    bool
    RepeatRL();

    bool
    DscrWL();
    

    bool DscrRdPlx();

	bool DscrWrPlx();

    bool
    SectionNameDscr();
    bool
    MaskDscr();

    bool
    DscrRead();
    bool
    RegRdDscr();
    bool
    VpinsRdDscr();
    bool
    ExpectDscr();


    bool
    DscrWrite();
    bool
    RegWrDscr();
    bool
    VpinsWrDscr();
    bool
    RepeatDscr();
    bool
    FuncListDscr();

    bool
    Break();

    bool
    Loop();
    bool
    EndLoop();
    bool
    Include();

    bool Instrument();
	bool CheckInstTypeName();

    bool
    Enable();
    bool
    Disable();
    bool
    EnableOption(bool bEnable);

    bool
    EnStopOnFail(bool bEn);
    bool
    EnBreak(bool bEn);
    bool
    EnRawAddrValid(bool bEn);
    bool
    EnDp96BurstRW(bool bEn);

    enum FuncType
    {
        UNKNOWN_FUNC,
        A_FUNC,
        D_FUNC
    };

    FuncType
    FuncDscr(FuncType eFuncType);
    bool
    FuncArgDscr(FuncType eFuncType);

//////////////////////////////////////////////////////////////////////////
// Send Message commands:

    // SM opcode operand
    bool
    SmSendMessage();

    // IT instrumenttype
    bool
    SmInstrumentType();

//??  // IR instrumentrevision
//??  bool SmInstrumentRevision();

    // SGRP signalgroup
    bool
    SmSignalGroup();

    // MOD modifier
    bool
    SmModifier();

//////////////////////////////////////////////////////////////////////////


    bool
    IsLxLocked()
    {
        return m_pLx->m_bBufferLocked;
    };
    void
    LxLock()
    {
        m_pLx->m_bBufferLocked = true;
    };
    void
    LxUnLock()
    {
        m_pLx->m_bBufferLocked = false;
    };

    bool
    IsTokenIdentifier()
    {
        return m_pLx->IsTokenIdentifier();
    };
    bool
    IsTokenVariable()
    {
        return (m_pLx->m_enTokenType & CSCLexer::ID_VARIABLE) ==
            CSCLexer::ID_VARIABLE;
    };
    bool
    IsTokenNumber()
    {
        return m_pLx->m_enTokenType == CSCLexer::TOKEN_NUMBER;
    };
    bool
    IsTokenUnsignedNumber()
    {
        return m_pLx->m_enNumberType == CSCLexer::UNSIGNED_NUMBER;
    };

// bool IsTokenDecNumber(){return m_pLx->m_enTokenType == CSCLexer::TOKEN_NUMBER && m_pLx->m_nBase_Format==DECIMAL_BASE;};
    bool
    IsTokenRealNumber()
    {
        return m_pLx->m_enNumberType == CSCLexer::REAL_NUMBER;
    };
    bool
    IsTokenString()
    {
        return m_pLx->m_enTokenType == CSCLexer::TOKEN_STRING;
    };

    bool
    IsTokenNoPrefHex();

    bool
    IsTokenOperator()
    {
        return m_pLx->m_enTokenType == CSCLexer::TOKEN_OPERATOR;
    };
	
    bool    InstFuncCall();
    bool    InstFuncArgs();

    int
    KeyWordCmpNoCase(const char *strToken, const char *strKeyword);
    bool
    ShortKeyWordCmp(const char *strToken, const char *strKeyword, int iMin);

    int
    TokenCmpNoCase(const char *strToken, const char *strKeyword);

    bool
    SysFuncCall();
    bool
    SysFuncArgs();

  public:
    void
    SetActiveInstrument(CSCInstrument * pActiveInst)
    {
        m_pActiveInst = pActiveInst;
    };
    void
    SetCharPos(long lCharPos)
    {
        m_pLx->SetCharPos(lCharPos);
    };

    void
    SetAttr(bool m_bNewThread,
            bool bHexPrefix,
            unsigned int uiRepeat, bool bStopOnFail, bool bBreak)
    {
        m_bNewThread = m_bNewThread;
        m_pLx->m_bHexPrefix = bHexPrefix;
        m_uiRepeat = uiRepeat;
        m_bStopOnFail = bStopOnFail;
        m_bBreak = bBreak;
    }

    unsigned int
    GetRepeat()
    {
        return m_uiRepeat;
    };

    void
    setStopOnFail(bool bStopOnFail)
    {
        m_bStopOnFail = bStopOnFail;
    };
    bool
    getStopOnFail()
    {
        return m_bStopOnFail;
    };

    void
    setBreak(bool bBreak)
    {
        m_bBreak = bBreak;
    };
    bool
    getBreak()
    {
        return m_bBreak;
    };

  public:
    CSCParser(CSCBuTester * pTester);
    virtual ~ CSCParser();

  private:
    void
    MessageType(int iMsgCode);
    void
    Message(int iMsgCode, const char *strMsg1);

    void
    ShowRepeatState(unsigned int uiRepeat);

  private:
    unsigned int
        m_nKeyToken;
    unsigned int
        m_uiNumber;
    double
        m_dDouble;

  private:
    CSCLexer * m_pLx;
//   CSCLexer m_Lx;

    string *
        m_pstrMessage;
    string
        m_strDocName;
    CSCRegCommand *
        m_pCmd;
    CSCInstrument *
        m_pActiveInst;
    int
        m_iRegIndex;
    char
        m_Message[2048];
    char
        m_msgType[1024];
    char
        m_msgNum[1024];

    int
        m_nErrors;
    int
        m_Warnings;
    long
        m_lParseLine;
    CSCBuTester *
        m_pTester;

    CSCInstMessage *
        m_InstMessage;

  private:
    int
        m_iSrciptFuncInd;
    UArgType
        m_arrFuncArgs[MAX_DPIN96_FUNC_ARGS];
    string
        strArgArr[MAX_DPIN96_FUNC_ARGS];

    int
        m_iDpin96SecInd;
    CSCSrciptBase **
        m_pScripCmd;

    unsigned int
        m_uiRepeat;
    bool
        m_bNewThread;

// Debugger user Options
    bool
        m_bStopOnFail;
    bool
        m_bBreak;
};

#endif // !defined(AFX_PARSER_H__A4C9A376_8140_47D8_95EB_56049149F448__INCLUDED_)
