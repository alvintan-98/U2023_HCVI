/*************************************************************************\
* (c) Copyright 2021-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VicModule.cpp

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "VicModule.h"
#include "VI100Globals.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/jtag/JTagMaster.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
#include <cmath>
#include <iomanip>
#include <iostream>

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::PHX_VI100::SEG1::RSC;

//#define VI100_DEBUG_TRIGGER

//--------------------------------------------------------------------------
namespace
{
  bool waitStatus(Core::RegisterBus &regBus, Core::HwStatus::ItemPtr &statItem, Core::HwStatus::Condition cmplStat, int timeout) {
    Cosmos::MicroSecDelay lvlDly;
    Core::HwStatus::TagPtr resetTag = regBus.getTag(10).get();
    resetTag->append(Core::HwStatus::Event(statItem, cmplStat), timeout);
    lvlDly |= resetTag.get();
    lvlDly.wait();
    if (cmplStat == Core::HwStatus::IsClear)
      return statItem->isClear();
    else
      return statItem->isSet();
  }

  unsigned const ddrInitTimeout = 500000; // 0.5 sec
  unsigned const firmwareBusyTimeout = 500000; // 0.5 sec
  unsigned const maxSwitchSettlingTime = 500; // 500us
  unsigned const gateOffLozWaitTime = 100000; // 0.1 sec
}

//--------------------------------------------------------------------------

VicModule::VicModule(const Core::InstrumentInfo &iInfo, const std::string& name, Core::RegisterBus &rBus, Core::JTagPort &jport, Core::I2C_Bus &i2c) :
    // InstrumentModule(iInfo, UTL_PHX_MODULE_VI100 + rBus.getName(false)),
    InstrumentModule(iInfo, name), // name = "Baseboard" or "Mezzanine"
    _eep(iInfo, getName(), i2c, 0, EepRawSize, 32),
    _idEp(new LTXC::Core::EepromSection(_eep, _eep.getName()+"-Id", IdStart, IdSize)),
    _vi100Fpga(iInfo, UTL_PHX_FPGA_NAME_VI100),
    _regBus(rBus),
    _seFpga1(iInfo, "SE_CH", "SE1"),  // the FW version selected for this FPGA will be found from the CdbInstrumentDepends.xml entry for "SE_CH"
    _seFpga2(iInfo, "SE_CH", "SE2"),
    _seFpga3(iInfo, "SE_CH", "SE3"),
    _seFpga4(iInfo, "SE_CH", "SE4"),
    _seFpga5(iInfo, "SE_CAL", "SE5"), // the FW version selected for this FPGA will be found from the CdbInstrumentDepends.xml entry for "SE_CAL"
    _seFpga6(iInfo, "SE_CAL", "SE6")  // the FW version selected for this FPGA will be found from the CdbInstrumentDepends.xml entry for "SE_CAL"
{
#ifdef VI100_TRACE_ENABLED
    std::cout<<"VicModule::VicModule, "<<_regBus.getName()<<", _state,"<<_state<<", Configured,"<<Configured<<std::endl;
#endif
    _idEp.registerId(_modId);
    iInfo.getInstr().registerEeprom(
        *new Core::EepromSection(_eep, getName() + "-Scratch", ScratchStart, ScratchSize));
    iInfo.getInstr().registerEeprom(
        *new Core::EepromSection(_eep, getName() + "-Spare", SpareStart, _eep.getSize()-SpareStart));

    // The FPGA's will get loaded in the order that they get registered
    registerFpga(_vi100Fpga);
    registerFpga(_seFpga1);
    registerFpga(_seFpga2);
    registerFpga(_seFpga3);
    registerFpga(_seFpga4);
    registerFpga(_seFpga5);
    registerFpga(_seFpga6);

    // Construct our JTag chain.  // Our fpga is a Artix,
    // The one based index of the device position in the chain is determined from the CPI JTag Port TDO output through the devices and back into the CPI JTag Port TDI
    //  This jtag device handle is used to program the FPGA.

    _seFpga1.setJTagDevice(*new Core::JTagDevice(jport, _seFpga1.getName(), 1, Core::JTagDevice::getControl("MAX10")));
    _seFpga2.setJTagDevice(*new Core::JTagDevice(jport, _seFpga2.getName(), 2, Core::JTagDevice::getControl("MAX10")));
    _seFpga3.setJTagDevice(*new Core::JTagDevice(jport, _seFpga3.getName(), 3, Core::JTagDevice::getControl("MAX10")));
    _seFpga4.setJTagDevice(*new Core::JTagDevice(jport, _seFpga4.getName(), 4, Core::JTagDevice::getControl("MAX10")));
    _seFpga5.setJTagDevice(*new Core::JTagDevice(jport, _seFpga5.getName(), 5, Core::JTagDevice::getControl("MAX10")));
    _seFpga6.setJTagDevice(*new Core::JTagDevice(jport, _seFpga6.getName(), 6, Core::JTagDevice::getControl("MAX10")));
    _vi100Fpga.setJTagDevice(*new Core::JTagDevice(jport, _vi100Fpga.getName(), 7, Core::JTagDevice::getControl("XC7A200T")));

    Phoenix::CpiRegBus &mir(static_cast<Phoenix::CpiRegBus &>(_regBus.wrappedBus()));
    // VIC_STAT
    _iPrimeBsy    = mir.registerStatusItem("PRIME_BSY",      Core::HwStatus::Busy,  VIC_STAT, VIC_STAT_PRIME_BSY,      0, true);
    _iHotSwitchErr= mir.registerStatusItem("HOTSWITCH_ERR",  Core::HwStatus::Error, VIC_STAT, VIC_STAT_HOTSWITCH_ERR,  0, true);
    _iSettleCapBsy= mir.registerStatusItem("SETTLE_CAP_BSY", Core::HwStatus::Busy,  VIC_STAT, VIC_STAT_SETTLE_CAP_BSY, 0, true);
    _iHvAuthzdErr = mir.registerStatusItem("HVAUTHZD_ERR",   Core::HwStatus::Error, VIC_STAT, VIC_STAT_HVAUTHZD_ERR,   0, true);
    _iLbPresent   = mir.registerStatusItem("LB_PRESENT",     Core::HwStatus::Info,  VIC_STAT, VIC_STAT_LB_PRESENT,     0, true);
    _iLbPresentErr= mir.registerStatusItem("LB_PRESENT_ERR", Core::HwStatus::Error, VIC_STAT, VIC_STAT_LB_PRESENT_ERR, 0, true);
    _iIclAlm      = mir.registerStatusItem("ICL_ALM",        Core::HwStatus::Error, VIC_STAT, VIC_STAT_ICL_ALM,        0, true);
    _iVclAlm      = mir.registerStatusItem("VCL_ALM",        Core::HwStatus::Error, VIC_STAT, VIC_STAT_VCL_ALM,        0, true);
    _iFastClp     = mir.registerStatusItem("FASTCLP",        Core::HwStatus::Error, VIC_STAT, VIC_STAT_FASTCLP,        0, true);
    _iFcmPgErr    = mir.registerStatusItem("FCM_PAGE_ERR",   Core::HwStatus::Error, VIC_STAT, VIC_STAT_FCM_PAGE_ERR,   0, true);
    _iAwgTrErr    = mir.registerStatusItem("AWG_TR_ERR",     Core::HwStatus::Error, VIC_STAT, VIC_STAT_AWG_TR_ERR,     0, true);
    _iAwgBusy     = mir.registerStatusItem("AWG_BUSY",       Core::HwStatus::Busy,  VIC_STAT, VIC_STAT_AWG_BUSY,       0, true);
    _iDigTrErr    = mir.registerStatusItem("DIG_TR_ERR",     Core::HwStatus::Error, VIC_STAT, VIC_STAT_DIG_TR_ERR,     0, true);
    _iUpdInv      = mir.registerStatusItem("UPD_INV",        Core::HwStatus::Info,  VIC_STAT, VIC_STAT_UPD_INV,        0, true);
    _iTimeout     = mir.registerStatusItem("TIMEOUT",        Core::HwStatus::Error, VIC_STAT, VIC_STAT_TIMEOUT,        0, true);
    _iRailOvfUnf  = mir.registerStatusItem("RAIL_OVF_UNF",   Core::HwStatus::Info,  VIC_STAT, VIC_STAT_RAIL_OVF_UNF,   0, true);
    _iRailBsy     = mir.registerStatusItem("RAIL_BSY",       Core::HwStatus::Busy,  VIC_STAT, VIC_STAT_RAIL_BSY,       0, true);
    _iPllLock     = mir.registerStatusItem("PLL_LOCK",       Core::HwStatus::Info,  VIC_STAT, VIC_STAT_PLL_LOCK,       0, true);
    _iOverPower   = mir.registerStatusItem("OVERPOWER",      Core::HwStatus::Error, VIC_STAT, VIC_STAT_OVERPOWER,      0, true);
    _iOvfUnf      = mir.registerStatusItem("OVF_UNF",        Core::HwStatus::Info,  VIC_STAT, VIC_STAT_OVF_UNF,        0, true);
    _iHvauthzd    = mir.registerStatusItem("HVAUTHZD",       Core::HwStatus::Info,  VIC_STAT, VIC_STAT_HVAUTHZD,       0, true);
    _iConBsy      = mir.registerStatusItem("CON_BSY",        Core::HwStatus::Busy,  VIC_STAT, VIC_STAT_CON_BSY,        0, true);
    _iCaptureBsy  = mir.registerStatusItem("CAPTURE_BSY",    Core::HwStatus::Busy,  VIC_STAT, VIC_STAT_CAPTURE_BSY,    0, true);
    _DdrInit      = mir.registerStatusItem("DDR_INIT",       Core::HwStatus::Info,  VIC_STAT, VIC_STAT_DDR_INIT,       0, true);
    _iBistErr     = mir.registerStatusItem("BIST_ERR",       Core::HwStatus::Error, VIC_STAT, VIC_STAT_BIST_ERR,       0, true);
    _iTdTransient = mir.registerStatusItem("TD_TRANSIENT",   Core::HwStatus::Info,  VIC_STAT, VIC_STAT_TD_TRANSIENT,   0, true);
    _iTmrBsy      = mir.registerStatusItem("TMR_BSY",        Core::HwStatus::Busy,  VIC_STAT, VIC_STAT_TMR_BSY,        0, true);
    _iFrwErr      = mir.registerStatusItem("FRW_ERR",        Core::HwStatus::Error, VIC_STAT, VIC_STAT_FRW_ERR,        0, true);
    _iBusy        = mir.registerStatusItem("BUSY",           Core::HwStatus::Busy,  VIC_STAT, VIC_STAT_BUSY,           0, true);
}

VicModule::~VicModule()
{
#ifdef VI100_TRACE_ENABLED
    std::cout<<"VicModule::~VicModule, "<<_regBus.getName()<<", _state,"<<_state<<", Configured,"<<Configured<<std::endl;
#endif
}

//--------------------------------------------------------------------------
Core::Eeprom* VicModule::findEeprom(const std::string &name, std::string *nameList)
{
    Cosmos::Token tok(name.c_str()); // Convert to token to make case-insensitive.
    if (tok == "Id") return &_eep;
    if (nameList && name.empty()) *nameList = "Id";
    return 0;
}

//--------------------------------------------------------------------------
bool VicModule::isProgrammed() const
{
    return _vi100Fpga.jTagDevice()->isProgrammed();
}

//--------------------------------------------------------------------------
bool VicModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
#ifdef VI100_TRACE_ENABLED
    std::cout<<"VicModule::isAlive, "<<_regBus.getName()<<", _state,"<<_state<<", Configured,"<<Configured<<std::endl;
#endif
    bool alive(false);
    if (_state >= Configured){
        //wait for XDB of VI100
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_regBus);
        unsigned int dbgMask = FPGA_DIAG_N0 |
                               FPGA_DIAG_N1 |
                               FPGA_DIAG_B1 |
                               FPGA_DIAG_B2 |
                               FPGA_DIAG_B3 ;
        reg.write(FPGA_DIAG, 0xa382);  // Try to talk to FPGA fpga regs.
        unsigned int hwr1 = reg.read(FPGA_REV);
        unsigned int dbg1 = reg.read(FPGA_DIAG);
        reg.write(FPGA_DIAG, 0xdb91);
        unsigned int hwr2 = reg.read(FPGA_REV);
        unsigned int dbg2 = reg.read(FPGA_DIAG);
        alive = ((hwr1 == hwr2)              &&
                ((dbg1 & dbgMask) == 0xa382) &&
                ((dbg2 & dbgMask) == 0xdb91));
    }
    if (str!=NULL){
        *str << getStateString(alive);
    }
    return alive || hwc.isSimMode();
}

//--------------------------------------------------------------------------
bool VicModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
#ifdef VI100_TRACE_ENABLED
    std::cout<<"VicModule::checkAndClearStatus, "<<_regBus.getName()<<", _state,"<<_state<<", Configured,"<<Configured<<std::endl;
#endif
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    if (reg.isSimMode()) return false;

    if ( false == isProgrammed() ) {
#ifdef VI100_TRACE_ENABLED
      std::cout<<"Warning => VIC FPGA is not programmed!"<<std::endl;
#endif
      return false;
    }

    std::ostringstream detail;

    reg.setRegisterBus(_regBus); // use reg.setRegisterBus(_regBus) to setup access to global non-resource based registers in the segment
    Core::SitelessHwResource segRsrc(_regBus.getRsrcId()); // use reg.setResource(segRsrc) to setup access to write to all channels in the segment
    Core::SitelessHwResource firstSegRsrc(segRsrc.getFirstResourceItem());
    Core::Resource Seg1BankRsrc(VI100_BANK_RESOURCES_SEG1);
    int segNum(Seg1BankRsrc.hasIntersect(firstSegRsrc) ? 1 : 2);

    unsigned int status(reg.read(VIC_STAT)); // Read the raw status
    if ( (status & DEADBAD_MASK) == DEADBAD_VAL ) {
      detail << "VI100STAT_Seg" << segNum << "(0x" << std::hex << status << std::dec << ")";
      estat.insertError(getSlotId(), 0x40000010, detail.str());
      return true;  //if DEADBAD occurred, do not try to do anything else with this segment.
    }

#ifdef VI100_TRACE_ENABLED
    if ( _iPrimeBsy->isSet() ) {
      std::cout<<"Warning => _iPrimeBsy->isSet()"<<std::endl;
    }
    if ( _iSettleCapBsy->isSet() ) {
      std::cout<<"Warning => _iSettleCapBsy->isSet()"<<std::endl;
    }
#endif

    // SPR194758 : Only want to end up reporting persistant clamp alarms
    // So if either is active, clear them and if they reassert (or don't clear) then they will get reported later in this method.
    if ( _iIclAlm->isSet() || _iVclAlm->isSet() ) {
        reg.write(VIC_ICL_ALM, (VIC_ICL_ALM_SRC  | VIC_ICL_ALM_SNK));
        reg.write(VIC_VCL_ALM, (VIC_VCL_ALM_HIGH | VIC_VCL_ALM_LOW));
        hwc.usDelay().wait(reg.getTag(0).get());  // send tag and wait for it to return; will cause status poller to update.
    }

    if ( _iRailOvfUnf->isSet() ) {
#ifdef VI100_TRACE_ENABLED
      std::cout<<"Warning => _iRailOvfUnf->isSet()"<<std::endl;
#endif
      Core::Resource segBankRsrc(segRsrc);
      if ( 1 == segNum ) {
        segBankRsrc &= Seg1BankRsrc;
      } else {
        Core::Resource Seg2BankRsrc(VI100_BANK_RESOURCES_SEG2);
        segBankRsrc &= Seg2BankRsrc;
      }

      reg.setResource(segBankRsrc); // Talk to all banks in the segment
      reg.write(RAIL_COR, RAIL_COR_OVF_UNF);
      hwc.usDelay().wait(reg.getTag(0).get());  // send tag and wait for it to return; will cause status poller to update.
#ifdef VI100_TRACE_ENABLED
      if ( _iRailOvfUnf->isSet() )
        std::cout<<"Warning => _iRailOvfUnf->isSet() did not clear!"<<std::endl;
#endif
    }

    bool ddrInitDone(_DdrInit->isSet());
    if ( !ddrInitDone ) {
      ddrInitDone = waitStatus(_regBus, _DdrInit, Core::HwStatus::IsSet, ddrInitTimeout);
    }

    if (_iPrimeBsy->isClear()     &&
        _iHotSwitchErr->isClear() &&
        _iSettleCapBsy->isClear() &&
        _iHvAuthzdErr->isClear()  &&
        _iLbPresentErr->isClear() &&
        _iIclAlm->isClear()       &&
        _iVclAlm->isClear()       &&
        _iFastClp->isClear()      &&
        _iFcmPgErr->isClear()     &&
        _iAwgTrErr->isClear()     &&
        _iAwgBusy->isClear()      &&
        _iDigTrErr->isClear()     &&
        _iUpdInv->isClear()       &&
        _iTimeout->isClear()      &&
        _iRailOvfUnf->isClear()   &&
        _iRailBsy->isClear()      &&
        _iPllLock->isSet()        &&
        _iOverPower->isClear()    &&
        _iOvfUnf->isClear()       &&
        _iConBsy->isClear()       &&
        _iCaptureBsy->isClear()   &&
        ddrInitDone               &&
        _iBistErr->isClear()      &&
        _iTdTransient->isClear()  &&
        _iTmrBsy->isClear()       &&
        _iFrwErr->isClear()       &&
        _iBusy->isClear())
        return false; // return if no further status to process

    reg.setRegisterBus(_regBus);
    status = reg.read(VIC_STAT); // Reread the raw status as it may have changed e.g. based on clearing transient ICL or VCL conditions above
    detail << "VI100STAT_Seg" << segNum << "(0x" << std::hex << status << std::dec << "):";

    auto rptChanInfo = [&detail, &segNum](const char *msg, const uint32_t segChanMask, const uint32_t chMask = 0x1, const int shiftL = 1) -> void {
        if ( 0 != segChanMask ) {
            const int baseCh(1 + ((segNum-1) * MAX_CHANNELS_PER_SEGMENT));
            detail << "\n    " << msg << " Ch# :";
            for ( uint32_t chIdx(0), mask(chMask); chIdx < MAX_CHANNELS_PER_SEGMENT; ++chIdx, mask <<= shiftL ) {
                if ( segChanMask & mask ) {
                    detail << " " << (baseCh + chIdx);
                }
            }
        }
    };

#if 0
    // report significant bits (from MSB -> LSB)                      // can be cleared by ...
    if (status & VIC_STAT_PRIME_BSY)     detail << " PRIME_BSY";      // no register to clear this
    if (status & VIC_STAT_HOTSWITCH_ERR) detail << " HOTSWITCH_ERR";  // HOTSWITCH_CHK_OPEN_ERR[0]=1 & HOTSWITCH_CHK_CLOSE_ERR[0]=1
    if (status & VIC_STAT_SETTLE_CAP_BSY)detail << " SETTLE_CAP_BSY"; // don't clear as this capture is for debugging and may be needed to complete the debugging
    if (status & VIC_STAT_HVAUTHZD_ERR)  detail << " HVAUTHZD_ERR";   // RAIL_CSR.HVAUTHZD_ERR1/2/3/4
    if (status & VIC_STAT_LB_PRESENT_ERR)detail << " LB_PRESENT_ERR"; // VIC_SAFETY.LB_PRESENT_ERR
    if (status & VIC_STAT_ICL_ALM)       detail << " ICL_ALM";        // VIC_ICL_ALM.SRC & VIC_ICL_ALM.SNK
    if (status & VIC_STAT_VCL_ALM)       detail << " VCL_ALM";        // VIC_VCL_ALM.SRC & VIC_VCL_ALM.SNK
    if (status & VIC_STAT_FASTCLP)       detail << " FASTCLP";        // VIC_FASTCLP_FCM_ERR
    if (status & VIC_STAT_FCM_PAGE_ERR)  detail << " FCM_PAGE_ERR";   // VIC_FASTCLP_FCM_ERR
    if (status & VIC_STAT_AWG_TR_ERR)    detail << " AWG_TR_ERR";     // AWG_CSR.TR_ERR
    if (status & VIC_STAT_AWG_BUSY)      detail << " AWG_BUSY";       // AWG_CSR.ARM = 0 & AWG_CSR.RUN = 0
    if (status & VIC_STAT_DIG_TR_ERR)    detail << " DIG_TR_ERR";     // SAMPLE_CNT.DIG_TR_ERR
    if (status & VIC_STAT_UPD_INV)       detail << " UPD_INV";        // DUT_CONNECT.UPD_INV
    if (status & VIC_STAT_TIMEOUT)       detail << " TIMEOUT";        // ACT_SETTLE.TIMEOUT
    if (status & VIC_STAT_RAIL_OVF_UNF)  detail << " RAIL_OVF_UNF";   // RAIL_COR_OVF_UNF
    if (status & VIC_STAT_RAIL_BSY)      detail << " RAIL_BSY";       // no register to clear this
    if (!(status & VIC_STAT_PLL_LOCK))   detail << " PLL_LOCK";       // no register to clear this
    if (status & VIC_STAT_OVERPOWER)     detail << " OVERPOWER";      // DBG_POWER_CHK.OVERPOWER
    if (status & VIC_STAT_OVF_UNF)       detail << " OVF_UNF";        // DIG_MV_DATA.OVF_UNF & DIG_MI_DATA.OVF_UNF
    if (status & VIC_STAT_CON_BSY)       detail << " CON_BSY";        // no register to clear this, wait for 0.5sec
    if (status & VIC_STAT_CAPTURE_BSY)   detail << " CAPTURE_BSY";    // DIG_CSR.EN = 0 & DIG_CSR.TR = 0
    if (!(status & VIC_STAT_DDR_INIT))   detail << " DDR_INIT_DONE";  // no register to clear this, wait for 0.5sec
    if (status & VIC_STAT_BIST_ERR)      detail << " BIST_ERR";       // DDR_BIST_CSR.START, but should we do that??
    if (status & VIC_STAT_TD_TRANSIENT)  detail << " TD_TRANSIENT";   // FIXME, future sprint
    if (status & VIC_STAT_TMR_BSY)       detail << " TMR_BSY";        // ACT_SETTLE.TIMEOUT
    if (status & VIC_STAT_FRW_ERR)       detail << " FRW_ERR";        // mirror of all *_ERR fields
    if (status & VIC_STAT_BUSY)          detail << " BUSY";           // mirror of TMR_BSY, CON_BSY, RAIL_CSR.RAIL_SETTLE_BSY, FDAC/CDAC
#else
    // report significant bits in MSB->LSB order within type order of Errors, Alarms, Busy
    // Errors:                                                        // can be cleared by ...
    if (status & VIC_STAT_HOTSWITCH_ERR) detail << " HOTSWITCH_ERR";  // HOTSWITCH_CHK_OPEN_ERR[0]=1 & HOTSWITCH_CHK_CLOSE_ERR[0]=1
    if (status & VIC_STAT_HVAUTHZD_ERR)  detail << " HVAUTHZD_ERR";   // RAIL_CSR.HVAUTHZD_ERR1/2/3/4
    if (status & VIC_STAT_LB_PRESENT_ERR)detail << " LB_PRESENT_ERR"; // VIC_SAFETY.LB_PRESENT_ERR
    if (status & VIC_STAT_FCM_PAGE_ERR)  detail << " FCM_PAGE_ERR";   // VIC_FASTCLP_FCM_ERR
    if (!(status & VIC_STAT_PLL_LOCK))   detail << " PLL_LOCK";       // no register to clear this
    if (status & VIC_STAT_OVERPOWER)     detail << " OVERPOWER";      // DBG_POWER_CHK.OVERPOWER
    if (!(status & VIC_STAT_DDR_INIT))   detail << " DDR_INIT_DONE";  // no register to clear this, wait for 0.5sec
    if (status & VIC_STAT_BIST_ERR)      detail << " BIST_ERR";       // DDR_BIST_CSR.START, but should we do that??
    if (status & VIC_STAT_FRW_ERR)       detail << " FRW_ERR";        // mirror of all *_ERR fields
    // Alarms:                                                        // can be cleared by ...
    if (status & VIC_STAT_ICL_ALM)       detail << " ICL_ALM";        // VIC_ICL_ALM.SRC & VIC_ICL_ALM.SNK
    if (status & VIC_STAT_VCL_ALM)       detail << " VCL_ALM";        // VIC_VCL_ALM.SRC & VIC_VCL_ALM.SNK
    if (status & VIC_STAT_FASTCLP)       detail << " FASTCLP";        // VIC_FASTCLP_FCM_ERR
    if (status & VIC_STAT_AWG_TR_ERR)    detail << " AWG_TR_ERR";     // AWG_CSR.TR_ERR
    if (status & VIC_STAT_DIG_TR_ERR)    detail << " DIG_TR_ERR";     // SAMPLE_CNT.DIG_TR_ERR
    if (status & VIC_STAT_UPD_INV)       detail << " UPD_INV";        // DUT_CONNECT.UPD_INV
    if (status & VIC_STAT_TIMEOUT)       detail << " TIMEOUT";        // ACT_SETTLE.TIMEOUT
    if (status & VIC_STAT_RAIL_OVF_UNF)  detail << " RAIL_OVF_UNF";   // RAIL_COR_OVF_UNF
    if (status & VIC_STAT_OVF_UNF)       detail << " OVF_UNF";        // DIG_MV_DATA.OVF_UNF & DIG_MI_DATA.OVF_UNF
    if (status & VIC_STAT_TD_TRANSIENT)  detail << " TD_TRANSIENT";   // FIXME, future sprint
    // Busy:                                                          // can be cleared by ...
    if (status & VIC_STAT_PRIME_BSY)     detail << " PRIME_BSY";      // no register to clear this
    if (status & VIC_STAT_SETTLE_CAP_BSY)detail << " SETTLE_CAP_BSY"; // don't clear as this capture is for debugging and may be needed to complete the debugging
    if (status & VIC_STAT_AWG_BUSY)      detail << " AWG_BUSY";       // AWG_CSR.ARM = 0 & AWG_CSR.RUN = 0
    if (status & VIC_STAT_RAIL_BSY)      detail << " RAIL_BSY";       // no register to clear this
    if (status & VIC_STAT_CON_BSY)       detail << " CON_BSY";        // no register to clear this, wait for 0.5sec
    if (status & VIC_STAT_CAPTURE_BSY)   detail << " CAPTURE_BSY";    // DIG_CSR.EN = 0 & DIG_CSR.TR = 0
    if (status & VIC_STAT_TMR_BSY)       detail << " TMR_BSY";        // ACT_SETTLE.TIMEOUT
    if (status & VIC_STAT_BUSY)          detail << " BUSY";           // mirror of TMR_BSY, CON_BSY, RAIL_CSR.RAIL_SETTLE_BSY, FDAC/CDAC
#endif

    // clear active status bits that can be cleared (don't ignore consideration and completeness of the ordering)
    // FIXME: determine if the correct completeness is accomplished, i.e. what else might need to be added/changed to accomplish the clearing of a status bit.

    if (status & VIC_STAT_HOTSWITCH_ERR) {
        unsigned int hotSwitchChk(reg.read(HOTSWITCH_CHK)); // Read the raw status
        rptChanInfo("Stale (Latched) Hot Switch detected opening HF", ((hotSwitchChk & HOTSWITCH_CHK_OPEN_ERR) >> HOTSWITCH_CHK_OPEN_ERR_OFFSET));
        rptChanInfo("Stale (Latched) Hot Switch detected closing HF", ((hotSwitchChk & HOTSWITCH_CHK_CLOSE_ERR) >> HOTSWITCH_CHK_CLOSE_ERR_OFFSET));

        reg.write(HOTSWITCH_CHK, hotSwitchChk);  // Clear the hot switch detected flags
#ifdef VI100_TRACE_ENABLED
        hwc.usDelay().wait(reg.getTag(0).get());  // send tag and wait for it to return; will cause status poller to update.
        if (_iHotSwitchErr->isSet() ) {
            std::cout<<"Warning => HOTSWITCH_CHK did not clear!"<<std::endl;
        }
#endif
    }

    if (status & VIC_STAT_HVAUTHZD_ERR) {
        reg.write(RAIL_CSR, RAIL_CSR_HVAUTHZD_ERR1 | RAIL_CSR_HVAUTHZD_ERR2 | RAIL_CSR_HVAUTHZD_ERR3 | RAIL_CSR_HVAUTHZD_ERR4);
    }

    if (status & VIC_STAT_LB_PRESENT_ERR) {
        reg.write(VIC_SAFETY, VIC_SAFETY_LB_PRESENT_ERR);
    }

    if (status & VIC_STAT_AWG_BUSY) {
        unsigned int awgBusyStatus(reg.read(VIC_AWG_BSY)); // Read the raw status
        rptChanInfo("Active Waveform not stopped", (awgBusyStatus & 0x0000FFFF));

        reg.setResource(segRsrc); // write all resources per segment on per resource registers
        reg.write(AWG_CSR, AWG_CSR_ARM_WE | AWG_CSR_RUN_WE);
    }

    if (status & VIC_STAT_OVERPOWER) {
        reg.setResource(segRsrc); // write all resources per segment on per resource registers
        reg.write(DBG_POWER_CHK, DBG_POWER_CHK_OVERPOWER);
    }

    reg.setRegisterBus(_regBus);

    if (status & VIC_STAT_ICL_ALM) {
        unsigned int iclStatus(reg.read(VIC_ICL_ALM)); // Read the raw status
        rptChanInfo("Active Isrc Clamped", ((iclStatus & VIC_ICL_ALM_SRC) >> VIC_ICL_ALM_SRC_OFFSET));
        rptChanInfo("Active Isnk Clamped", ((iclStatus & VIC_ICL_ALM_SNK) >> VIC_ICL_ALM_SNK_OFFSET));

        reg.write(VIC_ICL_ALM, VIC_ICL_ALM_SRC | VIC_ICL_ALM_SNK);
    }

    if (status & VIC_STAT_VCL_ALM) {
        unsigned int vclStatus(reg.read(VIC_VCL_ALM)); // Read the raw status
        rptChanInfo("Active Vclamp Clamped High", ((vclStatus & VIC_VCL_ALM_HIGH) >> VIC_VCL_ALM_HIGH_OFFSET));
        rptChanInfo("Active Vclamp Clamped Low",  ((vclStatus & VIC_VCL_ALM_LOW) >> VIC_VCL_ALM_LOW_OFFSET));

        reg.write(VIC_VCL_ALM, VIC_VCL_ALM_HIGH | VIC_VCL_ALM_LOW);
    }

    if (status & (VIC_STAT_FASTCLP | VIC_STAT_FCM_PAGE_ERR) ) {
        unsigned int fastClamp_FcmErr_Status(reg.read(VIC_FASTCLP_FCM_ERR)); // Read the raw status
        rptChanInfo("Latched OverCurrent (Fast Clamp) detected", ((fastClamp_FcmErr_Status & VIC_FASTCLP_FCM_ERR_FASTCLP) >> VIC_FASTCLP_FCM_ERR_FASTCLP_OFFSET));
        rptChanInfo("Latched FCM Page Err detected", ((fastClamp_FcmErr_Status & VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR) >> VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR_OFFSET));

        // clear VIC_FASTCLP_FCM_ERR by writing the set bits
        reg.write(VIC_FASTCLP_FCM_ERR, fastClamp_FcmErr_Status);
#ifdef VI100_TRACE_ENABLED
        hwc.usDelay().wait(reg.getTag(0).get());  // send tag and wait for it to return; will cause status poller to update.
        if (_iFastClp->isSet()) {
            std::cout<<"Warning => Overcurrent (Fast Clamp) did not clear!"<<std::endl;
        }
        if (_FcmPgErr->isSet()) {
            std::cout<<"Warning => FCM Page Err did not clear!"<<std::endl;
        }
#endif
    }

    if (status & VIC_STAT_AWG_TR_ERR) {
        unsigned int awgTrErrStatus(reg.read(VIC_AWG_TR_STAT)); // Read the raw status
        rptChanInfo("Latched AWG Trigger Err detected", awgTrErrStatus, VIC_AWG_TR_STAT_CH1_ERR, 2);

        // clear AWG_CSR.TR_ERR by writing 3
        reg.setResource(segRsrc); // write all resources per segment on per resource registers
        reg.write(AWG_CSR, AWG_CSR_TR_ERR);
    }

    if ((status & VIC_STAT_TIMEOUT) || (status & VIC_STAT_TMR_BSY)) {
        // FS 0.44 section 4.15.1.2 SW can clear global reg TMR_BSY and VIC_CHAN_BSY and channel timeout with RC bit in ACT_SETTLE
        // FS 0.45 history, clearing ACT_SETTLE.TIMEOUT will also clear VIC_STAT.TIMEOUT
        // FS 0.64, VIC_CHAN_BSY is only relevant for channels that have an associated bit set to 1 in VIC_SETTLE.
        // clear ACT_SETTLE.TIMEOUT and don't change ACT_SETTLE.VAL
        reg.setResource(segRsrc); // write all resources per segment on per resource registers
        reg.write(ACT_SETTLE, ACT_SETTLE_TIMEOUT);
    }

    if (status & VIC_STAT_CAPTURE_BSY) {
        reg.setRegisterBus(_regBus);
        unsigned int digBusyStatus(reg.read(VIC_CAPTURE_TD_STAT)); // Read the raw status
        rptChanInfo("Active Capture not stopped", ((digBusyStatus & VIC_CAPTURE_TD_STAT_CAPTURE_BSY) >> VIC_CAPTURE_TD_STAT_CAPTURE_BSY_OFFSET));

        reg.setResource(segRsrc); // write all resources per segment on per resource registers
        reg.write(DIG_CSR, DIG_CSR_EN_WE | DIG_CSR_TR_WE);
    }

    if (status & VIC_STAT_DIG_TR_ERR) {
        reg.setRegisterBus(_regBus);
        unsigned int digTrErrStatus(reg.read(VIC_DIG_TR_STAT)); // Read the raw status
        rptChanInfo("Latched DIG Trigger Err detected", digTrErrStatus, VIC_DIG_TR_STAT_CH1_ERR, 2);

        // clear SAMPLE_CNT.DIG_TR_ERR by writing 3
        reg.setResource(segRsrc); // write all resources per segment on per resource registers
        reg.write(SAMPLE_CNT, SAMPLE_CNT_DIG_TR_ERR);
    }

    // the clearing should happen only in the case of no active capture.
    if (status & VIC_STAT_OVF_UNF) {
        reg.setRegisterBus(_regBus);
        unsigned int digSatStatus(reg.read(VIC_OVF_STAT)); // Read the raw status
        rptChanInfo("Latched DIG Saturated", ((digSatStatus & VIC_OVF_STAT_OVF_UNF) >> VIC_OVF_STAT_OVF_UNF_OFFSET));

        reg.setResource(segRsrc); // write all resources per segment on per resource registers
        reg.write(DIG_MV_DATA, DIG_MV_DATA_OVF_UNF);
        reg.write(DIG_MI_DATA, DIG_MI_DATA_OVF_UNF);
    }

    if (status & VIC_STAT_UPD_INV) {
        // Avoid register I/O to the Connect Block while the connect block is busy.
        // Otherwise a DEADBAD may occur due to VIC not responding to the CPIn within 10ms (e.g. VIC settle time handling may take longer than 10ms).
        if (status & VIC_STAT_CON_BSY) {
            hwc.usDelay().wait(reg.getTag(firmwareBusyTimeout).get());
        }
        if (_iConBsy->isClear()) {
            reg.setResource(segRsrc); // write all resources per segment on per resource registers
            //need to make certain the channels are in GATE_OFF_LOZ state before issuing the UPD_INV request
            reg.write(DUT_CONNECT,
                      DUT_CONNECT_GATE_WE      | (DUT_CONNECT_GATE_RESET      << DUT_CONNECT_GATE_OFFSET     ) |
                      DUT_CONNECT_GATE_MODE_WE | (DUT_CONNECT_GATE_MODE_RESET << DUT_CONNECT_GATE_MODE_OFFSET));

            //wait 100ms between a GATE_OFF_LOZ request and the UPD_INV request
            //N.B. issuing the GATE_OFF_LOZ request will cause CON_BSY to go active again
            hwc.usDelay().wait(reg.getTag(gateOffLozWaitTime).get());

            if (_iConBsy->isClear()) {
                reg.write(DUT_CONNECT, DUT_CONNECT_UPD_INV); // This should make CON_BSY go active again
            }
        }
    }

    estat.insertError(getSlotId(), 0x40000010, detail.str());
    return true;
}

//--------------------------------------------------------------------------
// Update design revs for already programmed fpgas
void VicModule::configInitialize(Core::HWContext& hwc, Core::InstrumentConfig::ConfigMode cmode)
{
#ifdef VI100_TRACE_ENABLED
    std::cout<<"VicModule::configInitialize entry, "<<_regBus.getName()<<", _state,"<<_state<<", Configured,"<<Configured<<std::endl;
#endif
    bool fpgaProgrammed(false);
    unsigned int revMask(FPGA_REV_MAJOR | FPGA_REV_MINOR | FPGA_REV_REV);
    if (_vi100Fpga.jTagDevice()->isProgrammed()){
      Core::Register &reg(hwc.getRegister());
      reg.setRegisterBus(_regBus);
      unsigned int designRev(reg.read(FPGA_REV));
      unsigned int pureRev(designRev & revMask);
      setFpgaDesignRev(_vi100Fpga, designRev, pureRev);
      fpgaProgrammed = true;
    }

    // All the Serial Expansion (SE) FPGAs firmware is loaded from the device
    // eeprom, so should always be programmed after the inital load
    if(_seFpga1.jTagDevice()->isProgrammed()){
      unsigned int designRev(_seFpga1.jTagDevice()->userCode());
      unsigned int pureRev(designRev & revMask);
      setFpgaDesignRev(_seFpga1,designRev, pureRev);
      fpgaProgrammed = true;
    }

    if(_seFpga2.jTagDevice()->isProgrammed()){
      unsigned int designRev(_seFpga2.jTagDevice()->userCode());
      unsigned int pureRev(designRev & revMask);
      setFpgaDesignRev(_seFpga2,designRev, pureRev);
      fpgaProgrammed = true;
    }

    if(_seFpga3.jTagDevice()->isProgrammed()){
      unsigned int designRev(_seFpga3.jTagDevice()->userCode());
      unsigned int pureRev(designRev & revMask);
      setFpgaDesignRev(_seFpga3,designRev, pureRev);
      fpgaProgrammed = true;
    }

    if(_seFpga4.jTagDevice()->isProgrammed()){
      unsigned int designRev(_seFpga4.jTagDevice()->userCode());
      unsigned int pureRev(designRev & revMask);
      setFpgaDesignRev(_seFpga4,designRev, pureRev);
      fpgaProgrammed = true;
    }

    if(_seFpga5.jTagDevice()->isProgrammed()){
      unsigned int designRev(_seFpga5.jTagDevice()->userCode());
      unsigned int pureRev(designRev & revMask);
      setFpgaDesignRev(_seFpga5,designRev, pureRev);
      fpgaProgrammed = true;
    }

    if(_seFpga6.jTagDevice()->isProgrammed()){
      unsigned int designRev(_seFpga6.jTagDevice()->userCode());
      unsigned int pureRev(designRev & revMask);
      setFpgaDesignRev(_seFpga6,designRev, pureRev);
      fpgaProgrammed = true;
    }
    // Set the state to Configured so it can advance if any of the fpgas are
    // loaded. If the FW Revision does not match, it will reload firmware
    // for those FPGAs only. Only return NeedsFpga if none of the FPGAs are
    // loaded.
    _state = ((fpgaProgrammed) ? Configured : NeedsFpga);
}
//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void VicModule::configFinalize(Core::HWContext &hwc, const Core::InstrumentConfig::ConfigMode cmode)
{
#ifdef VI100_TRACE_ENABLED
    std::cout<<"VicModule::configFinalize entry, "<<_regBus.getName()<<", _state,"<<_state<<", Configured,"<<Configured<<std::endl;
#endif
    if (_state != Configured){
        return; // Do no redo other than first time.
    }

    // Issue a reset on our external interface, Not the HW / Instrument itself.
    static_cast<Phoenix::CpiRegBus&>(_regBus.wrappedBus()).resetExternalInterface(hwc.getRegister());

    if (isAlive(hwc)) {
        _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_regBus);
        unsigned int revMask(FPGA_REV_MAJOR | FPGA_REV_MINOR | FPGA_REV_REV);

        unsigned int designRev(reg.read(FPGA_REV));
        unsigned int pureRev(designRev & revMask);
        setFpgaDesignRev(_vi100Fpga, designRev, pureRev);

        // Re-validate the JTAG chain(s) containing the SE devices (UserCode based revision info)
        // so that their version info gets updated if they did not contain a previously loaded image or they were reloaded with a different image;
        // otherwise the version reported is what was detected when the JTag chain was initially probed.
        {
            Core::JTagPort *SEPortSeg1(getInstrInfo().getInstr().getBus().findJTagPort("JTag1_1"));
            if (SEPortSeg1)
                SEPortSeg1->master().validatePorts(hwc);

            Core::JTagPort *SEPortSeg2(getInstrInfo().getInstr().getBus().findJTagPort("JTag2_0"));
            if (SEPortSeg2)
                SEPortSeg2->master().validatePorts(hwc);
        }

        {
            unsigned int designRev(_seFpga1.jTagDevice()->userCode());
            unsigned int pureRev(designRev & revMask);
            setFpgaDesignRev(_seFpga1,designRev, pureRev);
        }
        {
            unsigned int designRev(_seFpga2.jTagDevice()->userCode());
            unsigned int pureRev(designRev & revMask);
            setFpgaDesignRev(_seFpga2,designRev, pureRev);
        }

        {
            unsigned int designRev(_seFpga3.jTagDevice()->userCode());
            unsigned int pureRev(designRev & revMask);
            setFpgaDesignRev(_seFpga3,designRev, pureRev);
        }
        {
            unsigned int designRev(_seFpga4.jTagDevice()->userCode());
            unsigned int pureRev(designRev & revMask);
            setFpgaDesignRev(_seFpga4,designRev, pureRev);
        }

        {
            unsigned int designRev(_seFpga5.jTagDevice()->userCode());
            unsigned int pureRev(designRev & revMask);
            setFpgaDesignRev(_seFpga5,designRev, pureRev);
        }

        {
            unsigned int designRev(_seFpga6.jTagDevice()->userCode());
            unsigned int pureRev(designRev & revMask);
            setFpgaDesignRev(_seFpga6,designRev, pureRev);
        }

        _idEp.updateInstrId(hwc);
    }
    else if (_state != NeedsFpga) {
        // Let NeedsFpga state remain if already set.
        _state = ConfigError;
    }
#ifdef VI100_TRACE_ENABLED
    std::cout<<"VicModule::configFinalize exit, "<<_regBus.getName()<<", _state,"<<_state<<", Configured,"<<Configured<<std::endl;
#endif
}

void VicModule::selfInit(Core::HWContext &hwc)
{
#ifdef VI100_TRACE_ENABLED
    std::cout<<"VicModule::selfInit, "<<_regBus.getName()<<", _state,"<<_state<<", Configured,"<<Configured<<std::endl;
#endif
    if ( false == isProgrammed() ) {
#ifdef VI100_TRACE_ENABLED
      std::cout<<"Warning => VicModule::selfInit, VIC FPGA is not programmed!"<<std::endl;
#endif
      return;
    }

    setRailsToMinSpan(hwc);

    Core::Resource allRsrc(_regBus.getRsrcId());
    Core::Register &reg(hwc.getRegister());
    // The following registers are per resource (channel)
    reg.setResource(allRsrc); // Talk to all channels

    // For 979-1855-04 and 979-1854-01 and newer revs, initialize the LS
    // switches to connect 0.5ohm switch (active low)
    int variationId = std::stoul (getInstrInfo().getInstr().getId().variationId(), nullptr, 0);
    bool initLsSwitch(false);
    if (getInstrInfo().getInstr().getId().partNum() == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_16) {
      if (variationId >= PHX_VI100::MINIMUM_NEW_VI100_16_VARIATION_ID)
        initLsSwitch = true;
    }
    else if (getInstrInfo().getInstr().getId().partNum() == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_32) {
      if (variationId >= PHX_VI100::MINIMUM_NEW_VI100_32_VARIATION_ID)
        initLsSwitch = true;
    }

    if (initLsSwitch) {
      reg.write(SW_CAL, SW_CAL_HS_LS_MUX_0_WE |
                        SW_CAL_HS_LS_MUX_1 | SW_CAL_HS_LS_MUX_1_WE |
                        SW_CAL_HS_LS_MUX_2 | SW_CAL_HS_LS_MUX_2_WE );
    }

#ifdef VI100_DEBUG_TRIGGER
    std::cout <<" init ITRG_CSR"
              << "\n  b4, P,0x" << std::hex << reg.read(ITRG_CSR_P);
    reg.write(ITRG_CSR_P, ITRG_CSR_P_NUM_WE);
    for (unsigned idx(0); idx < ITRG_CSR_DEPTH; ++idx) {
        std::cout << ", P"<<(reg.read(ITRG_CSR_P) & ITRG_CSR_P_NUM);
        std::cout <<",0x" << reg.read(ITRG_CSR); // separate line because ITRG_CSR_P auto-incr
    }
#endif
    // ITRG_CSR hydrant of 8 locations
    // Warning: issueLocalReset() called in VI100Instrument::selfInit() resets to 0, not ITRG_CSR_DLY_RESET=10, so force init here
    reg.write(ITRG_CSR_P, ITRG_CSR_P_NUM_WE); // auto-increments at wr/rd
    for (unsigned idx(0); idx < ITRG_CSR_DEPTH; ++idx)
        reg.write(ITRG_CSR, ITRG_CSR_DLY_WE | (0 << ITRG_CSR_DLY_OFFSET)); //Change from ITRG_CSR_DLY_RESET to 0
#ifdef VI100_DEBUG_TRIGGER
    std::cout << "\n  af, P,0x" << reg.read(ITRG_CSR_P);
    reg.write(ITRG_CSR_P, ITRG_CSR_P_NUM_WE);
    for (unsigned idx(0); idx < ITRG_CSR_DEPTH; ++idx) {
        std::cout << ", P"<<(reg.read(ITRG_CSR_P) & ITRG_CSR_P_NUM);
        std::cout <<",0x" << reg.read(ITRG_CSR); // separate line because ITRG_CSR_P auto-incr
    }
    std::cout << "\n rd segRsrcs = rd 1st rsrc: FCM_CSR,0x" << reg.read(FCM_CSR)
              << ", ICL_REF,0x" << reg.read(ICL_REF) << ", VCL_REF,0x" << reg.read(VCL_REF)
              << ", DIG_CSR,0x" << reg.read(DIG_CSR) << ", ACT_SETTLE,0x" << reg.read(ACT_SETTLE)
              << ", DBG_CHAN_SE,0x" << reg.read(DBG_CHAN_SE) << ", DBG_PA_RNG,0x" << reg.read(DBG_PA_RNG)
              << ", RAIL_POS_COEFF,0x" << reg.read(RAIL_POS_COEFF) << ", RAIL_NEG_COEFF,0x" << reg.read(RAIL_NEG_COEFF)
              << ", RAIL_TIMERS,0x" << reg.read(RAIL_TIMERS) << ", CH_MAX,0x" << reg.read(CH_MAX)
              << ", RAIL_IQ,0x" << reg.read(RAIL_IQ) << ", RAIL_VBOOST,0x" << reg.read(RAIL_VBOOST)
              << ", CONNECT_CSR,0x" << reg.read(CONNECT_CSR) << ", VI_ADC_CSR,0x" << reg.read(VI_ADC_CSR)
              << ", MVD_SAMPLE_INT,0x" << reg.read(MVD_SAMPLE_INT) << ", DAC_CSR,0x" << reg.read(DAC_CSR)
              << ", DBG_ADC_IDLY,0x" << reg.read(DBG_ADC_IDLY) << ", IORLY_SE,0x" << reg.read(IORLY_SE)
              << ", SW_CAL,0x" << reg.read(SW_CAL) << ", XADC_CSR,0x" << reg.read(XADC_CSR)
              << ", DDR_BIST_CSR,0x" << reg.read(DDR_BIST_CSR) << ", DDR_BIST_DPTH,0x" << reg.read(DDR_BIST_DPTH)
              << ", DBG_ADC_IDLY,0x" << reg.read(DBG_ADC_IDLY) << ", IORLY_SE,0x" << reg.read(IORLY_SE)
              << ", DDR_CH_OFFSET,0x" << reg.read(DDR_CH_OFFSET);
    std::cout << std::dec << std::endl;
#endif

    //MVD_ADC_CSR
    reg.write(MVD_ADC_CSR,
              MVD_ADC_CSR_MVD_ADC_ACT_WE | (MVD_ADC_CSR_MVD2_ADC_ACT | MVD_ADC_CSR_MVD1_ADC_ACT)); // The sampling rate is fixed at 200k. It's OK to enable all MVD pairs and fix them.

    // In sim, set writable register fields with non-zero reset values to their reset values
    // warning: this part only reset NON-ZERO reset values! so not all reg are reset manually!
    // FIXME dlam is it confirmed that issueLocalReset() reset these regs to reset value on HW?
    if ( !hwc.isSimMode() )
      return;

        // FCM_CSR
        reg.write(FCM_CSR,
                  FCM_CSR_FV_RNG_WE     | (FCM_CSR_FV_RNG_RESET     << FCM_CSR_FV_RNG_OFFSET    ) |
                  FCM_CSR_MVD_RNG_WE    | (FCM_CSR_MVD_RNG_RESET    << FCM_CSR_MVD_RNG_OFFSET   ) |
                  FCM_CSR_MV_RNG_WE     | (FCM_CSR_MV_RNG_RESET     << FCM_CSR_MV_RNG_OFFSET    ) |
                  FCM_CSR_IRNG_WE       | (FCM_CSR_IRNG_RESET       << FCM_CSR_IRNG_OFFSET      ) |
                  FCM_CSR_FV_MODE_WE    | (FCM_CSR_FV_MODE_RESET    << FCM_CSR_FV_MODE_OFFSET   ));

        // ICL_REF
        reg.write(ICL_REF,
                  ICL_REF_SNK_WE | (ICL_REF_SNK_RESET << ICL_REF_SNK_OFFSET) |
                  ICL_REF_SRC_WE | (ICL_REF_SRC_RESET << ICL_REF_SRC_OFFSET));

        // VCL_REF
        reg.write(VCL_REF,
                  VCL_REF_LO_WE | (VCL_REF_LO_RESET << VCL_REF_LO_OFFSET) |
                  VCL_REF_HI_WE | (VCL_REF_HI_RESET << VCL_REF_HI_OFFSET));

        // DIG_CSR
        reg.write(DIG_CSR,
                  DIG_CSR_COUNT_WE | (DIG_CSR_COUNT_RESET << DIG_CSR_COUNT_OFFSET));

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
        // ACT_SETTLE
        reg.write(ACT_SETTLE,
                  ACT_SETTLE_VAL_WE | (ACT_SETTLE_VAL_RESET << ACT_SETTLE_VAL_OFFSET));
#endif

        // DBG_CHAN_SE
        reg.write(DBG_CHAN_SE,
                  DBG_CHAN_SE_CLP_WE    | (DBG_CHAN_SE_CLP_PI_RESET   << DBG_CHAN_SE_CLP_PI_OFFSET)   |
                                          (DBG_CHAN_SE_CLP_NI_RESET   << DBG_CHAN_SE_CLP_NI_OFFSET)   |
                  DBG_CHAN_SE_MV_DIV_WE | (DBG_CHAN_SE_MV_DIV_RESET   << DBG_CHAN_SE_MV_DIV_OFFSET)   |
                  DBG_CHAN_SE_FV_WE     | (DBG_CHAN_SE_FV_RESET       << DBG_CHAN_SE_FV_OFFSET)       |
                  DBG_CHAN_SE_KELVIN_WE | (DBG_CHAN_SE_HS_LCL_RESET << DBG_CHAN_SE_HS_LCL_OFFSET) |
                                          (DBG_CHAN_SE_HS_LS_L_RESET  << DBG_CHAN_SE_HS_LS_L_OFFSET)  |
                  DBG_CHAN_SE_VRNG_WE   | (DBG_CHAN_SE_VRNG_RESET     << DBG_CHAN_SE_VRNG_OFFSET));

        // DBG_PA_RNG
        reg.write(DBG_PA_RNG,
                  DBG_PA_RNG_IRANGE_WE | (DBG_PA_RNG_IRANGE_RESET << DBG_PA_RNG_IRANGE_OFFSET));

#if 0  // Not needed here because setRailsToMinSpan() setup the desired RAIL_REF value
       // RAIL_REF
       reg.write(RAIL_REF,
                 RAIL_REF_EN100_WE | (RAIL_REF_EN100_RESET << RAIL_REF_EN100_OFFSET) |
                 RAIL_REF_POS_WE | (RAIL_REF_POS_RESET << RAIL_REF_POS_OFFSET) |
                 RAIL_REF_NEG_WE | (RAIL_REF_NEG_RESET << RAIL_REF_NEG_OFFSET));
#endif

        // RAIL_POS_COEFF
        reg.write(RAIL_POS_COEFF,
                  RAIL_POS_COEFF_GAIN_WE   | (RAIL_POS_COEFF_GAIN_RESET   << RAIL_POS_COEFF_GAIN_OFFSET) |
                  RAIL_POS_COEFF_OFFSET_WE | (RAIL_POS_COEFF_OFFSET_RESET << RAIL_POS_COEFF_OFFSET_OFFSET));

        // RAIL_NEG_COEFF
        reg.write(RAIL_NEG_COEFF,
                  RAIL_NEG_COEFF_GAIN_WE   | (RAIL_NEG_COEFF_GAIN_RESET   << RAIL_NEG_COEFF_GAIN_OFFSET) |
                  RAIL_NEG_COEFF_OFFSET_WE | (RAIL_NEG_COEFF_OFFSET_RESET << RAIL_NEG_COEFF_OFFSET_OFFSET));

        // RAIL_TIMERS
        reg.write(RAIL_TIMERS,
                  // eliminated from FS0.47
                  //RAIL_TIMERS_SETTLE_WE  | (RAIL_TIMERS_SETTLE_RESET  << RAIL_TIMERS_SETTLE_OFFSET) |
                  RAIL_TIMERS_RAMP_WE    | (RAIL_TIMERS_RAMP_RESET    << RAIL_TIMERS_RAMP_OFFSET  ) );

        // CH_MAX
        reg.write(CH_MAX,
                  CH_MAX_POWER_WE | (CH_MAX_POWER_RESET << CH_MAX_POWER_OFFSET));

        // RAIL_IQ
        reg.write(RAIL_IQ,
                  RAIL_IQ_IQ2_WE | (RAIL_IQ_IQ2_RESET << RAIL_IQ_IQ2_OFFSET) |
                  RAIL_IQ_IQ1_WE | (RAIL_IQ_IQ1_RESET << RAIL_IQ_IQ1_OFFSET));

        // RAIL_VBOOST
        reg.write(RAIL_VBOOST,
                  RAIL_VBOOST_VAL_RESET << RAIL_VBOOST_VAL_OFFSET);

        // RAIL_DCSYNC_POS
        reg.write(RAIL_DCSYNC_POS,
                  RAIL_DCSYNC_POS_HI_WE | (RAIL_DCSYNC_POS_HI_RESET << RAIL_DCSYNC_POS_HI_OFFSET) |
                  RAIL_DCSYNC_POS_LO_WE | (RAIL_DCSYNC_POS_LO_RESET << RAIL_DCSYNC_POS_LO_OFFSET));

        // RAIL_DCSYNC_NEG
        reg.write(RAIL_DCSYNC_NEG,
                  RAIL_DCSYNC_NEG_HI_WE | (RAIL_DCSYNC_NEG_HI_RESET << RAIL_DCSYNC_NEG_HI_OFFSET) |
                  RAIL_DCSYNC_NEG_LO_WE | (RAIL_DCSYNC_NEG_LO_RESET << RAIL_DCSYNC_NEG_LO_OFFSET));

        // RAIL_DCSYNC_CMP
        reg.write(RAIL_DCSYNC_CMP,
                  RAIL_DCSYNC_CMP_POS_WE | (RAIL_DCSYNC_CMP_POS_RESET << RAIL_DCSYNC_CMP_POS_OFFSET) |
                  RAIL_DCSYNC_CMP_NEG_WE | (RAIL_DCSYNC_CMP_NEG_RESET << RAIL_DCSYNC_CMP_NEG_OFFSET));

        // CONNECT_CSR
        reg.write(CONNECT_CSR,
                  CONNECT_CSR_PS_DLY_WE | (CONNECT_CSR_PS_DLY_RESET << CONNECT_CSR_PS_DLY_OFFSET));

        // VI_ADC_CSR
        reg.write(VI_ADC_CSR,
                  VI_ADC_CSR_EN_CH_ADC_CVT_WE | (VI_ADC_CSR_EN_CH_ADC_CVT_RESET << VI_ADC_CSR_EN_CH_ADC_CVT_OFFSET));

        // MVD_SAMPLE_INT
        reg.write(MVD_SAMPLE_INT,
                  MVD_SAMPLE_INT_VAL_WE | (MVD_SAMPLE_INT_VAL_RESET << MVD_SAMPLE_INT_VAL_OFFSET));

        // DAC_CSR
        reg.write(DAC_CSR,
                  DAC_CSR_LDAC_DLY_WE    | (DAC_CSR_LDAC_DLY_RESET    << DAC_CSR_LDAC_DLY_OFFSET));

        // DBG_ADC_IDLY
        reg.write(DBG_ADC_IDLY,
                  (DBG_ADC_IDLY_DLY16_RESET << DBG_ADC_IDLY_DLY16_OFFSET) |
                  (DBG_ADC_IDLY_DLY15_RESET << DBG_ADC_IDLY_DLY15_OFFSET) |
                  (DBG_ADC_IDLY_DLY14_RESET << DBG_ADC_IDLY_DLY14_OFFSET) |
                  (DBG_ADC_IDLY_DLY13_RESET << DBG_ADC_IDLY_DLY13_OFFSET) |
                  (DBG_ADC_IDLY_DLY12_RESET << DBG_ADC_IDLY_DLY12_OFFSET) |
                  (DBG_ADC_IDLY_DLY11_RESET << DBG_ADC_IDLY_DLY11_OFFSET) |
                  (DBG_ADC_IDLY_DLY10_RESET << DBG_ADC_IDLY_DLY10_OFFSET) |
                  (DBG_ADC_IDLY_DLY9_RESET  << DBG_ADC_IDLY_DLY9_OFFSET ) |
                  (DBG_ADC_IDLY_DLY8_RESET  << DBG_ADC_IDLY_DLY8_OFFSET ) |
                  (DBG_ADC_IDLY_DLY7_RESET  << DBG_ADC_IDLY_DLY7_OFFSET ) |
                  (DBG_ADC_IDLY_DLY6_RESET  << DBG_ADC_IDLY_DLY6_OFFSET ) |
                  (DBG_ADC_IDLY_DLY5_RESET  << DBG_ADC_IDLY_DLY5_OFFSET ) |
                  (DBG_ADC_IDLY_DLY4_RESET  << DBG_ADC_IDLY_DLY4_OFFSET ) |
                  (DBG_ADC_IDLY_DLY3_RESET  << DBG_ADC_IDLY_DLY3_OFFSET ) |
                  (DBG_ADC_IDLY_DLY2_RESET  << DBG_ADC_IDLY_DLY2_OFFSET ) |
                  (DBG_ADC_IDLY_DLY1_RESET  << DBG_ADC_IDLY_DLY1_OFFSET));

        // IORLY_SE
        reg.write(IORLY_SE,
                  IORLY_SE_HS_CLS_L_WE | (IORLY_SE_HS_CLS_L_RESET << IORLY_SE_HS_CLS_L_OFFSET) |
                  IORLY_SE_HS_CAL_L_WE | (IORLY_SE_HS_CAL_L_RESET << IORLY_SE_HS_CAL_L_OFFSET) |
                  IORLY_SE_LS_CAL_L_WE | (IORLY_SE_LS_CAL_L_RESET << IORLY_SE_LS_CAL_L_OFFSET) |
                  IORLY_SE_B_HS_L_WE   | (IORLY_SE_B_HS_L_RESET   << IORLY_SE_B_HS_L_OFFSET  ) |
                  IORLY_SE_A_HS_L_WE   | (IORLY_SE_A_HS_L_RESET   << IORLY_SE_A_HS_L_OFFSET  ) |
                  IORLY_SE_A_LS_L_WE   | (IORLY_SE_A_LS_L_RESET   << IORLY_SE_A_LS_L_OFFSET));

        // SW_CAL
        reg.write(SW_CAL,
                  SW_CAL_HS_LS_CAL_L_WE | (SW_CAL_HS_LS_CAL_L_RESET << SW_CAL_HS_LS_CAL_L_OFFSET));

        // XADC_CSR
        reg.write(XADC_CSR,
                  XADC_CSR_STIME_WE | (XADC_CSR_STIME_RESET << XADC_CSR_STIME_OFFSET) |
                  XADC_CSR_AVG_WE   | (XADC_CSR_AVG_RESET   << XADC_CSR_AVG_OFFSET));

        // DDR_BIST_CSR
        reg.write(DDR_BIST_CSR,
                  DDR_BIST_CSR_START_RESET << DDR_BIST_CSR_START_OFFSET);

        // DDR_BIST_DPTH
        reg.write(DDR_BIST_DPTH,
                  DDR_BIST_DPTH_DEPTH_RESET << DDR_BIST_DPTH_DEPTH_OFFSET);

        // DDR_CH_OFFSET
        reg.write(DDR_CH_OFFSET,
                  0x2000 << DDR_CH_OFFSET_OFFSET_OFFSET); // 0x2000 which is the DDRDAT memory depth in simulation / the number of channels defined per segment by the firmware

        // STORAGE_LIMIT
        reg.write(STORAGE_LIMIT,
                  0x2FFFFFFF << STORAGE_LIMIT_VAL_OFFSET); // See RSC.docx; 805306367 = 0x2FFFFFFF
}

void VicModule::selfReset(Core::HWContext &hwc)
{
#ifdef VI100_TRACE_ENABLED
  std::cout<<"VicModule::selfReset("<<_regBus.getName()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
    //TODO
}

void VicModule::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
    using namespace Core::TestSupport;
    Phoenix::TestSupport::SegBusRegRsrcIter *rtr(new Phoenix::TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 1));

    // The Lfsr hydrant CPIN::SBUS_LFSR is already covered in CPInativeModule.cpp.
    using namespace PHX_VI100::SEG1::VIC; // Set to FPGA register space.
    RegisterObj coeffDat(getInstrTypeInfo(), "COEFF_CAL", COEFF_CAL_CALDAT, RegisterObj::MemoryPort,
                       _regBus.getRegisterTable().getReg(COEFF_CAL), 0, rtr);
    RegisterObj coeffPtr(getInstrTypeInfo(), "COEFF_CAL", COEFF_CAL_P_PTR, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
                       _regBus.getRegisterTable().getReg(COEFF_CAL_P), 0, rtr);
    HydControlReg coeffHyd(new BasicMemAddrReg(coeffPtr, COEFF_CAL_P_PTR));
    hset.insert(TestHydrant("COEFF_CAL_PTR", coeffDat, coeffHyd));

    Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    reg.setRegisterBus(_regBus);
    const uint32_t vicFpgaRev(reg.read(FPGA_REV));
    uint32_t revMask(FPGA_REV_MAJOR | FPGA_REV_MINOR | FPGA_REV_REV);
    uint32_t pureFpgaRev(vicFpgaRev & revMask);
    const uint32_t ddrdatMinFpgaRev = (1 << FPGA_REV_MAJOR_OFFSET)|(1 << FPGA_REV_MINOR_OFFSET)|(20 << FPGA_REV_REV_OFFSET);

    // Hydrant DDRDAT is supported starting with VIC firmware v1.1.20
    if (pureFpgaRev >= ddrdatMinFpgaRev) {
        // DDR Memory
        RegisterObj ddrDat(getInstrTypeInfo(), "DDRDAT", DDRDAT_VAL, RegisterObj::MemoryPort,
                           _regBus.getRegisterTable().getReg(DDRDAT), 0, rtr);
        RegisterObj ddrPtr(getInstrTypeInfo(), "DDRDAT", DDRDAT_P_ADR, RegisterObj::MemoryPort,
                           _regBus.getRegisterTable().getReg(DDRDAT_P), 0, rtr);
        HydControlReg ddrDatHyd(new BasicMemAddrReg(ddrPtr,DDRDAT_P_ADR));
        hset.insert(TestHydrant("DDRDAT_P_ADR",ddrDat, ddrDatHyd));

        // XADC_READ register is read only, we are not sure that is worked
        /*
        RegisterObj xdacRead(getInstrTypeInfo(), "XADC_READ", XADC_READ_VAL, RegisterObj::MemoryPort,
                           _regBus.getRegisterTable().getReg(XADC_READ), 0, rtr);
        RegisterObj xdacReadPtr(getInstrTypeInfo(), "XADC_READ", XADC_READ_P_PTR, RegisterObj::MemoryPort,
                           _regBus.getRegisterTable().getReg(XADC_READ_P), 0, rtr);
        HydControlReg xdaceReadHyd(new BasicMemAddrReg(xdacReadPtr,XADC_READ_P_PTR));
        hset.insert(TestHydrant("XADC_READ_P_PTR",xdacRead, xdaceReadHyd));
        */

        // RSC FRAMDAT memory accessed via the RSC_FRAMDAT_P, RCS_FRAMDAT registers should not be registered as a test hydrant because the relay switch counters memory must not be corrupted.
    }

}

// Only the first of the following that is set to 1 will be performed
#define PARALLEL_WRITE_ALL_BANKS_IN_SEGMENT  0
#define SERIAL_WRITE_EACH_BANK_IN_SEGMENT    1
#define SERIAL_WRITE_EACH_RAIL_IN_SEGMENT    0

void VicModule::setRailsToHWSafeState(Core::HWContext &hwc)
{
#ifdef VI100_TRACE_ENABLED
    std::cout<<"VicModule::setRailsToHWSafeState, "<<_regBus.getName()<<", _state,"<<_state<<", Configured,"<<Configured<<std::endl;
#endif
    // set RAIL_REF back to HW default values: EN100(0), POS(+24), NEG(-50)
    Core::Register &reg(hwc.getRegister());
    Core::SitelessHwResource segRsrc(_regBus.getRsrcId());

    // FIXME dlam VicModule is per segment thus should not contain code spanning on multiple segments
    Core::Resource Seg1BankRsrc(VI100_BANK_RESOURCES_SEG1);
    Core::Resource Seg2BankRsrc(VI100_BANK_RESOURCES_SEG2);
    int segNum(Seg1BankRsrc.hasIntersect(segRsrc.getFirstResourceItem()) ? 1 : 2);

#ifdef VI100_TRACE_ENABLED
    std::cout<<" segRsrc,"<<segRsrc<<", Seg1BankRsrc,"<<Seg1BankRsrc<<", Seg2BankRsrc,"<<Seg2BankRsrc<<", segNum,"<<segNum<<std::endl;
    char restoreFill(std::cout.fill());
#endif

    if ( 1 == segNum ) {
       segRsrc &= Seg1BankRsrc;
    } else {
       segRsrc &= Seg2BankRsrc;
    }
#ifdef VI100_TRACE_ENABLED
    int bankNum(1 + ((segNum-1) * NUM_BANKS_SEGMENT));

    for (LTXC::Core::RsrcItemIter rItr(segRsrc); !rItr.atEnd(); ++rItr, ++bankNum) {
        reg.setResource(*rItr);
        uint32_t railRef(reg.read(RAIL_REF));
        uint32_t railCor(reg.read(RAIL_COR));
        std::cout << " Getting ready for VicModule::setRailsToHWSafeState, " << *rItr << ", Bank[" << bankNum
                  << "], RAIL_REF,0x" << std::setw(8) << std::setfill('0') << std::hex << railRef
                  << ", RAIL_COR,0x" << std::setw(8) << std::setfill('0') << std::hex << railCor
                  << std::dec << std::endl;
    }
    std::cout << std::setfill(restoreFill) << std::endl;
#endif

    // RAIL_REF register is per bank
    const unsigned railMax = RAIL_REF_POS_RESET << RAIL_REF_POS_OFFSET;
    //const unsigned railMax = (int)lround(fabs((20.0 + 3.3 + 0.7)/RAIL_REF_POS_LSB)) << RAIL_REF_POS_OFFSET;
    //const unsigned railMin = RAIL_REF_NEG_RESET << RAIL_REF_NEG_OFFSET;  // this can cause RAIL_OVF_UNF due to application of calibration coefficients
    const unsigned railMin = (int)lround(fabs((-45.0 - 3.3)/     RAIL_REF_NEG_LSB)) << RAIL_REF_NEG_OFFSET;

#if PARALLEL_WRITE_ALL_BANKS_IN_SEGMENT
    reg.setResource(segRsrc); // Talk to all banks in the segment

    // Move all rails concurrently if HW can tolerate it.
    reg.write(RAIL_REF,
              RAIL_REF_EN100_WE | // clear EN100
              RAIL_REF_POS_WE   | railMax |
              RAIL_REF_NEG_WE   | railMin );

    //FIXME, work-around to delay until the FW is ready to handle the delay time
    Cosmos::MicroSecDelay::wait(4000);
#elif SERIAL_WRITE_EACH_BANK_IN_SEGMENT
    for (LTXC::Core::RsrcItemIter rItr(segRsrc); !rItr.atEnd(); ++rItr) {
        reg.setResource(*rItr);

        // Move both rails concurrently if HW can tolerate it.
        reg.write(RAIL_REF,
                  RAIL_REF_EN100_WE | // clear EN100
                  RAIL_REF_POS_WE   | railMax |
                  RAIL_REF_NEG_WE   | railMin );

        //FIXME, work-around to delay until the FW is ready to handle the delay time
        Cosmos::MicroSecDelay::wait(4000);
    }
#elif SERIAL_WRITE_EACH_RAIL_IN_SEGMENT
    for (LTXC::Core::RsrcItemIter rItr(segRsrc); !rItr.atEnd(); ++rItr) {
        reg.setResource(*rItr);

        // Don't move both rails concurrently - especially when multiple banks exist; it can cause power management problems in the HW.
        reg.write(RAIL_REF,
                  RAIL_REF_EN100_WE | // clear EN100
                  RAIL_REF_POS_WE   | railMax );

        //FIXME, work-around to delay until the FW is ready to handle the delay time
        Cosmos::MicroSecDelay::wait(4000);

        reg.write(RAIL_REF,
                  RAIL_REF_NEG_WE   | railMin );

        //FIXME, work-around to delay until the FW is ready to handle the delay time
        Cosmos::MicroSecDelay::wait(4000);
    }
#endif
}

void VicModule::setRailsToMinSpan(Core::HWContext &hwc)
{
#ifdef VI100_TRACE_ENABLED
    std::cout<<"VicModule::setRailsToMinSpan, "<<_regBus.getName()<<", _state,"<<_state<<", Configured,"<<Configured<<std::endl;
#endif
    if (-1 == access("/tmp/skip_rail_ref_set_default", F_OK) ) {
        // set RAIL_REF back to SW default values: +-1.5 and the associated overheads
        Core::Register &reg(hwc.getRegister());
        Core::Resource segRsrc(_regBus.getRsrcId());

        // FIXME dlam VicModule is per segment thus should not contain code spanning on multiple segments
        Core::Resource Seg1BankRsrc(VI100_BANK_RESOURCES_SEG1);
        Core::Resource Seg2BankRsrc(VI100_BANK_RESOURCES_SEG2);
        int segNum(Seg1BankRsrc.hasIntersect(segRsrc.getFirstResourceItem()) ? 1 : 2);

#ifdef VI100_TRACE_ENABLED
        std::cout<<" segRsrc,"<<segRsrc<<", Seg1BankRsrc,"<<Seg1BankRsrc<<", Seg2BankRsrc,"<<Seg2BankRsrc<<", segNum,"<<segNum<<std::endl;
        char restoreFill(std::cout.fill());
#endif

        if ( 1 == segNum ) {
           segRsrc &= Seg1BankRsrc;
        } else {
           segRsrc &= Seg2BankRsrc;
        }
#ifdef VI100_TRACE_ENABLED
        int bankNum(1 + ((segNum-1) * NUM_BANKS_SEGMENT));

        for (LTXC::Core::RsrcItemIter rItr(segRsrc); !rItr.atEnd(); ++rItr, ++bankNum) {
            reg.setResource(*rItr);
            uint32_t railRef(reg.read(RAIL_REF));
            uint32_t railCor(reg.read(RAIL_COR));
            std::cout << " Getting ready for VicModule::setRailsToMinSpan, " << *rItr << ", Bank[" << bankNum
                      << "], RAIL_REF,0x" << std::setw(8) << std::setfill('0') << std::hex << railRef
                      << ", RAIL_COR,0x" << std::setw(8) << std::setfill('0') << std::hex << railCor
                      << std::dec << std::endl;
        }
        std::cout << std::setfill(restoreFill) << std::endl;
#endif

        // RAIL_REF register is per bank
        const unsigned railMax = (int)lround(fabs((1.5 + 3.3 + 0.7)/RAIL_REF_POS_LSB)) << RAIL_REF_POS_OFFSET;
        const unsigned railMin = (int)lround(fabs((-1.5 - 3.3)/     RAIL_REF_NEG_LSB)) << RAIL_REF_NEG_OFFSET;

#if PARALLEL_WRITE_ALL_BANKS_IN_SEGMENT
        reg.setResource(segRsrc); // Talk to all banks in the segment

        // Move all rails concurrently if HW can tolerate it.
        reg.write(RAIL_REF,
                  RAIL_REF_EN100_WE | // clear EN100
                  RAIL_REF_POS_WE   | railMax |
                  RAIL_REF_NEG_WE   | railMin );

        //FIXME, work-around to delay until the FW is ready to handle the delay time
        Cosmos::MicroSecDelay::wait(4000);
#elif SERIAL_WRITE_EACH_BANK_IN_SEGMENT
        for (LTXC::Core::RsrcItemIter rItr(segRsrc); !rItr.atEnd(); ++rItr) {
            reg.setResource(*rItr);

            // Move both rails concurrently if HW can tolerate it.
            reg.write(RAIL_REF,
                      RAIL_REF_EN100_WE | // clear EN100
                      RAIL_REF_POS_WE   | railMax |
                      RAIL_REF_NEG_WE   | railMin );

            //FIXME, work-around to delay until the FW is ready to handle the delay time
            Cosmos::MicroSecDelay::wait(4000);
        }
#elif SERIAL_WRITE_EACH_RAIL_IN_SEGMENT
        for (LTXC::Core::RsrcItemIter rItr(segRsrc); !rItr.atEnd(); ++rItr) {
            reg.setResource(*rItr);

            // Don't move both rails concurrently - especially when multiple banks exist; it can cause power management problems in the HW.
            reg.write(RAIL_REF,
                      RAIL_REF_EN100_WE | // clear EN100
                      RAIL_REF_POS_WE   | railMax );

            //FIXME, work-around to delay until the FW is ready to handle the delay time
            Cosmos::MicroSecDelay::wait(4000);

            reg.write(RAIL_REF,
                      RAIL_REF_NEG_WE   | railMin );

            //FIXME, work-around to delay until the FW is ready to handle the delay time
            Cosmos::MicroSecDelay::wait(4000);
        }
#endif
    }
}
