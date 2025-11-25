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
// VI100Instrument.cpp

#include "VI100Instrument.h" // assure can build standalone
#include "VI100Globals.h"
#include "cap/worker/server/CapServer.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "instrument_generic/i2c/I2cTempLM75.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "testerbus/manager/InstanceTable.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include <ctime>

// registers
#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace LTXC::PHX_VI100::SEG1;

//#define VI100_DEBUG_TRIGGER
#define VI100_16_ENABLE_LOCAL_RESET_AND_REALIGNMENT_CONTROL  // KLUDGE: Allow baseboard bringup with/without localReset and localAlign
#define VI100_FORCE_RSC_STORE_ALL  // until the FW is updated to flush the cached RSC values to NVRAM when local reset is performed, the SW must write 1 to CPIn Seg0 CALBUS.STORE_ALL

namespace {
    std::string getPinNameByResourceNum(int const slotNum, int const rsrcChn) {
        //Resource number(0-95)   Pins
        //     0-14 (even)        1A-8A
        //     1-15 (odd)         1B-8B
        //     16-30 (even)       9A-16A
        //     17-31 (odd)        9B-16B
        //     32-46 (even)       17A-24A
        //     33-47 (odd)        17B-24B
        //     48-62 (even)       25A-32A
        //     49-63 (odd)        25B-32B
        return "Slot" + std::to_string(slotNum) + ".VI_" + // Slotx.VI_
          std::to_string(rsrcChn / 2 + 1) + "_" + // Slotx.VI_channel_
          (((rsrcChn & 1) == 0) ? "A" : "B"); // Slotx.VI_pinNum_A/B
    }
}

namespace LTXC {
    namespace PHX_VI100 {
        Phoenix::InstrumentFactory<VI100_16> VI100_16_Fac(UTL_PHX_INSTRUMENT_FAC_VI100_16);
        Phoenix::InstrumentFactory<VI100_32> VI100_32_Fac(UTL_PHX_INSTRUMENT_FAC_VI100_32);

        Phoenix::CpiBasicUserEvent::BasicAcc _vi100Events(Phoenix::CpiBasicUserEvent::ActMask, 2);

        Phoenix::CpiDcSync_Control2 &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
            // Get / Register our PowerIta control unit for our instrument type.
            // We use a type 2 setup (1MHz to 1.5MHz program range with system default of 1.25MHz).
            double min= 1e6,  max = 1.5e6,  dflt= 1.25e+6;
            // Need to support mixed system with 16/32 boards. ITA drivers are by InstrType
            if (tinfo.getFactoryName() == VI100_16_Fac.name()) { // Compiler will make this thread safe 1-time execution.
                static Phoenix::CpiDcSync_Control2 *pwrIta16 = new Phoenix::CpiDcSync_Control2(tinfo, Phoenix::CpiDcSync_Control2::phase0, min,  max,  dflt); // Compiler will make this thread safe 1-time execution.
                return *pwrIta16;
            }
            else { // Compiler will make this thread safe 1-time execution.
                static Phoenix::CpiDcSync_Control2 *pwrIta32 = new Phoenix::CpiDcSync_Control2(tinfo, Phoenix::CpiDcSync_Control2::phase0, min,  max,  dflt); // Compiler will make this thread safe 1-time execution.
                return *pwrIta32;
            }
        }
    }

    enum{ // Instancing BusID's for InstancingBusMask.  Id matches PCIe barspace / Segment ID.
        VI100_SEG0_BUSMASK = 0x1, // Seg0 = Bar0, No runtime functional registers here.
        VI100_SEG1_BUSMASK = 0x2, // Seg1 = Bar1
        VI100_SEG2_BUSMASK = 0x4, // Seg2 = Bar2
        VI100_ALL_SEGS_BUSMASK = VI100_SEG1_BUSMASK | VI100_SEG2_BUSMASK 
    };
}

static XDB::RegisterTable &rTbl1()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("VI100_Seg1", PHX_VI100::SEG1::installRegTable);
    return *instance;
}

static XDB::RegisterTable &rTbl2()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("VI100_Seg2", PHX_VI100::SEG2::installRegTable);
    return *instance;
}

namespace {
#ifdef VI100_16_ENABLE_LOCAL_RESET_AND_REALIGNMENT_CONTROL
#include <unistd.h>
static bool vi100_16_localResetAlignmentEnabled(0 == access("/tmp/vi100_16_enable_localResetAlignment", F_OK));
#endif
/*
  // Bit defines to be moved into the header file.
  const XDB::REG_MASK_TYPE SEG0_STATL_TOUT_STAT  = 0x00000002;
  const XDB::REG_MASK_TYPE SEG0_STATL_INT_WCHDOG = 0x00000004;
  const XDB::REG_MASK_TYPE SEG0_STATL_IPIFC_ERR  = 0x00000100;
  const XDB::REG_MASK_TYPE SEG0_STATL_IPFRM_ERR  = 0x00000200;
  const XDB::REG_MASK_TYPE SEG0_STATL_IPLEN_ERR  = 0x00000400;
  const XDB::REG_MASK_TYPE SEG0_STATL_IPPSN_ERR  = 0x00000800;
  const XDB::REG_MASK_TYPE SEG0_STATL_IPTTY_ERR  = 0x00001000;
  const XDB::REG_MASK_TYPE SEG0_STATL_IPBEN_ERR  = 0x00002000;
  const XDB::REG_MASK_TYPE SEG0_STATL_IPENA_STAT = 0x00004000;
  const XDB::REG_MASK_TYPE SEG0_STATL_IPTRG_STAT = 0x00008000;
  const XDB::REG_MASK_TYPE SEG0_STATL_OPCMD_ERR  = 0x00010000;
  const XDB::REG_MASK_TYPE SEG0_STATL_OPARB_ERR  = 0x00020000;
  const XDB::REG_MASK_TYPE SEG0_STATL_OPLEN_ERR  = 0x00040000;
  const XDB::REG_MASK_TYPE SEG0_STATL_OPCRD_ERR  = 0x00080000;
  const XDB::REG_MASK_TYPE SEG0_STATL_OPENA_STAT = 0x00400000;
  const XDB::REG_MASK_TYPE SEG0_STATL_OPTRG_STAT = 0x00800000;
  const XDB::REG_MASK_TYPE SEG0_STATL_EVLNK_ERR  = 0x01000000;
  const XDB::REG_MASK_TYPE SEG0_STATL_EVCHK_ERR  = 0x02000000;
  const XDB::REG_MASK_TYPE SEG0_STATL_EVADN_STAT = 0x04000000;
  const XDB::REG_MASK_TYPE SEG0_STATL_EVALC_STAT = 0x08000000;
  const XDB::REG_MASK_TYPE SEG0_STATL_EVPLC_STAT = 0x10000000;

  const XDB::REG_MASK_TYPE SEG0_STATU_DSQ1ST_ERR = 0x00000001;
  const XDB::REG_MASK_TYPE SEG0_STATU_DSQ2ST_ERR = 0x00000002;
  const XDB::REG_MASK_TYPE SEG0_STATU_DSQ1SD_ERR = 0x00000004;
  const XDB::REG_MASK_TYPE SEG0_STATU_DSQ2SD_ERR = 0x00000008;
  const XDB::REG_MASK_TYPE SEG0_STATU_DSPLL_ERR  = 0x00000020;
}

VI100CPInModule::VI100CPInModule(Core::InstrumentInfo const &iInfo, Phoenix::InstrumentPciFabric &pci):
    CPInModule(iInfo, pci)
{
    isVI100_16 = (UTL_INSTRUMENT_PARTNUM_VI100_16 == iInfo.getId().partNum()) ? true : false;
    variationId = std::stoul (iInfo.getId().variationId(), nullptr, 0); // variationId should be equal to or greater than 05 for VI100_16 and 02 for VI100_32
}

VI100CPInModule::~VI100CPInModule() {}

bool VI100CPInModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
#ifdef VI100_TRACE_ENABLED
  std::cout<<"VI100CPInModule::checkAndClearStatus(Slot "<<getSlotId()<<")"<<std::endl;
#endif
  // Handle CPIn related errors. PCI is already handled by the THCTL-PciFabric module.
  // NOTE: this override is only needed to ignore errors about the missing data sequencer memory.
  // It should largely be the same as in /vobs/idrivers/config/infrastructures/PhxInfrastruc/databus/CPInativeModule.cpp
  bool err(false);

  Core::HWContext hwc;
  Core::Register &reg(hwc.getRegister());
  if (reg.isSimMode())
    return err;

  int const len(_busAccess->size());
  union {
    unsigned int w[2];
    Cosmos::ulong64 q;
  } stat[len];

  {
    using namespace SEG0::CPIN; // Set to Segment0 access.
    reg.setRegisterBus(_segBus0);
    unsigned int ictl(reg.read(ITR_CTL));
    if ((ictl & ITR_CTL_MIR_EN) == 0) {
      err = true; estat.insertError(getSlotId(), 0x40000010, "Mirroring disabled");
      stat[0].w[0] = reg.read(SEG0_STATL); // Mirroring disabled, read the status directly.
      stat[0].w[1] = reg.read(SEG0_STATU);
      for (int segId(1), offset(SEG_STATL_S1 - SEG0_STATL); segId < len; ++segId) {
        stat[segId].w[0] = reg.read(SEG0_STATL + offset); // Read the segN status via Seg0 (will not block).
        stat[segId].w[1] = reg.read(SEG0_STATU + offset);
      }
    }
    else { // Mirroring enabled, simply read the mirrored data.
      for (int segId(0); segId < len; ++segId)
        stat[segId].q = _busAccess->cpiBus(segId).getMirroredStatus();
    }

    unsigned int seg0EventCheckMask(SEG0_STATL_EVLNK_ERR  |
                                    SEG0_STATL_EVCHK_ERR  |
                                    SEG0_STATL_EVADN_STAT |
                                    SEG0_STATL_EVALC_STAT |
                                    SEG0_STATL_EVPLC_STAT);
    if (getEventLink().evsRsrcId().getMask().empty()) // Independent CPI usage (Eg. NightHawk instrument).
      seg0EventCheckMask = 0; // Only check if eventlink is active (THCTL env).

    // Process Seg0 error status.
    if (((stat[0].w[0] ^ (SEG0_STATL_EVADN_STAT |
                          SEG0_STATL_EVALC_STAT |
                          SEG0_STATL_EVPLC_STAT)) &
                         (SEG0_STATL_TOUT_STAT  |
                          SEG0_STATL_INT_WCHDOG |
                          SEG0_STATL_IPIFC_ERR  |
                          SEG0_STATL_IPFRM_ERR  |
                          SEG0_STATL_IPLEN_ERR  |
                          SEG0_STATL_IPPSN_ERR  |
                          SEG0_STATL_IPTTY_ERR  |
                          SEG0_STATL_IPBEN_ERR  |
                          SEG0_STATL_OPCMD_ERR  |
                          SEG0_STATL_OPARB_ERR  |
                          SEG0_STATL_OPLEN_ERR  |
                          SEG0_STATL_OPCRD_ERR  |
                          seg0EventCheckMask))) {
      std::ostringstream detail;
      detail << "Seg0Err(0x" << std::hex << stat[0].q << std::dec << "):";
      if (stat[0].w[0] & SEG0_STATL_TOUT_STAT) {
        detail << " Timeout";
        reg.write(SEG0_STATL, SEG0_STATL_TOUT_STAT);
      }
      if (stat[0].w[0] & SEG0_STATL_INT_WCHDOG) {
        unsigned int sstat = reg.read(ITR_CTL);
        detail << " Interupt Swarm detected, setup=0x" << std::hex << sstat << std::dec;
        reg.write(ITR_CTL, (ITR_CTL_CLR_ERR | ITR_CTL_CLR_ERR_WE));
      }
      if (stat[0].w[0] & (SEG0_STATL_IPIFC_ERR  |
                          SEG0_STATL_IPFRM_ERR  |
                          SEG0_STATL_IPLEN_ERR  |
                          SEG0_STATL_IPPSN_ERR  |
                          SEG0_STATL_IPTTY_ERR  |
                          SEG0_STATL_IPBEN_ERR)) {
        detail << " IPP-PCIe(";
        if (stat[0].w[0] & SEG0_STATL_IPIFC_ERR) detail << " Interface";
        if (stat[0].w[0] & SEG0_STATL_IPFRM_ERR) detail << " Frame";
        if (stat[0].w[0] & SEG0_STATL_IPLEN_ERR) detail << " Length";
        if (stat[0].w[0] & SEG0_STATL_IPPSN_ERR) detail << " Poisoned";
        if (stat[0].w[0] & SEG0_STATL_IPTTY_ERR) detail << " TransType";
        if (stat[0].w[0] & SEG0_STATL_IPBEN_ERR) detail << " ByteEn";
        reg.write(IPP_PKT_ERR, ((stat[0].w[0]/SEG0_STATL_IPIFC_ERR) & 0x3f));
        detail << " )";
      }
      if (stat[0].w[0] & (SEG0_STATL_OPCMD_ERR  |
                          SEG0_STATL_OPARB_ERR  |
                          SEG0_STATL_OPLEN_ERR  |
                          SEG0_STATL_OPCRD_ERR)) {
        detail << "OPP(";
        if (stat[0].w[0] & SEG0_STATL_OPCMD_ERR) detail << " BadCmd";
        if (stat[0].w[0] & SEG0_STATL_OPARB_ERR) detail << " Arb";
        if (stat[0].w[0] & SEG0_STATL_OPLEN_ERR) detail << " Length";
        if (stat[0].w[0] & SEG0_STATL_OPCRD_ERR) detail << " PCIe Credit";
        reg.write(OPA_PKT_ERR, ((stat[0].w[0]/SEG0_STATL_OPCMD_ERR) & 0xf));
        detail << " )";
      }
      if ((stat[0].w[0] ^ (SEG0_STATL_EVADN_STAT |
                           SEG0_STATL_EVALC_STAT |
                           SEG0_STATL_EVPLC_STAT)) & seg0EventCheckMask) {
        detail << " EVT(";
        if (stat[0].w[0] & SEG0_STATL_EVLNK_ERR) detail << " LnkErr";
        if (stat[0].w[0] & SEG0_STATL_EVCHK_ERR) detail << " ChkErr";
        if (!(stat[0].w[0] & SEG0_STATL_EVADN_STAT)) detail << " !Algn";
        if (!(stat[0].w[0] & SEG0_STATL_EVALC_STAT)) detail << " !ALock";
        if (!(stat[0].w[0] & SEG0_STATL_EVPLC_STAT)) detail << " !PLLlock";
        detail << " )";
      }
      err = true; estat.insertError(getSlotId(), 0x40000010, detail.str());
    }
  }

  using namespace SEG1::CPIN;
  for (int segId(1); segId < len; ++segId) {
    // Process SegN error status.
    unsigned int errStat(SEG_STATL_STP_ERR | SEG_STATL_DMA_ERR | SEG_STATL_SEG_ERR);
    if (_busAccess->cpiBus(segId).isSegBusActive())
      errStat |= SEG_STATL_SGB_OFF;
    errStat &= stat[segId].w[0];
    if (errStat) {
      std::ostringstream detail;
      detail << "Seg" << segId << "Err(0x" << std::hex << stat[segId].q << std::dec << "):";
      reg.setRegisterBus(*_regBuses[segId]); // Switch to SegBusN to get detail / clear eror.
      if (errStat & (SEG_STATL_SEG_ERR | SEG_STATL_SGB_OFF)) {
        unsigned int sstat = reg.read(SBUS_STAT);
        detail << " SBus=0x" << std::hex << sstat << std::dec << "(";
        if (sstat & SBUS_STAT_P0_TO) detail << " P0TO";
        if (sstat & SBUS_STAT_RD_TO) detail << " RDTO";
        if ((errStat & SEG_STATL_SEG_ERR) &&
            !(sstat & (SBUS_STAT_P0_TO | SBUS_STAT_RD_TO)))
          detail << " Seg-ERR";
        if (sstat & SBUS_STAT_SB_TO) detail << " SBTO";
        if (_busAccess->cpiBus(segId).isSegBusActive()) {
          if (sstat & SBUS_STAT_SB_OFF) detail << " SBOFF";
          else if (errStat & SEG_STATL_SGB_OFF) detail << " SBus-OFF";
        }
        detail << " )";
        unsigned int clrStat(SBUS_STAT_SB_TO | SBUS_STAT_P0_TO | SBUS_STAT_RD_TO);
        if (_busAccess->cpiBus(segId).isSegBusActive()) // Only re-enable if bus is active.
          clrStat |= SBUS_STAT_SB_OFF;
        reg.write(SBUS_STAT, clrStat);
      }

      if (stat[segId].w[0] & SEG_STATL_STP_ERR) {
        unsigned int sstat = reg.read(STP_CSR);
        detail << " Poll=0x" << std::hex << sstat << std::dec << "(";
        if (sstat & STP_CSR_RD_ERR) detail << " RdErr";
        if (sstat & STP_CSR_P0_ERR) detail << " AcqErr";
        if (sstat & STP_CSR_SQ_ERR) detail << " SeqErr";
        detail << " )";
        reg.write(STP_CSR, STP_CSR_RD_ERR | STP_CSR_P0_ERR | STP_CSR_SQ_ERR);
      }
      if (stat[segId].w[0] & SEG_STATL_DMA_ERR) {
        // Simply report status, dma handler needs to clear errors.
        unsigned int sstat = reg.read(DMA_CSR);
        detail << " DMA=0x" << std::hex << sstat << std::dec;
      }
      err = true; estat.insertError(getSlotId(), 0x40000010, detail.str());
    }
  }
  std::ostringstream stm;
  for (int segId(1); segId < len; ++segId)
    if ((stat[segId].w[0] & SEG_STATL_STP_BUSY) == 0) { if (!stm.str().empty()) stm << "&"; stm << segId; }
  if (!stm.str().empty()) {
    err = true; estat.insertError(getSlotId(), 0x40000010, ("Seg"+stm.str()+" Poller disabled"));
  }
  std::string pstr("");
  Core::PciDevice::ErrorMask emask;
  if ((emask = getPciFabric().getCpiDevice().hasError(&pstr,true)) != 0) {
    std::ostringstream msg; msg << "CPIn-PciErrs=" << pstr;
    err = true; estat.insertError(getSlotId(), emask, msg.str());
  }

    // detect mezzanine board for VI100_32
    if (!isVI100_16) {
        if (VI100_SUP_LIB::VI100ConfigSupport::hasMezzanineBoard(getSlotId())) {
            err = true;
            std::ostringstream msg;
            msg << "Missing mezzanine board, mezzanine part number: " << UTL_MEZZANINE_PARTNUM;
            estat.insertError(getSlotId(), 0x40000010, msg.str());
        }
    }
    else { // variationId should be equal to or greater than 05 for VI100_16
        if (variationId < MINIMUM_NEW_VI100_16_VARIATION_ID) {
            err = true;
            std::ostringstream msg;
            msg << "variation ID should be equal to or greater than 5, but it was " << variationId;
            estat.insertError(getSlotId(), 0x40000010, msg.str());
        }
    }

    return err;
*/

    class VI100CpiSensorMgr : public Core::SensorMgr
    {
    public:
        VI100CpiSensorMgr() : Core::SensorMgr() {}
        ~VI100CpiSensorMgr() {}

        // sensors registration: swId=calIdx (calData.temperature.cpin element index)
        // [0] = Outlet hot air exit motherboard
        // [1] = Inlet cold input air motherboard
        // [2] = Inlet mezzanine rider card, does not exists on VI100_16
        // [3] = Power motherboard
        // [4] = DUT I/O motherboard
        void registerSensors(Core::HWContext &hwc, Core::InstrumentBusSM const &bus) {
            if (isRegistered) // caller configFinalize() may be called many times as part of bootTP configuration
                return;

            Core::I2C_Bus &i2cPort0(bus.getI2cBus("CpiId"));
            Core::I2C_Bus &i2cPort1(bus.getI2cBus("CpiB1"));
            Core::SensorUptr lsensors[] = {
                Core::SensorUptr(new Core::I2C_LM75TempSensor(PHX_VI100::Outlet           , "Outlet"         , i2cPort0, 0)), // hot air exit motherboard
                Core::SensorUptr(new Core::I2C_LM75TempSensor(PHX_VI100::Inlet_Motherboard, "Inlet"          , i2cPort0, 1)), // cold input air motherboard
                Core::SensorUptr(new Core::I2C_LM75TempSensor(PHX_VI100::Inlet_Ridercard  , "Inlet Mezzanine", i2cPort1, 0)), // inlet rider card, does not exists on VI100_16
                Core::SensorUptr(new Core::I2C_LM75TempSensor(PHX_VI100::Power            , "Power"          , i2cPort0, 2)), // Power motherboard
                Core::SensorUptr(new Core::I2C_LM75TempSensor(PHX_VI100::DutIO            , "DUT I/O"        , i2cPort0, 3)), // DUT I/O motherboard
            };
            bool const isVI100_16(UTL_INSTRUMENT_PARTNUM_VI100_16 == bus.getId().partNum());
            for (Core::SensorUptr &sensor : lsensors) {
                if (isVI100_16 && PHX_VI100::Inlet_Ridercard == sensor->swId())
                    continue; // no Mezzanine for VI100_16
                if (sensor->isAvailable(hwc)) {
                    sensor->init(hwc);
                    emplace(sensor); // takes ownership of Uptr
                }
            }
            finalize();
        }

    private: // disallow copies of any kind.
        VI100CpiSensorMgr(VI100CpiSensorMgr const &) = delete;
        VI100CpiSensorMgr &operator=(VI100CpiSensorMgr const &) = delete;
    };

    class NullSensorMgr : public Core::SensorMgr
    {
    public:
        NullSensorMgr() : Core::SensorMgr() {}
        ~NullSensorMgr() {}
        void registerSensors(Core::HWContext &, Core::InstrumentBusSM const &) {}

    private: // disallow copies of any kind.
        NullSensorMgr(NullSensorMgr const &) = delete;
        NullSensorMgr &operator=(NullSensorMgr const &) = delete;
    };
}

VI100Base::VI100Base(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci, unsigned minVariationId):
    Instrument(id),
    _myBus(_instrInfo, pci),
    _section1(_instrInfo,
              "Baseboard",
              _myBus.getRegisterBus("Seg1"),
              _myBus.getJTagPort("JTag1_1"),
              _myBus.getI2cBus("CpiId")), // I2C0 bus to mainboard's ID EEPROM. However, there is not "CpiB0", just "CpiId"
    _pSection2(),
    minVariationId(minVariationId)
{
    registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
    registerModule(_section1);

    _myBus.mergeSegRegTbl(1, rTbl1());

    _vi100Events.registerToLink(_myBus.getEventLink());

    // Currently sensors (non-threaded) are registered for all processes, not just cmiServer
    // Due to SYSTEM_PR_DCV_TEMP_SENSOR property calls InstrumentBusSM.getTemp() directly on the local process, DCV Temp Check will fail on VI100 if only registering sensors for cmiServer.
    // About the potential race condition, at this time there is no race condition because DCV is not threaded (sequential), (apps) VI APIs are only getting temp via cmiServer cap 
    // thus at any given time sensors are not read simultaneously from all processes;
    // except when TP is running (sensor via cmiServer) and ConfigDisplay.py or ReadSensor.py are also run attached to utlrt (sensor via utlrt).
    // if server mode (program server or EUT no server), set VI100CpiSensorMgr else set NullSensorMgr
    // if (Cosmos::CapServer::getServerMode() == Cosmos::CapServer::ShrSysSrv || // Program Server (HUT, FUT)
    //     Cosmos::CapServer::getServerMode() == Cosmos::CapServer::UtilSrv)     // 0 (EUT)
        _myBus.setSensorMgr(new VI100CpiSensorMgr()); // takes ownership of ptr
    // else
    //     _myBus.setSensorMgr(new NullSensorMgr()); // takes ownership of ptr

    // finalizeConstruction() called in derived class after completion of all sections/segments
}

VI100Base::~VI100Base()
{
}

void VI100Base::identifyUnisonIDrivers()
{
}

void VI100Base::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    _myBus.getThreadableRsrcTable(tTbl);
}

bool VI100Base::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
#ifdef VI100_TRACE_ENABLED
  std::cout<<"VI100Base::checkAndClearStatus(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
    int const busMask(Core::TesterBus::InstanceTable::Reference().getBusMask(getSlotId()));
    bool err(((busMask & VI100_ALL_SEGS_BUSMASK) == VI100_ALL_SEGS_BUSMASK)
             ? _myBus.checkAndClearStatus(estat) // We own all bus segments, check everything
             : _myBus.checkAndClearStatus(estat, busMask)); // Only check what we own.
    if (busMask & VI100_SEG1_BUSMASK) err |= _section1.checkAndClearStatus(estat);
    if (_pSection2 &&
        (busMask & VI100_SEG2_BUSMASK)) err |= _pSection2->checkAndClearStatus(estat);

    return err;
}

void VI100Base::initialize(Core::HWContext &hwc)
{
#ifdef VI100_TRACE_ENABLED
  std::cout<<"VI100Base::initialize(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
    if (!isConfigured()) return;

    // VI100Base must do serial initialization for each module / segBus section.
    Instrument::initSerial(hwc);
    // Calls selfInit in order of:
    //  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
    //   instr.bus.selfInit(), instr.mod[x].selfInit(), instr.selfInit();
}

void VI100Base::fullReset(Core::HWContext &hwc)
{
#ifdef VI100_TRACE_ENABLED
  std::cout<<"VI100Base::fullReset(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
    // Serialized across instrument type locally since VI100 supports instancing per segment.
    for(Core::InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
        VI100Base *thisVi(dynamic_cast<VI100Base*>(&itemIter.getInstrument()));
        if (!thisVi || !thisVi->isConfigured()) continue; // Should never happen but crash protect.
        Core::HWContext::ResourcePusher pusher(hwc, *itemIter);
        int busMask(Core::TesterBus::InstanceTable::Reference().getBusMask(thisVi->getSlotId()));
        if ((busMask & VI100_ALL_SEGS_BUSMASK) == VI100_ALL_SEGS_BUSMASK) { // Whole instrument
            thisVi->selfReset(hwc); // Do Instrument self reset first.
            doSelfReset(thisVi->getBus(), hwc); // Then the Bus module
            auto const &mList = thisVi->getModules();
            for(auto mod(mList.begin()), modEnd(mList.end()); mod != modEnd; ++mod)
                doSelfReset(*(*mod), hwc); // Then each module
            thisVi->selfFinalReset(hwc); // Finally do whatever reset-cleanup is required of this instrument.
        }
        else { // Instancing active.  We can only reset the segments we own.

            // FIXME:: thixVi->selfReset(hwc); pull data from VI100Base::selfReset(Core::HWContext &hwc)
            //   and operate on the per-segment pieces that we own.

            //thisVi->getBus().selfReset(hwc, busMask);  // This clears events / DataSequencer. We cannot touch this in instancing.
            //  DataSequencer is un-usable with instancing as Unison currently uses it in a whole-system mode.
            //  ** Local perSegment usage is possible, where the IDriver defines a per-segement image driven by start (done) triggers.
            //  ** This would operate independently from Unison high-level whole-system Data-Sequencer knowledge.
            
            if (busMask & VI100_SEG1_BUSMASK) doSelfReset(thisVi->_section1, hwc);
            if (thisVi->_pSection2 &&
                (busMask & VI100_SEG2_BUSMASK)) doSelfReset(*thisVi->_pSection2, hwc);
            
            // thisVi->selfFinalReset(hwc); // NotUsed, so nothing to change.
        }
    }
}

void VI100Base::fastReset(Core::HWContext &hwc)
{
#ifdef VI100_TRACE_ENABLED
  std::cout<<"VI100Base::fastReset(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
    // Don't want to do this unless the instrument is configured and Fpga is loaded.
    if (!isConfigured()) return;

#ifdef VI100_FORCE_RSC_STORE_ALL  // until the FW is updated to flush the cached RSC values to NVRAM when local reset is performed, the SW must write 1 to CPIn Seg0 CALBUS.STORE_ALL
    {
#ifdef VI100_TRACE_ENABLED
      std::cout << " Issuing RSC STORE_ALL request" << std::endl;
#endif
      using namespace PHX_VI100::SEG0::CPIN;
      Core::Register &reg(hwc.getRegister());
      reg.setRegisterBus(_myBus.getRegisterBus("Seg0"));
      reg.write(CALBUS, CALBUS_STORE_ALL);
      hwc.usDelay().wait(reg.getTag(50000).get());
    }
#endif

#ifdef VI100_16_ENABLE_LOCAL_RESET_AND_REALIGNMENT_CONTROL  // KLUDGE: Allow baseboard bringup with/without localReset and localAlign
    if ( (!_pSection2 && vi100_16_localResetAlignmentEnabled) || _pSection2)
#endif
    {
#ifdef VI100_TRACE_ENABLED
      std::cout << " Performing localReset and localAlign..." << std::endl;
#endif
    // Reset the VIC fpga (On HW, this will cause all VIC registers except RAIL_REF to revert to their reset state)
    // warning: local reset is required to recover from deadbad and/or non default hw state situation without force loading fpga
    // NOTE: the local reset will also cause the Relay Switch Counts to be flushed out to NVRAM and the cached RSC values to be cleared
    _myBus.issueLocalReset(hwc);

    // wait for FPGA DLL's to relock
    // - note, when SPR 165865 is fixed, this wait can be removed
    // do not use status poller it may not yet be available after fpga local reset
    Cosmos::MicroSecDelay::wait(5000);

    // warning: local reset also clears segment alignment, so realign now, which does not affect system alignment (both segment and system rely on CPIn info to align)
    // if FW change behavior of local reset to not wipe out segment alignment then realign may be skipped
    std::ostringstream lclDetail;
    if (_myBus.getEventLink().localAlign(hwc, false, &lclDetail))
      std::cout<<"**** Warning: VI100Base::fastReset(): Event local alignment error."<<"\n Instrument="<<getInstrInfo().getName()<<" Slot="<<getInstrInfo().getSlotId()
               <<", error:"<<lclDetail.str()<<std::endl;
#ifdef VI100_16_ENABLE_LOCAL_RESET_AND_REALIGNMENT_CONTROL  // KLUDGE: Allow baseboard bringup with/without localReset and localAlign
    } else {
#ifdef VI100_TRACE_ENABLED
      std::cout << " Skipping localReset and localAlign!" << std::endl;
#endif
#endif
    }

    // Set the Rails to their HW reset value
    {
        _section1.setRailsToHWSafeState(hwc);
        if (_pSection2)
            _pSection2->setRailsToHWSafeState(hwc);
    }
}

// Create the special Resource Groups for the instrument.
void VI100Base::createSpecialGroups()
{
    int const slot = getSlotId();
#ifdef VI100_TRACE_ENABLED
  std::cout<<"VI100Base::createSpecialGroups(Slot "<<slot<<")"<<std::endl;
#endif
    std::string pinName = "";
    Cosmos::BitMask bMsk, tMsk, iMsk;
    Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
    int instanceBusMask(Core::TesterBus::InstanceTable::Reference().getBusMask(getSlotId()));
    int maxSegPerBoard (_pSection2 ? MAX_SEGMENTS_PER_BOARD_32 : MAX_SEGMENTS_PER_BOARD_16);
    int maxRsrcPerSeg  (MAX_RESOURCES_PER_SEGMENT);
    int index (0);

    for (int segIdx(0); segIdx < maxSegPerBoard; ++segIdx) {
        for (int rdx(0); rdx < maxRsrcPerSeg; ++rdx, ++index) {
            tMsk = 0;
            tMsk += index + getBaseRsrc();
            bMsk += tMsk;
            if (instanceBusMask & (2 << segIdx)) iMsk += tMsk; // Grow CurrInstanceResources.

            pinName = getPinNameByResourceNum(slot, index);

            rsrcMgr.createResourceGroup(pinName, tMsk);
        }
    }
    rsrcMgr.growResourceGroup(Core::TesterBus::CurrInstanceResources, iMsk);
    
    rsrcMgr.growResourceGroup(UTL_PHX_HWTYPE_VI100, bMsk);
    rsrcMgr.growResourceGroup(_pSection2 ? UTL_PHX_HWTYPE_VI100_32 : UTL_PHX_HWTYPE_VI100_16, bMsk);

    _myBus.assignBusToModule(1, _section1);
    if (_pSection2)
        _myBus.assignBusToModule(2, *_pSection2);

    createSpecialGroupsForPortA();
}

void VI100Base::createSpecialGroupsForPortA()
{
    int const slot = getSlotId();
    std::string pinName = "";
    Cosmos::BitMask bankMsk, chanMsk, tMsk;
    Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
    int maxSegPerBoard (_pSection2 ? MAX_SEGMENTS_PER_BOARD_32 : MAX_SEGMENTS_PER_BOARD_16);
    int maxRsrcPerSeg  (MAX_RESOURCES_PER_SEGMENT);
    int index (0);

    for (int segIdx(0); segIdx < maxSegPerBoard; ++segIdx) {
        bankMsk = chanMsk = 0;
        for (int rdx(0); rdx < maxRsrcPerSeg; ++rdx, ++index) {
            tMsk = 0;
            tMsk += index + getBaseRsrc();

            pinName = getPinNameByResourceNum(slot, index);
            if (pinName.back() == 'A') {
                chanMsk += tMsk;
                if ( 0 == (index % (NUM_RESOURCES_PER_CHANNEL * NUM_CHANNEL_PER_BANK)) )
                    bankMsk += tMsk;
            }
        }

        if (0 == segIdx){ // SEG1
            rsrcMgr.growResourceGroup(VI100_PRIMARY_RESOURCES_SEG1, chanMsk);
            rsrcMgr.growResourceGroup(VI100_BANK_RESOURCES_SEG1, bankMsk);
        }
        else if (_pSection2 && 1 == segIdx) { // SEG2
            rsrcMgr.growResourceGroup(VI100_PRIMARY_RESOURCES_SEG2, chanMsk);
            rsrcMgr.growResourceGroup(VI100_BANK_RESOURCES_SEG2, bankMsk);
        }
        else {} // should never reach here
    }
}

void VI100Base::instantiateDrivers()
{
#ifdef VI100_TRACE_ENABLED
  std::cout<<"VI100Base::instantiateDrivers(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
    _myBus.instantiateDrivers(_instrInfo.accessTypeInfo());

    getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.

    // directly load associated PhysicalDrivers.
    std::string const &testerType("PHX");
    std::string const &installDir(getInstallDir());

    // NOTE (N.B.) : Due to latent problem in silo mechanism w.r.t. packaging schemes, if driver A has a dependency on driver B,
    // then driver B must be loaded before driver A. Otherwise, the install location of driver B will incorrectly think it came
    // from location of driver A. While the actual loading of drivers A and B will succeed, downstream things that need to know
    // the install location of driver B will get the wrong location (it will think it came from location of driver A).
    // THUS - Need to load the matrix driver first because it has no dependencies whereas the vi driver depends on the matrix driver.
    // E.g. If the order was reversed, attempts to load the GDT xml file for the matrix driver will fail because it is not in
    // the driver installation location.
    CommonSys::PluginFinder::loadIDriver(testerType, VI100_TMU::DRIVER_NAME, installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, VI100_VI::DRIVER_NAME, installDir);
}

void VI100Base::hwProbe(Core::HWContext& hwc)
{
#ifdef VI100_TRACE_ENABLED
  std::cout<<"VI100Base::hwProbe(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif

    unsigned const variationId(std::stoul(getId().variationId(), nullptr, 0));
    if (variationId < minVariationId) {
        std::ostringstream err, msg;
        err << getMarketingName() << " Slot "<< getSlotId() << " board error: ";
        msg << "variation ID should be equal to or greater than " << minVariationId << ", but it was " << variationId;
        //COSMOS_THROW(Cosmos::ValidationError, err.str(), msg.str());
        std::cout << "*** ERROR! " << err.str() << msg.str() << std::endl;
    }
    if (_pSection2) {
        // detect mezzanine board for VI100_32
        if (!VI100_SUP_LIB::VI100ConfigSupport::hasMezzanineBoard(getSlotId())) {
            std::ostringstream err, msg;
            err << UTL_PHX_BOARD_NAME_VI100_32 << " Slot "<< getSlotId() << " board error: ";
            msg << "Missing mezzanine board, mezzanine part number: " << UTL_MEZZANINE_PARTNUM;
            //COSMOS_THROW(Cosmos::ValidationError, err.str(), msg.str());
            std::cout << "*** ERROR! " << err.str() << msg.str() << std::endl;
        }
    }

    _myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

    Cosmos::BitMask seg1Msk;
    Cosmos::BitMask seg2Msk;

    int maxRsrcPerSeg(MAX_RESOURCES_PER_SEGMENT);

    // Allocate all channel resources as they all exist when the instrument exists.
    int jdx(getBaseRsrc());
    for (int idx(maxRsrcPerSeg); idx > 0; --idx, ++jdx){
        seg1Msk += jdx;
    }
    if (_pSection2) {
        jdx = getBaseRsrc() + maxRsrcPerSeg;
        for (int idx(maxRsrcPerSeg); idx > 0; --idx, ++jdx){
            seg2Msk += jdx;
        }
    }

    // Let the bus and base-class know the resources we need.
    _myBus.initBus(0, Cosmos::BitMask::emptyMask());
    _myBus.initBus(1, seg1Msk);
    if (_pSection2)
        _myBus.initBus(2, seg2Msk);

    // Since this instrument HW has the CPI BP_HVAUTHZD pin connected to the backplane HVAUTHZD pin,
    // set the Hi Voltage authorized to 0.
    // This allows the backplane HVAUTHZD to be passed through our CPIn to the instrument.
    {
      using namespace PHX_VI100::SEG0::CPIN;
      Core::Register &reg(hwc.getRegister());
      reg.setRegisterBus(_myBus.getRegisterBus("Seg0"));
      reg.write(SEG0_CTL, SEG0_CTL_BP_HVAUTHZD_NC_WE /* | (0 << SEG0_CTL_BP_HVAUTHZD_NC_OFFSET) */);
    }

    registerRsrcList(seg1Msk + seg2Msk);

    if (!_pSection2) {
        // Setup our SegBus segments.
        // *** Disabling bus when not used eliminates Status error due to no connection status.
        static_cast<LTXC::Phoenix::CpiRegBus &>(_myBus.getRegisterBus("Seg2").wrappedBus()).setSegBusActive(false);
    }

    _state = Instanciated;
}

void VI100Base::configFinalize(Core::HWContext& hwc, Core::InstrumentConfig::ConfigMode cmode)
{
#ifdef VI100_TRACE_ENABLED
  std::cout<<"VI100Base::configFinalize entry(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
    if (!_myBus.isAlive(hwc)) {
        _state = ConfigError;
    }
    else {
        Instrument::configFinalize(hwc, cmode);
    }

    if (isConfigured()){
        Cosmos::BitMask pollerSegments;
        if (_section1.isConfigured()) pollerSegments += 1;

        if (_pSection2 && _pSection2->isConfigured()) pollerSegments += 2;

        _myBus.initializeMirror(hwc, pollerSegments);
        getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc);
    }

    // Set Pwr Sequencer IC RTC
    {
      Core::Register &reg(hwc.getRegister());
      const double ADM1266_RTC_LSB = 1.0/(32768*2);
      const unsigned char ADM1266_RTC_REG = 0xDF;
      const int NUM_PWR_SEQ_IC = 3;
      const int NUM_CMD_BYTES = 2;
      const int NUM_TIME_BYTES = 7;
      const int ADM1266_UPDATE_TIME_US = 500;
      const unsigned char addrPwrSeq[NUM_PWR_SEQ_IC] = {0x80, 0x81, 0x82};

      reg.setRegisterBus(_myBus.getRegisterBus("Seg0"));

      for (int icIdx = 0; icIdx < NUM_PWR_SEQ_IC; ++icIdx) {
        unsigned char wcmd[NUM_CMD_BYTES] = {addrPwrSeq[icIdx], ADM1266_RTC_REG};
        unsigned char time2Byte[NUM_TIME_BYTES] = {0x6, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}; //data to write

        Core::I2C_Bus &i2c = getInstrInfo().getInstr().getBus().getI2cBus("CpiB2");

        Cosmos::Mutex::Lock portLock(i2c.getMutex()); // Get access to port.
        i2c.init(hwc,Core::I2C_Bus::S400k);  // Select port and set scan speed.

        time_t t = std::time(0); // get unix time
        unsigned long long int unixTime = t; //save unix time as int
        unsigned long long int unixTimeRTC = unixTime/ADM1266_RTC_LSB; //convert to RTC lsb

        for (int _i = 1; _i < NUM_TIME_BYTES; ++_i) {
          time2Byte[_i] = (unixTimeRTC >> 8*(_i-1)) & 0xFF;
        }

        //write unix time
        i2c.blockWrite(hwc, wcmd, NUM_CMD_BYTES, &time2Byte[0], NUM_TIME_BYTES);

        hwc.usDelay().wait(reg.getTag(ADM1266_UPDATE_TIME_US).get());

        i2c.disable(hwc);   // Done, disable access.
      }
    }
#ifdef VI100_TRACE_ENABLED
  std::cout<<"VI100Base::configFinalize exit(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
}

// calltree from bootTP to selfInit (tailored to VI100) (* means many similar calls)
// void UTL_DRIVER_MANAGER::ExchangeInventory()
// Step1: Bus detect (now done earlier)
//  testerBusIf.busDetect();
//  bootTP()
// Step2: Instantiate instruments
//   testerBusIf.probeBus(unisonConfigInstrIDs)
// Step3: InstrumentTable config
//   testerBusIf.configBus(Update, unisonConfigInstrIDs)
//   testerBusIf.initBus()
// Step4: Probe instruments
//   instr->probeConfig(context)*
// Step5: Configure ResourceManager
//   rsrcMgr.initialize()
// Step6: Configure instruments
//   instr.hwConfig(context, Update)*
// Step7: register drivers
//   instTable.registerDrivers()
// Step8: Reset the system
//   lcap->setS("Config.Reset", "SystemInitialize")
//    THCTL_Instrument::initialize()
//     Instrument::initSerial()
//      THCTL_Instrument::selfInit()
//       THCTL_Instrument::selfReset()
//        ThctlImaFabric::setClkRefFreq()
//         ThctlImaFabric::_cycleAlign()*  // sync clock
//          CPInEvents::localAlign()*
//           CPInEvents::_segAlign()*
//    VI100Base::initialize()*
//     Instrument::initSerial()
//      VI100Base::selfInit()
//      CPInModule::selfInit()
//      VicModule::selfInit()*
//      VI100Base::selfFinalInit()
void VI100Base::selfInit(Core::HWContext &hwc)
{
#ifdef VI100_TRACE_ENABLED
  std::cout<<"VI100Base::selfInit(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
    // Don't want to do this unless the instrument is configured and Fpga is loaded.
    if (!isConfigured()) return;

    if (false == _section1.isProgrammed()) return;
    if (_pSection2 && (false == _pSection2->isProgrammed())) return;

#ifdef VI100_DEBUG_TRIGGER
    std::cout <<" B4 issueLocalReset + event localAlign" << std::hex;
    Core::Register &reg(hwc.getRegister());
    for (unsigned mdx(1); mdx < 3; ++mdx) { // modules/segments indexes [1,2]
        Core::RegisterBus &rbus(getRegisterBusByIndex(mdx));
        reg.setRegisterBus(rbus);
        std::cout <<"\n  b4, "<<rbus.getName() << ", ITRG_CSR, P,0x" << reg.read(VIC::ITRG_CSR_P);
        reg.write(VIC::ITRG_CSR_P, VIC::ITRG_CSR_P_NUM_WE);
        for (unsigned idx(0); idx < ITRG_CSR_DEPTH; ++idx) {
            std::cout << ", P"<<(reg.read(VIC::ITRG_CSR_P) & VIC::ITRG_CSR_P_NUM);
            std::cout <<",0x" << reg.read(VIC::ITRG_CSR); // separate line because ITRG_CSR_P auto-incr
        }
#if 0 // wr dummy values
        reg.write(VIC::ITRG_CSR_P, VIC::ITRG_CSR_P_NUM_WE);
        for (unsigned idx(0); idx < ITRG_CSR_DEPTH; ++idx)
            reg.write(VIC::ITRG_CSR, VIC::ITRG_CSR_DLY_WE | ((0x111<<idx) << VIC::ITRG_CSR_DLY_OFFSET));
        std::cout <<"\n b4, "<<rbus.getName() << ", ITRG_CSR, P,0x" << std::hex << reg.read(VIC::ITRG_CSR_P);
        reg.write(VIC::ITRG_CSR_P, VIC::ITRG_CSR_P_NUM_WE);
        for (unsigned idx(0); idx < ITRG_CSR_DEPTH; ++idx) {
            std::cout << ", Q"<<(reg.read(VIC::ITRG_CSR_P) & VIC::ITRG_CSR_P_NUM);
            std::cout <<",0x" << reg.read(VIC::ITRG_CSR); // separate line because ITRG_CSR_P auto-incr
        }
#endif
    }
    std::cout << std::dec << std::endl;
#endif

#ifdef VI100_16_ENABLE_LOCAL_RESET_AND_REALIGNMENT_CONTROL  // KLUDGE: Allow baseboard bringup with/without localReset and localAlign
    if ( (!_pSection2 && vi100_16_localResetAlignmentEnabled) || _pSection2)
#endif
    {
#ifdef VI100_TRACE_ENABLED
      std::cout << " Performing localReset and localAlign..." << std::endl;
#endif
    // Reset the VIC fpga (On HW, this will cause all VIC registers except RAIL_REF to revert to their reset state)
    // warning: local reset is required to recover from deadbad and/or non default hw state situation without force loading fpga
    // issueLocalReset() could be called from configFinalize() (before system wide clock alignment done as part of THCTL instrument selfInit)
    _myBus.issueLocalReset(hwc);
    // wait for FPGA DLL's to relock
    // - note, when SPR 165865 is fixed, this wait can be removed
    // do not use status poller it may not yet be available after fpga local reset
    Cosmos::MicroSecDelay::wait(5000);
    // warning: local reset also clears segment alignment, so realign now, which does not affect system alignment (both segment and system rely on CPIn info to align)
    // if FW change behavior of local reset to no wipe out segment alignment then realign may be skipped
    std::ostringstream lclDetail;
    if (_myBus.getEventLink().localAlign(hwc, false, &lclDetail))
      std::cout<<"**** Warning: VI100Base::selfInit(): Event local alignment error."<<"\n Instrument="<<getInstrInfo().getName()<<" Slot="<<getInstrInfo().getSlotId()
               <<", error:"<<lclDetail.str()<<std::endl;
#ifdef VI100_16_ENABLE_LOCAL_RESET_AND_REALIGNMENT_CONTROL  // KLUDGE: Allow baseboard bringup with/without localReset and localAlign
    } else {
#ifdef VI100_TRACE_ENABLED
      std::cout << " Skipping localReset and localAlign!" << std::endl;
#endif
#endif
    }

    PHX_VI100::VI100CalData *calData(0);
    try { // catch the exception in case of bad calData from file and output the error message (cal data file not found)
        calData = &PHX_VI100::VI100CalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL);
    }
    catch (Cosmos::BaseException &exc) {
        calData = 0;
        std::cout<<std::endl
                 <<"**** Warning: Failed referencing Cal Data."<<std::endl
                 <<" Instrument="<<getInstrInfo().getName()
                 <<" Slot="<<getInstrInfo().getSlotId()
                 <<", error:"<<exc.getErrorData().getDetail()
                 <<std::endl;
    }
    Cosmos::BaseException::clearException();
    if (calData) {
        try { // catch the exception in case of bad calData from file and output the error message (write data to hw fail)
            calData->writeDataToHw(hwc);
        }
        catch (Cosmos::BaseException &exc) {
            std::cout<<std::endl
                     <<"**** Warning: Failed writing Cal Data to hardware."<<std::endl
                     <<" Instrument="<<getInstrInfo().getName()
                     <<" Slot="<<getInstrInfo().getSlotId()
                     <<", error:"<<exc.getErrorData().getDetail()
                     <<std::endl;
        }
        Cosmos::BaseException::clearException();
    }
}

void VI100Base::selfReset(Core::HWContext &hwc)
{
#ifdef VI100_TRACE_ENABLED
  std::cout<<"VI100Base::selfReset(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
    //TODO
}

VI100_16::VI100_16(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci) :
    VI100Base(id, pci, MINIMUM_NEW_VI100_16_VARIATION_ID)
{
#ifdef VI100_TRACE_ENABLED
    std::cout<<"VI100_16::VI100_16(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif

    // After all completion of all sections/segments finalize the Construction.
    _myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
        (new Core::JTagDevice(_myBus.getJTagPort("JTag1_0"), "CPIn", 1, _myBus.getJTagDevControl()));
}

VI100_16::~VI100_16()
{
    // Intentionally left blank
}

std::string const &VI100_16::getInstallDir() const
{
    return VI100_16_Fac.findInstallDir();
}

std::string const &VI100_16::getFactoryName() const
{
    return VI100_16_Fac.name();
}

int VI100_16::getResourceSpaceSize() const
{
    return MAX_RESOURCES_PER_BOARD_16;
}

VI100_32::VI100_32(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci) :
    VI100Base(id, pci, MINIMUM_NEW_VI100_32_VARIATION_ID)
{
#ifdef VI100_TRACE_ENABLED
    std::cout<<"VI100_32::VI100_32(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
    _pSection2 = std::unique_ptr<VicModule>(new VicModule(_instrInfo, // for mezzanine board
                                                          "Mezzanine",
                                                          _myBus.getRegisterBus("Seg2"),
                                                          _myBus.getJTagPort("JTag2_0"),
                                                          _myBus.getI2cBus("CpiB1"))); // I2C1 bus to MEZZ's ID EEPROM
    registerModule(*_pSection2);
    _myBus.mergeSegRegTbl(2, rTbl2());

    // After all completion of all sections/segments finalize the Construction.
    _myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
        (new Core::JTagDevice(_myBus.getJTagPort("JTag1_0"), "CPIn", 1, _myBus.getJTagDevControl()));
}

VI100_32::~VI100_32()
{
    // Intentionally left blank
}

std::string const &VI100_32::getInstallDir() const
{
    return VI100_32_Fac.findInstallDir();
}

std::string const &VI100_32::getFactoryName() const
{
    return VI100_32_Fac.name();
}

int VI100_32::getResourceSpaceSize() const
{
    return MAX_RESOURCES_PER_BOARD_32;
}
