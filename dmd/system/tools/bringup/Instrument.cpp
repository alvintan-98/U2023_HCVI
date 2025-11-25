// Instrument.cpp: implementation of the CSCInstrument class.
//
//////////////////////////////////////////////////////////////////////
#include "wx/wxprec.h"

#ifndef EMULATOR
#endif

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#ifndef EMULATOR

#ifdef PCI_API_DRIVER

#include <PciApi.h>

typedef enum _BaseAddrReg
{
    bar0va, bar1va, bar2va, bar3va,
    bar4va, bar5va, eepromva, barhba
} BaseAddrReg;

extern "C"
{
    U8 Cmd_Read(U32 Addr, U32 * Data, BaseAddrReg BarNum, char size);
    U8 Cmd_Write(U32 Addr, U32 Data, BaseAddrReg BarNum, char size);
}

#else //PCI_API_DRIVER

#include <iostream>
#include <string>
#include <sstream>
#include <stdlib.h>



#endif //PCI_API_DRIVER
#endif //EMULATOR

#include "Instrument.h"
#include "RegCommand.h"
#include "wx/string.h"
#include "Tester.h"

#include "CErrorException.h"
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

using namespace std;
using namespace LTXC;

CSCBuTester *
    CSCInstrument::m_pTester = NULL;

CSCInstrument::EBitfieldWrMode CSCInstrument::m_eBitfieldWrMode =
    CSCInstrument::READ_MODIFY_WRITE;
const unsigned int
    CSCInstrument::m_uiPrev = 0;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
IMPLEMENT_DYNAMIC_CLASS(CSCInstrument, wxObject)

     int
         CSCInstrument::m_iInstruments;

CSCInstrument::CSCInstrument():
#if defined(DEVICE_DRIVER)
#ifdef STATUS_MAILBOX
m_pBoardStatusServer(NULL),
#endif //STATUS_MAILBOX
#else
m_iModule(0), m_iSlot(0),
#endif //DEVICE_DRIVER
m_SlotConfigMap(0),
    m_uiBoardOrdinalIndex(0),
m_instInfo(0),
m_dmdBus(Core::RegisterBus::getNullBus()),
m_pciBus(Core::RegisterBus::getNullBus()),
m_plxBus(Core::RegisterBus::getNullBus())
{
    ++m_iInstruments;
}

CSCInstrument::CSCInstrument(unsigned int uiBoardOrdinalIndex):
#if defined(DEVICE_DRIVER)
#ifdef STATUS_MAILBOX
m_pBoardStatusServer(NULL),
#endif //STATUS_MAILBOX
#else
m_iModule(0),
m_iSlot(0),
#endif
       //DEVICE_DRIVER
m_SlotConfigMap(0),
m_uiBoardOrdinalIndex(uiBoardOrdinalIndex),
m_instInfo(0),
m_dmdBus(Core::RegisterBus::getNullBus()),
m_pciBus(Core::RegisterBus::getNullBus()),
m_plxBus(Core::RegisterBus::getNullBus())
{
    ++m_iInstruments;
}

#if !defined(DEVICE_DRIVER)
CSCInstrument::CSCInstrument(unsigned int uiBoardOrdinalIndex, int iModule,
                             int iSlot):
m_iModule(iModule),
m_iSlot(iSlot),
m_SlotConfigMap(0),
m_uiBoardOrdinalIndex(uiBoardOrdinalIndex),
m_instInfo(0),
m_dmdBus(Core::RegisterBus::getNullBus()),
m_pciBus(Core::RegisterBus::getNullBus()),
m_plxBus(Core::RegisterBus::getNullBus())
{
    ++m_iInstruments;
}
#endif //DEVICE_DRIVER


CSCInstrument::~CSCInstrument()
{
    --m_iInstruments;
}

const char* 
CSCInstrument::InstrumentTypeName()
{
#if defined(DEVICE_DRIVER)
	return getInstrumentTypeName(m_SlotConfigMap.get_m_instrumentType());
#else
    return CSCBuCommon::InstrumentTypeName[InstrumentType()];
#endif
}

bool
CSCInstrument::RegAddrByName(int iSecInd, char *psRegName, int &riRegInd,
                             unsigned int &ruiRegAddr)
{
    riRegInd = -1;
    ruiRegAddr = ~0U;
    return false;
}

unsigned int
CSCInstrument::GetRegSize(int iRegInd)
{
    return 1;
}

#ifdef EMULATOR
bool
CSCInstrument::GetAddressData(unsigned int uiAddr, unsigned int *&puiData,
                              unsigned char ucVpin)
{
    //ucVpin;
    RegList::iterator i;
    //int x = 0;
    for (i = m_RegList.begin(); i != m_RegList.end(); ++i) {
        if (i->m_uiAddr == uiAddr) {
            puiData = &(i->m_uiData);
            return true;
        }
    }
    m_RegList.push_back(Register(uiAddr, 0));
    i = m_RegList.end();
    i--;
    puiData = &(i->m_uiData);
    return true;
}
#endif //EMULATOR


#if defined(DEVICE_DRIVER)

CSCInstrument::CSCInstrument(unsigned int uiBoardOrdinalIndex,
							 const CSCTHConfigMap::SlotConfigMap & slotConfigMap):
#ifdef STATUS_MAILBOX
m_pBoardStatusServer(NULL),
#endif //STATUS_MAILBOX
m_SlotConfigMap(slotConfigMap),
m_uiBoardOrdinalIndex(uiBoardOrdinalIndex),
m_instInfo(m_SlotConfigMap.get_m_instInfoPtr()),
m_dmdBus(m_instInfo->getInstr().getBus().getRegisterBus("DmdBus")),
m_pciBus(m_instInfo->getInstr().getBus().getRegisterBus("DmdCfgBus")),
m_plxBus(m_instInfo->getInstr().getBus().getRegisterBus("Plx9656"))
{
    ++m_iInstruments;
}


void
CSCInstrument::DeviceReadL(unsigned int uiAddr, unsigned int &uiRdData)
{
    DMD_TRY if (!m_instInfo)
        return;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    uiRdData = reg.read(uiAddr);

#if defined(ECHO_DEVICE)
    printf("memAddress = %x, read = %x \n", uiAddr, uiRdData);
#endif

    return;

DMD_CATCH}

void
CSCInstrument::DeviceWriteL(unsigned int uiAddr, unsigned int uiWrData)
{
    DMD_TRY if (!m_instInfo)
        return;

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );
    reg.write(uiAddr, uiWrData);

#if defined(ECHO_DEVICE)
    printf("memAddress = %x, write = %x \n", uiAddr, uiWrData);
#endif

DMD_CATCH}


#endif //DEVICE_DRIVER

bool
CSCInstrument::readPlxReg(unsigned int address, unsigned int& data)
{
#if defined(DEVICE_DRIVER)

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_plxBus );
    data = reg.read(address);

#if defined(ECHO_DEVICE)
    printf("P9656 read >>> address: 0x%x  \t data: 0x%lx \n", address, data);
#endif

	return true;;

#else //DEVICE_DRIVER
	data = 0;
	return true;
#endif //DEVICE_DRIVER
}

bool
CSCInstrument::writePlxReg(unsigned int address, unsigned int data)
{
#if defined(DEVICE_DRIVER)
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_plxBus );
    reg.write(address, data);

    CSCBuCommon::usleep(1);

#if defined(ECHO_DEVICE)
    printf("P9656 write <<< address: 0x%x  \t data: 0x%x \n", address, data);
#endif

	return true;

#else //DEVICE_DRIVER
	return true;
#endif //DEVICE_DRIVER
}
bool
CSCInstrument::ScriptRdPlx(CSCRegCommand * pCmd)
{
	unsigned int uiAddr = pCmd->m_Dpin96RegCmd.GetRegAddr();
	unsigned int uiOffset = pCmd->m_Dpin96RegCmd.GetOffset();
	unsigned int &uiData = pCmd->m_uiRegData;

	bool & bChanged = pCmd->bChanged;
	unsigned int uiLastRunData = pCmd->m_Dpin96RegCmd.GetData();

	unsigned int uiRdData = 0;

	if(!readPlxReg(uiAddr + uiOffset, uiRdData))
		return false;

	uiData = uiRdData;
	bChanged = pCmd->m_Dpin96RegCmd.GetLastRunData().IsEmpty() 
		? false 
		: uiLastRunData != uiData;

	return true;
}

bool
CSCInstrument::ScriptRL(CSCRegCommand * pCmd)
{
    unsigned int uiAddr = pCmd->m_Dpin96RegCmd.GetRegAddr();
    unsigned int uiOffset = pCmd->m_Dpin96RegCmd.GetOffset();
    unsigned int &uiData = pCmd->m_uiRegData;

    bool & bChanged = pCmd->bChanged;
    unsigned int uiLastRunData = pCmd->m_Dpin96RegCmd.GetData();

    unsigned int uiPrevData;
    unsigned int uiRdData = 0;

    //bool bFindPrev = 
    m_pTester->ReadInst(uiRdData, this, uiAddr + uiOffset, uiPrevData);

    //bChanged = bFindPrev && (*puiPrevData != uiRdData);
    uiData = uiRdData;
    bChanged =
        pCmd->m_Dpin96RegCmd.GetLastRunData().
        IsEmpty()? false : uiLastRunData != uiData;

    return true;
}

bool
CSCInstrument::CmdWriteL(unsigned int uiAddr, unsigned int uiOffset,
                         unsigned int uiData)
{
#ifdef EMULATOR
    unsigned int *puiPrevData = 0;

    GetAddressData(uiAddr + uiOffset, puiPrevData);
    *puiPrevData = uiData;
#endif //EMULATOR

    WriteL(uiAddr, uiData);
    return true;
}

bool
CSCInstrument::ReadL(unsigned int uiAddr, unsigned int &uiRdData,
                     unsigned int &uiPrevData)
{
    bool bFindAddr = true;

#if defined(EMULATOR)           //|| defined(COLOR_PREVIOUS_MODE)
    unsigned int *puiPrevData;

    bFindAddr = GetAddressData(uiAddr, puiPrevData);
    uiPrevData = *puiPrevData;
#endif //EMULATOR

    ReadDevice(uiAddr, uiRdData, uiPrevData);

    return bFindAddr;
}


void
CSCInstrument::ReadDevice(unsigned int uiAddr, unsigned int &uiRdData,
                          unsigned int uiPrevData)
{
#if defined(DEVICE_DRIVER)

    DeviceReadL(uiAddr, uiRdData);

#elif defined(PCI_API_DRIVER)

    Cmd_Read(uiAddr, (U32 * &)uiRdData, bar2va, sizeof(unsigned long));

#else //EMULATOR

    uiRdData = uiPrevData;

#endif //DEVICE_DRIVER
}

void
CSCInstrument::WriteL(unsigned int uiAddr, unsigned int uiWrData)
{
#if defined(DEVICE_DRIVER)

    DeviceWriteL(uiAddr, uiWrData);

#elif defined(PCI_API_DRIVER)

    Cmd_Write(uiAddr, uiWrData, bar2va, sizeof(unsigned long));

#else //EMULATOR

    //uiAddr;
    //uiWrData;

#endif //DEVICE_DRIVER
}

//===============================================================================
//              CSCInstMessage 
//===============================================================================

CSCInstMessage::CSCInstMessage():
m_Modifiers(0),
m_Opcode(0),
m_InstType(0), m_InstRev(0), m_GroupNum(0), m_pOperands(NULL), m_nOperands(0)
{
}

CSCInstMessage::~CSCInstMessage()
{
    delete m_pOperands;
}

void
CSCInstMessage::setOperands(list < unsigned int >&smOperands)
{
    list < unsigned int >::iterator i;

    delete m_pOperands;

    m_nOperands = smOperands.size();

    m_pOperands = m_nOperands ? new unsigned int[m_nOperands] : NULL;

    int j = 0;

    for (i = smOperands.begin(); i != smOperands.end(); ++i, j++)
        m_pOperands[j] = *i;
}

//////////////////////////////////////////////////////////////////////////


