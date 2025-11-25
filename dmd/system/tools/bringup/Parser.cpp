// Parser.cpp: implementation of the CSCParser class.
//
//////////////////////////////////////////////////////////////////////
#include "wx/log.h"
#include <wx/statusbr.h>

#include "Parser.h"
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "Tester.h"
#include "messagedef.h"
#include "wx/string.h"
#include "InstDpin96.h"
#include "RegisterMap.h"
#include "Script.h"


using namespace std;

#define IsToken(x) (KeyWordCmpNoCase(TokenStr(),(x))==0)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


CSCParser::CSCParser(CSCBuTester * pTester):
m_pActiveInst(NULL),
m_iRegIndex(-1),
m_pTester(pTester), m_InstMessage(NULL), m_bStopOnFail(false), m_bBreak(false)
{
    m_InstMessage = new CSCInstMessage;
    memset(m_Message, 0, sizeof(m_Message));
}

CSCParser::~CSCParser()
{
    delete m_InstMessage;
}

bool
CSCParser::Token()
{
    //static char *pchTokenBeg=NULL; 

    if (IsLxLocked()) {
        LxUnLock();
        return true;
    } else {
        if (m_pLx->m_bNewLine)
            return false;

        if (!m_pLx->Scanner())
            return false;
    }

    if (IsTokenNumber()) {
        if (m_pLx->m_enNumberType == CSCLexer::ERROR_INT) {
            Message(FATAL_INVALID_NUMBER, TokenStr());
            throw FATAL_INVALID_NUMBER;
        }
        CalcNumber();
        m_pLx->m_uiDigitNum = 0;
        m_pLx->m_uiNumberPart = 0;
        m_pLx->SetBaseFormat();
    } else if (IsTokenIdentifier()) {
        IdentifierType();
    }

    return true;
}

void
CSCParser::CalcNumber()
{
    if (IsTokenRealNumber()) {
        m_dDouble = atof(TokenStr());
        return;
    }

    switch (m_pLx->m_nBase_Format) {
     case CSCLexer::BINARY_BASE:
         {
             m_uiNumber = 0;
             char *pSim = m_pLx->m_pchTokenBeg + 2;

             for (; *pSim; pSim++) {
                 if (*pSim != '_') {
                     m_uiNumber = m_uiNumber << 1;
                     m_uiNumber |= *pSim - '0';
                 }
             }
         }
         break;
     case CSCLexer::OCTAL_BASE:
         sscanf(TokenStr(), "%o", &m_uiNumber);
         break;
     case CSCLexer::DECIMAL_BASE:
     case CSCLexer::DEFAULT_BASE:
         sscanf(TokenStr(), "%u", &m_uiNumber);  //SPR 161389
         break;
     case CSCLexer::NO_PREFIX_HEX_BASE:
     case CSCLexer::HEXADECIMAL_BASE:
         sscanf(TokenStr(), "%x", &m_uiNumber);
         break;
    }
}

void
CSCParser::IdentifierType()
{
    m_nKeyToken = ~0U;
    unsigned int uiRegAddr = ~0U;
    int uiRegInd = -1;

    if (m_pActiveInst->
        RegAddrByName(m_iDpin96SecInd, TokenStr(), uiRegInd, uiRegAddr)) {
        m_pLx->m_enTokenType = CSCLexer::ID_VARIABLE;
        m_pCmd->m_Dpin96RegCmd.SetRegAddr(uiRegAddr);
        m_pCmd->m_Dpin96RegCmd.SetRegIndex(uiRegInd);
    }
    return;
}

int
CSCParser::Parse(CSCSrciptBase ** pScripCmd, unsigned int &ulSrcBufOff,
                 CSCRegCommand & rReg, string & strMessage, long lParseLine)
{
    int Ret = PARSE_SUCCESS;

    m_pstrMessage = &strMessage;
    m_strDocName = strMessage;
    m_pCmd = &rReg;
    m_lParseLine = lParseLine;

    m_pLx->m_bNewLine = false;

    m_nErrors = 0;
    m_Warnings = 0;
    m_Message[0] = 0;
    m_msgType[0] = 0;
    m_msgNum[0] = 0;
    m_iDpin96SecInd = -1;
    m_pScripCmd = pScripCmd;

    try {
        if (!ParseDscr()) {
            Ret = PARSE_ERROR;
        }
    }
    catch(int nFatalError)
    {
        switch (nFatalError) {
         case FATAL_INVALID_STRING_DEFINITION:
             Message(FATAL_INVALID_STRING_DEFINITION, "");
             break;
         case FATAL_END_OF_STRING_NOT_FOUND:
             Message(FATAL_END_OF_STRING_NOT_FOUND, "");
             break;
         case FATAL_INVALID_NUMBER_DEFINITION:
             Message(FATAL_INVALID_NUMBER_DEFINITION, "");
             break;
         case FATAL_INVALID_REAL_NUMBER_E_DEFINITION:
             Message(FATAL_INVALID_REAL_NUMBER_E_DEFINITION, "");
             break;
         case FATAL_INVALID_REAL_NUMBER_E_SIGN_DEFINITION:
             Message(FATAL_INVALID_REAL_NUMBER_E_SIGN_DEFINITION, "");
             break;
         default:
             break;
        }

        //nFatalError;
        Ret = PARSE_FATAL;
    }
    m_pstrMessage->assign(m_Message);
    ulSrcBufOff = m_pLx->m_dwCharPos;
    return Ret;
}

bool
CSCParser::Instrument()
{
    int iSt = 0;
    int iModule;
    int iSlot;

    char *strNum = NULL;
    char *endptr = NULL;

    char *pchMS = NULL;
	wxString strInstTpNm; 


    while (Token()) {
        if (iSt == 0) {
            if (!CheckInstTypeName()) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }
			strInstTpNm=TokenStr();
            iSt++;
        } else if (iSt == 1) {
            if (TokenStr()[0] != 'M' && TokenStr()[0] != 'm') {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }
            pchMS = TokenStr();

            strNum = &TokenStr()[1];
            endptr = strNum;

            if (!*endptr) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }

            iModule = strtoul(strNum, &endptr, 10);

            if (*endptr) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }
            iSt++;
        } else if (iSt == 2) {
            if (*TokenStr() != ':') {

                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }
            iSt++;
        } else if (iSt == 3) {
            if (TokenStr()[0] != 'S' && TokenStr()[0] != 's') {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }
            strNum = &TokenStr()[1];
            endptr = strNum;

            if (!*endptr) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }

            iSlot = strtoul(strNum, &endptr, 10);

            if (*endptr) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }

            CSCInstrument *pInst =
                m_pTester->FindModuleSlotBoard(iModule, iSlot);

            if (!pInst) {
                Message(ERR_UNDEFINED_BOARD, pchMS);
                return false;
            }

            if (TokenCmpNoCase(strInstTpNm.c_str(), pInst->InstrumentTypeName())!=0) {
                Message(ERR_INSTRUMENT_DO_NOT_MATCH, strInstTpNm.c_str());
                return false;
            }

            m_pActiveInst = pInst;
            return true;
        }
    }

    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::EnableOption(bool bEnable)
{
    static _SEnableCmd ShortCmds[] = {
        {"stop", sizeof("stop") - 1, &CSCParser::EnStopOnFail}
        ,
        {"break", sizeof("break") - 1, &CSCParser::EnBreak}
        ,
        {"address", sizeof("addr") - 1, &CSCParser::EnRawAddrValid}
        ,
        {"burst", sizeof("burst") - 1, &CSCParser::EnDp96BurstRW}
        ,
        {"", 0, NULL}
    };

    bool ret = false;

    if (Token()) {
        int i;

        for (i = 0; ShortCmds[i].strCmd[0]; i++) {
            if (ShortKeyWordCmp
                (TokenStr(), ShortCmds[i].strCmd, ShortCmds[i].iMinChars)) {
                ret = (this->*ShortCmds[i].pCmdParse) (bEnable);
                break;
            }
        }
    } else
        Message(ERR_INCOMPLETE_COMMAND, "");
    return ret;
}


bool
CSCParser::Enable()
{
    return EnableOption(true);
}

bool
CSCParser::Disable()
{
    return EnableOption(false);
}

bool
CSCParser::EnStopOnFail(bool bEn)
{
    if (Token()) {
        if (IsToken("fail")) {
            m_bStopOnFail = bEn;
            return true;
        }
        Message(ERR_UNEXPECTED_TOKEN, TokenStr());
    } else
        Message(ERR_INCOMPLETE_COMMAND, "");

    return false;
}

bool
CSCParser::EnBreak(bool bEn)
{
    m_bBreak = bEn;
    return true;
}

bool
CSCParser::ParseDscr()
{
    static SInstCmds CommonRW[] = {
        {"rl", &CSCParser::DscrRL},
        {"wl", &CSCParser::DscrWL},

	{"rdplx", &CSCParser::DscrRdPlx},
	{"wrplx", &CSCParser::DscrWrPlx},

        {"sm", &CSCParser::SmSendMessage},
        {"it", &CSCParser::SmInstrumentType},
        {"sgrp", &CSCParser::SmSignalGroup},
        {"mod", &CSCParser::SmModifier},

        {"break", &CSCParser::Break},
        {"loop", &CSCParser::Loop},
        {"endloop", &CSCParser::EndLoop},
        {"include", &CSCParser::Include},

        {"", NULL}
    };

    static SInstCmds Dpin96Cmds[] = {
        {"read", &CSCParser::DscrRead},
        {"write", &CSCParser::DscrWrite},
        {"", NULL}
    };


    static SShortCmd ShortCmds[] = {
        {"instrument", sizeof("inst") - 1, &CSCParser::Instrument}
        ,
        {"enable", sizeof("en") - 1, &CSCParser::Enable}
        ,
        {"disable", sizeof("dis") - 1, &CSCParser::Disable}
        ,
        {"", 0, NULL}
    };

    bool bDp96 = wxGetApp().GetBuMode() != CSCBringupApp::BU_LIGHT
        && m_pActiveInst->InstrumentType()==CSCBuCommon::IT_DPin96;

    bool ret = false;
    bool bCommand = false;
    bool bKeyword = false;
    int i;

    while (Token()) {
        LxUnLock();

        if (!bCommand) {
            if (bDp96) {
                for (i = 0; Dpin96Cmds[i].strCmd[0]; i++) {
                    if (KeyWordCmpNoCase(TokenStr(), Dpin96Cmds[i].strCmd) ==
                        0) {
                        bKeyword = true;
                        ret = (this->*Dpin96Cmds[i].pCmdParse) ();
                        break;
                    }
                }
            }

            if (!bKeyword) {
                for (i = 0; CommonRW[i].strCmd[0]; i++) {
                    if (KeyWordCmpNoCase(TokenStr(), CommonRW[i].strCmd) == 0) {
                        bKeyword = true;
                        ret = (this->*CommonRW[i].pCmdParse) ();
                        break;
                    }
                }
            }

            if (!bKeyword) {
                m_iSrciptFuncInd = m_pTester->FindSysFunc(TokenStr());
                if (m_iSrciptFuncInd != -1) {
                    if (!SysFuncCall())
                        return false;

                    bKeyword = true;
                    ret =
                        m_pTester->FuncCall(m_iSrciptFuncInd,
                                            &m_arrFuncArgs[0]);
                } else {
                    m_iSrciptFuncInd = m_pActiveInst->FindInstSrciptFunc(TokenStr());
                    if (m_iSrciptFuncInd != -1) {
                        if (!InstFuncCall())
                            return false;

                        bKeyword = true;
                        ret = m_pActiveInst->ScriptFuncCall(m_iSrciptFuncInd, &m_arrFuncArgs[0]);
                    }
				}
            }

            if (!bKeyword) {
                for (i = 0; ShortCmds[i].strCmd[0]; i++) {
                    if (ShortKeyWordCmp
                        (TokenStr(), ShortCmds[i].strCmd,
                         ShortCmds[i].iMinChars)) {
                        bKeyword = true;
                        ret = (this->*ShortCmds[i].pCmdParse) ();
                        break;
                    }
                }

            }

            if (!bKeyword) {
                Message(ERR_UNDEFINED_COMMAND, TokenStr());
                return false;
            }
        } else {
            Message(ERR_UNEXPECTED_TOKEN, TokenStr());
            return false;
        }

        if (!ret) {
            return ret;
        }
        bCommand = true;

        if (m_pLx->m_bNewLine)
            return true;
    }
    return true;
}

bool
CSCParser::DscrRead()
{
    static SInstCmds Dpin96Read[] = {
        { "mask", &CSCParser::MaskDscr},
        { "vpins", &CSCParser::VpinsRdDscr},
        { "expect", &CSCParser::ExpectDscr}
    };
    bool bCmdArgs[3] = { 0 };
    int i = 0;
    bool bRadix = false;
    unsigned int uiRegInd = ~0U;

    m_pCmd->m_uiRegData = 0;
    m_pCmd->m_eRdWrType = CSCRegCommand::READ_WRITE;
    CSCDpin96RegCmd *pDpin96RegCmd = &m_pCmd->m_Dpin96RegCmd;

    pDpin96RegCmd->SetInstDpin96((CSCInstDpin96 *) m_pActiveInst);
    pDpin96RegCmd->SetCommand(CSCDpin96RegCmd::READ_CMD);


    int iSt = 0;

    while (Token()) {
        if (iSt == 0) {
            LxLock();
            if (!SectionNameDscr())
                return false;
            iSt++;
            continue;
        } else if (iSt == 1) {
            LxLock();
            if (!RegRdDscr())
                return false;
            m_iDpin96SecInd = -1;
            iSt++;
            uiRegInd = pDpin96RegCmd->GetRegIndex();
            continue;
        } else {
            if (!bRadix) {
                for (i = 0; i < 5; i++) {
                    if (IsToken(CSCBuCommon::arrRadix[i])) {
                        pDpin96RegCmd->m_pDpin96Rd->
                            SetRadix((CSCBuCommon::EDataRadix) i);
                        bRadix = true;
                        iSt++;
                        break;
                    }
                }
                if (bRadix)
                    continue;
            }

            for (i = 0; i < 3; i++) {
                if (!bCmdArgs[i] && IsToken(Dpin96Read[i].strCmd)) {
                    if (i == 0) {
                        if (uiRegInd != ~0U
                            && ((CSCInstDpin96 *) m_pActiveInst)->
                            RegBitfield(uiRegInd)) {
                            Message(ERR_UNEXPECTED_MASK, TokenStr());
                            return false;
                        }
                    } else if (i == 1) {
                        if (uiRegInd == ~0U) {
                            Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                            return false;
                        } else if (!((CSCInstDpin96 *) m_pActiveInst)->
                                   RegChannel(uiRegInd)) {
                            Message(ERR_NOT_CHANNEL_REG,
                                    ((CSCInstDpin96 *) m_pActiveInst)->
                                    RegName(uiRegInd));
                            return false;
                        }
                    }
                    if (!(this->*Dpin96Read[i].pCmdParse) ()) {
                        return false;
                    }
                    bCmdArgs[i] = true;
                    iSt++;
                    break;
                }
            }
            if (i < 3) {
                continue;
            }
        }
        LxLock();
        break;
    }
    if (iSt == 1) {
        Message(ERR_INCOMPLETE_COMMAND, "");
        return false;
    }
    if (iSt > 1) {
        if (uiRegInd != ~0U && !bCmdArgs[1]
            && ((CSCInstDpin96 *) m_pActiveInst)->RegChannel(uiRegInd)) {
            Message(ERR_UNDEFINED_VPINS, "");
            return false;
        }
        if (!((CSCInstDpin96 *) m_pActiveInst)->ScriptRead(pDpin96RegCmd)) {
            Message(ERR_INCORRECT_ADDR, "");
            return false;
        }
        return true;
    }
    return false;
}

bool
CSCParser::RegRdDscr()
{
    int iSt = 0;

    m_pCmd->m_uiRegData = 0;

    while (Token()) {
        if (iSt == 0) {
            if (IsTokenNumber()) {
                m_pCmd->m_Dpin96RegCmd.SetRegAddr(m_uiNumber);
            } else if (!IsTokenVariable()) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            } else {
                if (CSCRegisterMap::
                    RegWrOnly(m_pCmd->m_Dpin96RegCmd.GetRegIndex())) {
                    Message(ERR_WRITE_ONLY_REG, TokenStr());
                    return false;
                }
            }
            ReadDataPos();
            iSt++;
        } else {
            if (iSt == 1 && IsTokenOperator()
                && m_pLx->OperatorNum() == OPER_PLUS) {
                iSt++;
                continue;
            } else if (iSt == 2 && IsTokenNumber()) {
                unsigned int size =
                    m_pActiveInst->GetRegSize(m_pCmd->m_Dpin96RegCmd.
                                              GetRegIndex());
                if (m_uiNumber < size) {
                    m_pCmd->m_Dpin96RegCmd.SetOffset(m_uiNumber);
                    ReadDataPos();
                    iSt++;
                    continue;
                }
                Message(ERR_INVALID_OFFSET, TokenStr());
                return false;
            } else if (iSt & 1) {
                if (IsToken("=")) {
                    iSt = 4;
                    continue;
                } else {
                    LxLock();
                    break;
                }
            } else if (iSt == 4 && IsTokenNumber()) {
                m_pCmd->m_Dpin96RegCmd.SetLastRunData(TokenStr());
                m_pCmd->m_Dpin96RegCmd.SetData(m_uiNumber);
                ReadDataPos();
                return true;
            }

            Message(ERR_UNEXPECTED_TOKEN, TokenStr());
            return false;
        }
    }

    if (iSt & 1) {
        m_pCmd->lPosFrom = m_pCmd->lPosTo;
        return true;
    }

    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::DscrRL()
{
    int iSt = 0;

    m_pCmd->m_uiRegData = 0;
    m_pCmd->m_eRdWrType = CSCRegCommand::RL_WL;


    while (Token()) {
        if (iSt == 0) {
            if (!IsTokenNoPrefHex()) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }
            m_pCmd->m_Dpin96RegCmd.SetRegAddr(m_uiNumber);
            ReadDataPos();
            iSt++;
        } else {
            if (iSt == 1) {
                if (IsTokenOperator()) {
                    if (m_pLx->OperatorNum() == OPER_PLUS) {
                        iSt++;
                        continue;
                    }
                    Message(ERR_UNEXPECTED_OPERATOR, TokenStr());
                    return false;
                }
            }
            if (iSt >= 1) {
                if (IsTokenNoPrefHex()) {
                    // address offset
                    if (iSt == 2) {
                        //unsigned int size = m_pActiveInst->GetRegSize(m_pCmd->m_Dpin96RegCmd.GetRegIndex()); 
                        //if(m_uiNumber < size)
                        //{
                        m_pCmd->m_Dpin96RegCmd.SetOffset(m_uiNumber);
                        ReadDataPos();
                        iSt++;
                        continue;
                        //}
                        //Message(ERR_INVALID_OFFSET, TokenStr());
                        //return false;
                    }
                    // data
                    else {
                        m_pCmd->m_Dpin96RegCmd.SetLastRunData(TokenStr());
                        m_pCmd->m_Dpin96RegCmd.SetData(m_uiNumber);
                        if (!RepeatRL()) {
                            Message(ERR_INCORRECT_ADDR, "");
                            return false;
                        }
                        ReadDataPos();
                        return true;
                    }
                } else if (iSt == 2) {
                    Message(ERR_INVALID_OFFSET, TokenStr());
                    return false;
                } else if (iSt == 1) {
                    Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                    return false;
                }
                ReadDataPos();
                return true;
            }
        }
    }
    if (iSt & 1) {
        if (!RepeatRL()) {
            Message(ERR_INCORRECT_ADDR, "");
            return false;
        }
        m_pCmd->lPosFrom = m_pCmd->lPosTo;
        return true;
    }

    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::RepeatRL()
{
    if (m_uiRepeat) {
        for (unsigned int i = 0; i < m_uiRepeat; i++) {
            if (!m_pActiveInst->ScriptRL(m_pCmd))
                return false;

            ShowRepeatState(i);
        }
    } else {
        if (!m_pActiveInst->ScriptRL(m_pCmd))
            return false;
    }
    return true;
}

void
CSCParser::ReadDataPos()
{
    if (m_pCmd->lPosFrom == (long) -1) {
        m_pCmd->lPosFrom = m_pLx->m_pchTokenBeg - m_pLx->m_pbuf;
        m_pCmd->lPosTo = m_pLx->m_pchTokenEnd - m_pLx->m_pbuf;
    } else {
        m_pCmd->lPosFrom = m_pCmd->lPosTo;
        m_pCmd->lPosTo = m_pLx->m_pchTokenEnd - m_pLx->m_pbuf;
    }
}


bool
CSCParser::MaskDscr()
{
    int iSt = 0;

    while (Token()) {
        if (iSt == 0) {
            if (IsToken("=")) {
                iSt++;
                continue;
            }
        } else if (iSt) {
            if (IsTokenNumber()) {
                if (m_pCmd->m_Dpin96RegCmd.SetMask(m_uiNumber)) {
                    return true;
                }
                Message(ERR_INVALID_MASK, TokenStr());
                return false;
            }
        }
        Message(ERR_UNEXPECTED_TOKEN, TokenStr());
        return false;
    }
    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}


bool
CSCParser::VpinsRdDscr()
{
    int iSt = 0;

    while (Token()) {
        if (iSt == 0) {
            if (IsToken("=")) {
                iSt++;
                continue;
            }
        } else if (iSt) {
            if (IsTokenNumber()) {
                int iChnlFrom, iChnlTo;

                CSCInstDpin96::ChipIdChnlRange(m_pCmd->m_Dpin96RegCmd.
                                               GetSectionIndex(), iChnlFrom,
                                               iChnlTo);
                if (iChnlFrom <= (int) m_uiNumber && (int) m_uiNumber <= iChnlTo)       //bs
                {
                    m_pCmd->m_Dpin96RegCmd.m_pDpin96Rd->
                        SetChannel(m_uiNumber);
                    return true;
                }
                Message(ERR_EXCEED_VPIN_MAX, TokenStr());
                return false;
            }
        }
        Message(ERR_UNEXPECTED_TOKEN, TokenStr());
        return false;
    }
    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::ExpectDscr()
{
    int iSt = 0;

    while (Token()) {
        if (iSt == 0) {
            if (IsToken("=")) {
                m_pCmd->m_Dpin96RegCmd.m_pDpin96Rd->
                    SetTestCmd(CSCDpin96Read::MATCH);
                iSt++;
                continue;
            }
            if (IsToken("!=")) {
                m_pCmd->m_Dpin96RegCmd.m_pDpin96Rd->
                    SetTestCmd(CSCDpin96Read::NO_MATCH);
                iSt++;
                continue;
            }
        } else if (iSt == 1) {
            if (IsToken("delta")) {
                m_pCmd->m_Dpin96RegCmd.m_pDpin96Rd->
                    SetTestCmd(CSCDpin96Read::DELTA);
                return true;
            }
            if (IsToken("none")) {
                m_pCmd->m_Dpin96RegCmd.m_pDpin96Rd->
                    SetTestCmd(CSCDpin96Read::NONE);
                return true;
            }
#if defined(COLOR_PREVIOUS_MODE)
            if (IsToken("previous")) {
                m_pCmd->m_Dpin96RegCmd.m_pDpin96Rd->
                    SetTestCmd(CSCDpin96Read::PREVIOUS);
                return true;
            }
#endif

            if (IsTokenNumber()) {
                m_pCmd->m_Dpin96RegCmd.m_pDpin96Rd->SetExpectMax(m_uiNumber);
                return true;
            } else if (IsToken("[")) {
                iSt++;
                continue;
            }
        } else if (iSt == 2 && IsTokenNumber()) {
            m_pCmd->m_Dpin96RegCmd.m_pDpin96Rd->SetExpectMin(m_uiNumber);
            iSt++;
            continue;
        } else if (iSt == 3 && IsToken(",")) {
            iSt++;
            continue;
        } else if (iSt == 4 && IsTokenNumber()) {
            m_pCmd->m_Dpin96RegCmd.m_pDpin96Rd->SetExpectMax(m_uiNumber);
            iSt++;
            continue;
        } else if (iSt == 5 && IsToken("]")) {
            m_pCmd->m_Dpin96RegCmd.m_pDpin96Rd->SetTestCmd(m_pCmd->
                                                           m_Dpin96RegCmd.
                                                           m_pDpin96Rd->
                                                           GetTestCmd() ==
                                                           CSCDpin96Read::
                                                           MATCH ?
                                                           CSCDpin96Read::
                                                           INSIDE :
                                                           CSCDpin96Read::
                                                           OUTSIDE);
            return true;
        }
        Message(ERR_UNEXPECTED_TOKEN, TokenStr());
        return false;
    }
    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::DscrWrite()
{
    static const int iWrArgs = 4;

    static SInstCmds Dpin96Wr[iWrArgs] = {
        { "mask", &CSCParser::MaskDscr},
        { "vpins", &CSCParser::VpinsWrDscr},
        { "repeat", &CSCParser::RepeatDscr},
        { "func", &CSCParser::FuncListDscr}
    };
    bool bCmdArgs[iWrArgs] = { 0 };
    int i = 0;
    int iSt = 0;
    unsigned int uiRegInd = ~0U;

    m_pCmd->m_eRdWrType = CSCRegCommand::READ_WRITE;
    CSCDpin96RegCmd *pDpin96RegCmd = &m_pCmd->m_Dpin96RegCmd;

    pDpin96RegCmd->SetInstDpin96((CSCInstDpin96 *) m_pActiveInst);
    pDpin96RegCmd->SetCommand(CSCDpin96RegCmd::WRITE_CMD);

    while (Token()) {
        if (iSt == 0) {
            LxLock();
            if (!SectionNameDscr())
                return false;
            iSt++;
            continue;
        } else if (iSt == 1) {
            LxLock();
            if (!RegWrDscr())
                return false;
            m_iDpin96SecInd = -1;
            iSt++;
            uiRegInd = m_pCmd->m_Dpin96RegCmd.GetRegIndex();
            continue;
        } else {
            for (i = 0; i < iWrArgs; i++) {
                if (!bCmdArgs[i] && IsToken(Dpin96Wr[i].strCmd)) {
                    if (i == 0) {
                        if (uiRegInd != ~0U
                            && ((CSCInstDpin96 *) m_pActiveInst)->
                            RegBitfield(uiRegInd)) {
                            Message(ERR_UNEXPECTED_MASK, TokenStr());
                            return false;
                        }
                    } else if (i == 1) {
                        if (uiRegInd == ~0U) {
                            Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                            return false;
                        } else if (!((CSCInstDpin96 *) m_pActiveInst)->
                                   RegChannel(uiRegInd)) {
                            Message(ERR_NOT_CHANNEL_REG,
                                    ((CSCInstDpin96 *) m_pActiveInst)->
                                    RegName(uiRegInd));
                            return false;
                        }
                    }

                    if (!(this->*Dpin96Wr[i].pCmdParse) ()) {
                        return false;
                    }
                    bCmdArgs[i] = true;
                    iSt++;
                    break;
                }
            }
            if (i < iWrArgs) {
                continue;
            }
        }
        LxLock();
        break;
    }
    if (iSt == 1) {
        Message(ERR_INCOMPLETE_COMMAND, "");
        return false;
    }
    if (iSt > 1) {
        if (uiRegInd != ~0U && !bCmdArgs[1]
            && ((CSCInstDpin96 *) m_pActiveInst)->RegChannel(uiRegInd)) {
            Message(ERR_UNDEFINED_VPINS, "");
            return false;
        }

        if (!((CSCInstDpin96 *) m_pActiveInst)->ScriptWrite(pDpin96RegCmd)) {
            Message(ERR_INCORRECT_ADDR, "");
            return false;
        }
        return true;
    }
    return false;
}

bool
CSCParser::DscrWL()
{
    int iSt = 0;

    m_pCmd->m_eRdWrType = CSCRegCommand::RL_WL;

    while (Token()) {
        if (iSt == 0) {
            if (!IsTokenNoPrefHex()) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }
            m_pCmd->m_Dpin96RegCmd.SetRegAddr(m_uiNumber);
            iSt++;
        } else {
            if (iSt == 1) {
                if (IsTokenOperator()) {
                    if (m_pLx->OperatorNum() == OPER_PLUS) {
                        iSt++;
                        continue;
                    }
                    Message(ERR_UNEXPECTED_OPERATOR, TokenStr());
                    return false;
                }
            }

            if (iSt >= 1) {
                if (IsTokenNoPrefHex()) {
                    // address offset
                    if (iSt == 2) {
                        //unsigned int size = m_pActiveInst->GetRegSize(m_pCmd->m_Dpin96RegCmd.GetRegIndex()); 
                        //if(m_uiNumber < size)
                        //{
                        m_pCmd->m_Dpin96RegCmd.SetOffset(m_uiNumber);
                        iSt++;
                        continue;
                        //}
                        //Message(ERR_INVALID_OFFSET, TokenStr());
                        //return false;
                    }
                    // data
                    else {
                        m_pCmd->m_uiRegData = m_uiNumber;
                        if (!m_pTester->
                            WriteInst(m_pActiveInst,
                                      m_pCmd->m_Dpin96RegCmd.GetRegAddr(),
                                      m_pCmd->m_Dpin96RegCmd.GetOffset(),
                                      m_pCmd->m_uiRegData)) {
                            Message(ERR_INCORRECT_ADDR, "");
                            return false;
                        }
                        m_pCmd->bChanged = false;
                        m_pCmd->lPosTo = 0;
                        return true;
                    }
                } else {
                    Message(iSt == 2 ? ERR_INVALID_OFFSET : ERR_INVALID_DATA,
                            TokenStr());
                }
                return false;
            }
        }
    }
    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}


bool
CSCParser::RegWrDscr()
{
    int iSt = 0;

    m_pCmd->m_uiRegData = 0;

    while (Token()) {
        if (iSt == 0) {
            if (IsTokenNumber()) {
                m_pCmd->m_Dpin96RegCmd.SetRegAddr(m_uiNumber);
            } else if (!IsTokenVariable()) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            } else {
                if (CSCRegisterMap::
                    RegRdOnly(m_pCmd->m_Dpin96RegCmd.GetRegIndex())) {
                    Message(ERR_READ_ONLY_REG, TokenStr());
                    return false;
                }
            }
            iSt++;
        } else {
            if (iSt == 1 && IsTokenOperator()
                && m_pLx->OperatorNum() == OPER_PLUS) {
                iSt++;
                continue;
            } else if (iSt == 2 && IsTokenNumber()) {
                unsigned int size =
                    m_pActiveInst->GetRegSize(m_pCmd->m_Dpin96RegCmd.
                                              GetRegIndex());
                if (m_uiNumber < size) {
                    m_pCmd->m_Dpin96RegCmd.SetOffset(m_uiNumber);
                    iSt++;
                    continue;
                }
                Message(ERR_INVALID_OFFSET, TokenStr());
                return false;
            } else if (iSt & 1) {
                if (IsToken("=")) {
                    iSt = 4;
                    continue;
                }
            } else if (iSt == 4 && IsTokenNumber()) {
                m_pCmd->m_Dpin96RegCmd.SetData(m_uiNumber);
                return true;
            }

            Message(ERR_UNEXPECTED_TOKEN, TokenStr());
            return false;
        }
    }
    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::VpinsWrDscr()
{
    int iChnlFrom, iChnlTo;

    CSCInstDpin96::ChipIdChnlRange(m_pCmd->m_Dpin96RegCmd.GetSectionIndex(),
                                   iChnlFrom, iChnlTo);

    int iSt = 0;

    while (Token()) {
        if (iSt == 0) {
            if (IsToken("=")) {
                iSt++;
                continue;
            }
        } else if (iSt == 1) {
            if (IsTokenNumber()) {
                if (iChnlFrom <= (int) m_uiNumber && (int) m_uiNumber <= iChnlTo)       //bs
                {
                    m_pCmd->m_Dpin96RegCmd.m_pDpin96Wr->
                        SetChannelFrom(m_uiNumber);
                    m_pCmd->m_Dpin96RegCmd.m_pDpin96Wr->
                        SetChannelTo(m_uiNumber);
                    return true;
                }
                Message(ERR_EXCEED_VPIN_MAX, TokenStr());
                return false;
            } else if (IsToken("(")) {
                iSt++;
                continue;
            }
        } else if (iSt == 2 && IsTokenNumber() && IsTokenUnsignedNumber()) {
            if (iChnlFrom <= (int) m_uiNumber && (int) m_uiNumber <= iChnlTo)   //bs
            {
                m_pCmd->m_Dpin96RegCmd.m_pDpin96Wr->
                    SetChannelFrom(m_uiNumber);
                iSt++;
                continue;
            }
            Message(ERR_EXCEED_VPIN_MAX, TokenStr());
            return false;
        } else if (iSt == 3 && IsToken("..")) {
            iSt++;
            continue;
        } else if (iSt == 4 && IsTokenNumber()) {
            if (iChnlFrom <= (int) m_uiNumber && (int) m_uiNumber <= iChnlTo)   //bs
            {
                m_pCmd->m_Dpin96RegCmd.m_pDpin96Wr->SetChannelTo(m_uiNumber);
                iSt++;
                continue;
            }
            Message(ERR_EXCEED_VPIN_MAX, TokenStr());
            return false;
        } else if (iSt == 5 && IsToken(")")) {
            return true;
        }
        Message(ERR_UNEXPECTED_TOKEN, TokenStr());
        return false;
    }
    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::RepeatDscr()
{
    int iSt = 0;

    while (Token()) {
        if (iSt == 0) {
            if (IsToken("=")) {
                iSt++;
                continue;
            }
        } else if (iSt) {
            if (IsTokenNumber()) {
                m_pCmd->m_Dpin96RegCmd.SetRepeat(m_uiNumber);
                return true;
            }
        }
        Message(ERR_UNEXPECTED_TOKEN, TokenStr());
        return false;
    }
    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::FuncListDscr()
{
    FuncType eFuncType;
    int iSt = 0;

    while (Token()) {
        if (iSt == 0) {
            if (IsToken("=")) {
                iSt++;
                continue;
            }
        }

        if (iSt == 1) {
            if (IsToken("(")) {
                eFuncType = FuncDscr(UNKNOWN_FUNC);
                if (eFuncType != UNKNOWN_FUNC) {
                    iSt++;
                    continue;
                }
                return false;
            }
            LxLock();
            return FuncDscr(UNKNOWN_FUNC) != UNKNOWN_FUNC;
        }
        if (iSt == 2) {
            if (IsToken(",")) {
                if (FuncDscr(eFuncType == A_FUNC ? D_FUNC : A_FUNC) !=
                    UNKNOWN_FUNC) {
                    iSt++;
                    continue;
                }
                return false;
            } else {
                iSt = 3;
            }
        }
        if (iSt == 3) {
            if (IsToken(")")) {
                return true;
            }
        }
        Message(ERR_UNEXPECTED_TOKEN, TokenStr());
        return false;
    }
    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

CSCParser::FuncType CSCParser::FuncDscr(FuncType eFuncType)
{
    if (Token()) {
        if (eFuncType != D_FUNC && IsToken("a")) {
            if (FuncArgDscr(A_FUNC)) {
                return A_FUNC;
            }
            return UNKNOWN_FUNC;
        } else if (eFuncType != A_FUNC && IsToken("d")) {
            if (FuncArgDscr(D_FUNC)) {
                return D_FUNC;
            }
            return UNKNOWN_FUNC;
        }
        Message(ERR_UNEXPECTED_TOKEN, TokenStr());
        return UNKNOWN_FUNC;
    }
    return UNKNOWN_FUNC;
}

bool
CSCParser::FuncArgDscr(FuncType eFuncType)
{
    int iSt = 0;

    while (Token()) {
        if (iSt == 0) {
            if (IsTokenOperator()) {
                unsigned int iOper = m_pLx->OperatorNum();

                if (iOper >= OPER_PLUS && iOper <= OPER_RIGHT_SHIFT) {
                    if (eFuncType == A_FUNC)
                        m_pCmd->m_Dpin96RegCmd.
                            SetAddrFunc((CSCDpin96RegCmd::EFunction) iOper);
                    else
                        m_pCmd->m_Dpin96RegCmd.m_pDpin96Wr->
                            SetDataFunc((CSCDpin96RegCmd::EFunction) iOper);

                    iSt++;
                    continue;
                }
            }
        } else if (iSt) {
            if (IsTokenNumber()) {
                if (eFuncType == A_FUNC)
                    m_pCmd->m_Dpin96RegCmd.SetAddrFuncArg(m_uiNumber);
                else
                    m_pCmd->m_Dpin96RegCmd.m_pDpin96Wr->
                        SetDataFuncArg(m_uiNumber);

                return true;
            }
        }
        LxLock();
        if (eFuncType == A_FUNC)
            m_pCmd->m_Dpin96RegCmd.SetAddrFunc(CSCDpin96RegCmd::UNCHANGED);
        else
            m_pCmd->m_Dpin96RegCmd.m_pDpin96Wr->
                SetDataFunc(CSCDpin96RegCmd::UNCHANGED);

        return true;
    }

    if (iSt == 0) {
        if (eFuncType == A_FUNC)
            m_pCmd->m_Dpin96RegCmd.SetAddrFunc(CSCDpin96RegCmd::UNCHANGED);
        else
            m_pCmd->m_Dpin96RegCmd.m_pDpin96Wr->
                SetDataFunc(CSCDpin96RegCmd::UNCHANGED);

        return true;
    }
    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::IsTokenNoPrefHex()
{
    if (m_pLx->m_enTokenType == CSCLexer::TOKEN_NUMBER)
        return true;

    if (IsTokenIdentifier()) {
        unsigned int uiNum;

        if (m_pLx->m_nBase_Format == CSCLexer::NO_PREFIX_HEX_BASE
            && sscanf(m_pLx->m_pchTokenBeg, "%x", &uiNum) == 1) {
            m_uiNumber = uiNum;
            return true;
        }
    }
    return false;
};


bool
CSCParser::SectionNameDscr()
{
    int iSt = 0;

    while (Token()) {
        if (iSt == 0) {
            if (IsTokenIdentifier()) {
                m_iDpin96SecInd = CSCRegisterMap::FindSectNameInd(TokenStr());
                if (m_iDpin96SecInd != -1) {
                    m_pCmd->m_Dpin96RegCmd.SetSectionIndex(m_iDpin96SecInd);
                    iSt++;
                    continue;
                }
            }
        } else {
            if (IsToken(":")) {
                return true;
            }
        }
        Message(ERR_UNEXPECTED_TOKEN, TokenStr());
        return false;
    }
    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::SysFuncCall()
{
    int iSt = 0;

    while (Token()) {
        if (iSt == 0) {
            if (!IsToken("(")) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }
        } else if (iSt == 1) {
            LxLock();
            if (!SysFuncArgs())
                return false;
        } else if (iSt == 2) {
            if (!IsToken(")")) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }
            return true;
        }
        iSt++;
    }
    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::SysFuncArgs()
{
    int iArg = 0;
    int iFt = m_pTester->m_arrSysFuncs[m_iSrciptFuncInd].iFuncTypeInd;
    int iMaxArg = CSCBuCommon::m_arrFuncTypes[iFt].iArgs;

    if (!iMaxArg)
        return true;

    int iSt = 0;

    while (Token()) {
        if (iSt == 0) {
            EArgTypes eArgType =
                CSCBuCommon::m_arrFuncTypes[iFt].peArgs[iArg];

            switch (eArgType) {
             case AT_INT:
             case AT_CONST_INT:
             case AT_UINT:
             case AT_CONST_UINT:
             case AT_LONG:
             case AT_CONST_LONG:
                 {
                     if (!IsTokenNumber()) {
                         Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                         return false;
                     }
                     m_arrFuncArgs[iArg].tpInt = m_uiNumber;
                 }
                 break;
             default:
                 break;
            }

            if (++iArg == iMaxArg)
                return true;

            iSt = 1;
        } else if (iSt == 1) {
            if (!IsToken(",")) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }
            iSt = 0;
        }
    }
    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::InstFuncCall()
{
    int iSt = 0;

    while (Token()) {
        if (iSt == 0) {
            if (!IsToken("(")) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }
        } else if (iSt == 1) {
            LxLock();
            if (!InstFuncArgs())
                return false;
        } else if (iSt == 2) {
            if (!IsToken(")")) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }
            return true;
        }
        iSt++;
    }
    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}


bool
CSCParser::InstFuncArgs()
{
    int iArg = 0;
    int iFt =((CSCInstDpin96 *) m_pActiveInst)->SrciptFuncType(m_iSrciptFuncInd);
    int iMaxArg = CSCBuCommon::m_arrFuncTypes[iFt].iArgs;

    if (!iMaxArg)
        return true;

    int iSt = 0;

    while (Token()) {
        if (iSt == 0) {
            EArgTypes eArgType =
                CSCBuCommon::m_arrFuncTypes[iFt].peArgs[iArg];

            switch (eArgType) {
             case AT_CHAR_PTR:
             case AT_CHAR_PTR_REF:
             case AT_CONST_CHAR_PTR:
             case AT_CONST_CHAR_PTR_REF:
                 {
                     if (!IsTokenString()) {
                         Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                         return false;
                     }
                     strArgArr[iArg] = TokenStr();
                     m_arrFuncArgs[iArg].tpCharPtr =
                         (char *) strArgArr[iArg].c_str();
                 }
                 break;
             case AT_INT:
             case AT_CONST_INT:
             case AT_UINT:
             case AT_CONST_UINT:
             case AT_LONG:
             case AT_CONST_LONG:
                 {
                     if (!IsTokenNumber()) {
                         Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                         return false;
                     }
                     m_arrFuncArgs[iArg].tpInt = m_uiNumber;
                 }
                 break;
             case AT_DBL:
             case AT_CONST_DBL:
                 {
                     if (IsTokenNumber()) {
                         m_arrFuncArgs[iArg].tpDbl = m_uiNumber;
                     } else if (IsTokenRealNumber()) {
                         m_arrFuncArgs[iArg].tpDbl = m_dDouble;
                     } else {
                         Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                         return false;
                     }
                 }
                 break;
             default:
                 break;
            }

            if (++iArg == iMaxArg)
                return true;

            iSt = 1;
        } else if (iSt == 1) {
            if (!IsToken(",")) {
                Message(ERR_UNEXPECTED_TOKEN, TokenStr());
                return false;
            }
            iSt = 0;
        }
    }
    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}


int
CSCParser::KeyWordCmpNoCase(const char *strToken, const char *strKeyword)
{
    int t, k;

    do {
        t = *strToken++;
        t = isupper(t) ? tolower(t) : t;
        k = *strKeyword++;
    }
    while (t && (t == k));
    return (t - k);
}

bool
CSCParser::ShortKeyWordCmp(const char *strToken, const char *strKeyword,
                           int iMin)
{
    int t, k, i;

    for (i = 0;; i++) {
        t = *strToken++;
        t = isupper(t) ? tolower(t) : t;
        k = *strKeyword++;

        if (!t || t != k)
            break;
    }

    return iMin <= i && !t;
}

int
CSCParser::TokenCmpNoCase(const char *strToken, const char *strKeyword)
{
    int t, k;

    do {
        t = *strToken++;
        t = isupper(t) ? tolower(t) : t;
        k = *strKeyword++;
        k  = isupper(k ) ? tolower(k ) : k ;
    }
    while (t && (t == k));
    return (t - k);
}



bool
CSCParser::SmSendMessage()
{
    int iSt = 0;
    list < unsigned int >smOperands;

    while (Token()) {
        if (!IsTokenNumber()) {
            Message(ERR_UNEXPECTED_TOKEN, TokenStr());
            return false;
        }

        if (iSt == 0) {
            if (m_uiNumber > 0xFF)      // Opcode is 8 bits
            {
                Message(ERR_TOO_MANY_BITS, TokenStr());
                return false;
            }
            m_InstMessage->setOpcode(m_uiNumber);
        } else {
            smOperands.push_back(m_uiNumber);
        }
        iSt++;
    }

    if (iSt) {
        if (iSt > 0x10000)      // Operand field is 16 bits
        {
            Message(ERR_TOO_MANY_OPERANDS, "");
            return false;
        }

        m_InstMessage->setOperands(smOperands);

        if (m_pActiveInst->InstSendMessage(m_InstMessage))
            return true;
        else {
            Message(ERR_SEND_MESSAGE_NOT_SUPPLIED, "");
            return false;
        }
    }

    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::SmInstrumentType()
{
    if (Token() && IsTokenNumber()) {
        if (m_uiNumber > 0xFF)  // Instrument Type is 8 bits
        {
            Message(ERR_TOO_MANY_BITS, TokenStr());
            return false;
        }
        m_InstMessage->setInstType(static_cast < unsigned char >(m_uiNumber));
        return true;
    }

    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::SmSignalGroup()
{
    if (Token() && IsTokenNumber()) {
        if (m_uiNumber > 0xFFFF)        // Group # is 16 bits
        {
            Message(ERR_TOO_MANY_BITS, TokenStr());
            return false;
        }
        m_InstMessage->setGroupNum(m_uiNumber);
        return true;
    }

    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::SmModifier()
{
    if (Token() && IsTokenNumber()) {
        if (m_uiNumber > 0xFF)  // Modifiers is 8 bits
        {
            Message(ERR_TOO_MANY_BITS, TokenStr());
            return false;
        }
        m_InstMessage->setModifiers(static_cast <
                                    unsigned char >(m_uiNumber));
        return true;
    }

    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::Break()
{
    static CSCSrciptBreak scripBreak;

    if (m_bBreak)
        *m_pScripCmd = &scripBreak;

    return true;
}

bool
CSCParser::Loop()
{
    if (Token()) {
        if (IsTokenNumber()) {
            *m_pScripCmd = new CSCScriptLoop(m_uiNumber, m_lParseLine - 1);
            return true;
        } else {
            Message(ERR_INVALID_DATA, TokenStr());
            return false;
        }
    }

    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

bool
CSCParser::EndLoop()
{
    static CSCSrciptEndLoop scripEndLoop;

    *m_pScripCmd = &scripEndLoop;
    return true;
}


bool
CSCParser::Include()
{
    static CSCScriptInclude scriptInclude;

    if (Token()) {
        if (IsTokenString()) {
            scriptInclude.setFilePath(TokenStr());
            scriptInclude.setLineNum(m_lParseLine);

            *m_pScripCmd = &scriptInclude;
            return true;
        }

        Message(ERR_UNEXPECTED_TOKEN, TokenStr());
        return false;
    }

    Message(ERR_INCOMPLETE_COMMAND, "");
    return false;
}

//////////////////////////////////////////////////////////////////////////
#include "BringupFrame.h"

bool
CSCParser::EnRawAddrValid(bool bEn)
{
    if (Token()) {
        if (ShortKeyWordCmp(TokenStr(), "validation", sizeof("valid") - 1)) {
            if (m_bNewThread)
                ::wxMutexGuiEnter();

            wxGetApp().GetFrame()->SetDpin96RawAddrValid(bEn);

            if (m_bNewThread)
                ::wxMutexGuiLeave();

            return true;
        }
        Message(ERR_UNEXPECTED_TOKEN, TokenStr());
    } else
        Message(ERR_INCOMPLETE_COMMAND, "");

    return false;
}

bool
CSCParser::EnDp96BurstRW(bool bEn)
{
    if (Token()) {
        if (IsToken("rw")) {
            if (m_bNewThread)
                ::wxMutexGuiEnter();

            wxGetApp().GetFrame()->SetDpin96BurstRW(bEn);

            if (m_bNewThread)
                ::wxMutexGuiLeave();

            return true;
        }
        Message(ERR_UNEXPECTED_TOKEN, TokenStr());
    } else
        Message(ERR_INCOMPLETE_COMMAND, "");

    return false;
}

void
CSCParser::ShowRepeatState(unsigned int uiRepeat)
{
    wxString strDebugOut;

    strDebugOut.Printf("Exec line [%li], repeat %i", m_lParseLine,
                       uiRepeat + 1);
#if 0
    if (m_bNewThread)
        ::wxMutexGuiEnter();

    wxGetApp().GetFrame()->GetStatusBar()->SetStatusText(strDebugOut,
                                                         CSCBringupFrame::
                                                         ST_RUN);

    if (m_bNewThread)
        ::wxMutexGuiLeave();
#else
	wxCommandEvent eventCustom(wxEVT_MY_CUSTOM_COMMAND);
	eventCustom.SetString(strDebugOut);

    wxPostEvent(wxGetApp().GetFrame(), eventCustom);

#endif

}

//////////////////////////////////////////////////////////////////////////
bool CSCParser::CheckInstTypeName()
{
   for (int i = 0; i < m_pTester->InstrumentCount(); i++) 
   {
		if(TokenCmpNoCase(TokenStr(), m_pTester->GetInstrument(i)->InstrumentTypeName())==0)
			return true;
   }
   return false;
}

bool
CSCParser::DscrRdPlx()
{
	int iSt = 0;

	m_pCmd->m_uiRegData = 0;
	m_pCmd->m_eRdWrType = CSCRegCommand::RL_WL;


	while (Token()) {
		if (iSt == 0) {
			if (!IsTokenNoPrefHex()) {
				Message(ERR_UNEXPECTED_TOKEN, TokenStr());
				return false;
			}
			m_pCmd->m_Dpin96RegCmd.SetRegAddr(m_uiNumber);
			ReadDataPos();
			iSt++;
		} else {
			if (iSt == 1) {
				if (IsTokenOperator()) {
					if (m_pLx->OperatorNum() == OPER_PLUS) {
						iSt++;
						continue;
					}
					Message(ERR_UNEXPECTED_OPERATOR, TokenStr());
					return false;
				}
			}
			if (iSt >= 1) {
				if (IsTokenNoPrefHex()) {
					// address offset
					if (iSt == 2) {
						m_pCmd->m_Dpin96RegCmd.SetOffset(m_uiNumber);
						ReadDataPos();
						iSt++;
						continue;
					}
					// data
					else {
						m_pCmd->m_Dpin96RegCmd.SetLastRunData(TokenStr());
						m_pCmd->m_Dpin96RegCmd.SetData(m_uiNumber);
						if (!m_pActiveInst->ScriptRdPlx(m_pCmd)) {
							Message(ERR_READING_PLX_REG, "");
							return false;
						}
						ReadDataPos();
						return true;
					}
				} else if (iSt == 2) {
					Message(ERR_INVALID_OFFSET, TokenStr());
					return false;
				} else if (iSt == 1) {
					Message(ERR_UNEXPECTED_TOKEN, TokenStr());
					return false;
				}
				ReadDataPos();
				return true;
			}
		}
	}
	if (iSt & 1) {
		if (!m_pActiveInst->ScriptRdPlx(m_pCmd)) {
			Message(ERR_READING_PLX_REG, "");
			return false;
		}
		m_pCmd->lPosFrom = m_pCmd->lPosTo;
		return true;
	}

	Message(ERR_INCOMPLETE_COMMAND, "");
	return false;
}

bool
CSCParser::DscrWrPlx()
{
	int iSt = 0;

	m_pCmd->m_eRdWrType = CSCRegCommand::RL_WL;

	while (Token()) {
		if (iSt == 0) {
			if (!IsTokenNoPrefHex()) {
				Message(ERR_UNEXPECTED_TOKEN, TokenStr());
				return false;
			}
			m_pCmd->m_Dpin96RegCmd.SetRegAddr(m_uiNumber);
			iSt++;
		} else {
			if (iSt == 1) {
				if (IsTokenOperator()) {
					if (m_pLx->OperatorNum() == OPER_PLUS) {
						iSt++;
						continue;
					}
					Message(ERR_UNEXPECTED_OPERATOR, TokenStr());
					return false;
				}
			}

			if (iSt >= 1) {
				if (IsTokenNoPrefHex()) {
					// address offset
					if (iSt == 2) {
						m_pCmd->m_Dpin96RegCmd.SetOffset(m_uiNumber);
						iSt++;
						continue;
					}
					// data
					else {
						m_pCmd->m_uiRegData = m_uiNumber;
						if (!m_pActiveInst->writePlxReg(  m_pCmd->m_Dpin96RegCmd.GetRegAddr() 
														+ m_pCmd->m_Dpin96RegCmd.GetOffset(),
														m_pCmd->m_uiRegData)) {
								Message(ERR_WRITING_PLX_REG, "");
								return false;
							}
							m_pCmd->bChanged = false;
							m_pCmd->lPosTo = 0;
							return true;
					}
				} else {
					Message(iSt == 2 ? ERR_INVALID_OFFSET : ERR_INVALID_DATA,
						TokenStr());
				}
				return false;
			}
		}
	}
	Message(ERR_INCOMPLETE_COMMAND, "");
	return false;
}

