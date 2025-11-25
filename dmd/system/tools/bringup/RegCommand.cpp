// RegCommand.cpp: implementation of the CSCRegCommand class.
//
//////////////////////////////////////////////////////////////////////
#include <assert.h>

#include "RegCommand.h"
#include "InstDpin96.h"
#include "wx/string.h"
#include "Lexer.h"
#include "RegisterMap.h"

#include "Tester.h"


//===============================================================================
//              CSCRegCommand 
//===============================================================================

CSCRegCommand::CSCRegCommand():
m_uiRegData(~0U), lPosFrom((long) -1), lPosTo((long) -1), bChanged(false)
{
};


CSCRegCommand::~CSCRegCommand()
{
}

//===============================================================================
//              CSCDpin96RegCmd 
//===============================================================================


CSCDpin96RegCmd::EFunction CSCDpin96RegCmd::m_arrInt2EFunction[5] = {
UNCHANGED, INCREMENT, DECREMENT, ROTATE_LEFT, ROTATE_RIGHT};


CSCDpin96RegCmd::CSCDpin96RegCmd():
m_pInstDpin96(NULL),
m_iSectInd(-1),
m_iRegIndex(-1),
m_uiOffset(0),
m_uiMask(~0U),
m_uiData(0), m_uiRepeat(0), m_eAddrFunc(INCREMENT), m_iAddrFuncArg(1)
{
    m_pDpin96Rd = new CSCDpin96Read();
    m_pDpin96Wr = new CSCDpin96Write();
}

CSCDpin96RegCmd::CSCDpin96RegCmd(ECommand eCmd, CSCInstDpin96 * pInstDpin96):
m_pDpin96Rd(NULL),
m_pDpin96Wr(NULL),
m_pInstDpin96(pInstDpin96),
m_eCmd(eCmd),
m_iSectInd(-1), m_iRegIndex(-1), m_uiOffset(0), m_uiMask(~0U), m_uiData(0)
{
    switch (eCmd) {
     case READ_CMD:
         m_pDpin96Rd = new CSCDpin96Read();
         break;
     case WRITE_CMD:
         m_pDpin96Wr = new CSCDpin96Write();
         break;
    }
}

CSCDpin96RegCmd::~CSCDpin96RegCmd()
{
    if (m_pDpin96Rd)
        delete m_pDpin96Rd;

    if (m_pDpin96Wr)
        delete m_pDpin96Wr;
}


//===============================================================================
//              CSCDpin96Read 
//===============================================================================

CSCDpin96Read::CSCDpin96Read():
m_eDefautRadix(CSCBuCommon::DATA_HEX)
{
    Reset();
}

CSCDpin96Read::CSCDpin96Read(CSCBuCommon::EDataRadix iDefautRadix):
m_eDefautRadix(iDefautRadix)
{
    Reset();
}


CSCDpin96Read::~CSCDpin96Read()
{

}

void
CSCDpin96Read::Reset()
{
    m_eRadix = CSCBuCommon::DATA_AUTO;
    m_eTestCmd = DELTA;
    m_iChannel = 0;
    m_strExpectMin = "0";
    m_strExpectMax = "0";
    m_uiExpectMax = 0;
    m_uiExpectMin = 0;
}

CSCDpin96Write::CSCDpin96Write()
{
    Reset();
}


CSCDpin96Write::~CSCDpin96Write()
{

}
void
CSCDpin96Write::Reset()
{
    m_strData = "0";
    m_iChannelFrom = 0;
    m_iChannelTo = 0;
// m_uiRepeat=0;
// m_eAddrFunc=INCREMENT;
// m_iAddrFuncArg=1;
    m_eDataFunc = CSCDpin96RegCmd::UNCHANGED;
    m_iDataFuncArg = 0;
}

wxString
CSCDpin96Read::GenerateScript(const char *pchRegName, const char *pchMask,
                              bool bChannel, CSCDpin96RegCmd * pCmd,
                              int &iValidRepCount)
{
    unsigned int uiRepeat = pCmd->GetRepeat();

    CSCDpin96RegCmd::EFunction eAddrFunc = pCmd->GetAddrFunc();
    unsigned int iAddrFuncArg = pCmd->GetAddrFuncArg();
    int iRegIndex = pCmd->GetRegIndex();

    wxString strRead;
    wxString strChannel;
    wxString strRadix;
    wxString strExpect;

    if (bChannel) {
        strChannel.Printf(" vpins=%d", m_iChannel);
    }
    if (m_eRadix != CSCBuCommon::DATA_AUTO) {
        strRadix.Printf(" %s", CSCBuCommon::arrRadix[m_eRadix]);
    }
    if (m_eTestCmd != DELTA) {
        wxString strCondition;

        if (m_eTestCmd == NONE) {
            strCondition = "none";
        }
#if defined(COLOR_PREVIOUS_MODE)
        else if (m_eTestCmd == PREVIOUS) {
            strCondition = "previous";
        }
#endif //COLOR_PREVIOUS_MODE
        else {
            if (m_eTestCmd & RANGE) {
                strCondition.Printf("[%s,%s]", m_strExpectMin.c_str(),
                                    m_strExpectMax.c_str());
            } else {
                strCondition.Printf("%s", m_strExpectMin.c_str());
            }
        }
        strExpect.Printf(" expect%s%s", m_eTestCmd & NOT_EQUAL ? "!=" : "=",
                         strCondition.c_str());
    }


    unsigned int uiOffset = pCmd->GetOffset() << OFFSET_SHIFT;

    unsigned int uiAddrStart = CSCRegisterMap::RegAddress(iRegIndex);   //pCmd->GetRegAddr()

    //unsigned int size = CSCRegisterMap::RegSize(iRegIndex);    
    //unsigned int uiAddrLast = uiAddrStart + size; 
    unsigned int uiAddr = uiAddrStart + uiOffset;

    bool bValid = true;

    iValidRepCount = 0;
    wxString strReadA;

    for (unsigned int i = 0; i <= uiRepeat; ++i) {
        bValid = uiAddrStart <= uiAddr; //&& uiAddr <= uiAddrLast;
        if (!bValid) {
            iValidRepCount = (int) i;
            return "";
        }

        int iOffestN = (uiAddr - uiAddrStart) >> OFFSET_SHIFT;


        wxString strOffset;

        if (iOffestN) {
            strOffset.Printf("+%d", iOffestN);
        }


        strRead.Printf("read %s%s %s%s%s%s\n",
                       pchRegName,
                       strOffset.c_str(),
                       pchMask,
                       strChannel.c_str(), strRadix.c_str(), strExpect.c_str()
            );

        strReadA += strRead;

        switch (eAddrFunc) {
         case CSCDpin96RegCmd::INCREMENT:
             uiAddr += iAddrFuncArg << OFFSET_SHIFT;
             break;
         case CSCDpin96RegCmd::DECREMENT:
             uiAddr -= iAddrFuncArg << OFFSET_SHIFT;
             break;
         case CSCDpin96RegCmd::ROTATE_LEFT:
             uiAddr <<= iAddrFuncArg;
             break;
         case CSCDpin96RegCmd::ROTATE_RIGHT:
             uiAddr >>= iAddrFuncArg;
             break;
         default:
             break;
        }
    }

    return strReadA;
}


wxString
CSCDpin96RegCmd::GetRegLastData(int iSectInd, int iRegIndex,
                                unsigned int uiOffset, unsigned int iChannel,
                                CSCBuCommon::EDataRadix eRadix)
{
    assert(m_pDpin96Rd);

    if (eRadix == CSCBuCommon::DATA_AUTO) {
        eRadix = m_pDpin96Rd->m_eDefautRadix;
    }
    return CSCBuCommon::Uint2Str(m_pInstDpin96->
                                 RegLastData(iSectInd, iRegIndex, uiOffset,
                                             (unsigned char) iChannel),
                                 eRadix);
}

wxString
CSCDpin96Write::GenerateScript(const char *pchRegName, const char *pchOffset,
                               const char *pchMask, bool bChannel,
                               CSCDpin96RegCmd * pCmd)
{
    wxString strWrite;
    wxString strChannel;
    wxString strRepeat;
    wxString strFunc;

    if (bChannel) {
        if (m_iChannelFrom == m_iChannelTo) {
            strChannel.Printf(" vpins=%d", m_iChannelFrom);
        } else {
            strChannel.Printf(" vpins=(%d..%d)", m_iChannelFrom,
                              m_iChannelTo);
        }
    }

    unsigned int uiRepeat = pCmd->GetRepeat();

    if (uiRepeat) {
        strRepeat.Printf(" repeat=%d", uiRepeat);

        CSCDpin96RegCmd::EFunction eAddrFunc = pCmd->GetAddrFunc();
        unsigned int iAddrFuncArg = pCmd->GetAddrFuncArg();

        if (eAddrFunc != CSCDpin96RegCmd::INCREMENT || iAddrFuncArg != 1
            || m_eDataFunc != CSCDpin96RegCmd::UNCHANGED) {
            wxString strAddrFunc;
            wxString strDataFunc;

            if (eAddrFunc == CSCDpin96RegCmd::UNCHANGED) {
                strAddrFunc = "A";
            } else if (eAddrFunc != CSCDpin96RegCmd::INCREMENT
                       || iAddrFuncArg != 1) {
                strAddrFunc.Printf("A%s%u", CSCLexer::Operators[eAddrFunc],
                                   iAddrFuncArg);
            }

            if (m_eDataFunc != CSCDpin96RegCmd::UNCHANGED) {
                strDataFunc.Printf("D%s%u", CSCLexer::Operators[m_eDataFunc],
                                   m_iDataFuncArg);
            }

            if (strAddrFunc.IsEmpty() || strDataFunc.IsEmpty()) {
                strFunc.Printf(" func=%s",
                               strAddrFunc.IsEmpty()? strDataFunc.
                               c_str() : strAddrFunc.c_str());
            } else {
                strFunc.Printf(" func=(%s,%s)", strAddrFunc.c_str(),
                               strDataFunc.c_str());
            }
        }
    }

    strWrite.Printf("write %s%s=%s%s%s%s%s\n",
                    pchRegName,
                    pchOffset,
                    m_strData.c_str(),
                    pchMask,
                    strChannel.c_str(), strRepeat.c_str(), strFunc.c_str()
        );

    return strWrite;
}


bool
CSCDpin96RegCmd::SetMask(unsigned int uiMask)
{
    if (CSCBuCommon::CheckMask(uiMask)) {
        m_uiMask = uiMask;
        return true;
    }
    return false;
}

wxString
CSCDpin96RegCmd::GenerateScript(int &iValidRepCount)
{
    wxString strOffset;
    wxString strMask;
    bool bChannel = m_pInstDpin96->RegChannel(m_iRegIndex);
    wxString strRegSpec =
        CSCRegisterMap::m_pSectionNames[m_iSectInd].sectionName;

    strRegSpec += ":";
    strRegSpec += m_pInstDpin96->RegName(m_iRegIndex);

    if (m_uiOffset) {
        strOffset.Printf("+%d", m_uiOffset);
    }
    if (!m_pInstDpin96->RegBitfield(m_iRegIndex) && m_uiMask) {
        strMask.Printf(" mask=0x%X", m_uiMask);
    }

    wxString strRepeat, strAddrFunc;

    iValidRepCount = 0;

    if (m_eCmd == READ_CMD) {
        return m_pDpin96Rd->GenerateScript(strRegSpec.c_str(),
                                           strMask.c_str(), bChannel, this,
                                           iValidRepCount);
    } else {
        return m_pDpin96Wr->GenerateScript(strRegSpec.c_str(),
                                           strOffset.c_str(), strMask.c_str(),
                                           bChannel, this);
    }
}
