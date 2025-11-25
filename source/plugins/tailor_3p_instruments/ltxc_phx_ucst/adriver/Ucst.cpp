/*************************************************************************\
* (c) Copyright 2015-2022, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "include/Ucst.h" // Assure can compile standalone
#include "../support/config/UCSTBoardCalData.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "cosmlib/thread_support/Mutex.h"
#include "dev/Plugin.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/UTLDigitalSupport.h"
#include "dev/UTLPropertyManager.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "XDB/Phoenix/derived/registers/PHX_UCST.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstanceTable.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"

//#define UCST_DEBUG
#ifdef UCST_DEBUG
#include <iomanip>
#endif

using namespace LTXC;
using namespace std;

namespace {
  unsigned int convertDouble2UInt(double fval, double rangeLsb) {
    return static_cast<unsigned int>(fval / rangeLsb + 0.5);
  }

  // GX1 slots which interface to UCST.
  Cosmos::BitMask const ConditionedSlotsSet("2, 5, 6, 9, 10, 13, 14, 17");

  double const UCST_DAC_LEVEL_LSB(4.1 * 4.096 / 65536.0);
  double const UCST_DAC_LEVEL_MIN_HW(0.0);
  double const UCST_DAC_LEVEL_MIN(UCST_DAC_LEVEL_LSB * convertDouble2UInt(6.0, UCST_DAC_LEVEL_LSB));
  double const UCST_DAC_LEVEL_MAX_HW(UCST_DAC_LEVEL_LSB * 65535.0);
  double const UCST_DAC_LEVEL_MAX(UCST_DAC_LEVEL_LSB * convertDouble2UInt(16.0, UCST_DAC_LEVEL_LSB));
  double const UCST_DAC_LEVEL_DEF(UCST_DAC_LEVEL_MIN);

  constexpr unsigned int UCST_SPI_CH_CSR_OFFSET(PHX_UCST::SEG1::UCST_B::SPI_1_CSR - PHX_UCST::SEG1::UCST_B::SPI_0_CSR);
  constexpr int STATUS_EVNT_DET_MASK( PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_0 | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_1
                                    | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_2 | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_3
                                    | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_4 | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_5
                                    | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_6 | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_7
                                    | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_8 | PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_9 );

  const std::string PsGateEv("HvGateTH");
  const Cosmos::PooledString PsUser  ("User");

  // caches
  Cosmos::Mutex _cacheMutex;
  FloatS cacheHvLevel(UCST_DAC_LEVEL_DEF);
  Core::SitelessHwResource cacheHvEnabledGxRsrc;
  Core::SitelessHwResource cacheDisconnectGxRsrc;

  // Event setup (global to program) cache
  Core::EventFolder *hvEventFolder(0);
  PinM hvGatePin;
  Core::Resource gateRsrcs;  // To keep track of source resources (will contain single resource pre test head, based on gatePin definition)

  //For instacing support 
  unsigned int ucstChsBits(0);
  std::vector<int> ucstChNum;
  std::string ucstImaRsrcStr("IMAS_UCST");

  UTL_PROPERTY_MANAGER *getDigPM() {
    static UTL_PROPERTY_MANAGER *digPM(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME));
    return digPM;
  }

  // helper to return true if there are any pins of a given hwtype in the filtered pins
  bool isAnyFilteredPin(utl_IPinML const &pins) {
    bool isAnyPin = false;
    for (utl_IPinMLIter pinItr(pins.Begin()); !isAnyPin && !pinItr.End(); ++pinItr)
      isAnyPin = true;
    return isAnyPin;
  }

  // A singleton class is used for translation between UCST and GX resources. It builds and records in
  // the map per UCST slot ID once in the construtor with the following: UCST module, gx slot offset, and gx resource name.
  // Caller can access to this information in the subsequence calls to the get() function to save time.
  class UcstGxRsrcTranslator {
  private:
    struct UcstGxInfo {
      int _ucstModule;
      int _gxSlotOffset;
      std::string _gxRsrcName;

      UcstGxInfo() : _ucstModule(-1), _gxSlotOffset(-1), _gxRsrcName("") {}
      UcstGxInfo(int ucstModule, int gxSlotOffset, const std::string & gxRsrcName) :
        _ucstModule(ucstModule), _gxSlotOffset(gxSlotOffset) , _gxRsrcName(gxRsrcName) {}
    };

    // map <ucstSlotId, UcstGxInfo>
    std::map<int, UcstGxInfo> _ucstGxInfoMap;
    mutable Cosmos::Mutex _mutex;

    UcstGxRsrcTranslator(); // Singleton existence.
    ~UcstGxRsrcTranslator();
  public:
    static UcstGxRsrcTranslator &Reference(); // Get Singleton reference.
    bool get(int ucstSlotId, int & ucstModule, int & gxSlotOffset, std::string & gxRsrcName);

  private: // Disallow copies.
    UcstGxRsrcTranslator(const UcstGxRsrcTranslator&);
    UcstGxRsrcTranslator &operator=(const UcstGxRsrcTranslator&);
  }; // UcstGxRsrcTranslator

  // The constructor builds the map of the UCST and GX translation information once using the UCST slot ID as a key to the map
  UcstGxRsrcTranslator::UcstGxRsrcTranslator()
  {
    Cosmos::Mutex::Lock lock(_mutex);

    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    static const Core::Resource allUcsts("IMAS_UCST");
    static std::string gxRsrcName("IMA0_UCST_GX");

    // 1 pin per slot so does not matter whether slotItr or pinItr
    for (Core::SlotRsrcIter uItr(allUcsts); !uItr.atEnd(); ++uItr) {
      int const ucstSlotId(uItr.getSlotId());
      // get user GX resources associated with this ucst slot
      int ucstModule(-1);
      translator.systemSlot2physicalCageSlot(ucstSlotId, ucstModule);
      int const gxSlotOffset(translator.getMaxLogicalSlotsPerCage() * ucstModule);
      gxRsrcName.replace(3, 1, 1, '0' + ucstModule);
      _ucstGxInfoMap[ucstSlotId] = UcstGxInfo(ucstModule, gxSlotOffset, gxRsrcName);
    }
  }

  UcstGxRsrcTranslator &UcstGxRsrcTranslator::Reference() 
  {
    static UcstGxRsrcTranslator *self(new UcstGxRsrcTranslator); // Compiler assure thread-safe one-time creation.
    return *self;
  }

  // With a UCST slot ID input, return the ucst module, gx slot offset, and gx rsrc name in the parameters.
  // If the UCST slot ID input is in the map, return true; otherwise, false.
  bool UcstGxRsrcTranslator::get(int ucstSlotId, int & ucstModule, int & gxSlotOffset, std::string & gxRsrcName)
  {
    Cosmos::Mutex::Lock lock(_mutex);
    bool found(false);
    auto ucstGxInfoItr = _ucstGxInfoMap.find(ucstSlotId);
    if (ucstGxInfoItr != _ucstGxInfoMap.end()) {
      const UcstGxInfo &ucstGxInfo(ucstGxInfoItr->second);
      ucstModule = ucstGxInfo._ucstModule;
      gxSlotOffset = ucstGxInfo._gxSlotOffset;
      gxRsrcName = ucstGxInfo._gxRsrcName;
      found = true;
    }
    return found; 
  }

  // enable/disable HvMode
  void setHvMode(Core::HWContext &hwc, bool isEnable)
  {
    Cosmos::Mutex::Lock lock(_cacheMutex);

    Core::Register &reg(hwc.getRegister());
    static const Core::Resource allUcsts(ucstImaRsrcStr);
    static std::string gxRegBusName("UCST_C0BusA");

    using namespace PHX_UCST::SPIBUS;
    // 1 pin per slot so does not matter whether slotItr or pinItr
    for (Core::SlotRsrcIter uItr(allUcsts); !uItr.atEnd(); ++uItr) {
      // get user GX resources associated with this ucst slot
      int const ucstSlotId(uItr.getSlotId());
      int ucstModule(-1);
      int gxSlotOffset(-1);
      std::string gxRsrcName;
      // get the ucstModule, gxSlotOffset, and gxRsrcName from caches in the singleton object for this ucstSlotId
      if ( ! UcstGxRsrcTranslator::Reference().get(ucstSlotId, ucstModule, gxSlotOffset, gxRsrcName))
        continue;;

      Core::Resource gxRsrcAssoc(gxRsrcName);
      gxRsrcAssoc &= hwc.getResource(); // user rsrcs masked with associated GX rsrcs within IMA

      // if resource is disconnected, do not allowed setting HV mode to avoid inconsistency between caches and hardware values
      // When connecting back, HV mode will be set based on user input.
      gxRsrcAssoc -= cacheDisconnectGxRsrc;
#ifdef UCST_DEBUG
      std::cout<<"ucstModule="<<module<<" ucstSlot="<<ucstSlotId<<" gxRsrcName="<<gxRsrcName<<" gxRsrc="<<gxRsrcAssoc<<std::endl;
#endif
      if (gxRsrcAssoc.empty())
        continue;

      // get ucst instrument
      const Core::Instrument &instr(uItr.getInstrument());

      // loop through user associated gx slot
      for (Core::SlotRsrcIter gItr(gxRsrcAssoc); !gItr.atEnd(); ++gItr) {
        Cosmos::BitMask gxRelId((*gItr).constructMask()); // GX rsrcId (per slot)
        int ucstIdx;
        for (ucstIdx = 0;ucstIdx < TailorUcst::MAX_ASSOC_GX_SLOTS;ucstIdx++) {
          if ((gItr.getSlotId() - gxSlotOffset) == TailorUcst::ucstChannelsToGxSlots[ucstIdx])
            break;
        }
        gxRelId.shift(-gItr.currInstrumentBase()->getBaseRsrc()); // GX relative rsrcId (per slot)
#ifdef UCST_DEBUG
        std::cout<<"  gxRelId="<<gxRelId<<std::endl;
#endif
        gxRegBusName.replace(6, 1, 1, '0'+ucstIdx);
        int bitOffset(0);
        for (char abx('A'); abx <= 'B'; ++abx) { // 'A' channel is for pins 0-95, 'B' channel is 96-191
          gxRegBusName.replace(10, 1, 1, abx);
          reg.setRegisterBus(instr.getRegisterBusByName(gxRegBusName));
          for (int cdx(0); cdx < TailorUcst::MAX_NUM_OF_PER_CHAN_UCST_REGISTERS; cdx++, bitOffset+=8) { // ucst channel index
            unsigned regData(gxRelId.extract(bitOffset) & UCST_C::HV_MODE_0_DATA); // 8 bits data
            if (regData) {
              if (isEnable)
                regData |= (regData << UCST_C::HV_MODE_0_DATA_WE_OFFSET);
              else // disable
                regData = (regData << UCST_C::HV_MODE_0_DATA_WE_OFFSET);
              reg.write(UCST_C::HV_MODE_0 + 4 * cdx, regData);
#ifdef UCST_DEBUG
              std::cout<<"    gxRegBusName="<<gxRegBusName<<" HV_MODE_"<<cdx<<" bitOffset="<<std::setw(3)<<bitOffset<<" regData=0x"<<std::hex<<(gxRelId.extract(bitOffset) & UCST_C::HV_MODE_0_DATA)
                       <<"  :wr 0x"<<std::setw(3)<<(UCST_C::HV_MODE_0 + 4 * (cdx - '0'))<<" 0x"<<regData<<std::dec<<std::endl;
#endif
            }
          }
        }
      }
      // caching
      if (isEnable)
        cacheHvEnabledGxRsrc += gxRsrcAssoc;
      else // disable
        cacheHvEnabledGxRsrc -= gxRsrcAssoc;
    }
  }

  // This function sets connect or disconnect to/from normal operation base on the isConnect parameter.
  // A nornal operation (or connect) is when either ST or HV switch is enabled (or closed)
  // An abnormal operation (or disconnect) is when both ST and HV switches are disabled (or opened)
  // The GX1 resource must be pushed into hwc before calling this function
  void setConnect(Core::HWContext &hwc, bool isConnect)
  {
    Cosmos::Mutex::Lock lock(_cacheMutex);

    Core::Register &reg(hwc.getRegister());
    static const Core::Resource allUcsts(ucstImaRsrcStr);
    static std::string gxRegBusName("UCST_C0BusA");

    using namespace PHX_UCST::SEG1;
    using namespace PHX_UCST::SPIBUS;

    // 1 pin per slot so does not matter whether slotItr or pinItr
    for (Core::SlotRsrcIter uItr(allUcsts); !uItr.atEnd(); ++uItr) {
      // get user GX resources associated with this ucst slot
      int const ucstSlotId(uItr.getSlotId());
      int ucstModule(-1);
      int gxSlotOffset(-1);
      std::string gxRsrcName;
      // get the ucstModule, gxSlotOffset, and gxRsrcName from caches in the singleton object for this ucstSlotId
      if ( ! UcstGxRsrcTranslator::Reference().get(ucstSlotId, ucstModule, gxSlotOffset, gxRsrcName))
        continue;

      Core::Resource gxRsrcAssoc(gxRsrcName);
      gxRsrcAssoc &= hwc.getResource(); // user rsrcs masked with associated GX rsrcs within IMA
#ifdef UCST_DEBUG
std::cout<<"module="<<ucstModule<<" ucstSlot="<<ucstSlotId<<" gxRsrcName="<<gxRsrcName<<" gxRsrc="<<gxRsrcAssoc<<std::endl;
#endif
      if (gxRsrcAssoc.empty())
        continue;

      // get ucst instrument
      const Core::Instrument &instr(uItr.getInstrument());

      unsigned int discRegVal(0);
      // loop through user associated gx slot
      for (Core::SlotRsrcIter gItr(gxRsrcAssoc); !gItr.atEnd(); ++gItr) {
        Cosmos::BitMask gxRelId((*gItr).constructMask()); // GX rsrcId (per slot)
        const int gxSlotNum(gItr.getSlotId());
        // The GX1 slot number must be converted to the slot in the first IMA (by subtracting the gx slot offset)
        // before passing into this mapping gxSlotsToUcstChannels array
        const int ucstIdx(TailorUcst::gxSlotsToUcstChannels[gxSlotNum - gxSlotOffset]);
        if (ucstIdx == -1)
          continue; // this gx slot is not part of the UCST
        gxRelId.shift(-gItr.currInstrumentBase()->getBaseRsrc()); // GX relative rsrcId (per slot)
        switch (ucstIdx) {
        case 0:
          discRegVal |= UCST_B::DISCONNECT_CH0_WE | UCST_B::DISCONNECT_CH0;
          break;
        case 1:
          discRegVal |= UCST_B::DISCONNECT_CH1_WE | UCST_B::DISCONNECT_CH1;
          break;
        case 2:
          discRegVal |= UCST_B::DISCONNECT_CH2_WE | UCST_B::DISCONNECT_CH2;
          break;
        case 3:
          discRegVal |= UCST_B::DISCONNECT_CH3_WE | UCST_B::DISCONNECT_CH3;
          break;
        case 4:
          discRegVal |= UCST_B::DISCONNECT_CH4_WE | UCST_B::DISCONNECT_CH4;
          break;
        case 5:
          discRegVal |= UCST_B::DISCONNECT_CH5_WE | UCST_B::DISCONNECT_CH5;
          break;
        case 6:
          discRegVal |= UCST_B::DISCONNECT_CH6_WE | UCST_B::DISCONNECT_CH6;
          break;
        case 7:
          discRegVal |= UCST_B::DISCONNECT_CH7_WE | UCST_B::DISCONNECT_CH7;
          break;
        default:
          break; // should not get here
        }
#ifdef UCST_DEBUG
std::cout<<"  gxRelId="<<gxRelId<<" ucstIdx="<<ucstIdx<<" gxSlotNum="<<gxSlotNum<<" discRegVal=0x"<<std::hex<<discRegVal<<std::dec<<std::endl;
#endif
        gxRegBusName.replace(6, 1, 1, '0'+ucstIdx);
        int bitOffset(0);
        for (char abx('A'); abx <= 'B'; ++abx) { // 'A' channel is for pins 0-95, 'B' channel is 96-191
          gxRegBusName.replace(10, 1, 1, abx);
          reg.setRegisterBus(instr.getRegisterBusByName(gxRegBusName));
          for (int cdx(0); cdx < TailorUcst::MAX_NUM_OF_PER_CHAN_UCST_REGISTERS; cdx++, bitOffset+=8) { // ucst channel index
            unsigned regData(gxRelId.extract(bitOffset) & UCST_C::DISC_0_DATA); // 8 bits data
            if (regData) {
              if (isConnect) // connect
                regData = (regData << UCST_C::DISC_0_DATA_WE_OFFSET);
              else // disconnect
                regData |= (regData << UCST_C::DISC_0_DATA_WE_OFFSET);
              reg.write(UCST_C::DISC_0 + 4 * cdx, regData);
#ifdef UCST_DEBUG
std::cout<<"    gxRegBusName="<<gxRegBusName<<" Connect="<<isConnect<<" DISC_"<<cdx<<" bitOffset="<<std::setw(3)<<bitOffset<<" regData=0x"<<std::hex<<(gxRelId.extract(bitOffset) & UCST_C::DISC_0_DATA)
         <<"  :wr 0x"<<std::setw(3)<<(UCST_C::DISC_0 + 4 * (cdx - '0'))<<" 0x"<<regData<<std::dec<<std::endl;
#endif
            }
          }
        }
#ifdef UCST_DEBUG
std::cout<<std::endl;
#endif
      }
#ifdef UCST_DEBUG
std::cout<<"  discRegVal=0x"<<std::hex<<discRegVal<<std::dec<<std::endl<<std::endl;
#endif
      reg.setResource(uItr.getFirstResourceItem());
      reg.write(UCST_B::DISCONNECT, discRegVal);

      // caching
      if (isConnect)
        cacheDisconnectGxRsrc -= gxRsrcAssoc;
      else // disconnect
        cacheDisconnectGxRsrc += gxRsrcAssoc;
    }
  } // end of setConnect
} // namespace

Ucst UCST;

void Ucst::Initialize()
{
  Cosmos::Mutex::Lock lock(_cacheMutex);

  // disable hvMode for all gxpins that were enabled
  // gxpins not enabled from this adriver are not disabled here
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  {
    Core::HWContext::ResourcePusher push(hwc, cacheDisconnectGxRsrc);
    setConnect(hwc, true);
  }
  Core::HWContext::ResourcePusher push(hwc, cacheHvEnabledGxRsrc);
  setHvMode(hwc, false);

  // reset hvLevel
  SetHvLevel(UCST_DAC_LEVEL_DEF);

  // disconnect trigger
  DisconnectTrigger();
}

// pins are GX1 pins on slot(s) supported in the UCST
void Ucst::Connect(const PinML &pins, const UCST_ConnectModeM &mode)
{
  UCST_ConnectModeM1D modeM1D(pins.GetNumPins(), mode);
  Connect(pins, modeM1D);
}

// pins are GX1 pins on slot(s) supported in the UCST
void Ucst::Connect(const PinML &pins, const UCST_ConnectModeM1D &modes)
{
  utl_IPinML ipins(UTL_GetInternalPinML(pins));
  ipins.DisableInvalidPins();
  // cannot filter by GX hwtype since we have no access to GX hwtype
  // it will be filtered later when masking user rsrcs with associated GX rsrcs within IMA 
  if (!isAnyFilteredPin(ipins)) // no valid pins
    return;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  if (modes.GetDataConfig() == SV_SCALAR_S) {
    Core::HWContext::ResourcePusher push(hwc, ipins.GetFilteredTesterBusResource());
    const UCST_ConnectMode_ENUM mode(static_cast<UCST_ConnectMode_ENUM> (modes.GetScalarValue()));
    switch (mode) {
    case UCST_Disconnected:
      // Disable HV mode (or go to the default state) before disconnecting
      setHvMode(hwc, false);
      setConnect(hwc, false);
      break;
    case UCST_Connect_HvModeEnabled:
      // Connect before enabling HV mode
      setConnect(hwc, true);
      setHvMode(hwc, true);
      break;
    case UCST_Connect_HvModeDisabled:
      // Connect before disabling HV mode
      setConnect(hwc, true); 
      setHvMode(hwc, false);
      break;
    default:
      break; // should not get here
    }
  } else {
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter modeItr(modes, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      const UCST_ConnectMode_ENUM mode(static_cast<UCST_ConnectMode_ENUM> (*modeItr));
      const Core::Resource & rsrc((*pinItr).GetTesterBusResourceItem());
      Core::HWContext::ResourcePusher push(hwc, rsrc);
      switch (mode) {
      case UCST_Disconnected:
        // Disable HV mode (or go to the default state) before disconnecting
        setHvMode(hwc, false);
        setConnect(hwc, false);
        break;
      case UCST_Connect_HvModeEnabled:
        // Connect before enabling HV mode
        setConnect(hwc, true);
        setHvMode(hwc, true);
        break;
      case UCST_Connect_HvModeDisabled:
        // Connect before disabling HV mode
        setConnect(hwc, true);
        setHvMode(hwc, false);
        break;
      default:
        break; // should not get here
      }
    }
  }
}

void Ucst::Disconnect(const PinML &pins)
{
  utl_IPinML ipins(UTL_GetInternalPinML(pins));
  ipins.DisableInvalidPins();
  // cannot filter by GX hwtype since we have no access to GX hwtype
  // it will be filtered later when masking user rsrcs with associated GX rsrcs within IMA 
  if (!isAnyFilteredPin(ipins)) // no valid pins
    return;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::HWContext::ResourcePusher push(hwc, ipins.GetFilteredTesterBusResource());
  // Disable HV mode (default state) before disconnecting
  setHvMode(hwc, false);
  setConnect(hwc, false);
}

UCST_ConnectModeM Ucst::GetConnectMode(const PinM &pin)
{
  const PinML pins(pin);
  UCST_ConnectModeM1D connectModeM1D(GetConnectMode(pins));
  return connectModeM1D[0];
}

UCST_ConnectModeM1D Ucst::GetConnectMode(const PinML &pins)
{
  Cosmos::Mutex::Lock lock(_cacheMutex);

  UCST_ConnectModeM1D connectMode(pins.GetNumPins(), UCST_Connect_HvModeDisabled);
  utl_IPinML ipins(UTL_GetInternalPinML(pins));
  ipins.DisableInvalidPins();
  if (!isAnyFilteredPin(ipins)) // no valid pins
    return connectMode;

  // get connect mode by using resource caches
  utl_IPinMLIter pinItr;
  utl_IRWEnumM1DIter connectModeItr(connectMode, pinItr);
  for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
    const Core::Resource & rsrc((*pinItr).GetTesterBusResourceItem());
    if (rsrc.hasIntersect(cacheDisconnectGxRsrc)) { // disconnect is set
      *connectModeItr = UCST_Disconnected;
    } else { // if disconnect is not set, it will be connected with either HV mode enable or disable
      if (rsrc.hasIntersect(cacheHvEnabledGxRsrc))
        *connectModeItr = UCST_Connect_HvModeEnabled;
      else
        *connectModeItr = UCST_Connect_HvModeDisabled;
    }
  }

  return connectMode;
}

void Ucst::SetHvMode(PinML const &enableHvPins)
{
  utl_IPinML ipins(UTL_GetInternalPinML(enableHvPins));
  ipins.DisableInvalidPins();
  // cannot filter by GX hwtype since we have no access to GX hwtype
  // it will be filtered later when masking user rsrcs with associated GX rsrcs within IMA 
  if (!isAnyFilteredPin(ipins)) // no valid pins
    return;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::HWContext::ResourcePusher push(hwc, ipins.GetFilteredTesterBusResource());
  setHvMode(hwc, true);
}

void Ucst::DisableHvMode(PinML const &disableHvPins)
{
  utl_IPinML ipins(UTL_GetInternalPinML(disableHvPins));
  ipins.DisableInvalidPins();
  // cannot filter by GX hwtype since we have no access to GX hwtype
  // it will be filtered later when masking user rsrcs with associated GX rsrcs within IMA 
  if (!isAnyFilteredPin(ipins)) // no valid pins
    return;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::HWContext::ResourcePusher push(hwc, ipins.GetFilteredTesterBusResource());
  setHvMode(hwc, false);
}

BoolM1D Ucst::GetHvMode(PinML const &hvEnabledPinsToCheck)
{
  Cosmos::Mutex::Lock lock(_cacheMutex);

  BoolM1D result(hvEnabledPinsToCheck.GetNumPins(), false);
  utl_IPinML ipins(UTL_GetInternalPinML(hvEnabledPinsToCheck));
  ipins.DisableInvalidPins();
  // cannot filter by GX hwtype since we have no access to GX hwtype
  // it will be filtered later when masking user rsrcs with associated GX rsrcs within IMA 
  if (!isAnyFilteredPin(ipins)) // no valid pins
    return result;

  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter itr(result, pinItr);
  ipins.FilterToTesterBusRsrc(cacheHvEnabledGxRsrc);
  for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr)
    *itr = true;
  return result;
}

void Ucst::SetHvLevel(FloatS const &hvLevel)
{
  Cosmos::Mutex::Lock lock(_cacheMutex);

  // validation
  bool const isDiag(DCVAPI::DiagSupportAPI::IsUDSProgram());
  double const lvlMin((isDiag) ? UCST_DAC_LEVEL_MIN_HW : UCST_DAC_LEVEL_MIN);
  double const lvlMax((isDiag) ? UCST_DAC_LEVEL_MAX_HW : UCST_DAC_LEVEL_MAX);
  if (hvLevel < lvlMin || hvLevel > lvlMax) {
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    "UCST High Voltage value out of range",
                    UTL_VOID, NO_SITES,
                    "Value", hvLevel,
                    "Min", FloatS(lvlMin),
                    "Max", FloatS(lvlMax),
                    __FILE__, __LINE__);
    return;
  }

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  unsigned int spiVal(convertDouble2UInt(hvLevel, UCST_DAC_LEVEL_LSB));
  // 1 pin per slot so does not matter whether slotItr or pinItr
  static const Core::Resource allUcsts(ucstImaRsrcStr);
  for (Core::SlotRsrcIter sItr(allUcsts); !sItr.atEnd(); ++sItr) {
    reg.setResource(sItr.getFirstResourceItem());
    reg.write(PHX_UCST::SEG1::UCST_B::DAC_SPI, spiVal & PHX_UCST::SEG1::UCST_B::DAC_SPI_DATA);
  }
  cacheHvLevel = hvLevel;
}

FloatS Ucst::GetHvLevel()
{
  Cosmos::Mutex::Lock lock(_cacheMutex);

  return cacheHvLevel;
}

void Ucst::ConnectTrigger(PinM const &gatePin)
{
  if (!gatePin.Valid())
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "gatePin must be a single pin");
    return;  
  }      
  if (hvEventFolder && hvGatePin == gatePin) 
      return; // Already setup.

  DisconnectTrigger();  // Disconnect current setup (if any).
  
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  utl_IPinML ipin(UTL_GetInternalPinML(gatePin));

  hvGatePin = gatePin; // Save the gatePin for use by Ucst::GetTrigger() and Ucst::DisconnectTrigger()
  hvEventFolder = new Core::EventFolder("UCST-HVGateControl");  // Create a new event folder
  // Build gateRsrcs based on gatePin user definition, will contain first resource per test head TH0, TH1 (if different), otherwise single resource across both test heads
  Sites thRsrcSite[2] = { NO_SITES }; // site of the resource per test head
  for (utl_IPinMLIter iPinIter = ipin.Begin(); !iPinIter.End(); ++iPinIter) {
    unsigned slot = (*iPinIter).GetBoardSlot();
    if (thRsrcSite[slot/32] == NO_SITES) { // TH0 or TH1
      const LTXC::Core::ResourceItem &rsrcItem((*iPinIter).GetTesterBusResourceItem());
      gateRsrcs += rsrcItem;
      thRsrcSite[slot/32] = (*iPinIter).GetSite();
    }
  }
  // Iterate over the gateRsrcs and create either single EventMessage(for both test heads) or two separate EventMessage (one for each test head) based on gateRsrcs
  Core::Resource allTHxUcsts((gateRsrcs.isSingle()) ? ucstImaRsrcStr : "IMA0_UCST");
  char idxChar((gateRsrcs.isSingle()) ? 'S': '0');
  for (Core::RsrcItemIter rItr(gateRsrcs); !rItr.atEnd(); ++rItr, ++idxChar) {
    std::string evtMsgName(PsGateEv + idxChar);
    Core::EventMessage &gateEv(hvEventFolder->createMessage(Cosmos::PooledString(evtMsgName.c_str())));
    gateEv.addIntent(new Core::EventMessage::Intent(PsUser, *rItr,       "HwEvent=UserX"), false); // Generator (resourceItem).
    gateEv.addIntent(new Core::EventMessage::Intent(PsUser, allTHxUcsts, "HwEvent=UserX"), true ); // All UCST's are the actors.
    allTHxUcsts = Core::Resource("IMA1_UCST");
  }

  hvEventFolder->allocateEvents();    // Allocate actors
  {
    Core::Resource allRsrcs("AllSystemResources");
    Core::HWContext::ResourcePusher pushit(hwc, allRsrcs); // Assure all resources are setup in registration.
    hvEventFolder->registerFolder(hwc); //  Then register the folder to lock in HW assignments.
  }

  // Setup UCST generators and actors per messages created above (max one per test head)
  const Core::EventFolder::MessageList &messages = hvEventFolder->getMessages();
  bool isPerTH(messages.size() > 1); // Means different source pin (gatePin) specified per test head
  Sites savedActiveSites = ActiveSites;
  int idx(0);
  for (Core::EventFolder::MessageList::const_iterator msgIter = messages.begin(); msgIter != messages.end(); ++msgIter, ++idx) {
    // Setup UCST generators
    Core::EventMessage &gateEv(**msgIter);
    int gateId(gateEv.getGeneratorActions()[0]->getHwId()); // Get event line # on gatePin instrument.
    // Connect the hwGatePin to the event line.
    UTL_DigitalEventTriggerStruct evCon(gateId, DIGITAL_CMP_VOH); // Tie to Compare Hi pin.
    if (isPerTH) { // If different setup per test head, scope ActiveSites to the test head's sites
      UTL::RunTime.SetActiveSites(thRsrcSite[idx]);
    }
    getDigPM()->WriteProperty(DIGITAL_PR_PIN_EVENT_TRIGGER_TASK, hvGatePin, evCon);
    if (isPerTH) { // Restore the ActiveSites
      UTL::RunTime.SetActiveSites(savedActiveSites);
    }

    // Setup UCST actors
    const Core::EventMessage::ActionList &actors(gateEv.getActorActions());
    for(unsigned int i(0); i<actors.size(); ++i) {
      using namespace PHX_UCST::SEG1;
      int evId(actors[i]->getHwId());

      if (Core::TesterBus::InstanceTable::Reference().isActive()) {
        for (Core::SlotRsrcIter sItr(actors[i]->getResource()); !sItr.atEnd(); ++sItr) {
          reg.setResource(sItr.getFirstResourceItem());

          for (std::vector<int>::iterator chNum = ucstChNum.begin(); chNum != ucstChNum.end(); ++chNum) {
            reg.write(UCST_B::SPI_0_CSR + UCST_SPI_CH_CSR_OFFSET*(*chNum), 
                      UCST_B::SPI_0_CSR_SEL_EVNT_WE | ((evId << UCST_B::SPI_0_CSR_SEL_EVNT_OFFSET) & UCST_B::SPI_0_CSR_SEL_EVNT));
          }
          reg.write(UCST_B::EVNT_CTRL_EN,
                    ((ucstChsBits << UCST_B::EVNT_CTRL_EN_CH0_WE_OFFSET) | (ucstChsBits << UCST_B::EVNT_CTRL_EN_CH0_OFFSET))); // Enable ucst channels of the instance for gate control
          reg.write(UCST_B::EVNT_CSR, (UCST_B::EVNT_CSR_EVNT_SRC_WE | UCST_B::EVNT_CSR_EVNT_SRC | // Use local SEL_EVNTevent line
                                       UCST_B::EVNT_CSR_FRC_EC_WE |     // Clear individual ST/HV Diag control
                                       UCST_B::EVNT_CSR_FRC_LVL_EN_WE | // Clear static control.
                                       UCST_B::EVNT_CSR_FRC_LVL_WE));   // Force static control to 0.
        }
      } else {
        reg.setResource(actors[i]->getResource());
        reg.write(UCST_B::EVNT_CTRL_EN, (0xffffffff)); // Enable all channels for gate control
#if 1
#ifdef UCST_DEBUG
        std::cout << "Ucst::ConnectTrigger() using COBT (non-instance mode)" << std::endl;
#endif
        reg.write(COBT::EVNTO_CSR,COBT::EVNTO_CSR_SEL0_WE |
                  COBT::EVNTO_CSR_DIAG1_WE   | COBT::EVNTO_CSR_DIAG0_WE | // Clear all diag modes
                  COBT::EVNTO_CSR_DIAG_EN_WE | COBT::EVNTO_CSR_SEL1_WE |
                  ((evId << COBT::EVNTO_CSR_SEL0_OFFSET) & COBT::EVNTO_CSR_SEL0)); // Use COBT events since we don't support event alignment to TH
        reg.write(UCST_B::EVNT_CSR, (UCST_B::EVNT_CSR_EVNT_SRC_WE |   // Use TH event line from COBT
                                     UCST_B::EVNT_CSR_FRC_EC_WE |     // Clear individual ST/HV Diag control
                                     UCST_B::EVNT_CSR_FRC_LVL_EN_WE | // Clear static control.
                                     UCST_B::EVNT_CSR_FRC_LVL_WE));   // Force static control to 0.
#else
#ifdef UCST_DEBUG
        std::cout << "Ucst::ConnectTrigger() using SegBus" << std::endl;
#endif
        reg.write(UCST_B::EVNT_CSR, (UCST_B::EVNT_CSR_EVNT_SRC_WE | UCST_B::EVNT_CSR_EVNT_SRC | // Use local SEL_EVNTevent line
                                     UCST_B::EVNT_CSR_FRC_EC_WE |     // Clear individual ST/HV Diag control
                                     UCST_B::EVNT_CSR_FRC_LVL_EN_WE | // Clear static control.
                                     UCST_B::EVNT_CSR_FRC_LVL_WE));   // Force static control to 0.
        for (int ucstChIdx(0); ucstChIdx < LTXC::TailorUcst::MAX_ASSOC_GX_SLOTS; ++ucstChIdx)
          reg.write(UCST_B::SPI_0_CSR + UCST_SPI_CH_CSR_OFFSET*ucstChIdx, UCST_B::SPI_0_CSR_SEL_EVNT_WE | ((evId << UCST_B::SPI_0_CSR_SEL_EVNT_OFFSET) & UCST_B::SPI_0_CSR_SEL_EVNT));
#endif
      }
    }
  }
}

void Ucst::DisconnectTrigger()
{
  if (hvEventFolder) {
    // First disconnect the gate on the UCST and hardwire to off (normal GX mode).
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    static const Core::Resource allUcsts(ucstImaRsrcStr);
    // 1 pin per slot so does not matter whether slotItr or pinItr
    for (Core::SlotRsrcIter sItr(allUcsts); !sItr.atEnd(); ++sItr) {
      using namespace PHX_UCST::SEG1::UCST_B;
      reg.setResource(sItr.getFirstResourceItem());
      reg.write(EVNT_CSR, (EVNT_CSR_FRC_EC_WE |     // Clear individual ST/HV Diag control
                           EVNT_CSR_FRC_LVL_EN_WE | // Clear static control.
                           EVNT_CSR_FRC_LVL_WE));   // Force static control to 0.
      if (Core::TesterBus::InstanceTable::Reference().isActive()) {
        reg.write(EVNT_CTRL_EN,
                  (ucstChsBits << EVNT_CTRL_EN_CH0_WE_OFFSET) | 0); // Disable ucst channels of the instance for gate control
      } else {
        reg.write(EVNT_CTRL_EN, (0xffff0000)); // Disable all channels for gate control
      }
    }

    const Core::EventFolder::MessageList &messages = hvEventFolder->getMessages();
    for (Core::EventFolder::MessageList::const_iterator msgIter = messages.begin(); msgIter != messages.end(); ++msgIter) {
      Core::EventMessage *gateEv(*msgIter);
      int evId(0); // Find assigned HW event Id for gate pin.
      if(gateEv && !gateEv->getGeneratorActions().empty())
        evId = gateEv->getGeneratorActions()[0]->getHwId(); // Get event line # on gatePin instrument.

      // Now disconnect the hwGatePin from the event line.
      UTL_DigitalEventTriggerStruct discon(evId);
      getDigPM()->WriteProperty(DIGITAL_PR_PIN_EVENT_TRIGGER_TASK, hvGatePin, discon);
    }

    // Now release and then delete the folder.  Clears HW assignments.
    Core::Resource allRsrcs("AllSystemResources");
    Core::HWContext::ResourcePusher push(hwc, allRsrcs);
    hvEventFolder->releaseFolder(hwc);  // Deallocate event setup
    delete hvEventFolder; // then delete it.
    hvEventFolder = 0;
    hvGatePin = UTL_VOID;
    gateRsrcs.clear();    // clear the gateRsrcs
  }
}

BoolM1D Ucst::GetTrigger(PinML const &triggerPinsToCheck)
{
  BoolM1D result(triggerPinsToCheck.GetNumPins());
  if (hvEventFolder) {
    utl_IPinML ipins(UTL_GetInternalPinML(triggerPinsToCheck));

    utl_IPinMLIter pinItr;
    utl_IRWBoolM1DIter itr(result, pinItr);
    ipins.FilterToTesterBusRsrc(gateRsrcs); // Scope it down last connected gatePin resources
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr)
      *itr = true;
  }
  return result;
}

void Ucst::ReadHvState(BoolS1D &state, BoolS1D const &simValue)
{
  if (simValue != UTL_VOID && SYS.TesterSimulated())
    state = simValue;
  else {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    static const Core::Resource allUcsts(ucstImaRsrcStr);
    state.Resize(translator.getMaxPhysicalCages());
    state = false; // BoolS in Resize init val only for new array element, not existing ones
    for (Core::SlotRsrcIter sItr(allUcsts); !sItr.atEnd(); ++sItr) {
      reg.setResource(sItr.getFirstResourceItem());
      bool hwstate(false);
      if (Core::TesterBus::InstanceTable::Reference().isActive()) {
        hwstate = (reg.read(PHX_UCST::SEG1::UCST_B::STATUS) >> PHX_UCST::SEG1::UCST_B::STATUS_EVNT_DET_0_OFFSET) & ucstChsBits;
      } else {
        hwstate = reg.read(PHX_UCST::SEG1::UCST_B::STATUS) & STATUS_EVNT_DET_MASK;
      }
      if (hwstate) {
        int module;
        translator.systemSlot2physicalCageSlot(sItr.getSlotId(), module);
        state[module] = hwstate;
#ifdef UCST_DEBUG
        std::cout<<"ucst="<<(*sItr)<<" mod="<<module<<" STATUS=0x"<<std::hex<<reg.read(PHX_UCST::SEG1::UCST_B::STATUS)<<std::dec<<" hwstate="<<hwstate<<" state="<<state<<std::endl;
#endif
      }
    }
  }
}

namespace LTXC {
  // The event driver class is derived from Plugin, and is separate from the
  // Ucst class, so we do not have to expose the Plugin manager class to users
  // or 3pdi developers.
  class EventDriver : public LTXC::RunTime::Plugin {
  public:
    EventDriver() : LTXC::RunTime::Plugin("UCST") {}
    virtual void ProcessEvent(LTXC::RunTime::PluginEvent event);
  };
}

static LTXC::EventDriver *evtDriver = 0;
    Ucst::Ucst()
{
  // This method of creating the EventDriver instance avoids the static
  // initialiation order problem, and is thread-safe with the g++ compiler,
  // but it does leave the object on the heap when the program exits.
  evtDriver = new LTXC::EventDriver();
}

void LTXC::EventDriver::ProcessEvent(LTXC::RunTime::PluginEvent event)
{
 if (event == LTXC::RunTime::PLUGIN_EVENT_PROGRAM_PINMAP_UPDATED) {
#ifdef UCST_DEBUG
    cout << "EventDriver::ProcessEvent(PLUGIN_EVENT_PROGRAM_PINMAP_UPDATED) " << endl;
#endif
    // Whenver the adapterboard (pinmap) changes, update the per-pin path
    // resistance values.
    unsigned const MAX_SLOTS_PER_CRATE=32;
    static const Core::Resource allUcsts("IMAS_UCST");
    //Determine the active ucst resource group
    static const Core::Resource userPins("_AllPins");
    unsigned int activeUcst(0x0);
    for (Core::SlotRsrcIter uItr(allUcsts); !uItr.atEnd(); ++uItr) {
      unsigned ucstSlot = uItr.getSlotId();
      int ucstModule(-1);
      int gxSlotOffset(-1);
      std::string ucstGxRsrcName("");

      // get the ucstModule, gxSlotOffset, and gxRsrcName from caches in the singleton object for this ucstSlotId
      UcstGxRsrcTranslator::Reference().get(ucstSlot, ucstModule, gxSlotOffset, ucstGxRsrcName);

      bool valid(false);
      Core::Resource ucstGxs(ucstGxRsrcName, &valid);
      ucstGxs &= userPins;
      if (ucstGxs.any())
        activeUcst |= 1 << ucstModule;
    }    
    //set name of the active ucst ima resource
    switch (activeUcst) {
    case 0x1:
      ucstImaRsrcStr = "IMA0_UCST";
      break;
    case 0x2:
      ucstImaRsrcStr = "IMA1_UCST";
      break;
    default:
      ucstImaRsrcStr = "IMAS_UCST";
      break;
    }

    static const Core::Resource allActiveUcsts(ucstImaRsrcStr);
    FloatM res = 0.0;  // instantiate once, to reduce overhead
    for (Core::SlotRsrcIter uItr(allActiveUcsts); !uItr.atEnd(); ++uItr) {
      unsigned ucstSlot = uItr.getSlotId();
      // get ucst instrument
      using namespace LTXC::TailorUcst;
      using namespace LTXC::Core;
      Instrument &instr(uItr.getInstrument());
      InstrumentInfo const &instrInfo(instr.getInstrInfo());
      UCSTBoardCalData &calData(UCSTBoardCalData::reference(instrInfo, InstrCal::READONLY_CAL));

      //Get support information for the instance's UCST slot
      if (Core::TesterBus::InstanceTable::Reference().isActive()) {
        int ucstModule(-1);
        int gxSlotOffset(-1);
        std::string ucstGxRsrcName("");
        // get the ucstModule, gxSlotOffset, and gxRsrcName from caches in the singleton object for this ucstSlotId
        UcstGxRsrcTranslator::Reference().get(ucstSlot, ucstModule, gxSlotOffset, ucstGxRsrcName);

        ucstChNum.clear();
        ucstChsBits = 0;
        Core::Resource ucstGxs(ucstGxRsrcName);
        for (Core::SlotRsrcIter sGxItr(ucstGxs); !sGxItr.atEnd(); ++sGxItr) {
          int chNum(TailorUcst::gxSlotsToUcstChannels[(sGxItr.getSlotId() - gxSlotOffset)]);
          ucstChNum.push_back(chNum);
          ucstChsBits |= 1 << chNum;
        }
      }

      // Iterate through the adapterboard pins
      PinML pins = TestProg.GetActiveAdapterboard().GetPinList();
      for (PinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
        PinM pin(*piter);
        utl_IPinML iPins = UTL_GetInternalPinML(*piter);

        // Set path characteristics for conditioned slots
        iPins.DisableInvalidPins();
        for (utl_IPinMLIter iPinIter = iPins.Begin(); !iPinIter.End(); ++iPinIter) {
          unsigned gxSlot = (*iPinIter).GetBoardSlot();
          unsigned chan = (*iPinIter).GetBoardChannel();
          SITE iSite = (*iPinIter).GetSite();
          res[iSite] = 0.0;
          // If the GX1 pin is not associated with the current UCST
          // (tophat), do not set path resistance.  Also, if the current
          // PinM site does not equal the utl_IPinML site, skip.
          using namespace LTXC::Phoenix;
          if (PHXResourceHelper::getSystemIma(ucstSlot) != PHXResourceHelper::getSystemIma(gxSlot))
            continue;
          if (ConditionedSlotsSet[(gxSlot % MAX_SLOTS_PER_CRATE)]) {
            // Some slots are conditioned, others are just pass-through
            res[iSite] = calData.pathRes.getDefault((gxSlot % MAX_SLOTS_PER_CRATE), chan);
#ifdef UCST_DEBUG
        cout << "Ucst::ProcessEvent: set path resistance for (slot,chan,site) (" 
          << gxSlot << "," << chan << "," << iSite << ") = "
          << res[iSite] << endl;
#endif
          }
        }  // for iPinIter
        // Call SetPathResistance only once per pin.  Since successive calls
        // are cumulative in the driver, we cannot call it once per site.
        pin.SetPathResistance(res);
      }  // for piter
    }  // for uItr
  }  // if event
}

