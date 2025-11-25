/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

#include "VIS72DpsInstrumentModule.h" // 1st include to assure can compile standalone.
#include "instrument_generic/testsupport/TestHydrant.h"
#include "testerbus/hwaccess/HWContext.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "cosmlib/thread_support/ThreadTagger.h"

#include "PHX_VIS72.h"

using namespace LTXC; // For our code development.
using namespace LTXC::PHX_VIS72::SEG1;
using PHX_VIS72::VIS72DpsInstrumentModule;

namespace
{
    // Base the name not only by the busname, but also the partnumber of the board
    // the firmware versions are not pin compatible and Unison doesnt check the partnumber specified in CdbInstrumentDepends.xml
    // so in order to force Unison to load the correct firmware, the fpga names are different based on the partnumber
    // if no valid partnumber is found, an unknown name is given. Though this can crash some Unison applications!
    std::string determineName(const std::string &busName, const Core::InstrumentInfo &iInfo)
    {
        if(iInfo.getId().partNum() == "979-1533")
        {
            return (busName[busName.size() -1] == '1') ? "DPSLoChannels" : "DPSHiChannels";
        }
        
        if(iInfo.getId().partNum() == "979-1534")
        {
            return (busName[busName.size() -1] == '1') ? "PMVIx_LO" : "PMVIx_HI";
        }
        
        return (busName[busName.size() -1] == '1') ? "UnknownLo" : "UnknownHi";
    }
}

//-----------------------------------------------------------------------------
VIS72DpsInstrumentModule::VIS72DpsInstrumentModule(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus,
                                                   Core::JTagPort &jport):
    InstrumentModule(iInfo, determineName(rBus.getName(false), iInfo)),
    _myFpga(iInfo, determineName(rBus.getName(false), iInfo)),
    _myBus(rBus)
{
    registerFpga(_myFpga);

    // Construct our JTag chain.  // Our fpga is a Xilinix Spartan 6,
    //  This jtag device handle is used to program the FPGA.
    _myFpga.setJTagDevice(*new Core::JTagDevice(jport, _myFpga.getName(), 1, Core::JTagDevice::getControl("XC6S")));
}

VIS72DpsInstrumentModule::~VIS72DpsInstrumentModule()
{
}

//-----------------------------------------------------------------------
void VIS72DpsInstrumentModule::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
    // Use nop register AD5560_NOP as test register.

    using namespace Core::TestSupport;
    const XDB::RegisterInfo &pinData(_myBus.getRegisterTable().getReg(HAWK::DDR_SOURCE_POINTER));
    rset.insert(
        RegisterObj(
            getInstrTypeInfo(),
            "FPGA",
            (Cosmos::ulong64)HAWK::DDR_SOURCE_POINTER,
            (int)RegisterObj::BasicTest,
            pinData,
            NULL,
            new ModMaskRegRsrcIter(
                getInstrTypeInfo(),
                pinData.getRsrcs(),
                getName())));
}

void VIS72DpsInstrumentModule::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
    //lint --e{656} allow add of this enum
    //lint --e{429} rItr is cleaned up by Unison
    // CPIn defines Remote SegBusIP LFSR automatically.

    using namespace Core::TestSupport; // Limit hydrants to global items for speed testing.
    ModMaskRegRsrcIter *rItr(new ModMaskRegRsrcIter(getInstrTypeInfo(),"0",getName()));

    RegisterObj seqMem(getInstrTypeInfo(), "FPGA", (Cosmos::ulong64)HAWK::SOURCE_MEMORY_DATA_VAL, (int)(RegisterObj::MemoryPort),
                                        _myBus.getRegisterTable().getReg(HAWK::SOURCE_MEMORY_DATA), NULL, rItr);
    RegisterObj seqPtr(getInstrTypeInfo(), "FPGA", (Cosmos::ulong64)HAWK::DDR_SOURCE_POINTER_ADR,
                                        (int)(RegisterObj::AddrPointer+RegisterObj::DoNotTest),
                                        _myBus.getRegisterTable().getReg(HAWK::DDR_SOURCE_POINTER), NULL, rItr);
    HydControlReg seqHyd(new BasicMemAddrReg(seqPtr, HAWK::DDR_SOURCE_POINTER_ADR));
    hset.insert(TestHydrant("FPGA_SEQMEM", seqMem, seqHyd));
}

//--------------------------------------------------------------------------
bool VIS72DpsInstrumentModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    bool alive(false);
    if (_state >= Configured)
    {
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_myBus);
        reg.write(CPIN::FPGA_DIAG, 0xa382);  // Try to talk to FPGA fpga regs.
        unsigned int hwr1 = reg.read(CPIN::FPGA_REV);
        unsigned int dbg1 = reg.read(CPIN::FPGA_DIAG);
        reg.write(CPIN::FPGA_DIAG, 0xdb91);
        unsigned int hwr2 = reg.read(CPIN::FPGA_REV);
        unsigned int dbg2 = reg.read(CPIN::FPGA_DIAG);
        alive = ((hwr1 == hwr2) &&
                            ((dbg1 & 0xffff) == 0xa382) &&
                            ((dbg2 & 0xffff) == 0xdb91));
    }
    if (str!=NULL)
    {
        *str << getStateString(alive);
    }
    return alive || hwc.isSimMode();
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void VIS72DpsInstrumentModule::configFinalize(Core::HWContext &hwc, const Core::InstrumentConfig::ConfigMode cmode)
{
    // TODO clean up code and check lint errors
    //lint --e{948} Operator '!=' always evaluates to True
    //lint --e{774} Boolean within 'if' always evaluates to True

    if (_state != Configured)
    {
        return; // Do no redo other than first time.
    }

    // Issue a reset on our external interface, Not the HW / Instrument itself.
    static_cast<Phoenix::CpiRegBus&>(_myBus.wrappedBus()).resetExternalInterface(hwc.getRegister());

    std::stringstream  mstring;
    bool alive = isAlive(hwc, &mstring);
    Cosmos::ThreadTagger()<<"POLLERDEBGUG "<<this<<" "<<getName()<<" configFinalize, isAlive = " << alive << ", stat = " << mstring.str() << std::endl;
    if (alive)
    {
        _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_myBus);
        unsigned int designRev(reg.read(CPIN::FPGA_REV));
        unsigned int pureRev(designRev & 0xFFFF00);
        setFpgaDesignRev(_myFpga, designRev, pureRev);

        //----------------------------------------------------------------------------
        // ** Only create poller items if FPGA is alive.
        //-- Register named poller registers.  These are read about once every 500ns.
        //--  If multiple registers are read, each adds another 500ns to loop time.
        //--  multiple status checks from 1 register handled in 1 read cycle.
        // MainErr Global register read, HW rolls all bits into 1.
        _iMainErr  = _myBus.registerStatusItem
                (new Core::HwRegisterStatus(_myBus.getRsrcId(), HAWK::FPGA_STATUS,
                                                                       (HAWK::FPGA_STATUS_DPS_FULL   |  // DPS FIFO Full
                                                                        HAWK::FPGA_STATUS_DDR2_RW_ERR), // DDR2 Read/Write error
                                                                        0, true, "HAWK_MAIN_ERROR", Core::HwStatus::Error));

        _iMainBusy = _myBus.registerStatusItem
                (new Core::HwRegisterStatus(_myBus.getRsrcId(), HAWK::FPGA_STATUS,
                                                                        (HAWK::FPGA_STATUS_MOD_BSY  |       // Overall busy
                                                                         HAWK::FPGA_STATUS_DPS_BSY  |       // DPS busy
                                                                         HAWK::FPGA_STATUS_TMU_BSY  |       // TMU busy
                                                                         HAWK::FPGA_STATUS_DDR2_HF  ),      // DDR2 HF
                                                                        0, true, "HAWK_MAIN_BUSY", Core::HwStatus::Busy));

        _iDPSBusy = _myBus.registerStatusItem
                (new Core::HwRegisterStatus(_myBus.getRsrcId(), HAWK::FPGA_STATUS,
                                                                        HAWK::FPGA_STATUS_DPS_BSY,      // DPS busy
                                                                        0, true, "HAWK_DPS_BUSY", Core::HwStatus::Busy));

        _iTMUBusy = _myBus.registerStatusItem
                (new Core::HwRegisterStatus(_myBus.getRsrcId(), HAWK::FPGA_STATUS,
                                                                        HAWK::FPGA_STATUS_TMU_BSY,      // TMU busy
                                                                        0, true, "HAWK_TMU_BUSY", Core::HwStatus::Busy));

        _iDDR2Busy = _myBus.registerStatusItem
                (new Core::HwRegisterStatus(_myBus.getRsrcId(), HAWK::FPGA_STATUS,
                                                                        HAWK::FPGA_STATUS_DDR2_HF,      // DDR2 HF
                                                                        0, true, "HAWK_DDR2_HF", Core::HwStatus::Busy));

        _iPwrOverl = _myBus.registerStatusItem
                (new Core::HwRegisterStatus(_myBus.getRsrcId(), HAWK::FPGA_STATUS,
                                                                        HAWK::FPGA_STATUS_PWR_OVLD_LATCHED,                          // Power Overload
                                                                        0, true, "HAWK_POWER_OVERLOAD_LATCHED", Core::HwStatus::Error));

        _iDPSAlarm = _myBus.registerStatusItem
                (new Core::HwRegisterStatus(_myBus.getRsrcId(), HAWK::FPGA_STATUS,
                                                                        HAWK::FPGA_STATUS_DPS_ALM,      // DPS Alarm
                                                                        0, true, "HAWK_DPS_ALARM", Core::HwStatus::Info));

        _iPCLAlarm = _myBus.registerStatusItem
                (new Core::HwRegisterStatus(_myBus.getRsrcId(), HAWK::FPGA_STATUS,
                                                                        HAWK::FPGA_STATUS_PCL_ALM,      // PCL Alarm
                                                                        0, true, "HAWK_PCL_ALARM", Core::HwStatus::Info));
                                                                        
        _iEventOverloadAlarm = _myBus.registerStatusItem
                (new Core::HwRegisterStatus(_myBus.getRsrcId(), HAWK::FPGA_STATUS,
                                                                        HAWK::FPGA_STATUS_EVNT_OVLD,      // Event Overload Alarm
                                                                        0, true, "HAWK_EVENT_OVERLOAD_ALARM", Core::HwStatus::Info));

        _iDPSWaveBusy = _myBus.registerStatusItem
                (new Core::HwRegisterStatus(_myBus.getRsrcId(), HAWK::FPGA_STATUS,
                                                                       (HAWK::FPGA_STATUS_WAVE_BUSY |    // DPS waveform busy
                                                                        HAWK::FPGA_STATUS_DPS_BSY),      // DPS busy
                                                                        0, true, "HAWK_DPS_WAVE_BUSY", Core::HwStatus::Busy));

        _iDPSMultiMeasBusy = _myBus.registerStatusItem
                (new Core::HwRegisterStatus(_myBus.getRsrcId(), HAWK::FPGA_STATUS,
                                                                       (HAWK::FPGA_STATUS_MULTI_MEAS_BUSY | // DPS multiple measurement busy
                                                                        HAWK::FPGA_STATUS_DPS_BSY),         // DPS busy
                                                                        0, true, "HAWK_DPS_MULTI_MEAS_BUSY", Core::HwStatus::Busy));

	Cosmos::ArrayOfString sArr;
	_myBus.getStatusItems(sArr);
	Cosmos::ThreadTagger()<<"POLLERDEBGUG "<<&_myBus<<" "<<_myBus.getName()<<" pollerTable="<<sArr.size()<<" HawkDpsBusy="<<_myBus.statusItemExists("HAWK_DPS_BUSY")<<std::endl;
	    
	// TBD: work-around fix for the event alignment issue in cmiService
        //      When Bill F. has a better fix, this code must be removed
        for(int i(0); i < 8; ++i) 
        {
            // Set EventMap for 1to1 mapping, both in/out.
            reg.write(CPIN::EVMAP, (CPIN::EVMAP_PTR_WE | (i << CPIN::EVMAP_PTR_OFFSET) | CPIN::EVMAP_OUT |
                      CPIN::EVMAP_EV_WE  | (i << CPIN::EVMAP_EV_OFFSET)));
            reg.write(CPIN::EVMAP, (CPIN::EVMAP_PTR_WE | (i << CPIN::EVMAP_PTR_OFFSET) | CPIN::EVMAP_OPID_WE |
                      CPIN::EVMAP_EV_WE  | (i << CPIN::EVMAP_EV_OFFSET)));
        }
    }
    else if (_state != NeedsFpga)
    {
        // Let NeedsFpga state remain if already set.
        _state = ConfigError;
    }
}

// Initialize the FPGA (may occur multiple times after power-on).
void VIS72DpsInstrumentModule::selfInit(Core::HWContext &hwc)
{
    selfReset(hwc);
}

// Reset from any condition.
void VIS72DpsInstrumentModule::selfReset(Core::HWContext &hwc)
{
    isAlive(hwc);
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus);  // Reset errors that could have occured during config setup.

    //not necessary to reset status bits
    /*
    reg.write(HAWK::MAIN_STATUS, (HAWK::MAIN_STATUS_ERR1 |
                                                                    HAWK::MAIN_STATUS_ERR2 |
                                                                    HAWK::MAIN_STATUS_ERR3 |
                                                                    HAWK::MAIN_STATUS_ERR4));
    */

    // stop the TSU counter
    reg.write(
        HAWK::TSU_LB_CSR, 
        0x0 << HAWK::TSU_LB_CSR_EN        |
        HAWK::TSU_LB_CSR_EN_WE            );
    // set samples to 0
    reg.write(
        HAWK::TSU_LB_REQ_SMPL, 0x0);
    
    // stop the FSU counter
    reg.write(
        HAWK::TMU_LB_FREQ_CSR, 
        0x0 << HAWK::TMU_LB_FREQ_CSR_EN   |
        HAWK::TMU_LB_FREQ_CSR_EN_WE       );
    // disable for capture
    reg.write(
        HAWK::TMU_LB_GATE_DLY, 
        0x0 << HAWK::TMU_LB_GATE_DLY_EN_OFFSET    |
        HAWK::TMU_LB_GATE_DLY_EN_WE               );
    
    // set the read address to the start of the memory
    reg.write(HAWK::TSU_LB_ADDR, 0x00000000);  
    
    // Frequency counter control
    reg.write(
        HAWK::TMU_LB_FREQ_CSR,
        0x3 << HAWK::TMU_LB_FREQ_CSR_RESOURCE_TYPE_OFFSET   |   // NOP, no trigger at all
        0x0 << HAWK::TMU_LB_FREQ_CSR_EN_OFFSET              |   // EN = 0, gate closed
        HAWK::TMU_LB_FREQ_CSR_RESOURCE_TYPE_WE              |
        HAWK::TMU_LB_FREQ_CSR_EN_WE
        );
    
    // Frequency gate control
    reg.write(
        HAWK::TMU_LB_FREQ_GATE,
        0x0                                                     // No gate time
        );
    
    // Gate delay control
    reg.write(
        HAWK::TMU_LB_GATE_DLY,
        0x0 << HAWK::TMU_LB_GATE_DLY_EN_OFFSET              |   // No gate
        0x0 << HAWK::TMU_LB_GATE_DLY_CMP_OFFSET             |   // default to falling output
        0x0 << HAWK::TMU_LB_GATE_DLY_DLY_OFFSET             |   // No delay
        HAWK::TMU_LB_GATE_DLY_CMP_WE                        |
        HAWK::TMU_LB_GATE_DLY_CMP_WE                        |
        HAWK::TMU_LB_GATE_DLY_DLY_WE
        );
    
    // TSU control
    reg.write(
        HAWK::TSU_LB_CSR,
        0x3 << HAWK::TSU_LB_CSR_RSRC_TYPE_OFFSET            |   // NOP, no trigger at all
        0x0 << HAWK::TSU_LB_CSR_EN_OFFSET                   |   // EN = 0, gate closed
        HAWK::TSU_LB_CSR_RSRC_TYPE_WE                       |
        HAWK::TSU_LB_CSR_EN_WE
        );
    
    // TSU Memory access
    reg.write(
        HAWK::TSU_LB_ADDR,
        0x0                                                     // reset memory read/write pointer to 0
        );
    
    // TSU Sample size
    reg.write(
        HAWK::TSU_LB_REQ_SMPL,
        2  // value for PHX_VIS72::TMU_LB::SAMPLES_HARDWARE_DFLT in vis72.h
        );
    
    // TSU mode configuration
    reg.write(
        // disable all events by default
        // these will be set on Start
        HAWK::TSU_LB_MODE,
        HAWK::TSU_LB_MODE_REC_RESET 
        << HAWK::TSU_LB_MODE_REC_OFFSET                 |   // start recording on any event
        HAWK::TSU_LB_MODE_CHR_WE                            |
        HAWK::TSU_LB_MODE_CHF_WE                            |
        HAWK::TSU_LB_MODE_CLF_WE                            |
        HAWK::TSU_LB_MODE_CLR_WE                            |
        HAWK::TSU_LB_MODE_REC_WE
        );
    
    unsigned int vol_regval = 0x1c72L;
    unsigned int voh_regval = 0x1c72L;
    reg.write(HAWK::AD5560_CPL_DAC_X1, vol_regval);
    reg.write(HAWK::AD5560_CPH_DAC_X1, voh_regval);
    
    unsigned int iol_regval = 0x8000L; // base on the 25mA (4th) range
    unsigned int ioh_regval = 0x8000L; // base on the 25mA (4th) range
    reg.write(HAWK::AD5560_CPL_DAC_X1_5UA, iol_regval);
    reg.write(HAWK::AD5560_CPH_DAC_X1_5UA, ioh_regval);
    reg.write(HAWK::AD5560_CPL_DAC_X1_25UA, iol_regval);
    reg.write(HAWK::AD5560_CPH_DAC_X1_25UA, ioh_regval);
    reg.write(HAWK::AD5560_CPL_DAC_X1_250UA, iol_regval);
    reg.write(HAWK::AD5560_CPH_DAC_X1_250UA, ioh_regval);
    reg.write(HAWK::AD5560_CPL_DAC_X1_2_5MA, iol_regval);
    reg.write(HAWK::AD5560_CPH_DAC_X1_2_5MA, ioh_regval);
    reg.write(HAWK::AD5560_CPL_DAC_X1_25MA, iol_regval);
    reg.write(HAWK::AD5560_CPH_DAC_X1_25MA, ioh_regval);
    reg.write(HAWK::AD5560_CPL_DAC_X1_EXT_R1, iol_regval); //500mA
    reg.write(HAWK::AD5560_CPH_DAC_X1_EXT_R1, ioh_regval); //500mA
    reg.write(HAWK::AD5560_CPL_DAC_X1_EXT_R2, iol_regval); //1A
    reg.write(HAWK::AD5560_CPH_DAC_X1_EXT_R2, ioh_regval); //1A

    hwc.usDelay() |= reg.getTag(100).get(); // post a 100us to let reset set out.
}

//-----------------------------------------------------------------------
bool VIS72DpsInstrumentModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
//    std::cout << "VIS72DpsInstrumentModule::checkAndClearStatus" << std::endl;

    // Todo: add handling _iMainErr error bits.
    if (!_iMainErr.valid())
    {
        return false;
    }
    if (!_iMainErr->isSet() )
    {
        return false; // Exit if no errs to process
    }

    Core::HWContext hwc;
    Core::Register &reg(hwc.getRegister());
    if (reg.isSimMode())
    {
        return false;
    }

    reg.setRegisterBus(_myBus);
    unsigned int fpga_status = reg.read(HAWK::FPGA_STATUS);

    // Process error status.
    char detailChar[30];
    snprintf(detailChar, 30, "ERR::FPGA_STATUS(0x%08x)", fpga_status);
    std::string detail(detailChar);
    estat.insertError(getSlotId(), 0x40000010, detail);
    
    return true;
}

unsigned int VIS72DpsInstrumentModule::getFPGARev() const
{
    Core::HWContext hwc;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus);
    
    return reg.read(CPIN::FPGA_REV);
}

unsigned int VIS72DpsInstrumentModule::getFPGADate() const
{
    Core::HWContext hwc;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus);
    
    return reg.read(HAWK::FPGA_BUILD_DATE);
}

//-----------------------------------------------------------------------------------------
