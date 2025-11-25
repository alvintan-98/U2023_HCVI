/*************************************************************************\
* (c) Copyright 2012-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "MP1Instrument.h" // 1st include to assure can compile standalone.
#include "MP1BoardCalData.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "support_lib/port_support/PortRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "boost/lexical_cast.hpp"


using namespace LTXC;
using Phoenix::MP1Instr::MP1CPI;
using Phoenix::MP1Event;
using Phoenix::PHXResourceHelper;

namespace {
  Phoenix::InstrumentFactory<MP1CPI> MP1CPI_Fac("LTXC_PHX_MP1");

  Phoenix::CpiDcSync_Control &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
	// Get / Register our PowerIta control unit for our instrument type.
	// We use a type 2 setup (400kHz to 780kHz program range with system default of 625kHz).
	static Phoenix::CpiDcSync_Control *pwrIta = new Phoenix::CpiDcSync_Control(tinfo, 400e3); // Compiler will make this thread safe 1-time execution.
	return *pwrIta;
  }
}

//----------------------------------------------------------------------------
MP1CPI::MP1CPI(Core::InstrumentId const &id, Phoenix::InstrumentPciFabric &pci):
  Instrument(id),
  _myBus(_instrInfo, pci),
  _board(_instrInfo, _myBus.getRegisterBus("Seg1"), _myBus),
  _simpMod(_instrInfo, "SimMod")
{
  registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
  registerModule(_board);

  // Setup our SegBus segments.
  // *** Disabling bus when not used eliminates Status error due to no connection status.
  static_cast<CpiRegBus &>(_myBus.getRegisterBus("Seg2").wrappedBus()).setSegBusActive(false);

  // Register the MP1 Event capabilities.
  MP1Event::registerToLink(_myBus.getEventLink());

  // After all completion of all sections/segments finalize the Construction.
  _myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
    (new Core::JTagDevice(_myBus.getJTagPort("JTag1_0"), "CPIn", 1, _myBus.getJTagDevControl()));
}

MP1CPI::~MP1CPI()
{
}

std::string const &MP1CPI::getInstallDir() const
{
  return MP1CPI_Fac.findInstallDir();
}

std::string const &MP1CPI::getFactoryName() const
{
  return MP1CPI_Fac.name();
}

void MP1CPI::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
  _myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool MP1CPI::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  bool err(_myBus.checkAndClearStatus(estat));
  err |= _board.checkAndClearStatus(estat);
  return err;
}

void MP1CPI::initialize(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // MP1CPI must do serial initialization for each module / segBus section.
  Instrument::initSerial(hwc);
  // Calls selfInit in order of:
  //  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
  //   instr.bus.selfInit(), instr.mod[x].selfInit(), instr.selfInit();
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void MP1CPI::fullReset(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // MP1CPI must do serial reset for each module / segBus section.
  Instrument::resetSerial(hwc);
  // Calls selfReset in order of:
  //  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
  //   instr.bus.selfReset(), instr.mod[x].selfReset(), instr.selfReset();
}

// TODO remove fastReset?
// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void MP1CPI::fastReset(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // With serial Initialization required, leave fast Reset to the IDrivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void MP1CPI::instantiateDrivers()
{
  _myBus.instantiateDrivers(_instrInfo.accessTypeInfo());

  getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.

  //*** TODO directly load associated PhysicalDrivers.
}

void MP1CPI::identifyUnisonIDrivers()
{
  //*** TODO register Physical Driver type names to Unison.
}

//------------------------------------------------------------------
int MP1CPI::getResourceSpaceSize() const
{
  // System determines alignment rules within and across types.
  //  Include max count possible for instrument including internal resources if any.
  return MAX_RESOURCES_PER_BOARD_MP1;
}

void MP1CPI::hwProbe(Core::HWContext &hwc)
{
  _myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

  Cosmos::BitMask seg1Msk;  // It only contains 1 base resource the others are SW handled.

  // Allocate all channel resources's as they all exist when the MP1CPI instrument exists.
  int jdx(getBaseRsrc());
   for (int idx(MAX_CHANNELS_SECTION1); --idx >= 0; ++jdx)
    seg1Msk += jdx;

  // Let the bus and base-class know the what resources we need.
  _myBus.initBus(0, Cosmos::BitMask::emptyMask());
  _myBus.initBus(1, seg1Msk);
  _myBus.initBus(2, Cosmos::BitMask::emptyMask());


  //  Create specialized resource items
  int slot = getSlotId();
  const char *partnerSuffix[12] = {"D1",  "D0",  "D3",  "D2",  "D5",  "D4",  "D7",  "D6",  "D9","D8","CN","CP"};
  const char *primaryPin[12] = {"true", "false", "true", "false", "true", "false", "true", "false", "true", "false", "true", "false"  };
  for (int portNum = 0; portNum <= 6; ++portNum) {
    for (int portPin=0; portPin < MAX_CHANNELS_PER_PORT_MP1; ++portPin) {
      int rsrcIdx = (portNum*MAX_CHANNELS_PER_PORT_MP1) + portPin + getBaseRsrc();

      LTXC::Core::AttributeMap atMap;
      if (strlen(partnerSuffix[portPin]))
      {
          atMap["pinIsPrimary"].insert(primaryPin[portPin]); 
          atMap["partnerPin"].insert(PHXResourceHelper::getSlotChannelSyntax(portNum, slot, UTL_PHX_CHDESIG_DP, partnerSuffix[portPin]));
          _instrRsrcs.push_back(new Core::ResourceItem(rsrcIdx, _instrInfo, _myBus.getAssignedRegBus(rsrcIdx), atMap));
      }
    }
  }

  registerRsrcList(seg1Msk);

  _state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void MP1CPI::createSpecialGroups()
{
  using namespace Cosmos;
  Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());

  // Create Unison resource names which match the AdapterBoard naming convention.
  //  ** Do the individual Names first so the Resources pick up these names.
  //     Then do the groups.
  Cosmos::BitMask tMsk, bMsk;
  int slot = getSlotId();

  // One suffix for each pin of the port; all ports use the same suffixes
  const char *suffix[12] =         {"D0","D1","D2","D3","D4","D5","D6","D7","D8","D9","CP","CN"};

  for (int idx=0, portNum = 0; portNum <= 6; ++portNum) {
    int portIdx = idx + getBaseRsrc(); // = the first resource of the port
    Cosmos::BitMask portMsk;

    // Single-pin resource
    for (int portPin=0; portPin < MAX_CHANNELS_PER_PORT_MP1; ++idx, ++portPin) {
      tMsk = 0; tMsk += idx + getBaseRsrc(); bMsk += tMsk; portMsk += tMsk;
      std::string chnName(PHXResourceHelper::getSlotChannelSyntax(portNum, slot, UTL_PHX_CHDESIG_DP, suffix[portPin]));  // "Slot6.DP_6_CN"
      rsrcMgr.createResourceGroup(chnName, tMsk);
    }

    // Port resources (12 per port)
    std::string portName(PHXResourceHelper::getSlotChannelSyntax(portNum, slot, "MP1_PORT", ""));
    Core::ResourceId const &portRsrcGroup(rsrcMgr.createResourceGroup(portName, portMsk)); // "Slot6.MP1_PORT_0"
    PortRsrcGroupManager::instance()->addPortRsrcGroup(portIdx, portRsrcGroup);
  }

  PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_DP, bMsk); // "Slot6.DP"
  PHXResourceHelper::growResourceGroup(UTL_PHX_HWTYPE_MP1, bMsk); // "MP1"
  // These groups are used in the event folder creation process.
  PHXResourceHelper::growResourceGroup("UTL_MoonAlign_Needed", bMsk);
  PHXResourceHelper::growResourceGroup("UTL_PATBURST_CAPABLE", bMsk);
  PHXResourceHelper::growResourceGroup("UTL_SEQUENTIAL_FAIL_CAPABLE", bMsk);
  PHXResourceHelper::growResourceGroup("UTL_FRAME_CAPABLE", bMsk);

  Cosmos::BitMask diffNegChanMsk("9,21..57, 11,23..83");
  Cosmos::BitMask diffPosChanMsk(diffNegChanMsk);
  Cosmos::BitMask clockChanMsk("10,22..82, 11,23..83");
  Cosmos::BitMask clockSpecialChanMsk("69,81");
  // Define the channels associated with various registers in the FPGA.  These
  // channel groups do not represent every register in the FPGA, just the most
  // useful.  Representative register names are given along with each mask /
  // resource group.
  // For consistency, the first pin from each resource group is used to define
  // the mask.  Spaces are used to improve readability.
  Cosmos::BitMask txPortMask    ("0,10,12,22,24,34,36,46,48,58,60,   70,72,   82"); // TX_PORT2PORT_DESKEW, TX_T0_OFFSET_PE
  Cosmos::BitMask rxPortMask    ("0,   12,   24,   36,   48,   60,      72      "); // RX_PORT2PORT_DESKEW
  Cosmos::BitMask rxBitShiftMask("0,10,12,22,24,34,36,46,48,58,60,   68,72,   80"); // PE_RX_BIT_SHIFT, PFC_FAIL_CNT (for RX)
  Cosmos::BitMask txChannelMask ("0,10,12,22,24,34,36,46,48,58,60,69,70,72,81,82"); // PE_TX_BIT_SHIFT, PFC_FAIL_CNT (for TX)
  Cosmos::BitMask rxDataChanMask("0-8,10,12-20,22,24-32,34,36-44,46,48-56,58,60-70,72-82"); // PE_RX_RB

  // The following are for use with NestedRsrcIter
  const unsigned numTxPorts = 16;
  Cosmos::BitMask txFpgaPortMasks[numTxPorts] = {
    BitMask("0-9"),
    BitMask("10-11"),
    BitMask("12-21"),
    BitMask("22-23"),
    BitMask("24-33"),
    BitMask("34-35"),
    BitMask("36-45"),
    BitMask("46-47"),
    BitMask("48-57"),
    BitMask("58-59"),
    BitMask("60-68"),
    BitMask("69"),
    BitMask("70-71"),
    BitMask("72-80"),
    BitMask("81"),
    BitMask("82-83"),
    };
  const unsigned numRxPorts = 14;
  Cosmos::BitMask rxFpgaPortMasks[numRxPorts] = {
    BitMask("0-9"),
    BitMask("10-11"),
    BitMask("12-21"),
    BitMask("22-23"),
    BitMask("24-33"),
    BitMask("34-35"),
    BitMask("36-45"),
    BitMask("46-47"),
    BitMask("48-57"),
    BitMask("58-59"),
    BitMask("60-67"),
    BitMask("68-71"),
    BitMask("72-79"),
    BitMask("80-83"),
    };

  diffNegChanMsk.shift(getBaseRsrc());
  diffPosChanMsk.shift(getBaseRsrc() - 1);
  clockChanMsk.shift(getBaseRsrc());
  clockSpecialChanMsk.shift(getBaseRsrc());
  txPortMask.shift(getBaseRsrc());
  rxPortMask.shift(getBaseRsrc());
  rxBitShiftMask.shift(getBaseRsrc());
  txChannelMask.shift(getBaseRsrc());
  rxDataChanMask.shift(getBaseRsrc());

  std::string grpName = UTL_PHX_HWTYPE_MP1;
  // MP1_IODIFF_NEG:  contains the negative pins of each differential pair.
  // Used in MPT_CheckerSupport.cpp, in MP1Module.cpp, etc.
  PHXResourceHelper::growResourceGroup(grpName + "_IODIFF_NEG", diffNegChanMsk);
  PHXResourceHelper::growResourceGroup(grpName + "_IODIFF_POS", diffPosChanMsk);

  // MP1_CLOCK:  contains the per-port differential DQS clock pins (10,11,
  // 22,23, etc).  On ports 4,5,6, these need not be used as clock pins.
  PHXResourceHelper::growResourceGroup(grpName + "_CLOCK", clockChanMsk);
  // MP1_CLOCK_SPECIAL:  contains application-specific single-ended pins 69
  // and 81 (ports 5 and 6).  These pins are part of a differential pair on
  // ports 0-4 (and are contained in MP1_IODIFF_ENG for those ports).
  PHXResourceHelper::growResourceGroup(grpName + "_CLOCK_SPECIAL", clockSpecialChanMsk);
  // Rx and Tx phaser channels
  PHXResourceHelper::growResourceGroup(grpName + "_TX_PORT_CHANNELS", txPortMask);
  PHXResourceHelper::growResourceGroup(grpName + "_RX_PORT_CHANNELS", rxPortMask);
  PHXResourceHelper::growResourceGroup(grpName + "_RX_BIT_SHIFT_CHANNELS", rxBitShiftMask);
  PHXResourceHelper::growResourceGroup(grpName + "_TX_CHANNELS", txChannelMask);
  PHXResourceHelper::growResourceGroup(grpName + "_RX_DATA_CHANNELS", rxDataChanMask);

  // Create 16 TX port groups, and 14 RX port groups.  For use with
  // NestedRsrcIter.
  for (unsigned i=0; i<numTxPorts; ++i) {
    txFpgaPortMasks[i].shift(getBaseRsrc());
    std::string resName = grpName + "_TxGrp" + boost::lexical_cast<std::string>(i);  // e.g. MP1_TxGrp12
    PHXResourceHelper::growResourceGroup(resName, txFpgaPortMasks[i]);
  }
  for (unsigned i=0; i<numRxPorts; ++i) {
    rxFpgaPortMasks[i].shift(getBaseRsrc());
    std::string resName = grpName + "_RxGrp" + boost::lexical_cast<std::string>(i);  // e.g. MP1_RxGrp3
    PHXResourceHelper::growResourceGroup(resName, rxFpgaPortMasks[i]);
  }

  // Lastly establish our named module resource information.
  Cosmos::BitMask msk1;
  int jdx(getBaseRsrc());
  for (int idx(MAX_CHANNELS_SECTION1); --idx >= 0; ++jdx) msk1 += jdx;

  // Establish our named module resource information and assign the segBus's
  _board.setRsrcList(_myBus.getSegBusMask(1));
  updateManagedRsrcs(_board.getRsrcId()); // These are the managed resources for our instrument.
//  _myBus.assignBusToModule(1, _board); // channels have dedicated segBus.
}

void MP1CPI::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (!_myBus.isAlive(hwc)) _state = ConfigError;
  else Instrument::configFinalize(hwc, cmode);
  if (!isConfigured()) return;

  getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc); 

  // All our FPGA's are setup, start the statusMirror/Poller.
  Cosmos::BitMask pollerSegments;
  if (_board.isConfigured()) pollerSegments += 1;
  _myBus.initializeMirror(hwc, pollerSegments);
}

// Reset from any condition.
void MP1CPI::selfReset(Core::HWContext &hwc)
{
  using namespace PHX_MP1::SEG1::PAT;
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( _myBus.getRegisterBus("Seg0"));
  reg.write(PHX_MP1::SEG0::CPIN::DCSYNC_CLK, 0xa0); //set Freq to 160
  reg.setRegisterBus( _myBus.getRegisterBus("Seg1"));
  // TODO: Need to default this Register for now.
  //If this is calibrated and saved to cal file then this needs to be removed from here and put in the calBoardData.cpp.
  //Round trip delay: Extra sequencer pipeline clocks to Capture. 
  // MPAT rev 123:  RT_DELAY plus VMC_GSF_CSR_DLY should = 48 (decimal).
  reg.write(PHX_MP1::SEG1::PAT::RT_DELAY, 39); 
  // TODO rework Global StopFail delay once SPR152207 is fixed
  reg.write(PHX_MP1::SEG1::PAT::VMC_GSF_CSR, PHX_MP1::SEG1::PAT::VMC_GSF_CSR_DLY_WE | (PHX_MP1::SEG1::PAT::VMC_GSF_CSR_DLY & 0x09));
  // SPR 153759:  These 2 resets are necessary to ensure a stable TREF edge
  // time from run to run and from session to session.
  reg.write(PHX_MP1::SEG1::PAT::CLKDIV_CTL, PHX_MP1::SEG1::PAT::CLKDIV_CTL_VAR200_SYNC);
  hwc.usDelay() |= reg.getTag(1000).get();
  hwc.usDelay().wait();  // wait for delay to complete
  reg.write(PHX_MP1::SEG1::PAT::CLKDIV_CTL, PHX_MP1::SEG1::PAT::CLKDIV_CTL_FIX200_SYNC);
  hwc.usDelay() |= reg.getTag(1000).get();
  hwc.usDelay().wait();  // wait for delay to complete

  // Set TX and RX clock dividers to full rate.  Then re-sync.
  unsigned wrDat = 0x10000;
  reg.write(RATE_CLKDIV, wrDat | 0);  //RX
  reg.write(RATE_CLKDIV, wrDat | 1);  //TX right
  reg.write(RATE_CLKDIV, wrDat | 2);  //TX left
  reg.write(CLKDIV_CTL, CLKDIV_CTL_RATE_SYNC);
  hwc.usDelay() |= reg.getTag(1000).get();
  hwc.usDelay().wait();

  if (_state >= Configured) {// Don't want to do it unless the instrument is configured and Fpga is loaded.
    MP1::MP1BoardCalData *calData(0);
    try { // catch the exception in case of bad calData reference and output the error message
      calData = &(MP1::MP1BoardCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
    }
    catch (Cosmos::BaseException &exc) {
      calData = 0;
      std::cout<<std::endl
        <<"**** Warning: Failed to reference calData."<<std::endl
        <<" Instrument="<<getInstrInfo().getName()
        <<" Slot="<<getInstrInfo().getSlotId()
        <<", error:"<<exc.getErrorData().getDetail()
        <<std::endl;
    }
    Cosmos::BaseException::clearException();

    if (calData) {
      try { // catch the exception in case of bad calData from file and output the error message
        calData->writeDataToHw(hwc);
      }
      catch (Cosmos::BaseException &exc) {
        std::cout<<std::endl
          <<"**** Warning: Failed writing calData to hardware."<<std::endl
          <<" Instrument="<<getInstrInfo().getName()
          <<" Slot="<<getInstrInfo().getSlotId()
          <<", error:"<<exc.getErrorData().getDetail()
          <<std::endl;
      }
      Cosmos::BaseException::clearException();
    }
  }
  // initialize moon registers
  using namespace LTXC::PHX_MP1::SEG1::PAT;
  reg.setRegisterBus( _myBus.getRegisterBus("Seg1"));
  reg.write(TGEN_MOON_CAL_CNT, 0);
  reg.write(PAT_START_PM, MP1_TO_DPIN96_PRE_MOON_LATENCY);			// Calibration needs to setup the pre delay value
  reg.write(MSYNC_DLY, 0);			// Calibration needs to setup the post delay value
  reg.write(TGEN_MOON_REF50_CNT, TGEN_MOON_REF50_CNT_CVAL_WE | (1000 - 1));	// default moon period to 1us
  reg.write(TGEN_MOON_TREF_CNT, TGEN_MOON_REF50_CNT_CVAL_WE | (1000 - 1));	// default moon period to 1us
  reg.write(TGEN_MOON_DDS_CNT, TGEN_MOON_REF50_CNT_CVAL_WE | (1000 - 1));	// default moon period to 1us
  reg.write(VGEN_FRAME, 533); // Preset the FRAME_COUNT to 4uS for max frequency of 1066 (7.5ns sequence period)

  using namespace LTXC::PHX_MP1::SEG1;
  reg.write(CPIN::EVTRG_DLY, ((CPIN::EVTRG_DLY_ENEVA_WE | ( 0 << CPIN::EVTRG_DLY_ENEVA_OFFSET)) |   // default to disable source event delay feature
                              (CPIN::EVTRG_DLY_SCDLY_WE | (17 << CPIN::EVTRG_DLY_SCDLY_OFFSET))));  // default delay value to 17 for coarse delay for events generated in the segment (@30ns LSB)
}

//TODO add selfInit ?
