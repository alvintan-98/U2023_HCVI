//------------------------------------------------------------------------------
// Copyright (C) LTX-Credence Corporation 2003-2019 ALL RIGHTS RESERVED
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
//
// Description: This is the implementation class for VIS16 instrument. 
//              Each Instnace represents one VIS16 board.
//
//------------------------------------------------------------------------------

#include <algorithm>
#include <iterator> // required for ostream_iterator only with RH3
#include <sstream>
#include "VIS16CardImp.h"
#include "CInstrumentManager.h"
#include "CSCEventTypeUtils.h"
#include "OutputImpl.h"
#include "UtilImpl.h"
#include "PhxUtils.h"          // Phoenix adapter card registers

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo
#include "cosmlib/time/CpuTickTime.h"

using namespace std;
using namespace vis16;
using namespace CSC::DMD;
using namespace LTXC;

namespace {
//  double defaultDelay = 1e-6; // need at least 50 PCI cycles / 50 MHz PCI clock
  double defaultDelay = 0.0;
  // default is no debug output
#ifdef VISDEBUG
  int m_debugLevel = 0;
#endif
}

#define FOR_EACH_CHANNEL \
  for (unsigned int ch = 0; ch < 16; ++ch)\
    if (m_channelMap & (0x00000001U << ch))

/**
\brief Local helper class that holds channel specific data

************************************************************************************************/
//##ModelId=411BF25102D9
class CSCVIS16ChannelData
{
public:
  //##ModelId=411BF28D02D6
  CSCVIS16ChannelData();

  void   setWaveform(const string &name) { m_waveform = name; }
  string getWaveform() const { return m_waveform; }
  void setMemConfig(unsigned int measureMemBase, unsigned int measureMemSize,
                    unsigned int waveMemBase, unsigned int waveMemSize,
                    unsigned int tmuMemBase, unsigned int tmuMemSize,
                    unsigned int sampleMemBase, unsigned int sampleMemSize);
  unsigned int getMeasureMemBase() const { return m_measureMemBase; }
  unsigned int getMeasureMemSize() const { return m_measureMemSize; }
  unsigned int getWaveMemBase() const { return m_waveMemBase; }
  unsigned int getWaveMemSize() const { return m_waveMemSize; }
  unsigned int getTmuMemBase() const { return m_tmuMemBase; }
  unsigned int getTmuMemSize() const { return m_tmuMemSize; }
  unsigned int getSampleMemBase() const { return m_sampleMemBase; }
  unsigned int getSampleMemSize() const { return m_sampleMemSize; }
  void setMeasMode(CSCVIS16MeasMode mode) { m_measMode = mode; }
  CSCVIS16MeasMode getMeasMode() const { return m_measMode; }
  void setVRange(CSCVIS16CardImp::VRange rng) { m_vRange = rng; }
  CSCVIS16CardImp::VRange getVRange() const { return m_vRange; }
  void setIRange(CSCVIS16CardImp::IRange rng) { m_iRange = rng; }
  CSCVIS16CardImp::IRange getIRange() const { return m_iRange; }
  void setSampleCount(unsigned int count) { m_sampleCount = count; }
  unsigned int getSampleCount() const { return m_sampleCount; }

private:
  string m_waveform;
  unsigned int m_measureMemBase;
  unsigned int m_measureMemSize;
  unsigned int m_waveMemBase;
  unsigned int m_waveMemSize;
  unsigned int m_tmuMemBase;
  unsigned int m_tmuMemSize;
  unsigned int m_sampleMemBase;
  unsigned int m_sampleMemSize;
  CSCVIS16CardImp::VRange m_vRange;
  CSCVIS16CardImp::IRange m_iRange;
  CSCVIS16MeasMode m_measMode;
  unsigned int m_sampleCount;
};

//##ModelId=411BF28D02D6
// Specifies default values
CSCVIS16ChannelData::CSCVIS16ChannelData() :
  m_measureMemBase(8191), m_measureMemSize(1024),
  m_waveMemBase(0), m_waveMemSize(4096),
  m_tmuMemBase(4096), m_tmuMemSize(2048),
  m_sampleMemBase(6144), m_sampleMemSize(1024),
  m_vRange(CSCVIS16CardImp::V2), m_iRange(CSCVIS16CardImp::I300u),
  m_measMode(Voltage), m_sampleCount(10)
{
}

void CSCVIS16ChannelData::setMemConfig(unsigned int measureMemBase,  unsigned int measureMemSize,
                        unsigned int waveMemBase, unsigned int waveMemSize,
                        unsigned int tmuMemBase, unsigned int tmuMemSize,
                        unsigned int sampleMemBase, unsigned int sampleMemSize)
{
   m_measureMemBase = measureMemBase;
   m_measureMemSize = measureMemSize;
   m_waveMemBase = waveMemBase;
   m_waveMemSize = waveMemSize;
   m_tmuMemBase = tmuMemBase;
   m_tmuMemSize = tmuMemSize;
   m_sampleMemBase = sampleMemBase;
   m_sampleMemSize = sampleMemSize;
}

//##ModelId=411BF251032A
class CSCVIS16HWChannelData
{
   public:
   //##ModelId=411BF28E002F
      CSCVIS16HWChannelData();
   //##ModelId=411BF28E0030
  void setReg(csc::UINT32 offset, csc::UINT32 data) { m_regData[m_shadowMapping[offset >> 2]] = data; }
   //##ModelId=411BF28E0043
  void getReg(csc::UINT32 offset, csc::UINT32 &data) { data = m_regData[m_shadowMapping[offset >> 2]]; }
   //##ModelId=411BF28E0057
  static bool needsShadowReg(csc::UINT32 offset) { return !!m_shadowMapping[offset >> 2]; }
   //##ModelId=411BF28E006B
      static void initShadowRegs();
   //##ModelId=41DDCAAA0291
  void setCalReg(csc::UINT32 offset, csc::UINT16 data) { m_calValues[offset] = data; }
   //##ModelId=41DDCAAA02A5
  void getCalReg(csc::UINT32 offset, csc::UINT16 &data) { data = m_calValues[offset]; }

   //##ModelId=41DDCAAA02B9
  csc::UINT16 *calValues() { return m_calValues; }

   private:
   //##ModelId=411D0D9902EA
      std::vector<csc::UINT32> m_regData;
   //##ModelId=411BF28D03DC
      static std::vector<unsigned short> m_shadowMapping;
   //##ModelId=411BF28E001B
      static unsigned short m_mappedRegCount;

      csc::UINT16 m_calValues[128];
};

//##ModelId=411BF28D03DC
std::vector<unsigned short> CSCVIS16HWChannelData::m_shadowMapping;
//##ModelId=411BF28E001B
unsigned short CSCVIS16HWChannelData::m_mappedRegCount = 0;

//##ModelId=411BF28E002F
CSCVIS16HWChannelData::CSCVIS16HWChannelData()
{
  if (m_shadowMapping.empty())
    initShadowRegs();
  m_regData.resize(m_mappedRegCount);
}

/**
\brief Init software shadow registers.

Registers that share information used by different methods must always
be read, before written to be able to change only the required bits.
To avoid reading this information from the hardware, the values are
also stored in software shadow registers which provide faster access.
*********************************************************/
//##ModelId=411BF28E006B
void CSCVIS16HWChannelData::initShadowRegs()
{
  m_shadowMapping.resize(ChannelLastReg >> 2);
  //m_shadowMapping[VRangeReg >> 2] = m_mappedRegCount++;
  //m_shadowMapping[IRangeReg >> 2] = m_mappedRegCount++;
  m_shadowMapping[GenModeReg >> 2] = m_mappedRegCount++;
  m_shadowMapping[CalHiGuardReg >> 2] = m_mappedRegCount++;
  m_shadowMapping[SumAlarmEnableReg >> 2] = m_mappedRegCount++;
  m_shadowMapping[StoreAlarmEnableReg >> 2] = m_mappedRegCount++;
  //m_shadowMapping[ADCInSelectReg >> 2] = m_mappedRegCount++;
}

//##ModelId=411BF2890140
CSCVIS16CardImp::CSCVIS16CardImp(
  Core::InstrumentInfo const * instInfo,
  csc::UINT32 slot,
  string resName) :
  CSCCardImpBase( instInfo, slot, csc::keInstrumentType_VIS16, resName),
  m_groupTable(0), m_siteTable(0),
  m_groups(0), m_sites(0), m_siteCount(0), m_siteMask(0),
  m_channelMask(0), m_channelMap(0), m_signalID(0),
  m_mux(StMuxNone), m_60VRangeMask(0), m_300mARangeMask(0),
  m_channels(24, static_cast<CSCVIS16ChannelData *>(0)),
  m_hardwareChannels(16, static_cast<CSCVIS16HWChannelData *>(0)),
  m_boardVersion(20)
{
#ifdef VISDEBUG
  // check if debug output is required
  char const *const debVar = ::getenv("DMD_DEBUG");
  if (debVar && debVar[0] != '0')
    m_debugLevel = atoi(debVar);
#endif

  m_testerMode = CSCTesterMode::getInstance()->getTesterMode();
  softReset();
  // hardware initialization is done by the type instrument by calling init()
  initStage1();
  // Charles Ko says that there is no FW differences between board versions,
  // all versions requires minimum default delay
  // boardVersion is read in initStage1()
  if(m_boardVersion < 5) {
    const char* warning("CSCVIS16CardImp::CSCVIS16CardImp() - boardVersion < 5 not supported.");
    CSCWarningMajorVersion exc(warning);
    exc.setFormattedMessage(exc.getFormat(), "CSCVIS16CardImp::CSCVIS16CardImp", 5, m_boardVersion);
    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
    msg->output(csc::Warning_T, exc.getMessage().c_str());
#ifdef VISDEBUG
    if (m_debugLevel > 1) {
      cout << "=> " << warning << " Slot[" << slot << "]  boardVersion = " << m_boardVersion << endl;
    }
#endif
    THROW_FORMAT(exc);
  }
  //CSCUtilImpl::DMD_wait(0.5);
  initStage2();
}

//##ModelId=411BF289017C
CSCVIS16CardImp::~CSCVIS16CardImp()
{
   // bring down power supplies
   //setPowerSupply(StV0,   StV0);  // 30V power volt off
   //setBaseSupply(false);

  // clear the channel list
  for (ChannelDataList::iterator ctr(m_channels.begin()), cEnd(m_channels.end()); ctr != cEnd; ++ctr)
    delete *ctr;
  m_channels.clear();

  // clear the hardware channel list
  for (HWChannelDataList::iterator ctr(m_hardwareChannels.begin()), cEnd(m_hardwareChannels.end()); ctr != cEnd; ++ctr)
    delete *ctr;
  m_hardwareChannels.clear();

  delete [] m_groupTable;
  delete [] m_siteTable;
}

//##ModelId=411BF289017D
bool CSCVIS16CardImp::softReset()
{
#ifdef VISDEBUG
  if (m_debugLevel > 1)
    cout << "CSCVIS16CardImp::softReset slot=" << m_uiSlot << endl;
#endif

  if(!m_groupTable) {
      m_groupTable = new csc::UINT32[4096];
      memset(m_groupTable, 0, sizeof(csc::UINT32) * 4096);
  }
  if(!m_siteTable) {
      m_siteTable = new csc::UINT32[256];
      memset(m_siteTable, 0, sizeof(csc::UINT32) * 256);
  }
  m_groups = 0;
  m_sites = 0;
  m_siteCount = 0;
  m_siteMask = 0;
  memset(m_qualSites, 0, sizeof(csc::UINT32) * 8);
  memset(m_shadowReg, 0, sizeof(csc::UINT32) * vis16::LastShadowReg); //

   csc::UINT32 config = 0x00ffffff;
   setSigGrpMap(loadInitSigGroup, config);

  // clear and reinit channel list
  for (ChannelDataList::iterator ctr(m_channels.begin()), cEnd(m_channels.end()); ctr != cEnd; ++ctr) {
    delete *ctr;
    *ctr = new CSCVIS16ChannelData();
  }

  // clear and reinit hardware channel list
  for (HWChannelDataList::iterator ctr(m_hardwareChannels.begin()), cEnd(m_hardwareChannels.end()); ctr != cEnd; ++ctr) {
    delete *ctr;
    *ctr = new CSCVIS16HWChannelData();
  }

   m_freeTriggerLines.insert(Trg0);
   m_freeTriggerLines.insert(Trg1);
   m_freeTriggerLines.insert(Trg2);
   m_freeTriggerLines.insert(Trg3);
   m_freeTriggerLines.insert(Trg4);
   m_freeTriggerLines.insert(Trg5);
   m_freeTriggerLines.insert(Trg6);
   m_freeTriggerLines.insert(Trg7);
   m_freeTriggerLines.insert(Trg8);
   m_freeTriggerLines.insert(Trg9);
   m_freeTriggerLines.insert(Trg10);
   m_freeTriggerLines.insert(Trg11);
   m_freeTriggerLines.insert(Trg12);
   m_freeTriggerLines.insert(Trg13);
   m_freeTriggerLines.insert(Trg14);
   m_freeTriggerLines.insert(Trg15);
   m_allocatedTriggerLines.clear();
   
   m_freeExtTriggerLines.insert(Trig_In0);
   m_freeExtTriggerLines.insert(Trig_In1);
   m_freeExtTriggerLines.insert(Trig_In2);
   m_freeExtTriggerLines.insert(Trig_In3);
   m_freeExtTriggerLines.insert(Trig_In4);
   m_freeExtTriggerLines.insert(Trig_In5);
   m_freeExtTriggerLines.insert(Trig_In6);
   m_freeExtTriggerLines.insert(Trig_In7);
   m_freeExtTriggerLines.insert(Trig_Out0);
   m_freeExtTriggerLines.insert(Trig_Out1);
   m_freeExtTriggerLines.insert(Trig_Out2);
   m_freeExtTriggerLines.insert(Trig_Out3);
   m_freeExtTriggerLines.insert(Trig_Out4);
   m_freeExtTriggerLines.insert(Trig_Out5);
   m_freeExtTriggerLines.insert(Trig_Out6);
   m_freeExtTriggerLines.insert(Trig_Out7);
   m_allocatedExtTriggerLines.clear();
   m_triggerOutMask = 0;
   
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
   return true;
}


//##ModelId=411BF2890186
bool CSCVIS16CardImp::hardReset()
{
#ifdef VISDEBUG
  if (m_debugLevel > 1)
    cout << "  CSCVIS16CardImp::hardReset slot=" << m_uiSlot << endl;
#endif

   // 1) Set current range to 300uA (it costs at least 200us or 500us??)
   // 2) Set current clamp to 0A
   // 3) Set voltage range is 20V
   // 4) Set voltage to 0V
   // 5) Set slew rate to fast (SLEWRATE_1)
   // 6) Set settling time to slow (SETTLING_1)
   // 7) Set filter to 0, no filter
   // 8) Set sample count to 1
   // 9) Set sample frequency to 250kHz
   // 10) Disconnect the Kelvin link (the relay between force and sense line, it costs 100us to close or open)
   // 11) Disconnect the Kelvin clamp (the clamp relay between force and sense line, it costs 100us to close or open)
   // 12) All the gates are off

   
    // first read memory configuration from hardware
    // This way changes in default configuration are recognized by the instrument
    
   
   // this reset does all listed above and alot more
   writeReg(ResetReg, 0x0050);
   m_60VRangeMask = 0;
   m_300mARangeMask = 0;

#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
   return true;
}


//##ModelId=411BF2890190
void CSCVIS16CardImp::initStage1()
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::initStage1 slot=" << m_uiSlot << endl;
  }
#endif
  if (m_testerMode == csc::keOnline) {
    readReg(BoardVersionReg, m_boardVersion);
    m_boardVersion >>= 8;
    m_boardVersion &= 0x00ff;
    int module;  // this gets initialized in systemSlot2physicalCageSlot()
    LTXC::Core::TesterBusIf().getUserSystemTranslator().systemSlot2physicalCageSlot(m_uiSlot, module);
    m_hasNewBPM = CSCInstrumentManager::getIMInstance()->getBPMInterface(module);
  } else {
    m_boardVersion = 5;
    m_hasNewBPM = true;
  }
      // bring up power supplies
//   setBaseSupply(true);
//   CSCUtilImpl::DMD_wait(0.5);
//   setPowerSupply(StV30,   StVDNC);  // P30V power volt on
//   setPowerSupply(StVDNC,   StV30);  // N30V power volt on

#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

//##ModelId=411BF289019A
void CSCVIS16CardImp::initStage2()
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::initStage2 slot=" << m_uiSlot << endl;
  }
#endif
  // CSC165382: cannot use commom channel mask register to talk to per channel
  // register at this point or hw behavior is unknown
  // (Gates and relays not responding to ganged channel)
  // Init will be done in hardReset() and LoadInit()

  // for new BPM the output drivers should be always enabled
  // for old BPM they must be enable only when used.
  setTriggerOutDrivers((m_hasNewBPM) ? 0x00FF : 0x0);
  // FIXME not complete

#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

//##ModelId=411BF28901A4
void CSCVIS16CardImp::eot()
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::eot slot=" << m_uiSlot << endl;
  }
#endif
  csc::UINT32 const storedSiteMask = m_siteMask;
  // generate new mask with all bits for all channels set
  m_siteMask = 0xFFFF;
    setVIGates(loadInitSigID, Off, Off);
    setMGate(loadInitSigID, Off);
    setOGateHigh(loadInitSigID, Off);
    setOGateLow(loadInitSigID, Off);
  m_siteMask = storedSiteMask;
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

//##ModelId=411BF28901A5
void CSCVIS16CardImp::sot()
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::sot slot=" << m_uiSlot << endl;
  }
#endif
    // wait for reset to complete, before starting test
    csc::UINT32 regValue;
    int count = 0;
    if(m_testerMode == csc::keOnline) {
       readReg(ResetReg, regValue);
       while(regValue != 0x0080) {
          // wait up to 2s for the reset to complete.
          if(count > 200) {
             // read temperature alarm status for all temp sensors.
             csc::UINT32 regVal = 0;
             readReg(IFReadStoredAlarmReg, regVal);
        std::ostringstream str;
        str << "VIS16 slot=" << getSlot();
        if (regVal & 0x05) {
          str << " - Onboard power supplies are shut down, system must be powered off and on to become operational again!";
          CSCErrorServicesHardwareIOException exc("VIS16Type::sot() - Temperature Overflow!. Emergency shutdown detected!");
          exc.setFormattedMessage(exc.getFormat(), str.str().c_str());
          THROW_FORMAT(exc);
        }
        else {
          str << " - reset not complete after 2 seconds, aborting!";
          CSCErrorServicesHardwareIOException exc("VIS16Type::sot() - hardware not responding");
          exc.setFormattedMessage(exc.getFormat(), str.str().c_str());
          THROW_FORMAT(exc);
        }
          }
          count++;
          // wait for 10 ms, then try again
          CSCUtilImpl::DMD_wait(10e-3);
          readReg(ResetReg, regValue);
       }
    }
    // Turn off the VI gates, M gate, O Gate high and O Gate low.
    // Set current range to 300uA
    // Set current clamp to 0A
    // Set voltage range is 2V
    // Set voltage to 0V
    // Set Supplies to 32V range
    // Set slew rate to fast (SLEWRATE_1)
    // Set settling time to slow (SETTLING_1)
    // Disconnect the Kelvin link (the relay between force and sense line)
    // Disconnect the Kelvin clamp (the clamp relay between force and sense line)

  csc::UINT32 const storedSiteMask = m_siteMask;
  // generate new mask with all bits for all channels set
  m_siteMask = 0xFFFF;
    m_60VRangeMask = 0;
    m_300mARangeMask = 0;
    setVIGates(loadInitSigID, Off, Off);
    setMGate(loadInitSigID, Off);
    setOGateHigh(loadInitSigID, Off);
    setOGateLow(loadInitSigID, Off);
    CSCUtilImpl::DMD_wait(setIClamp(loadInitSigID, I300u, 0, 0));
    setVForce(loadInitSigID, V20, 0x8000);
    setSlewRate(loadInitSigID, Fast);
    setSettlingTime(loadInitSigID, Slow);
    unlinkFS(loadInitSigID);
    setClampFS(loadInitSigID, false);
    resetAlarms(loadInitSigID);
  m_siteMask = storedSiteMask;
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28901AE
void CSCVIS16CardImp::loadInit()
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::loadInit slot=" << m_uiSlot << endl;
  }
#endif
    // Turn off the VI gates, M gate, O Gate high and O Gate low.
    // Set current range to 300uA
    // Set current clamp to 0A
    // Set voltage range is 2V
    // Set voltage to 0V.
    // Set slew rate to fast (SLEWRATE_1)
    // Set settling time to slow (SETTLING_1)
    // Set filter to 0, no filter
    // Set sample count to 1
    // Set sample frequency to 100kHz
    // Disconnect the Kelvin link
    // Disconnect the Kelvin clamp
  // enable clamps, temp, adc and security alarms

  csc::UINT32 const storedSiteMask = m_siteMask;
  // generate new mask with all bits for all channels set
  m_siteMask = 0xFFFF;
    // default settings
    m_60VRangeMask = 0;
    m_300mARangeMask = 0;
    setVIGates(loadInitSigID, Off, Off);
    setMGate(loadInitSigID, Off);
    setOGateHigh(loadInitSigID, Off);
    setOGateLow(loadInitSigID, Off);
    CSCUtilImpl::DMD_wait(setIClamp(loadInitSigID, I300u, 0, 0));
    setVForce(loadInitSigID, V20, 0x8000);
    setSlewRate(loadInitSigID, Fast);
    setSettlingTime(loadInitSigID, Slow);
    setMeasFilter(loadInitSigID, 0);
    setMultiple(loadInitSigID, 10); // Changed from 1 to  10 for better results with default values
    //setSampleFrequency(loadInitSigID, 1677722); // 250kHz
    setSampleFrequency(loadInitSigID, 671089); // 100kHz (100,0000536KHz)
    unlinkFS(loadInitSigID);
    setClampFS(loadInitSigID, false);
  setActiveGroup(loadInitSigID);
  setChannelReg(StoreAlarmEnableReg, 0x103b);
  m_siteMask = storedSiteMask;

#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

//##ModelId=411BF28901B9
csc::UINT32 CSCVIS16CardImp::getSlot()
{
   return m_uiSlot;
}

//##ModelId=411BF2890208
bool CSCVIS16CardImp::loadSignalMap(char *& arrSigMap, csc::UINT32 width, csc::UINT32 depth)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::loadSignalMap slot=" << m_uiSlot << ", arrSigMap="<< hex << (void*)arrSigMap;
    cout << dec << ", width=" << width << ", depth=" << depth << endl;
  }
#endif

   m_signalID = 0; // clear signal ID so setActiveGroup() works with new group table on
                   // next call.
   // signal map with must be 24 bits, 3 byte
   if( (width < 3) || (width > 3) || (depth > (csc::UINT32)VIS16MaxSignals) ) {
      return false;
   }
   char* src = arrSigMap;
   char* dest = reinterpret_cast<char*>(m_groupTable);
   for(csc::UINT32 i = 0;i < depth;i++)
   {
      memcpy(dest, src, 3);
      dest += 3;
      src += 3;
      *dest = 0;
      dest++;
   }

   m_groups = depth;

#ifdef VISDEBUG
  if (m_debugLevel > 1) {
   //print the table in binary format
   csc::UINT32* ptr = m_groupTable;
   csc::UINT32 d;
   int bit;
   int row = 0;
   for(d = 0;d < depth;d++) {
      cout << (void*)ptr << "   ";
      for(bit = 0;bit < 32;bit++)
      {
         if(*ptr & (0x80000000U >> bit)) {
            cout << "1";
         } else {
            cout << "0";
         }
      }
      cout << " ";
      ptr++;
      cout << endl;
      row++;
   }
  }
#endif
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
   return true;
}

//##ModelId=411BF289023A
bool CSCVIS16CardImp::loadSiteMap(char *arrSiteMap, csc::UINT32 width, csc::UINT32 depth)
{
#ifdef VISDEBUG
  if (m_debugLevel > 0) {
    cout << "CSCVIS16CardImp::loadSiteMap resource=" << m_strResourceName << ", slot=" << m_uiSlot << ", arrSiteMap="<< hex << (void*)arrSiteMap;
    cout << dec << ", width=" << width << ", depth=" << depth << endl;
  }
#endif

   m_signalID = 0; // clear signal ID so setActiveGroup() works with new site table on
                   // next call.
   // site map with must be 32 bits, 4 byte
   if (width < 1 || width > 4 || depth > 256) {
      return false;
   }
   m_sites = depth;
   if(width == 4) {
      memcpy(m_siteTable, arrSiteMap, width*depth);
   } else {
      char* src = arrSiteMap;
      char* dest = reinterpret_cast<char*>(m_siteTable);
      for(csc::UINT32 i = 0;i < depth;i++)
      {
         m_siteTable[i] = 0;
         memcpy(dest, src, width);
         dest += 4;
         src += width;
      }
   }

#ifdef VISDEBUG
    if(m_debugLevel > 0) {
   //print the table in binary format
   csc::UINT32* ptr = m_siteTable;
   csc::UINT32 d;
   int bit;
   int row = 0;
   for(d = 0;d < depth;d++) {
      cout << (void*)ptr << "   ";
      for(bit = 0;bit < 32;bit++)
      {
         if(*ptr & (0x80000000U >> bit)) {
            cout << "1";
         } else {
            cout << "0";
         }
      }
      cout << " ";
      ptr++;
      cout << endl;
      row++;
   }
   }
#endif
#ifdef VISDEBUG
  if (m_debugLevel > 0) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
   return true;
}

bool CSCVIS16CardImp::updateHWPinGrp(char *&   arrSigMap, 
                                     csc::UINT32 uiWidth,
                                     csc::UINT32 uiDepth,
                                     csc::UINT32 grpID   )
{
#ifdef VISDEBUG
  if (m_debugLevel > 0) {
    cout << "CSCVIS16CardImp::updateHWPinGrp  grpID=" << dec << showbase << grpID << endl;
  }
#endif

    csc::UINT32 value = 0x0;

    grpID = grpID & 0xffff;
    // signal map with must be 24 bits, 3 byte
    char*       pSrc  = arrSigMap + ( uiWidth * grpID );
    char*       pDes  = reinterpret_cast<char*>(&value);
    memcpy( pDes, pSrc, 3);
    value = value & 0xFFFFFF;
#ifdef VISDEBUG
  if (m_debugLevel > 0) {
    cout << " sigMap update Mem= " << hex << showbase << value << dec << endl;
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
 
    return (setSigGrpMap( grpID , value) );
}


//##ModelId=411BF289026C
bool CSCVIS16CardImp::setSigGrpMap(csc::UINT32 sigGroup, csc::UINT32 value)
{
   if(sigGroup < 4096) {
      m_groupTable[sigGroup] = value;
      return true;
   } else {
      return false;
   }
}


//##ModelId=411BF28901E0
bool CSCVIS16CardImp::setQualifySite(  int siteCount,  csc::UINT32 *qualifiedSiteBits)
{
//sbaghdas on D40 after one load and exit from dmd_exe VIS stops measuring. However if I comment
// out this function second run starts working. That's as far as I could debug this strange behaviour.
#ifdef VISDEBUG
  if (m_debugLevel > 0) {
    cout << "CSCVIS16CardImp::setQualifySite resource=" << m_strResourceName << ", slot=" << m_uiSlot;
    cout << ", siteCount=" << siteCount << ", qualifiedSiteBits=";
    cout << hex << qualifiedSiteBits << dec << endl;
  }
#endif
   m_signalID = 0; // clear signal ID so setActiveGroup() works with new site mask on
                   // next call.

   m_siteCount = siteCount;
   std::memcpy(m_qualSites, qualifiedSiteBits, 32);

  // Now calculate the active channels out of this
  m_siteMask = 0;
  int actualCount(0);
  // there is a maximum of 16 sites per card
  for (int idx(0); idx < siteCount && actualCount < 16; ++idx){
    // (idx>>5) (same as idx/32) and (idx & 0x1F) (same as idx%32) are for checking by 32 bits words
    // m_siteTable[idx] == 0 means this site is not loaded on this card
    // skip sites that are already accounted for
    if ((qualifiedSiteBits[idx >> 5] & (1 << (idx & 0x1F))) && m_siteTable[idx] &&
        (m_siteMask & m_siteTable[idx]) != m_siteTable[idx]) {
      m_siteMask |= m_siteTable[idx];
      ++actualCount;
    }
  }
#ifdef VISDEBUG
  if (m_debugLevel > 0) {
    cout << " m_siteMask = " << hex << showbase << m_siteMask << dec << endl; 
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
   return true;
}

bool CSCVIS16CardImp::updateQualifySite(  int siteCount, int wordOffset, int wordCount,  csc::UINT32 *qualifiedSiteBits)
{
#ifdef VISDEBUG
  if (m_debugLevel > 0) {
    cout << "CSCVIS16CardImp::updateQualifySite resource=" << m_strResourceName << ", slot=" << m_uiSlot;
    cout << ", siteCount=" << siteCount << ", wordOffset=" << wordOffset << ", wordCount=" << wordCount << ", qualifiedSiteBits=";
    cout << hex << qualifiedSiteBits << dec << endl;
  }
#endif
   m_signalID = 0; // clear signal ID so setActiveGroup() works with new site mask on
                   // next call.

   if (m_siteCount != siteCount) {
      m_siteCount = siteCount;
      std::memcpy(m_qualSites, qualifiedSiteBits, 32);
   }
   else
      std::memcpy(&m_qualSites[wordOffset], &qualifiedSiteBits[wordOffset], wordCount * sizeof(csc::UINT32));

  // Now calculate the active channels out of this
  m_siteMask = 0;
  int actualCount(0);
  // there is a maximum of 16 sites per card
  for (int idx(0); idx < siteCount && actualCount < 16; ++idx){
    // (idx>>5) (same as idx/32) and (idx & 0x1F) (same as idx%32) are for checking by 32 bits words
    // m_siteTable[idx] == 0 means this site is not loaded on this card
    // skip sites that are already accounted for
    if ((qualifiedSiteBits[idx >> 5] & (1 << (idx & 0x1F))) && m_siteTable[idx] &&
        (m_siteMask & m_siteTable[idx]) != m_siteTable[idx]) {
      m_siteMask |= m_siteTable[idx];
      ++actualCount;
    }
  }
#ifdef VISDEBUG
  if (m_debugLevel > 0) {
    cout << " m_siteMask = " << hex << showbase << m_siteMask << dec << endl; 
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
  return true;
}

// voltage/current output commands
//##ModelId=411BF2890294
void CSCVIS16CardImp::setSupplyRanges(csc::SignalID sigGroupID, Supply vPosSupply, Supply vNegSupply)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setSupplyRanges slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", vPosSupply=" << vPosSupply << ", vNegSupply" << vNegSupply << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   csc::UINT32 data = 0;

   if(vPosSupply == S32) {
      data |= 0x0001;
   } else if(vPosSupply == S72) {
      data |= 0x0003;
   }

   if(vNegSupply == S32) {
      data |= 0x0004;
   } else if(vNegSupply == S72) {
      data |= 0x000c;
   }
   // power supply is now automatically switched with setVForce()
   //setChannelReg(PowerSupplyReg, data);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28902C6
void CSCVIS16CardImp::setVForce(csc::SignalID sigGroupID, VRange range,  csc::UINT32 vForce)  
{
   const csc::UINT32 supplyValues[] = { 0x0005, 0x0005, 0x0005, 0x000f};

#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setVForce slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID
         << ", range=" << range << ", vForce=" << vForce << endl;
  }
#endif

   if(setActiveGroup(sigGroupID) == false) return;
   // when switching to 60V range the 60V range mask must be set
   // and it has to be checked if all channels can be switched to 60V
   // (none is set to 300mA)
   if(range == V60) {
      if( (m_300mARangeMask & m_channelMap) != 0) {
         CSCErrorInvalidRangeException e("VIS16Type::setVForce() - invalid voltage, current range combination");
           e.setFormattedMessage(e.getFormat(), "following range combination is not allowed",
                                 "60V, 300mA");
        THROW_FORMAT(e);
      }
      m_60VRangeMask |= m_channelMap;
   } else {
      m_60VRangeMask &= ~m_channelMap;
   }

   csc::UINT32 rangeData = VRangeValues[range];
   csc::UINT32 supplyData = supplyValues[range];
  if (!compareVRange(range)) {
    setChannelReg(HoldReg, 0x0001); // hold all channels
    setChannelReg(PowerSupplyReg, supplyData); // set new power supply
    setChannelReg(VRangeReg, rangeData, 100e-6); // set new range
    setChannelReg(SourceValueDACReg, vForce); // set new force voltage
    setChannelReg(HoldReg, 0x0000); // remove hold
    FOR_EACH_CHANNEL
      m_channels[ch]->setVRange(range);
  }
  else
    setChannelReg(SourceValueDACReg, vForce); // set new force voltage
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28902F9
void CSCVIS16CardImp::getVForce (csc::UINT32 channel, csc::UINT32 &vForce)
{
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + SourceValueDACReg, vForce);
}



//##ModelId=411BF2890321
void CSCVIS16CardImp::getVPosSupplyRange(csc::UINT32 channel, Supply &vSupply)
{
   csc::UINT32 regVal;
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + PowerSupplyReg, regVal);
   if(regVal & 0x02) {
      vSupply = S72;
   } else if(regVal & 0x01) {
      vSupply = S32;
   } else {
      vSupply = S24;
   }
}



//##ModelId=411BF289033F
void CSCVIS16CardImp::getVNegSupplyRange(csc::UINT32 channel, Supply &vSupply)
{
   csc::UINT32 regVal;
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + PowerSupplyReg, regVal);
   if(regVal & 0x08) {
      vSupply = S72;
   } else if(regVal & 0x04) {
      vSupply = S32;
   } else {
      vSupply = S24;
   }
}



//##ModelId=411BF2890367
void CSCVIS16CardImp::getVRange(csc::UINT32 channel, VRange &range)
{
   csc::UINT32 regVal;
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + VRangeReg, regVal);
   switch(regVal) {
      case 0x000:
         range = V2;
         break;
      case 0x0002:
         range = V6;
         break;
      case 0x0004:
         range = V20;
         break;
      case 0x008:
         range = V60;
         break;
      default: {
         range = V60;
      }
   }
}



//##ModelId=411BF289038F
// added bool result, which signals if a wait() is required after this function
// the wait must be done by CSCVIS16Type::setIClamp()
// Raimund Baltin 10/06/2006
double CSCVIS16CardImp::setIClamp(csc::SignalID sigGroupID, IRange range, csc::UINT32 posClamp, csc::UINT32 negClamp)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setIClamp slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", range=" << range << ", posClamp=" << posClamp;
    cout << ", negClamp=" << negClamp << endl;
  }
#endif

   if(setActiveGroup(sigGroupID) == false) return 0.0;
   // when switching to 300mA range the 300mA range mask must be set
   // and it has to be checked if all channels can be switched to 300mA
   // (none is set to 60V)
   if(range == I300m) {
      if( (m_60VRangeMask & m_channelMap) != 0) {
         CSCErrorInvalidRangeException e("VIS16Type::setIClamp() - invalid voltage, current range combination");
           e.setFormattedMessage(e.getFormat(), "following range combination is not allowed",
                                 "60V, 300mA");
        THROW_FORMAT(e);
      }
      m_300mARangeMask |= m_channelMap;
   } else {
      m_300mARangeMask &= ~m_channelMap;
   }

   csc::UINT32 rangeData = IRangeValues[range];
   
  // changed the hardware access to write the new dac values immediately after the new range is set
  // and for the wait after this should avoid glitches on the output
  // Raimund Baltin 10/06/2006
  double delay = compareIRange(range);
  if (delay > 0.0) {
    setChannelReg(IRangeReg, rangeData);
    FOR_EACH_CHANNEL
      m_channels[ch]->setIRange(range);
  }
  setChannelReg(ClampPosDACReg, posClamp);
  setChannelReg(ClampNegDACReg, negClamp);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
  return delay;
}

//##ModelId=411BF28903CB
void CSCVIS16CardImp::getIClampRange(csc::UINT32 channel, IRange &range)
{
  csc::UINT32 regVal;
  csc::UINT32 rc = firstRawChannel(channel);
  readReg(ChannelBaseAddr[rc] + IRangeReg, regVal);
  switch (regVal) {
  case 0x0004:
    range = I300n;
    break;
  case 0x0008:
    range = I3u;
    break;
  case 0x0020:
    range = I300u;
    break;
  case 0x0040:
    range = I3m;
    break;
  case 0x0080:
    range = I30m;
    break;
  case 0x0100:
  default:
    VRange vrange = m_channels[rc]->getVRange();
    range = (vrange == V60) ? I100m : I300m;
    break;
  }
}

//##ModelId=411BF28A0001
void CSCVIS16CardImp::getIPosClamp (csc::UINT32 channel, csc::UINT32 &clamp)
{
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + ClampPosDACReg, clamp);
}



//##ModelId=411BF28A0029
void CSCVIS16CardImp::getINegClamp (csc::UINT32 channel, csc::UINT32 &clamp)
{
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + ClampNegDACReg, clamp);
}



//##ModelId=411BF28A005B
void CSCVIS16CardImp::setSlewRate(csc::SignalID sigGroupID, CSCVIS16Timing rate)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setSlewRate slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", rate=" << rate << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   csc::UINT32 sr = 0;
   if(rate == Fast) {
     sr = 0x0001;
   }
   setChannelReg(SrReg, sr);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28A0083
void CSCVIS16CardImp::getSlewRate(csc::UINT32 channel, CSCVIS16Timing &rate)
{
   csc::UINT32 regVal;
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + SrReg, regVal);
   if(regVal & 0x0001) {
      rate = Fast;
   } else {
      rate = Slow;
   }
}



//##ModelId=411BF28A00AB
void CSCVIS16CardImp::setSettlingTime(csc::SignalID sigGroupID, CSCVIS16Timing time)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setSettlingTime slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", time=" << time << endl;
  }
#endif

   if(setActiveGroup(sigGroupID) == false) return;
   csc::UINT32 st = 0;
   if(time == VerySlow) {
      st = 0x0003;
   } else if(time == Slow) {
      st = 0x0002;
   } else if(time == VeryFast) {
      st = 0x0001;
   } else {
      st = 0x0000;
   }
   setChannelReg(StReg, st);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28A00C9
void CSCVIS16CardImp::getSettlingTime(csc::UINT32 channel, CSCVIS16Timing &time)
{
   csc::UINT32 regVal;
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + StReg, regVal);
   regVal &= 0x0003; // slew rate is on the same register so it must be masked
   if(regVal == 0x0003) {
      time = VerySlow;
   } else if(regVal == 0x0002) {
      time = Slow;
   } else if(regVal == 0x0001) {
      time = VeryFast;
   } else {
      time = Fast;
   }
}


//##ModelId=411BF28A00F1
void CSCVIS16CardImp::trigger(csc::SignalID sigGroupID, unsigned int mask)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::trigger slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", mask=" << hex << mask << dec << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   mask &= 0x1FF;
   // digitizer reset is no longer necessary since continuous meas mode is now not enabled by default
   // with firmware version 4 and above
   setChannelReg(SoftTriggerReg, mask);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28A0119
void CSCVIS16CardImp::stopTimers(csc::SignalID sigGroupID)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::stopTimers slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   setChannelReg(SoftTriggerStopReg, 0x01ff);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


// Gates / Line Functions
//##ModelId=411BF28A0137
void CSCVIS16CardImp::setMGate(csc::SignalID sigGroupID, CSCVIS16GateState mode)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setMGate slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", mode=" << mode << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   setGate(sigGroupID, MgtBase, mode);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28A015F
void CSCVIS16CardImp::getMGate (csc::UINT32 channel, CSCVIS16GateState &mode)
{
   getGate(channel, MgtBase, mode);
}


//##ModelId=411BF28A0187
void CSCVIS16CardImp::setMGateTrigger(csc::SignalID sigGroupID, CSCVIS16TriggerLine trigger)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setMGateTrigger slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", trigger=" << trigger << endl;
  }
#endif
    setTriggerLine(sigGroupID, MgtBase, trigger);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

void CSCVIS16CardImp::setMGateTriggerChannel(csc::UINT32 channel, CSCVIS16TriggerLine trigger)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setMGateTriggerChannel channel=" << channel;
    cout << ", trigger=" << trigger << endl;
  }
#endif
    setTriggerLineChannel(channel, MgtBase, trigger);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28A01BA
void CSCVIS16CardImp::getMGateTrigger(csc::UINT32 channel, CSCVIS16TriggerLine &trigger)
{
   getTriggerLine(channel, MgtBase, trigger);
}


//##ModelId=411BF28A01EC
void CSCVIS16CardImp::setMGateTimer(csc::SignalID sigGroupID,  csc::UINT32 delay, csc::UINT32 duration, CSCVIS16TriggerSource source)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setMGateTimer slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", delay=" << delay << ", duration=" << duration;
    cout << ", source" << source << endl;
  }
#endif
   setGateTimer(sigGroupID, MgtBase, delay, duration, source);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28A0232
void CSCVIS16CardImp::getMGateTimer(csc::UINT32 channel,  csc::UINT32 &delay, csc::UINT32 &duration, CSCVIS16TriggerSource &source)
{
   getGateTimer(channel, MgtBase, delay, duration, source);
}



//##ModelId=411BF28A02A0
void CSCVIS16CardImp::setVIGates(csc::SignalID sigGroupID, CSCVIS16GateState vGate, CSCVIS16GateState iGate)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setVIGates slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", vGate=" << vGate << ", iGate=" << iGate << endl;
  }
#endif
   setGate(sigGroupID, SgtBase, vGate);
   setGate(sigGroupID, CgtBase, iGate);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28A02D2
void CSCVIS16CardImp::getVGate (csc::UINT32 channel, CSCVIS16GateState &vGate)
{
   getGate(channel, SgtBase, vGate);
}



//##ModelId=411BF28A02FA
void CSCVIS16CardImp::getIGate (csc::UINT32 channel, CSCVIS16GateState &iGate)
{
   getGate(channel, CgtBase, iGate);
}


void CSCVIS16CardImp::setVGateTriggerChannel(csc::UINT32 channel, CSCVIS16TriggerLine trigger)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setVGateTriggerChannel channel=" << channel;
    cout << ", trigger=" << trigger << endl;
  }
#endif
    setTriggerLineChannel(channel, SgtBase, trigger);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28A037C
void CSCVIS16CardImp::setVGateTimer(csc::SignalID sigGroupID,  csc::UINT32 delay, csc::UINT32 duration, CSCVIS16TriggerSource source)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setVGateTimer slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", delay=" << delay << ", duration=" << duration;
    cout << ", source=" << source << endl;
  }
#endif
   setGateTimer(sigGroupID, SgtBase, delay, duration, source);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28A03CC
void CSCVIS16CardImp::getVGateTimer(csc::UINT32 channel,  csc::UINT32 &delay, csc::UINT32 &duration, CSCVIS16TriggerSource &source)
{
   getGateTimer(channel, SgtBase, delay, duration, source);
}


void CSCVIS16CardImp::setIGateTriggerChannel(csc::UINT32 channel, CSCVIS16TriggerLine trigger)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setIGateTriggerChannel channel=" << channel;
    cout << ", trigger=" << trigger << endl;
  }
#endif
    setTriggerLineChannel(channel, CgtBase, trigger);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28B008F
void CSCVIS16CardImp::setIGateTimer(csc::SignalID sigGroupID,  csc::UINT32 delay, csc::UINT32 duration, CSCVIS16TriggerSource source)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setIGateTimer slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", delay=" << delay << ", duration=" << duration;
    cout << ", source=" << source << endl;
  }
#endif
   setGateTimer(sigGroupID, CgtBase, delay, duration, source);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28B00D5
void CSCVIS16CardImp::getIGateTimer(csc::UINT32 channel,  csc::UINT32 &delay, csc::UINT32 &duration, CSCVIS16TriggerSource &source)
{
   getGateTimer(channel, CgtBase, delay, duration, source);
}


//##ModelId=411BF28B0125
void CSCVIS16CardImp::setOGateHigh(csc::SignalID sigGroupID, CSCVIS16GateState state)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setOGateHigh slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", state=" << state <<  endl;
  }
#endif
    setGate(sigGroupID, OgtHBase, state);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28B014D
void CSCVIS16CardImp::getOGateHigh(csc::UINT32 channel, CSCVIS16GateState &state)
{
   getGate(channel, OgtHBase, state);
}


void CSCVIS16CardImp::setOGateHighTriggerChannel(csc::UINT32 channel, CSCVIS16TriggerLine trigger)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setOGateHighTriggerChannel channel=" << channel;
    cout << ", trigger=" << trigger << endl;
  }
#endif
    setTriggerLineChannel(channel, OgtHBase, trigger);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28B01D9
void CSCVIS16CardImp::setOGateHighTimer(csc::SignalID sigGroupID,  csc::UINT32 delay, csc::UINT32 duration, CSCVIS16TriggerSource source)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setOGateHighTimer slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", delay=" << delay << ", duration=" << duration;
    cout << ", source=" << source << endl;
  }
#endif
   setGateTimer(sigGroupID, OgtHBase, delay, duration, source);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28B0229
void CSCVIS16CardImp::getOGateHighTimer(csc::UINT32 channel,  csc::UINT32 &delay, csc::UINT32 &duration, CSCVIS16TriggerSource &source)
{
   getGateTimer(channel, OgtHBase, delay, duration, source);
}


//##ModelId=411BF28B0279
void CSCVIS16CardImp::setOGateLow(csc::SignalID sigGroupID, CSCVIS16GateState state)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setOGateLow slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", state=" << state << endl;
  }
#endif
   setGate(sigGroupID, OgtLBase, state);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28B0297
void CSCVIS16CardImp::getOGateLow(csc::UINT32 channel, CSCVIS16GateState &state)
{
   getGate(channel, OgtLBase, state);
}


void CSCVIS16CardImp::setOGateLowTriggerChannel(csc::UINT32 channel, CSCVIS16TriggerLine trigger)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setOGateLowTriggerChannel channel=" << channel;
    cout << ", trigger=" << trigger << endl;
  }
#endif
    setTriggerLineChannel(channel, OgtLBase, trigger);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28B0324
void CSCVIS16CardImp::setOGateLowTimer(csc::SignalID sigGroupID,  csc::UINT32 delay, csc::UINT32 duration, CSCVIS16TriggerSource source)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setOGateLowTimer slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", delay=" << delay << ", duration=" << duration;
    cout << ", source=" << source << endl;
  }
#endif
   setGateTimer(sigGroupID, OgtLBase, delay, duration, source);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28B036A
void CSCVIS16CardImp::getOGateLowTimer(csc::UINT32 channel,  csc::UINT32 &delay, csc::UINT32 &duration, CSCVIS16TriggerSource &source)
{
   getGateTimer(channel, OgtLBase, delay, duration, source);
}



//##ModelId=411BF28B03BA
void CSCVIS16CardImp::linkFS(csc::SignalID sigGroupID)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::linkFS slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   setChannelReg(FsLinkReg, 0x01, 100e-6);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28B03CE
void CSCVIS16CardImp::unlinkFS(csc::SignalID sigGroupID)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::unlinkFS slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   setChannelReg(FsLinkReg, 0x00, 100e-6);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28C0004
void CSCVIS16CardImp::getLinkFS(csc::UINT32 channel, bool &link)
{
   csc::UINT32 regVal;
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + FsLinkReg, regVal);
   link = regVal & 0x01;
}



//##ModelId=411BF28C002C
void CSCVIS16CardImp::setClampFS (csc::SignalID sigGroupID, bool sw)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setClampFS slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", sw=" << sw << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   csc::UINT32 newVal = sw?0x01:0x00;
   setChannelReg(FsClampReg, newVal, 100e-6);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28C0054
void CSCVIS16CardImp::getClampFS (csc::UINT32 channel, bool &sw)
{
   csc::UINT32 regVal;
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + FsClampReg, regVal);
   sw = regVal & 0x01;
}



   // Measurement Functions
//##ModelId=411BF28C0072
void CSCVIS16CardImp::setMeasMode(csc::SignalID sigGroupID, CSCVIS16MeasMode source)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setMeasMode slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", source=" << source << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   csc::UINT32 regVal = ADCInSelectValues[source];
   setChannelReg(ADCInSelectReg, regVal);
  FOR_EACH_CHANNEL
    m_channels[ch]->setMeasMode(source);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28C009A
void CSCVIS16CardImp::getMeasMode(csc::UINT32 channel, CSCVIS16MeasMode &source)
{
   csc::UINT32 regVal;
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + ADCInSelectReg, regVal);

   switch(regVal) {
      case 0:
         source = Voltage;
         break;
      case 1:
         source = Current;
         break;
      case 2:
         source = DiffVM;
         break;
      case 3:
         source = ST_MUX;
         break;
      default: {
         source = Voltage;
      }
   }
}


//##ModelId=411BF28C00C2
void CSCVIS16CardImp::setDiffVMRange(csc::SignalID sigGroupID, DiffVRange range)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setDiffVMRange slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", range=" << range << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   csc::UINT32 regVal = DiffVMRangeValues[range];
   setChannelReg(DiffVMRangeReg, regVal);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28C00EA
void CSCVIS16CardImp::getDiffVMRange(csc::UINT32 channel, DiffVRange &range)
{
   csc::UINT32 regVal;
   csc::UINT32 rc = evenChannel(channel);
   readReg(ChannelBaseAddr[rc] + DiffVMRangeReg, regVal);

   switch(regVal) {
      case 0:
         range = DiffV5;
         break;
      case 1:
         range = DiffV2;
         break;
      case 2:
         range = DiffV200m;
         break;
      case 3:
         range = DiffV20m;
         break;
      default: {
         range = DiffV5;
      }
   }
}



//##ModelId=411BF28C0108
void CSCVIS16CardImp::setMeasFilter(csc::SignalID sigGroupID, csc::UINT32 filter)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setMeasFilter slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", filter=" << filter << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   csc::UINT32 regVal = 0x03;
   if(filter == 0) {
      regVal = 0x03;
   } else if(filter == 1) {
      regVal = 0x02;
   } else if(filter == 2) {
      regVal = 0x01;
   } else if(filter == 10) {
      regVal = 0x00;  // this is a special selftest value, set if filter > 1000000
   }
   setChannelReg(FilterSelectReg, regVal);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28C0130
void CSCVIS16CardImp::getMeasFilter(csc::UINT32 channel, csc::UINT32 &filter)
{
   csc::UINT32 regVal;
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + FilterSelectReg, regVal);

   switch(regVal) {
      case 0:
         filter = 10;
         break;
      case 1:
         filter = 2;
         break;
      case 2:
         filter = 1;
         break;
      default: {
         filter = 0;
      }
   }
}



//##ModelId=411BF28C0158
void CSCVIS16CardImp::setDelay(csc::SignalID sigGroupID, csc::UINT32 delay)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setDelay slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", delay=" << delay << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   csc::UINT32 delayHigh = delay >> 16;
   csc::UINT32 delayLow = delay & 0x0000ffff;
   setChannelReg(MeasDelayLowReg, delayLow);
   setChannelReg(MeasDelayHighReg, delayHigh);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28C0176
void CSCVIS16CardImp::getDelay(csc::UINT32 channel, csc::UINT32 &delay)
{
   csc::UINT32 rc = firstRawChannel(channel);

   csc::UINT32 delayHighReg;
   csc::UINT32 delayLowReg;
   readReg(ChannelBaseAddr[rc] + MeasDelayLowReg, delayLowReg);
   readReg(ChannelBaseAddr[rc] + MeasDelayHighReg, delayHighReg);
   delay = delayLowReg + (delayHighReg << 16);
}



//##ModelId=411BF28C019E
void CSCVIS16CardImp::setSampleFrequency(csc::SignalID sigGroupID, csc::UINT32 frequency)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setSampleFrequency slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", frequency=" << frequency << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   setChannelReg(MeasFrequLoReg, frequency & 0x0000ffffUL);
   setChannelReg(MeasFrequHiReg, frequency >> 16);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28C01C6
void CSCVIS16CardImp::getSampleFrequency (csc::UINT32 channel, csc::UINT32 &frequency)
{
   csc::UINT32 lo, hi;
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + MeasFrequLoReg, lo);
   readReg(ChannelBaseAddr[rc] + MeasFrequHiReg, hi);
   frequency = lo + (hi << 16);
}



//##ModelId=411BF28C01E4
void CSCVIS16CardImp::setMultiple(csc::SignalID sigGroupID, csc::UINT32 sampleCount)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setMultiple slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", sampleCount=" << sampleCount << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   setChannelReg(NumSamplesReg, sampleCount);
  FOR_EACH_CHANNEL
    m_channels[ch]->setSampleCount(sampleCount);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



//##ModelId=411BF28C020D
void CSCVIS16CardImp::getMultiple(csc::UINT32 channel, csc::UINT32 &sampleCount)
{
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + NumSamplesReg, sampleCount);
}


//##ModelId=411BF28C025D
//void CSCVIS16CardImp::setExtMeasTrigger(csc::SignalID sigGroupID, bool external)
void CSCVIS16CardImp::setExtMeasTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerSource source)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setExtMeasTrigger slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", source=" << source << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   if(source != T_DNC) {
         csc::UINT32 regVal = 0;
         switch(source) {
           case T_Soft:
              regVal = 0x0300;
              break;
           case T_Rising:
              regVal = 0x0102;
              break;
           case T_Falling:
              regVal = 0x0003;
              break;
           case T_Any:
              regVal = 0x0201;
              break;
           default: {
              regVal = 0;
           }
         }
       setChannelReg(MeasTimerReg, regVal);
   }
   // FIXME retrigger still missing
   
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

//##ModelId=411BF28C027B
//void CSCVIS16CardImp::getExtMeasTrigger(csc::UINT32 channel, bool &external)
void CSCVIS16CardImp::getExtMeasTrigger(csc::UINT32 channel, vis16::CSCVIS16TriggerSource &source)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::getExtMeasTrigger slot=" << m_uiSlot << ", channel=" << channel << endl;
  }
#endif
   csc::UINT32 confReg;
   csc::UINT32 rc = firstRawChannel(channel);

   readReg(ChannelBaseAddr[rc] + MeasTimerReg, confReg);

      switch(confReg & 0x3) {
         case 0:
            source = T_Soft;
            break;
         case 1:
            source = T_Any;
            break;
         case 2:
            source = T_Rising;
            break;
         case 3:
            source = T_Falling;
            break;
      }
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "source=" << source
         << "\n------------------------------------------------------------"<< endl;
  }
#endif
}

// Wrapper for VI.Wait so that it does not need to recompute count
bool CSCVIS16CardImp::waitForMeasurementCompletion(csc::UINT32 channel, double timeoutSec)
{
    csc::UINT32 count(0);
    getMultipleStored(channel, count);
    return waitForMeasurementCompletion(channel, count, timeoutSec);
}

//##ModelId=411BF28D024A
// Return true if measurement completed
// Return false and set count to 0 if digitizer was not triggered or is still busy after timeout period
bool CSCVIS16CardImp::waitForMeasurementCompletion(csc::UINT32 channel, csc::UINT32 &count, double timeoutSec)
{
    // #define WAITDEBUG
    csc::UINT32 rc = firstRawChannel(channel);
    bool triggerLatch(false), digitizerBusy(true), triggerLatchFixed(false), completed(false), timedOut(false), timerChecked(false);
    LTXC::Cosmos::CpuTickTime startTime;
    while(!completed && !timedOut) {
        csc::UINT32 digitizerStatus = 0;
        readReg(ChannelBaseAddr[rc] + DigitizerStatusReg, digitizerStatus);
        triggerLatch      = (digitizerStatus & 0x10); // TRIGGER_LATCH
        digitizerBusy     = (digitizerStatus & 0x01); // BUSY
        triggerLatchFixed = (digitizerStatus & 0x20); // hardcoded to 1 in IC 4.1.11

        if(!triggerLatchFixed && !timerChecked) {

            // Only reached with old firmware or in simulation
            if(LTXC::Core::TesterBusIf().isSimMode())
                return true;

            csc::UINT32 timerStatus;
            //int maxTries = 5;

            // read timer status
            readReg(ChannelBaseAddr[rc] + TimerStatusReg,  timerStatus);

            // Wait up to 12 times 1/10 of the delay time if the delay timer is
            // running. Return timeout error if timer is still busy after that.
            bool timerReady = !(timerStatus & 0x40);
            if(!timerReady) {
                int waitCount = 12; // Only reached by DCV. Not reached by VI APIs
                csc::UINT32 delayVal;

                getDelay(rc, delayVal);
                double waitTime = valueToDelay(delayVal)/10.0;

                while (!timerReady && (waitCount >= 0)) {
                    CSCUtilImpl::DMD_wait(waitTime);
                    readReg(ChannelBaseAddr[rc] + TimerStatusReg,  timerStatus);
                    timerReady = !(timerStatus & 0x40);
                    --waitCount;
#ifdef WAITDEBUG
                    double elapsedTime = LTXC::Cosmos::CpuTickTime().time(startTime);
                    std::cout << "CSCVIS16CardImp::waitForMeasurementCompletion completed = false "
                              << ", channel " << std::setw(3) << std::setfill('0') << std::fixed << channel
                              << ", rc " << std::setw(3) << std::setfill('0') << std::fixed << rc
                              << ", triggerLatchFixed " << std::fixed << triggerLatchFixed
                              << ", triggerLatch " << std::fixed << triggerLatch
                              << ", digitizerBusy " << std::fixed << digitizerBusy
                              << ", timerReady " << std::fixed <<  timerReady
                              << ", count " << std::setw(4) << std::setfill('0') << std::fixed << count
                              << ", waitCount " << std::setw(4) << std::setfill('0') << std::fixed << waitCount
                              << ", delayVal " << std::scientific << delayVal
                              << ", waitTime " << std::scientific << waitTime
                              << ", timeoutSec " << std::scientific << timeoutSec
                              << ", elapsedTime " << std::scientific << elapsedTime
                              << std::endl;
#endif
                }
                
                // Timeout if timer does not complete in 120% of specified wait time
                if(!timerReady){
                    timedOut = true;
                    count = 0;
                }
            }

            // Re-read digitizer status
            readReg(ChannelBaseAddr[rc] + DigitizerStatusReg, digitizerStatus);
            triggerLatch      = (digitizerStatus & 0x10); // TRIGGER_LATCH
            digitizerBusy     = (digitizerStatus & 0x01); // BUSY
            triggerLatchFixed = (digitizerStatus & 0x20); // hardcoded to 1 in IC 4.1.11

            timerChecked = true;
        }

        if((!timedOut) && ((triggerLatch && !digitizerBusy) || (!triggerLatchFixed && !digitizerBusy))) {
            completed = true;
#ifdef WAITDEBUG
            double elapsedTime = LTXC::Cosmos::CpuTickTime().time(startTime);
            std::cout << "CSCVIS16CardImp::waitForMeasurementCompletion completed = true "
                      << ", channel " << std::setw(3) << std::setfill('0') << std::fixed << channel
                      << ", rc " << std::setw(3) << std::setfill('0') << std::fixed << rc
                      << ", triggerLatchFixed " << std::fixed << triggerLatchFixed
                      << ", triggerLatch " << std::fixed << triggerLatch
                      << ", digitizerBusy " << std::fixed << digitizerBusy
                      << ", count " << std::setw(4) << std::setfill('0') << std::fixed << count
                      << ", timeoutSec " << std::scientific << timeoutSec
                      << ", elapsedTime " << std::scientific << elapsedTime
                      << std::endl;
#endif
        }
        else {
            double elapsedTime = LTXC::Cosmos::CpuTickTime().time(startTime);
            if(elapsedTime > timeoutSec) {
                timedOut = true;
                count = 0;
#ifdef WAITDEBUG
                std::cout << "CSCVIS16CardImp::waitForMeasurementCompletion timedOut = true  "
                          << ", channel " << std::setw(3) << std::setfill('0') << std::fixed << channel
                          << ", rc " << std::setw(3) << std::setfill('0') << std::fixed << rc
                          << ", triggerLatchFixed " << std::fixed << triggerLatchFixed
                          << ", triggerLatch " << std::fixed << triggerLatch
                          << ", digitizerBusy " << std::fixed<< digitizerBusy
                          << ", count " << std::setw(4) << std::setfill('0') << std::fixed << count
                          << ", timeoutSec " << std::scientific << timeoutSec
                          << ", elapsedTime " << std::scientific << elapsedTime
                          << std::endl;
#endif
            }
            else {
                // Compute the amount of time calculated from measurement frequency and missing samples.
                csc::UINT32 actCount = 0;
                readReg(ChannelBaseAddr[rc] + ActSamplesReg, actCount);
                double sampleTime = getSampleTime(rc);
                sampleTime = ((sampleTime > 0.0) ? sampleTime : 0);
                int remCount = ((count > actCount) ? (count-actCount) : 0); // Protect against negative wait
                double waitTime = remCount*sampleTime;
#ifdef WAITDEBUG
                std::cout << "CSCVIS16CardImp::waitForMeasurementCompletion waiting          "
                          << ", channel " << std::setw(3) << std::setfill('0') << std::fixed << channel
                          << ", rc " << std::setw(3) << std::setfill('0') << std::fixed << rc
                          << ", triggerLatchFixed " << std::fixed << triggerLatchFixed
                          << ", triggerLatch " << std::fixed << triggerLatch
                          << ", digitizerBusy " << std::fixed << digitizerBusy
                          << ", count " << std::setw(4) << std::setfill('0') << std::fixed << count
                          << ", actcount " << std::setw(4) << std::setfill('0') << std::fixed << actCount
                          << ", remCount " << std::setw(4) << std::setfill('0') << std::fixed << remCount
                          << ", sampleTime " << std::scientific << sampleTime
                          << ", waitTime " << std::scientific << waitTime
                          << ", timeoutSec " << std::scientific << timeoutSec
                          << ", elapsedTime " << std::scientific << elapsedTime
                          << std::endl;
#endif
                if(waitTime > 0.0)
                    CSCUtilImpl::DMD_wait(waitTime);
            }
        }
    }
    return (completed && !timedOut);
}



//##ModelId=411BF28C02A3
void CSCVIS16CardImp::getMeasuredValue(csc::UINT32 channel, bool ganged, double timeoutSec, csc::UINT32 &value, csc::UINT32 &count, bool &measureCompleted)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::getMeasuredValue slot=" << m_uiSlot << ", channel=" << channel
         << ", ganged=" << ganged << ", timeoutSec=" << timeoutSec << endl;
  }
#endif
   measureCompleted = true;
   csc::UINT32 rc = firstRawChannel(channel);
   csc::UINT32 regValHi, regValLo, measVal;
   csc::UINT32 gc = 1;

   if(ganged) {
     gc = gangCount(channel);
   }

   count = 0;
   value = 0;

   for(csc::UINT32 channels = rc;channels < (gc+rc);++channels) {
    getMultipleStored(channels, count);
       if(!waitForMeasurementCompletion(channels, count, timeoutSec)) { // count set to 0 if timed out
           measureCompleted = false; // timed out
       }
       else {
         readReg(ChannelBaseAddr[channels] + MeasDataLowReg,  regValLo);
         readReg(ChannelBaseAddr[channels] + MeasDataHighReg, regValHi);
         measVal = regValLo + (regValHi << 16);
#ifdef VISDEBUG
         if (ganged && (m_debugLevel > 1)) {
           cout << "  rawchannel=" << channels << ", measVal=" << hex << (long)measVal << dec << endl;
         }
#endif
         value += measVal;
       }
   }
#ifdef VISDEBUG
   if (m_debugLevel > 1) {
       cout << " value=" << (long)value << ", count=" << count << ", measureCompleted=" << measureCompleted
            << "\n------------------------------------------------------------"<< endl;
   }
#endif
}

void CSCVIS16CardImp::getMeasData(csc::UINT32 channel, bool ganged, csc::UINT32 offset, csc::UINT32 expCount, double timeoutSec,
    csc::UINT32& sampleCount, std::vector<csc::UINT32> &values, bool &measureCompleted)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::getMeasData slot=" << m_uiSlot 
         << ", channel=" << channel
         << ", ganged=" << ganged
         << ", offset=" << offset 
         << std::hex << ", expCount=0x" << expCount << std::dec
         << ", timeoutSec=" << timeoutSec 
         << endl;
    }
#endif
   measureCompleted = true;
   csc::UINT32 rc = firstRawChannel(channel);
   csc::UINT32 gc = 1;
   csc::UINT32 realCount = 0;
   csc::UINT32 measVal;

   if(ganged) {
     gc = gangCount(channel);
   }
   // reading back measured values is not supported with firmware versions < 4
      csc::UINT32 arrLen = min<csc::UINT32>((m_channels[channel]->getMeasureMemSize()/2)-offset, expCount);
      arrLen = max<csc::UINT32>(arrLen, 0);
      values.clear();
      values.resize(arrLen);
   
      for(csc::UINT32 channels = rc;channels < (gc+rc);++channels) {
         csc::UINT32 storedCount(0);
         getMultipleStored(channels, storedCount);
         if (!waitForMeasurementCompletion(channels, storedCount, timeoutSec)) { // storedCount set to 0 if timed out
             measureCompleted = false; // timed out
         }
         sampleCount = storedCount;
         getMeasCount(rc, realCount);
         // do not read values that were not set during last measurement
         csc::UINT32 realLen = min<csc::UINT32>(realCount-offset, arrLen);
            // read measured values
            csc::UINT32 val1;
            csc::UINT32 val2;
            csc::UINT32 address = m_channels[channel]->getMeasureMemBase() - (offset *2);
            values.resize(realLen);
            // set start address for reading, access mode = meas mem, auto decrement
            writeReg(ChannelBaseAddr[channels] + RamAddrReg, address | 0xA000);
            for(csc::UINT32 arrIdx = 0;arrIdx < realLen;++arrIdx) {
               readReg(ChannelBaseAddr[channels] + RamDataReg,  val1);
               readReg(ChannelBaseAddr[channels] + RamDataReg,  val2);
               measVal = (val1 << 16) + val2;
#ifdef VISDEBUG
               if (ganged && (m_debugLevel > 1)) {
                 cout << "  rawchannel=" << channels << ", measVal[" << arrIdx << "]=" << hex << (long)measVal << dec << endl;
               }
#endif
               values[arrIdx] += measVal;
            }
      }
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "values=";
    std::vector<csc::UINT32>::iterator pos;
    for(pos = values.begin();pos != values.end();++pos)
    {
       cout << (*pos) << " ";
    }
    cout << ", realCount=" << realCount;
    cout << ", sampleCount=" << sampleCount;
    cout << endl;
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

void CSCVIS16CardImp::getMeasCount(csc::UINT32 channel, csc::UINT32& count)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::getMeasCount slot=" << m_uiSlot << ", channel=" << channel;
    cout << endl;
  }
#endif
   // reading back meas count is not supported with firmware versions < 4
      csc::UINT32 rc = firstRawChannel(channel);
      csc::UINT32 countReg = 0;
      readReg(ChannelBaseAddr[rc] + MeasRAMPosReg,  countReg);
      count = (0x3fff - countReg) / 2 ; // The reg counts down the memory address (plus 0x2000)
                                        // div by 2 because each value needs 2 data words
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "  count=" << count
         << "\n------------------------------------------------------------"<< endl;
  }
#endif

}

//##ModelId=411BF28C02DF
void CSCVIS16CardImp::getSampledValues(csc::UINT32 channel, bool ganged, csc::UINT32 offset, csc::UINT32 count, double timeoutSec, std::vector<int> &values, bool &measureCompleted)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::getSampledValues slot=" << m_uiSlot << ", channel=" << channel;
    cout << ", ganged=" << ganged << ", offset=" << offset << ", count=" << count
         << ", timeoutSec=" << timeoutSec << endl;
  }
#endif

   measureCompleted = true;

# if (0) // CWL: Fix CR 164714
  csc::UINT32 sampleMemSize(m_channels[channel]->getSampleMemSize());
# else
   csc::UINT32 arrLen = 0;
      arrLen = min<csc::UINT32>(m_channels[channel]->getSampleMemSize()-offset, count);
      arrLen = max<csc::UINT32>(arrLen, 0);
# endif

# if (0)  // CWL: Fix CR 164714 
  if (offset >= sampleMemSize) {
    CSCErrorInvalidRangeException exc("VIS16Type::getSampledValues() - invalid offset");
    exc.setFormattedMessage(exc.getFormat(), "Offset cannot exceed or equal to sample memory size");
    THROW_FORMAT(exc);
  }
  if (offset + count > sampleMemSize) {
    CSCErrorInvalidRangeException exc("VIS16Type::getSampledValues() - invalid offset and count combination");
    exc.setFormattedMessage(exc.getFormat(), "(offset + count) cannot exceed or equal to sample memory size");
    THROW_FORMAT(exc);
  }
# endif

   csc::UINT32 rc = firstRawChannel(channel);
   csc::UINT32 gc = 1;
   csc::UINT32 storedCount = 0;

   if(ganged) {
     gc = gangCount(channel);
   }

  // no need to check (count > sampleMemSize - offset), done above
  values.clear();
  values.resize(arrLen);

  for(csc::UINT32 channels = rc;channels < (gc+rc);++channels) {
      // storedCount is the expected sample count of last measurement set
      getMultipleStored(channels, storedCount);

      // read number of samples in digitizer ram 
      if (!waitForMeasurementCompletion(channels, storedCount, timeoutSec)) { // storedCount set to 0 if timed out
        measureCompleted = false;
      }
      // realMemSize is current ram sample size of all measurement set
      csc::UINT32 realMemSize;
      readReg(ChannelBaseAddr[channels] + DigRAMPosReg, realMemSize);
      csc::UINT32 realLen((m_testerMode != csc::keOnline) ? arrLen : realMemSize - offset);
      if (realLen > arrLen)
        realLen = arrLen;
      values.resize(realLen);
            // read sampled values
            csc::UINT32 val1;
            csc::UINT32 address = m_channels[channel]->getSampleMemBase() + offset;
            // set start address for reading, access mode = sample mem, auto increment
            writeReg(ChannelBaseAddr[channels] + RamAddrReg, address);
            for(csc::UINT32 arrIdx = 0;arrIdx < realLen;++arrIdx) {
               readReg(ChannelBaseAddr[channels] + RamDataReg,  val1);
#ifdef VISDEBUG
               if (ganged && (m_debugLevel > 1)) {
                 cout << "  rawchannel=" << channels << ", measVal[" << arrIdx << "]=" << hex << static_cast<short>(val1) << dec << endl;
               }
#endif
               values[arrIdx] += static_cast<short>(val1);	// SPR 150540
            }
    }
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "  values=";
    std::vector<int>::iterator pos;
    for(pos = values.begin();pos != values.end();++pos)
    {
       cout << (*pos) << " ";
    }
    cout << endl;
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

// get sampled values of last measurement
void CSCVIS16CardImp::getLastSampledValues(csc::UINT32 channel, bool ganged, double timeoutSec, std::vector<int> &values, bool &measureCompleted)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::getLastSampledValues slot=" << m_uiSlot << ", channel=" << channel
         << ", ganged=" << ganged << ", timeoutSec=" << timeoutSec << endl;
  }
#endif

  measureCompleted = true;
  csc::UINT32 rc = firstRawChannel(channel);
  csc::UINT32 const maxChannels = rc + ((ganged) ? gangCount(channel) : 1);
  csc::UINT32 const maxLen = m_channels[rc]->getSampleMemSize();
  csc::UINT32 storedCount = 0;

  values.clear();
  for (csc::UINT32 channels = rc; channels < maxChannels; ++channels) {
    // storedCount is the expected sample count of last measurement set
    getMultipleStored(channels, storedCount);

      // read number of samples in digitizer ram
      if (!waitForMeasurementCompletion(channels, storedCount, timeoutSec)) { // storedCount set to 0 if timed out
        measureCompleted = false;
      }
      // realMemSize is current ram sample size of all measurement set
      csc::UINT32 realMemSize;
      readReg(ChannelBaseAddr[channels] + DigRAMPosReg, realMemSize);
      csc::UINT32 realLen((m_testerMode != csc::keOnline) ? storedCount : realMemSize);
      if (realLen > maxLen)
        realLen = maxLen; // will never happen
      if (realLen > storedCount)
        realLen = storedCount; // we are in the case of multiple meas set
      values.resize(realLen);

        // read sampled values
        csc::UINT32 val1;
        csc::UINT32 address = m_channels[rc]->getSampleMemBase() + realMemSize - realLen;
        // set start address for reading, access mode = sample mem, auto increment
        writeReg(ChannelBaseAddr[channels] + RamAddrReg, address);
        for (csc::UINT32 arrIdx = 0; arrIdx < realLen; ++arrIdx) {
          readReg(ChannelBaseAddr[channels] + RamDataReg, val1);
#ifdef VISDEBUG
          if (ganged && (m_debugLevel > 1)) {
            cout << "  rawchannel=" << channels << ", measVal[" << arrIdx << "]=" << hex << static_cast<short>(val1) << dec << endl;
          }
#endif
          values[arrIdx] += static_cast<short>(val1);	// SPR 150540
        }
  }
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "  values=";
    std::copy(values.begin(), values.end(), std::ostream_iterator<int>(cout, " "));
    cout << endl;
  }
#endif
}

void CSCVIS16CardImp::setMeasTriggerLine(csc::SignalID sigGroupID, CSCVIS16TriggerLine trigger)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setMeasTriggerLine slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", trigger=" << trigger << endl;
  }
#endif
   setTriggerLine(sigGroupID, MeasBase, trigger);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::setMeasTriggerLineChannel(csc::UINT32 channel, CSCVIS16TriggerLine trigger)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setMeasTriggerLineChannel channel=" << channel;
    cout << ", trigger=" << trigger << endl;
  }
#endif
    setTriggerLineChannel(channel, MeasBase, trigger);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getMeasTriggerLine(csc::UINT32 channel, CSCVIS16TriggerLine &trigger)
{
   getTriggerLine(channel, MeasBase, trigger);
}


void CSCVIS16CardImp::resetDigitizer(csc::SignalID sigGroupID)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::resetDigitizer slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   setChannelReg(ResetSampleAddrReg, 0x00ff);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::setContinuousMeasMode(csc::SignalID sigGroupID, bool enable)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setContinuousMeasMode slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID << ", enable=" << enable << endl;
  }
#endif
    if(setActiveGroup(sigGroupID) == false) return;
    setChannelReg(DigitizerStatusReg, enable?0x00:0x08);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getContinuousMeasMode(csc::UINT32 channel, bool& enabled)
{
      csc::UINT32 rc = firstRawChannel(channel);
      csc::UINT32 regValue;
      readReg(ChannelBaseAddr[rc] + DigitizerStatusReg, regValue);
      enabled = !(regValue & 0x08);
}

void CSCVIS16CardImp::getSampleDataCount(csc::UINT32 channel, csc::UINT32 &count)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1)
    cout << "CSCVIS16CardImp::getSampleDataCount slot=" << m_uiSlot << ", channel=" << channel << endl;
#endif
  // reading back meas count is not supported with firmware versions < 4
    csc::UINT32 rc = firstRawChannel(channel);
    count = 0;
    readReg(ChannelBaseAddr[rc] + ActSamplesReg, count);
    csc::UINT32 const sampleMemSize = m_channels[rc]->getSampleMemSize();
    if (count > sampleMemSize)
      count = sampleMemSize;
#ifdef VISDEBUG
  if (m_debugLevel > 1)
    cout << "  count=" << count << endl;
#endif
}

void CSCVIS16CardImp::setGenerator(csc::SignalID sigGroupID, CSCVIS16GateState mode)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setGenerator slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", mode=" << mode << endl;
  }
#endif
   setGate(sigGroupID, GenBase, mode);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

void CSCVIS16CardImp::getGenerator(csc::UINT32 channel, CSCVIS16GateState &mode)
{
   getGate(channel, GenBase, mode);
}

void CSCVIS16CardImp::setGeneratorTrigger(csc::SignalID sigGroupID, CSCVIS16TriggerLine trigger)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setGeneratorTrigger slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", trigger=" << trigger << endl;
  }
#endif
   setTriggerLine(sigGroupID, GenBase, trigger);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

void CSCVIS16CardImp::setGeneratorTriggerChannel(csc::UINT32 channel, CSCVIS16TriggerLine trigger)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setGeneratorTriggerChannel channel=" << channel;
    cout << ", trigger=" << trigger << endl;
  }
#endif
    setTriggerLineChannel(channel, GenBase, trigger);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getGeneratorTrigger(csc::UINT32 channel, CSCVIS16TriggerLine &trigger)
{
   getTriggerLine(channel, GenBase, trigger);
}


void CSCVIS16CardImp::setGeneratorTimer(csc::SignalID sigGroupID,  csc::UINT32 delay, csc::UINT32 duration, vis16::CSCVIS16TriggerSource source)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setGeneratorTimer slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", delay=" << delay << ", duration=" << duration;
    cout << ", source" << source << endl;
  }
#endif
   setGateTimer(sigGroupID, GenBase, delay, duration, source);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getGeneratorTimer(csc::UINT32 channel,  csc::UINT32 &delay, csc::UINT32 &duration, vis16::CSCVIS16TriggerSource &source)
{
   getGateTimer(channel, GenBase, delay, duration, source);
}



void CSCVIS16CardImp::setGeneratorStepTrigger(csc::SignalID sigGroupID, CSCVIS16TriggerLine trigger)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setGeneratorStepTrigger slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID << ", trigger=" << trigger << endl;
  }
#endif
    setTriggerLine(sigGroupID, GenClkBase, trigger);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

void CSCVIS16CardImp::setGeneratorStepTriggerChannel(csc::UINT32 channel, CSCVIS16TriggerLine trigger)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setGeneratorStepTriggerChannel channel=" << channel;
    cout << ", trigger=" << trigger << endl;
  }
#endif
    setTriggerLineChannel(channel, GenClkBase, trigger);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getGeneratorStepTrigger(csc::UINT32 channel, CSCVIS16TriggerLine& trigger)
{
    getTriggerLine(channel, GenClkBase, trigger);
}


   

void CSCVIS16CardImp::setModulationMode(csc::SignalID sigGroupID, CSCModulationMode mode)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setModulationMode slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", mode=" << mode << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   csc::UINT32 regVal;
   switch(mode){
      case MODULATION_VOLTAGE:
         regVal = 0x01;
      break;
      case MODULATION_CURRENT:
         regVal = 0x02;
      break;
      default: {
         regVal = 0x01;
      }
   }
   setChannelReg(GenModulationModeReg, regVal);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getModulationMode(csc::UINT32 channel, CSCModulationMode &mode)
{
   csc::UINT32 regVal;
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + GenModulationModeReg, regVal);

   switch(regVal){
      case 1:
         mode = MODULATION_VOLTAGE;
         break;
      case 2:
         mode = MODULATION_CURRENT;
         break;
      default: {
         mode = MODULATION_VOLTAGE;
      }
   }
}


void CSCVIS16CardImp::setGeneratorMode(csc::SignalID sigGroupID, CSCVIS16Waveforms waveform, bool extStep, bool extDir, bool forward)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setGeneratorMode slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", waveform=" << waveform << ", stepMode=" << extStep << ", extDir=" << extDir <<", forward=" << forward << endl;
  }
#endif
      if(setActiveGroup(sigGroupID) == false) return;
      csc::UINT32 regVal;
      if(waveform == Ramp){
         regVal = 0x0000;
      } else if (waveform == Sine) {
         regVal = 0x0020;
      } else {
         regVal = 0x0060;
      }
      regVal += extStep ? 0x0010:0;
      regVal += extDir ? 0x0001:0;
      regVal += forward ? 0x0002:0;
      setChannelReg(GenModeReg, regVal, 0.0, 0x0073);
      
      if(extStep) {
         // this should be the default so it should not be necessary
         // but the default did not work
         setGate(sigGroupID, GenClkBase, Timer);
         setGateTimer(sigGroupID, GenClkBase, 0, 1, T_Rising);
      } else {
         setGate(sigGroupID, GenClkBase, Off);
         setGateTimer(sigGroupID, GenClkBase, 0, 1, T_Soft);
      }
      
      if(waveform == Sine) {
         setChannelReg(GenStartValueReg, 0x0000);
         setChannelReg(GenInitialPosReg, 0x0000);
         setChannelReg(GenStopValueReg, 0x03ff);
      }
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getGeneratorStepMode(csc::UINT32 channel,  bool& use)
{
      csc::UINT32 regVal;
      csc::UINT32 rc = firstRawChannel(channel);
      readReg(ChannelBaseAddr[rc] + GenModeReg, regVal);
      use = regVal & 0x0020;
}


void CSCVIS16CardImp::getDirectionForward(csc::UINT32 channel, bool& fw)
{
      csc::UINT32 regVal;
      csc::UINT32 rc = firstRawChannel(channel);
      readReg(ChannelBaseAddr[rc] + GenModeReg, regVal);
      fw = regVal & 0x0002;
}



void CSCVIS16CardImp::getWaveformName(csc::UINT32 channel, string& name)
{
      csc::UINT32 rc = firstRawChannel(channel);
      name = m_channels[rc]->getWaveform();
}


void CSCVIS16CardImp::setFrequency(csc::SignalID sigGroupID, csc::UINT32 frequ)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setFrequency slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", frequency=" << frequ << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   setChannelReg(GenFreqLowReg,  frequ & 0x0000ffff);
   setChannelReg(GenFreqHighReg, frequ >> 16);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getFrequency(csc::UINT32 channel, csc::UINT32 &frequ)
{
   csc::UINT32 regVal;
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + GenFreqLowReg, regVal);
   frequ = regVal;
   readReg(ChannelBaseAddr[rc] + GenFreqHighReg, regVal);
   frequ += regVal << 16;
}


void CSCVIS16CardImp::setIncrement(csc::SignalID sigGroupID, csc::UINT32 increment)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setIncrement slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID << ", increment=" << increment << endl;
  }
#endif
    if(setActiveGroup(sigGroupID) == false) return;
    setChannelReg(GenInclrementReg,  increment|(increment << 8));
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getIncrement(csc::UINT32 channel, csc::UINT32 &increment)
{
      csc::UINT32 rc = firstRawChannel(channel);
      readReg(ChannelBaseAddr[rc] + GenInclrementReg, increment);
}


void CSCVIS16CardImp::setInitialValue(csc::SignalID sigGroupID, csc::UINT32 phase)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setInitialValue aka PhaseOffset slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", phase=" << phase << endl;
  }
#endif
    if(setActiveGroup(sigGroupID) == false) return;
    setChannelReg(GenInitialPosReg,  phase);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getInitialValue(csc::UINT32 channel, csc::UINT32 &phase)
{
      csc::UINT32 rc = firstRawChannel(channel);
      readReg(ChannelBaseAddr[rc] + GenInitialPosReg, phase);
}


void CSCVIS16CardImp::setAmplitude(csc::SignalID sigGroupID, csc::UINT32 amplitude)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setAmplitude slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", amplitude=" << amplitude << endl;
  }
#endif
    if(setActiveGroup(sigGroupID) == false) return;
    setChannelReg(GenAmplitudeReg,  amplitude);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getAmplitude(csc::UINT32 channel, csc::UINT32 &amplitude)
{
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + GenAmplitudeReg, amplitude);
}


void CSCVIS16CardImp::setStartValue(csc::SignalID sigGroupID, csc::UINT32 value)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setStartValue slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", value=" << value << endl;
  }
#endif
    if(setActiveGroup(sigGroupID) == false) return;
    setChannelReg(GenStartValueReg,  value);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getStartValue(csc::UINT32 channel, csc::UINT32 &value)
{
      csc::UINT32 rc = firstRawChannel(channel);
      readReg(ChannelBaseAddr[rc] + GenStartValueReg, value);
}


void CSCVIS16CardImp::setStopValue(csc::SignalID sigGroupID, csc::UINT32 value)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setStopValue slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", value=" << value << endl;
  }
#endif
    if(setActiveGroup(sigGroupID) == false) return;
    setChannelReg(GenStopValueReg,  value);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getStopValue(csc::UINT32 channel, csc::UINT32 &value)
{
      csc::UINT32 rc = firstRawChannel(channel);
      readReg(ChannelBaseAddr[rc] + GenStopValueReg, value);
}

void CSCVIS16CardImp::setLoopCount(csc::SignalID sigGroupID, csc::UINT32 count)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setLoopCount slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", count=" << count << endl;
  }
#endif
      if(setActiveGroup(sigGroupID) == false) return;
      if(count > 1) {
         setChannelReg(GenModeReg, 0x0008, 0.0, 0x0008);
         count -= 2;
         csc::UINT32 regVal1 = count & 0x0000ffff;
         csc::UINT32 regVal2 =(count >> 16) & 0x0000ffff;
         setChannelReg(GenLoopCntLowReg,  regVal1);
         setChannelReg(GenLoopCntHighReg, regVal2);
      } else {
         setChannelReg(GenModeReg, 0x0000, 0.0, 0x0008);
      }
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getLoopCount(csc::UINT32 channel, csc::UINT32 &count)
{
      csc::UINT32 rc = firstRawChannel(channel);
      csc::UINT32 regVal;
      readReg(ChannelBaseAddr[rc] + GenModeReg, regVal);
      if(regVal & 0x0008) {
         count = 0;
      } else {
         csc::UINT32 regVal1;
         csc::UINT32 regVal2;
         readReg(ChannelBaseAddr[rc] + GenLoopCntLowReg, regVal1);
         readReg(ChannelBaseAddr[rc] + GenLoopCntHighReg, regVal2);
         count = (regVal1 & 0x0000ffff) + (regVal2 << 16) + 2;
      }
}


/**
\brief Download waveform data to memory


*****************************************************************************/
void CSCVIS16CardImp::loadWaveform(csc::SignalID sigGroupID, csc::UINT32 offset, const vector<csc::UINT32>& waveData)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::loadWaveform slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID << ", offset=" << offset
         << ", waveData(size)=" << waveData.size() << std::hex;
    for (unsigned int idx = 0, len = waveData.size(); idx < len; ++idx)
      cout << "\n0x" << waveData[idx];
    cout << std::dec << endl;
  }
#endif
      if(setActiveGroup(sigGroupID) == false) return;
      vector<csc::UINT32>::const_iterator it;
      csc::UINT32 regValLow;
      //csc::UINT32 regValHigh;
      
      // set memory configuration data
      FOR_EACH_CHANNEL {
        if ((offset + waveData.size()) > m_channels[ch]->getWaveMemSize()) {
          CSCErrorValueOutOfRangeException exc("VIS16Type::downloadWaveform() - insufficiant wave memory");
          exc.setFormattedMessage(exc.getFormat(), "Offset + wave length exeeds memory", "Memory Range", 0,  m_channels[ch]->getWaveMemSize(), offset + waveData.size());
          THROW_FORMAT(exc);
        }
        writeReg(ChannelBaseAddr[ch] + RamAddrReg, 0x4000 + m_channels[ch]->getWaveMemBase() + offset); // address xxx, Generator RAM, count up
      }
      
      for(it = waveData.begin();it != waveData.end();++it) {
         regValLow = (*it) & 0x0000ffff;
         //regValHigh = ((*it) >> 16);
         //setChannelReg(RamDataHighReg,  regValHigh);
         setChannelReg(RamDataReg,  regValLow);
      }
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



void CSCVIS16CardImp::setVOH(csc::SignalID sigGroupID, csc::UINT32 voh)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setVOH slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", voh=" << voh << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   setChannelReg(CompV1DACReg, voh);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getVOH (csc::UINT32 channel, csc::UINT32 &voh)
{
   csc::UINT32 rc = firstRawChannel(channel);
   csc::UINT32 regVal;
   readReg(ChannelBaseAddr[rc] + CompV1DACReg, regVal);
   voh = regVal;
}


void CSCVIS16CardImp::setVOL(csc::SignalID sigGroupID, csc::UINT32 vol)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setVOL slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", vol=" << vol << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   setChannelReg(CompV2DACReg, vol);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getVOL (csc::UINT32 channel, csc::UINT32 &vol)
{
   csc::UINT32 rc = firstRawChannel(channel);
   csc::UINT32 regVal;
   readReg(ChannelBaseAddr[rc] + CompV2DACReg, regVal);
   vol = regVal;
}


void CSCVIS16CardImp::setIOH(csc::SignalID sigGroupID, csc::UINT32 ioh)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setIOH slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", ioh=" << ioh << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   setChannelReg(CompI1DACReg, ioh);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getIOH (csc::UINT32 channel, csc::UINT32 &ioh)
{
   csc::UINT32 rc = firstRawChannel(channel);
   csc::UINT32 regVal;
   readReg(ChannelBaseAddr[rc] + CompI1DACReg, regVal);
   ioh = regVal;
}


void CSCVIS16CardImp::setIOL(csc::SignalID sigGroupID, csc::UINT32 iol)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setIOL slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", iol=" << iol << endl;
  }
#endif
   if(setActiveGroup(sigGroupID) == false) return;
   setChannelReg(CompI2DACReg, iol);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getIOL (csc::UINT32 channel, csc::UINT32 &iol)
{
   csc::UINT32 rc = firstRawChannel(channel);
   csc::UINT32 regVal;
   readReg(ChannelBaseAddr[rc] + CompI2DACReg, regVal);
   iol = regVal;
}


void CSCVIS16CardImp::getCompState(csc::UINT32 channel, csc::UINT32& compStateMask)
{
   csc::UINT32 rc = firstRawChannel(channel);
   csc::UINT32 regVal;
   readReg(ChannelBaseAddr[rc] + CompReadReg, regVal);
   compStateMask = regVal;
}


// Temperature Sensors


   // Memory Configuration
/**
\brief Set the use of all 8 memory blocks.
\param config New memory configuration mask.

There are 8 memory blocks available. Each of them can be used as wave memory,
sample memory, measure memory or tmu memory.
Each block is represente by 2 bit in the \bconfig parameter passed to this function.
\arg bit 0,1   = block 0
\arg bit 2,3   = block 1
\arg bit 4,5   = block 2
\arg bit 6,7   = block 3
\arg bit 8,9   = block 4
\arg bit 10,11 = block 5
\arg bit 12,13 = block 6
\arg bit 14,15 = block 7
The meaning of these bits is as follows:
\arg 00   Sample Memory
\arg 01   Measure Memory
\arg 10   Generator Memory
\arg 11   TMU Memory

This function assumes that the blocks for one memory type are continous and 
that measure memory is on the beginning and sample memory at the end of the 
configuration.
***************************************************************************/
void CSCVIS16CardImp::setMemoryConfiguration(csc::SignalID sigGroupID, csc::UINT32 config)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setMemoryConfiguration slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", config=" << config << endl;
  }
#endif
   // now calculate memory sizes and addresses
   unsigned int measureMemBase = 0;
   unsigned int measureMemSize = 0;
   unsigned int waveMemBase = 0;
   unsigned int waveMemSize = 0;
   unsigned int tmuMemBase = 0;
   unsigned int tmuMemSize = 0;
   unsigned int sampleMemBase = 0;
   unsigned int sampleMemSize = 0;
    if(setActiveGroup(sigGroupID) == false) return;
    setChannelReg(RamConfigurationReg, config);
    memConfRegToVal(config,
                    measureMemBase, measureMemSize, waveMemBase, waveMemSize,
                    tmuMemBase, tmuMemSize, sampleMemBase, sampleMemSize);

    // set memory configuration data
    FOR_EACH_CHANNEL
      m_channels[ch]->setMemConfig(measureMemBase, measureMemSize,
                                   waveMemBase, waveMemSize,
                                   tmuMemBase, tmuMemSize,
                                   sampleMemBase, sampleMemSize);

    // write memory configuration to registers (base addresses ...)
    setChannelReg(RamGenAddrOffsReg, waveMemBase);
    setChannelReg(RamTMUAddrOffsReg, tmuMemBase);
#ifdef VISDEBUG
  if (m_debugLevel > 1)
    cout << "  Memory Configuration:"
         << "\n    Wave Mem Base    = " << std::setw(4) << waveMemBase    << "   Wave Mem Size    = " << std::setw(4) << waveMemSize
         << "\n    TMU Mem Base     = " << std::setw(4) << tmuMemBase     << "   TMU Mem Size     = " << std::setw(4) << tmuMemSize
         << "\n    Sample Mem Base  = " << std::setw(4) << sampleMemBase  << "   Sample Mem Size  = " << std::setw(4) << sampleMemSize
         << "\n    Measure Mem Base = " << std::setw(4) << measureMemBase << "   Measure Mem Size = " << std::setw(4) << measureMemSize
         << "\n------------------------------------------------------------"<< endl;
#endif
}

/** 
\brief Read back memory configureation.

Read back the memory configuration register.
*****************************************************************************/
void CSCVIS16CardImp::getMemoryConfiguration(csc::UINT32 channel, csc::UINT32& config, bool& isValid)
{
      csc::UINT32 rc = firstRawChannel(channel);
      csc::UINT32 regVal;
      readReg(ChannelBaseAddr[rc] + RamConfigurationReg, regVal);
      config = regVal;
      isValid = true;
}


   


/**
\brief Enable/disable drivers of trigger output lines
\param[in] mask The mask for the output drivers, bit0=Trig_Out0-bit7=Tig_Out7.

Default is  all drivers off.
****************************************************************************/
void CSCVIS16CardImp::setTriggerOutDrivers(csc::UINT32 mask)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setTriggerOutDrivers slot=" << m_uiSlot;
    cout << ", mask=" << mask << endl;
  }
#endif
      if(!PhxUtils::isPhoenixSystem())
          writeReg(ExtTriggerEnableReg, 0x00ffff + ((mask << 16) & 0xff0000)); // tri-state required only on DMD tester
      else 
          writeReg(ExtTriggerEnableReg, 0xffffff); // On Phoenix need to enable trigger input / output but never Tristate.
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}





/**
\brief Set source or state of a trigger out line.

\param extOutLine Must be one of Trig_Out0..Trig_Out7 from CSCVIS16ExtTriggerLine.
\param internalLine Must be one of Trg0..Trg15 (internal trigger lines) or 
                    TS_0,TS_1 (fixed level 0 or 1).

Set the source for one of the 8 trigger output lines of a board. This can be either
on of the 16 internal trigger line or a fixed level (0 or 1).
There are 8 trigger output lines Trig_Out0..Trig_Out7 and 16 internal trigger
linse Trg0..Trg15 available per board.                    
Default connections are:
\arg Trig_Out0 -> Trg8
\arg Trig_Out1 -> Trg9
\arg Trig_Out2 -> Trg10
\arg Trig_Out3 -> Trg11
\arg Trig_Out4 -> Trg12
\arg Trig_Out5 -> Trg13
\arg Trig_Out6 -> Trg14
\arg Trig_Out7 -> Trg15
*****************************************************************************/
void CSCVIS16CardImp::setTriggerOut(int extOutLine, int internalLine)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setTriggerOut slot=" << m_uiSlot;
    cout << ", extOutLine=" << extOutLine << ", internalLine" << internalLine << endl;
  }
#endif
   csc::UINT32 extOffset = extOutLine - Trig_Out0;
   csc::UINT32 intLineVal = 0;
   if(internalLine == TS_0) {
      intLineVal = 0x20;
   } else if(internalLine == TS_1) {
      intLineVal = 0x30;
   } else {
      intLineVal = internalLine - Trg0;
   }
      writeReg(LSTriggerOutMuxBaseReg + (4* extOffset), intLineVal);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


/**
\brief Set the trigger source for an internal trigger line.
\param internalLine Must be one of Trg0..Trg15 (internal trigger lines).
\param source Can be an external trigger line (Trig_In0..Trig_In7) or the output
              of an comparator of a channel (CompI1Trg..CompHysVTrg). 
              In this case the channel parameter specifies the related channel.
              Also possible are fixed levels TS_0 and TS_1.
\param channel The channel used as trigger source. Only used if source is a
               comparator output.
               
Default connections are:
\arg Trig_In0 -> Trg0, Trg8
\arg Trig_In1 -> Trg1, Trg9
\arg Trig_In2 -> Trg2, Trg10
\arg Trig_In3 -> Trg3, Trg11
\arg Trig_In4 -> Trg4, Trg12
\arg Trig_In5 -> Trg5, Trg13
\arg Trig_In6 -> Trg6, Trg14
\arg Trig_In7 -> Trg7, Trg15
The internal trigger lines Trg8-Trg15 are also connected to the trigger
output lines Trig_Out0 this means that Trig_In0 is connected to Trig_Out0 ...\n
As long as the output drivers are not enabled, this causes no trouble.
****************************************************************************/
void CSCVIS16CardImp::setTriggerSource(int internalLine, int source, csc::UINT32 channel)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setTriggerSource slot=" << m_uiSlot;
    cout << ", internalLine=" << internalLine << ", source=" << source << ", channel=" << channel << endl;
  }
#endif
      csc::UINT32 regVal = 0;
      if((source >= Trig_In0) && (source <= Trig_In7)) {
         regVal = 0x04;
         csc::UINT32 extOffset = source - Trig_In0;
         writeReg(LSTriggerInMuxBaseReg + (4* (internalLine-Trg0)), extOffset);
      } else if((source == TS_0) || (source == TS_1)) {
         regVal = 0x04;
         writeReg(LSTriggerInMuxBaseReg + (4* (internalLine-Trg0)), (source==TS_0)?0x020:0x030);
      } else { // compXXTrg is used
         csc::UINT32 chOffset = (channel & 0x003) << 3;
         csc::UINT32 fpgaNum = (channel & 0x0c) >> 2;
         regVal = chOffset + fpgaNum;
         // now the connection in the channel fpga must be made
         csc::UINT32 muxRegVal = 0;
         switch (source) {
            case CompI1Trg:
               muxRegVal = 2;
               break; 
            case CompI2Trg:
               muxRegVal = 3;
               break; 
            case CompV1Trg:
               muxRegVal = 0;
               break; 
            case CompV2Trg:
               muxRegVal = 1;
               break;  
            case CompHysITrg:
               muxRegVal = 5;
               break; 
            case CompHysVTrg:
               muxRegVal = 4;
               break;
            case Sync100kHz:
               muxRegVal = 6;
               break;
            case Sync100Hz:
               muxRegVal = 7;
               break;
            default: {
               muxRegVal = 0;
            }
         }
         csc::UINT32 muxReg = min<int>(Trg15, internalLine) -  Trg0;
         writeReg(ChannelBaseAddr[channel] + TriggerMuxBaseReg + (4* muxReg), muxRegVal);
      }
      writeReg(LSTriggerDirBaseReg + (4* (internalLine-Trg0)), regVal);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

                                     
   // Kelvin Test Functions
void CSCVIS16CardImp::setKelvinLink(csc::SignalID sigGroupID, bool link)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setKelvinLink slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", link=" << link << endl;
  }
#endif
      if(setActiveGroup(sigGroupID) == false) return;
      setChannelReg(KelvinSwitchReg, link?0x0001:0x0000);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::latchKelvinStatus(csc::SignalID sigGroupID)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::latchKelvinStatus slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID << endl;
  }
#endif
      if(setActiveGroup(sigGroupID) == false) return;
      // write access to the kelvin latch register stores the actual values of the
      // KelvinReadReg in the KelvinLatchReg
      setChannelReg(KelvinLatchReg, 0xffff);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::getKelvin(csc::UINT32 channel, CSC::DMD::CSCKelvinResult& res)
{
      csc::UINT32 rc = firstRawChannel(channel);
      csc::UINT32 regVal;
      readReg(ChannelBaseAddr[rc] + KelvinLatchReg, regVal);
      switch(regVal) {
         case 1:
            res = KELVIN_FAILED_HIGH;
            break;
         case 2:
            res = KELVIN_FAILED_LOW;
            break;
         case 3:
            res = KELVIN_FAILED;
            break;
         default: {res = KELVIN_PASSED;}
      }
}

//##ModelId=411BF28C032F
bool CSCVIS16CardImp::setActiveGroup(csc::SignalID sigGroupID, int cmdType)
{
  // Check for enabled sites
  bool hasEnabledSites = m_dmdBus.getRsrcId().getMask().hasIntersect(Core::HWContext::getSiteRsrcs());

  // only recalculate if a new sigGroupID is selected
  if (sigGroupID != m_signalID) {
    m_signalID = sigGroupID;
    csc::UINT32 grpIdx = sigGroupID & 0x0000ffffU;
    m_channelMask = m_siteMask & m_groupTable[grpIdx];

    if(hasEnabledSites)
        writeReg(ChannelMaskReg, m_channelMask);

    // Convert logical channel mask to physical channel map
    m_channelMap = m_channelMask & 0x00ffff; // clear high bytes
    if (m_channelMask & 0xff0000) { // there are gang channels
      for (unsigned int ch = 16; ch < 24; ++ch)
        if (m_channelMask & (0x00000001U << ch))
          m_channelMap |= ChannelMap[ch];
    }
  }
  return hasEnabledSites;
}

/**
\brief Write to registers for all active channels.

\param address  Address relative to channel base address

\param data     Data to be written

\param time     Time to wait after write operation. This parameter is optional,
                if not set 0 is used.

\param mask     Bitmask that specifies part of a register to be written. This 
                parameter is optional, if not set, 0 is used.

Writes to the spaecified register for all active channels, the address is added
to the channels base address for each channel.
Shadow register values are set if mask != 0, which means that the given data
must be merged with the existing register state.
Shadow register is also written if one exists but mask == 0.

\note  There is no checking if a shadow register is available, when a mask is
used (mask != 0). In this case shadow register 0 is used so if you forgot to
add registers that are programmed with mask parameter, they will all use shadow
register 0.
******************************************************************************/
//##ModelId=411BF28C03B1
void CSCVIS16CardImp::setChannelReg(csc::UINT32 address,  csc::UINT32 data,  double time,
                                    csc::UINT32 mask)
{
  if (mask) { // requires shadow reg
    FOR_EACH_CHANNEL {
      csc::UINT32 oldData;
      m_hardwareChannels[ch]->getReg(address, oldData);
      if (oldData != data) {
        data = mergeReg(oldData, data, mask);
        m_hardwareChannels[ch]->setReg(address, data);
        writeReg(ChannelBaseAddr[ch] + address, data, time);
      }
    }
  }
  else if (CSCVIS16HWChannelData::needsShadowReg(address)) {
    if (m_testerMode != csc::keOnline) {
      FOR_EACH_CHANNEL {
        m_hardwareChannels[ch]->setReg(address, data);
        writeReg(ChannelBaseAddr[ch] + address, data, time);
      }
    }
    else {
      FOR_EACH_CHANNEL
        m_hardwareChannels[ch]->setReg(address, data);
      // Do not write common channel register if no channel is active 
      if (m_channelMap)
        writeReg(CommonChannel + address, data, time);
    }
  }
  else if (m_testerMode != csc::keOnline) {
    FOR_EACH_CHANNEL
      writeReg(ChannelBaseAddr[ch] + address, data, time);
  }
  else if (m_channelMap)
    writeReg(CommonChannel + address, data, time);
}

//##ModelId=41DDCAAA004C
void CSCVIS16CardImp::resetCalValues()
{
   writeReg(ResetReg, 0x0040, 10e-6);
   csc::UINT32 regValue;
   int count = 0;
   if(m_testerMode == csc::keOnline) {
       readReg(ResetReg, regValue);
       while(regValue != 0x0080) {
          // wait up to 200ms for cal value refresh to complete.
          if(count > 200) {
             if(regValue & 0x05) {
                CSCErrorServicesHardwareIOException e("VIS16Type::resetCalValues() - Temperature Overflow!. Emergency shutdown detected!");
                e.setFormattedMessage(e.getFormat(), "Onboard power supplies are shut down, system must be powered off and on to become operational again!" );
                THROW_FORMAT(e);
             } else {
                CSCErrorServicesHardwareIOException e("VIS16Type::resetCalValues() - hardware not responding");
             e.setFormattedMessage(e.getFormat(), "reading cal values from eeprom not complete after 200ms." );
             THROW_FORMAT(e);
          }
          }
          count++;
          // wait for 1 ms, then try again
          CSCUtilImpl::DMD_wait(1e-3);
          readReg(ResetReg, regValue);
       }
   }
}

/**
\brief Load cal values from eeprom into shadow registers.

\param mask This is a bit mask for the channels to be used.
            bit0 = Channel0 ...

This loads cal data for the selected channels into the software
shadow calibration registers.
This does NOT reset the calibration registers to the values of the eeprom,
but only the software copies of the registers.
Since the calibration registers are read only and are initialized automatically
on power up, this function is the only way to set the shadow registers to the
eeprom values.
\attention This function overwrites all shadow register values that were already change
by function writeCalReg().
****************************************************************************/
//##ModelId=41DDCAAA004D
bool CSCVIS16CardImp::loadCalValues(csc::UINT32 mask)
{
	csc::UINT32 address;
	csc::UINT16* data;
	csc::UINT16	sum1 = 0;
	csc::UINT16	sum2 = 0;
	unsigned char *	p;
	bool			ret = true;

	// Calculate the checksum of the cal data in EEPROM
	for(int ch = 0;ch < 16;ch++)
	{
		csc::UINT16 array[128];

		address = ch * 128;
		eepromRead(address, array, 128);

		p = (unsigned char *)array;
		for (int n = 0; n < 256; n++)
		{
			sum1 = (sum1 + (csc::UINT16)(*p)) % 255;
			sum2 = (sum2 + sum1) % 255;
			p++;
		}
	}

	// Read checksum that is saved in EEPROM
	data = m_eepromData;
	eepromRead(0x800, data, EepromDataEnd);

	// Compare the calculated checksum and the checksum saved in EEPROM.
	// If the checksums are match, the cal data in the EEPROM is not touched
	// accidently.
	if ((data[CalR9] != sum2) || (data[CalR10] != sum1))
	{
		ret = false;
	}

	for(int ch = 0;ch < 16;ch++)
	{
		address = ch * 128;
		data = m_hardwareChannels[ch]->calValues();
		if(mask & (0x0001 << ch)) {
			eepromRead(address, data, 128);
		}
	}
	if(mask & 0xffff0000U)
	{
		data = m_eepromData;
		eepromRead(0x800, data, EepromDataEnd);
	}

	return(ret);
}


// Calculate EEPROM checksum, but do not load cal values into hardware, nor
// into shadow memory.
bool CSCVIS16CardImp::verifyCalChecksum(csc::UINT32 mask)
{
  csc::UINT32 address;
  csc::UINT16* data;
  csc::UINT16 sum1 = 0;
  csc::UINT16 sum2 = 0;
  unsigned char * p;
  bool ret = true;

  // Calculate the checksum of the cal data in EEPROM
  for(int ch = 0;ch < 16;ch++)
  {
    csc::UINT16 array[128];

    address = ch * 128;
    eepromRead(address, array, 128);

    p = (unsigned char *)array;
    for (int n = 0; n < 256; n++)
    {
      sum1 = (sum1 + (csc::UINT16)(*p)) % 255;
      sum2 = (sum2 + sum1) % 255;
      p++;
    }
  }

  // Read checksum that is saved in EEPROM
  data = m_eepromData;
  csc::UINT16 data2[128*2];
  memset(data2, 0, sizeof(data2));
  //eepromRead(0x800, data, EepromDataEnd);
  eepromRead(0x800 , data2, 128 );

  // Compare the calculated checksum and the checksum saved in EEPROM.
  // If the checksums match, the cal data in the EEPROM are correct.
  if ((data[CalR9] != sum2) || (data[CalR10] != sum1)) {
    ret = false;
#if defined(DEBUG_BUILD)
    cout << "EEPROM checksum failure R9  / R10: "
      << "saved = 0x" << hex << setfill('0') << setw(4) << data[CalR9] << " 0x" << setw(4) << data[CalR10]
      << ", calculated = 0x" << setw(4) << sum2 << " 0x" << setw(4) << sum1 << dec << setfill(' ') << endl;
#endif
  }
#if defined(DEBUG_BUILD)
  if ((data[CalR10] != sum1) || (data[CalR9] != sum2)) {
      readCalDataDebug();
  }
#endif

  return(ret);
}

/**
\brief Store cal values from shadow registers into eeprom.

\param mask This is a bit mask for the channels to be used.
            bit0 = Channel0 ...

This stores the calibration shadow registers for the selected channels in the
eeprom. Keep in mind that the shadow calibration registers must be filled with
loadCalValues() before they are changed with writeCalReg(), otherwise the data
may be partially uninitialized.
****************************************************************************/
//##ModelId=41DDCAAA007E
void CSCVIS16CardImp::storeCalValues(csc::UINT32 mask)
{
   csc::UINT32 address;
   csc::UINT16* data;
   csc::UINT16	sum1 = 0;
   csc::UINT16	sum2 = 0;
   unsigned char *	p;

   for(int ch = 0;ch < 16;ch++)
   {
      address = ch * 128;
      data = m_hardwareChannels[ch]->calValues();
	  p = (unsigned char *)data;
      
	  // Calculate the checksum of the cal data
	  for (int n = 0; n < 256; n++)
	  {
		 sum1 = (sum1 + (csc::UINT16)(*p)) % 255;
		 sum2 = (sum2 + sum1) % 255;
		 p++;
	  }

	  // Write cal data to EEPROM
      if(mask & (0x0001 << ch)) {
         eepromWrite(address, data, 128);
      }
   }

   // Put the checksums into EEPROM
   // ... only if all channels are selected.  That's ugly.
   if(mask & 0xffff0000U)
   {
      data = m_eepromData;
	  data[CalR9]  = sum2;
	  data[CalR10] = sum1;
      eepromWrite(0x800, data, EepromDataEnd);
   }
}

// The following two functions are used to dump CAL EEPROM contents - CWLEE
// Data buffer size = (128 * 16 + 16) * 2 bytes = 4128 bytes
void CSCVIS16CardImp::readCalData(csc::UINT16 *data)
{
   csc::UINT32 address;
   for(int ch = 0;ch < 16;ch++)
   {
      address = ch * 128;
      eepromRead(address, data, 128);
	  data += 128;
   }
   eepromRead(0x800, data, EepromDataEnd);
}


// Read the cal data from EEPROM, and print it out, but do not load the cal
// data structures.  For debug purposes.
// Data buffer size = (128 * 16 + 17) * 2 bytes = 4130 bytes
void CSCVIS16CardImp::readCalDataDebug()
{
   csc::UINT32 address;
   csc::UINT16 data[128];
   for(int ch = 0; ch < 16; ++ch)
   {
      address = ch * 128;
      eepromRead(address, data, 128);
      cout << "Read EEPROM data for chan:  " << setw(2) << ch << setfill('0') << hex << endl;
      for (unsigned i=0; i<128; ++i) {
         cout << " 0x" << std::setw(4) << data[i] ;
         if ((i+1) % 8 == 0)
            cout << endl;
      }
      cout << setfill(' ') << dec << endl;
   }

   csc::UINT16 data2[32 /*EepromDataEnd*/];
   eepromRead(0x800, data2, 32);
   cout << "Read  EEPROM data trailer     :  " << setfill('0') << hex << endl;
   for (unsigned i=0; i<32; ++i) {
      cout << " 0x" << std::setw(4) << data2[i] ;
   }
   cout << setfill(' ') << dec << endl;
}

void CSCVIS16CardImp::writeCalData(csc::UINT16 *data)
{
   csc::UINT32 address;
   for(int ch = 0;ch < 16;ch++)
   {
      address = ch * 128;
      eepromWrite(address, data, 128);
	  data += 128;
   }
   eepromWrite(0x800, data, EepromDataEnd);
}

/**
\brief Write a new value to a calibration register.

\param channel The channel to be changed.
\param offset  The Register Offset (the calibration register)
\param data    The new value (only the lower 10 bit are used)

This function also sets the hardware register and the shadow calibration register.
\note Changing the calibration register does not immediately change the related
DAC because the calibration value is only used when the DAC value is written.
For the change to take affect also the DAC value must be written by calling
setVForce() for setting the voltage DAC e.g.
\attention The shadow register values set with this function are overwritten by
loadCalValues() and the hardware register values are overwritten by resetCalValues().
*****************************************************************************/
//##ModelId=41DDCAAA0092
void CSCVIS16CardImp::writeCalReg(int channel, csc::UINT32 offset, csc::UINT32 data)
{
   if((channel >= 0) && (channel <= 15)){
      if((offset >= 0x800) && (offset < 0xa00)) {
         writeReg(ChannelBaseAddr[channel] + offset, data);
         m_hardwareChannels[channel]->setCalReg((offset-0x800)/4, (csc::UINT16)data);
      }
   }
}


/**
\brief Read calibration register value.

\param channel The channel to be accessed.
\param offset  The Register Offset (the calibration register)
\param data    Referece to variable where the read value is stored
               (only the lower 10 bit are used)

This function read the calibration value from the specified calibration
shadow register.
\attention The shadow register values  are overwritten by
loadCalValues() and the hardware register values are overwritten by resetCalValues().
*****************************************************************************/

//##ModelId=41DDCAAA00D9
void CSCVIS16CardImp::readCalReg(int channel, csc::UINT32 offset, csc::UINT32 &data)
{
   csc::UINT16 d = 0;
   if((channel >= 0) && (channel <= 15)){
      if((offset >= 0x800) && (offset < 0xa00)) {
         m_hardwareChannels[channel]->getCalReg((offset-0x800)/4, d);
         data = d;
      }
   }
}



void CSCVIS16CardImp::setResistorCalValue(vis16::CSCVIS16EepromData location, double value)
{
   switch (location) {
      case CalR1:
         m_eepromData[CalR1] = doubleToUINT16(value, 10.0, 0.02);
         break;
         
      case CalR2:
         m_eepromData[CalR2] = doubleToUINT16(value, 100.0, 0.02);
         break;
         
      case CalR3:
         m_eepromData[CalR3] = doubleToUINT16(value, 1000.0, 0.02);
         break;
         
      case CalR4:
         m_eepromData[CalR4] = doubleToUINT16(value, 10000.0, 0.02);
         break;
         
      case CalR6:
         m_eepromData[CalR6] = doubleToUINT16(value, 1000000.0, 0.02);
         break;
         
      case CalR7:
         m_eepromData[CalR7] = doubleToUINT16(value, 10000000.0, 0.02);
         break;
      default: {}
   }
}


void CSCVIS16CardImp::getResistorCalValue(vis16::CSCVIS16EepromData location, double &value)
{
   value = 0.0;
   switch (location) {
      case CalR1:
         value = UINT16ToDouble(m_eepromData[CalR1], 10.0, 0.02);
         break;
         
      case CalR2:
         value = UINT16ToDouble(m_eepromData[CalR2], 100.0, 0.02);
         break;
         
      case CalR3:
         value = UINT16ToDouble(m_eepromData[CalR3], 1000.0, 0.02);
         break;
         
      case CalR4:
         value = UINT16ToDouble(m_eepromData[CalR4], 10000.0, 0.02);
         break;
         
      case CalR6:
         value = UINT16ToDouble(m_eepromData[CalR6], 1000000.0, 0.02);
         break;
         
      case CalR7:
         value = UINT16ToDouble(m_eepromData[CalR7], 10000000.0, 0.02);
         break;
      default: {}
   }
}



//##ModelId=411BF28C034D
void CSCVIS16CardImp::readReg(csc::UINT32 address, csc::UINT32 &data, double time)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  data = reg.read(address);

  // defaultDelay is required because there are no FIFO in BI and PCI clock is faster than clock on VIS16 BI
  if (time < defaultDelay)
    time = defaultDelay;
  // The DMD_wait function must be called, though time is specified as 0.
  if (time >= 0.0)
    CSCUtilImpl::DMD_wait(time);

#ifdef VISDEBUG
  if (m_debugLevel > 2)
    cout << "  read(" << hex << address << dec << ", " << time << "s)" << ") = " << hex << data << dec << endl;
#endif
}

//##ModelId=411BF28C037F
void CSCVIS16CardImp::writeReg(csc::UINT32 address, csc::UINT32 data, double time)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus( m_dmdBus );
  reg.write(address, data);

  // defaultDelay is required because there are no FIFO in BI and PCI clock is faster than clock on VIS16 BI
  if (time < defaultDelay)
    time = defaultDelay;
  // The DMD_wait function must be called, though time is specified as 0.
  if (time >= 0.0)
    CSCUtilImpl::DMD_wait(time);
#ifdef VISDEBUG
  if (m_debugLevel > 2)
    cout << "  write(" << hex << address << ", " << data << dec << ", " << time << "s)" << endl;
#endif
}

void CSCVIS16CardImp::tmsSetMeasMode(csc::SignalID sigID, TMSMeasMode mode)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::tmsSetMeasMode slot=" << m_uiSlot << ", mode=" << mode << endl;
  }
#endif
    if(setActiveGroup(sigID) == false) return;
    setChannelReg(TmuSetupReg, (mode == FrequencyCounter) ? 0x0001 : 0x0100);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::tmsSetStartLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::tmsSetStartLine slot=" << m_uiSlot << ", line=" << line << endl;
  }
#endif
    if(setActiveGroup(sigID) == false) return;
    csc::UINT32 regValue = triggerLineToRegVal(line) | 0x8000;
    setChannelReg(TmuStartStopSelReg, regValue);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


void CSCVIS16CardImp::tmsSetStartLineChannel(csc::UINT32 channel, CSCVIS16TriggerLine line)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::tmsSetStartLineChannel channel=" << channel;
    cout << ", line=" << line << endl;
  }
#endif
    if((channel >= 0) && (channel <= 15)) {
       csc::UINT32 regValue = triggerLineToRegVal(line);
       regValue |= 0x8000;
       writeReg(ChannelBaseAddr[channel] + TmuStartStopSelReg, regValue);
    }
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


vis16::CSCVIS16TriggerLine CSCVIS16CardImp::tmsGetStartLine(csc::UINT32 channel)
{
	CSCVIS16TriggerLine trigger(TrgNone);
    csc::UINT32 rc = firstRawChannel(channel);
    csc::UINT32 regValue;
    readReg(ChannelBaseAddr[rc] + TmuStartStopSelReg, regValue);
    trigger = regValueToTriggerLine(regValue);
  return trigger;
}



void CSCVIS16CardImp::tmsSetStopLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::tmsSetStopLine slot=" << m_uiSlot << ", line=" << line << endl;
  }
#endif
    if(setActiveGroup(sigID) == false) return;
    csc::UINT32 regValue = (triggerLineToRegVal(line) << 8) | 0x0080;
    setChannelReg(TmuStartStopSelReg, regValue);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

void CSCVIS16CardImp::tmsSetStopLineChannel(csc::UINT32 channel, CSCVIS16TriggerLine line)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::tmsSetStopLineChannel channel=" << channel;
    cout << ", line=" << line << endl;
  }
#endif
    if((channel >= 0) && (channel <= 15)) {
       csc::UINT32 regValue = triggerLineToRegVal(line);
       regValue <<= 8;
       regValue |= 0x0080;
       writeReg(ChannelBaseAddr[channel] + TmuStartStopSelReg, regValue);
    }
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

vis16::CSCVIS16TriggerLine CSCVIS16CardImp::tmsGetStopLine(csc::UINT32 channel)
{
	CSCVIS16TriggerLine trigger(TrgNone);
    csc::UINT32 rc = firstRawChannel(channel);
    csc::UINT32 regValue;
    readReg(ChannelBaseAddr[rc] + TmuStartStopSelReg, regValue);
    regValue >>= 8;
    trigger = regValueToTriggerLine(regValue);
  return trigger;
}



unsigned int CSCVIS16CardImp::tmsFcGetStatus(csc::UINT32 channel)
{
  csc::UINT32 regValue = 0;
    csc::UINT32 rc = firstRawChannel(channel);
    readReg(ChannelBaseAddr[rc] + TmuStatusReg, regValue);
   return regValue;
}



csc::UINT32 CSCVIS16CardImp::tmsFcGetMeasData(csc::UINT32 channel)
{
  csc::UINT32 regValue1 = 0;
  csc::UINT32 regValue2 = 0;
  csc::UINT32 status    = 0;
  int			counter = 0;
    csc::UINT32 rc = firstRawChannel(channel);

	while (1)
	{
    	readReg(ChannelBaseAddr[rc] + TmuStatusReg, status);
		status &= 0x0300;
		if (status == 0x0300)
		{
			regValue1 = 0xFFFF;
			regValue2 = 0xFFFF;
			break;
		}
		else
		if (status == 0x0200)
		{
    		readReg(ChannelBaseAddr[rc] + TmuDataLowReg, regValue1);
    		readReg(ChannelBaseAddr[rc] + TmuDataHighReg, regValue2);
			break;
		}
		else
		{
			CSCUtilImpl::DMD_wait(10E-6);
			counter++;
			if (counter >= 4000)
			{
				regValue1 = 0xFFFF;
				regValue2 = 0x0FFF;
				break;
			}
		}
	}

  return regValue1 + (regValue2 << 16);
}


csc::UINT32 CSCVIS16CardImp::tmsIcGetMeasData(csc::UINT32 channel)
{
   return tmsFcGetMeasData(channel);
}



unsigned int CSCVIS16CardImp::tmsIcGetStatus(csc::UINT32 channel)
{
   return tmsFcGetStatus(channel);
}



void CSCVIS16CardImp::tmsIcSetStartSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity polarity)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::tmsIcSetStartSlope slot=" << m_uiSlot << ", polarity=" << polarity << endl;
  }
#endif
    if(setActiveGroup(sigID) == false) return;
    csc::UINT32 regValue = (polarity == POSITIVE) ? 0x0200 : 0x0002;
    setChannelReg(TmuSetupReg, regValue);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



void CSCVIS16CardImp::tmsIcSetStopSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity polarity)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::tmsIcSetStopSlope slot=" << m_uiSlot << ", polarity=" << polarity << endl;
  }
#endif
    if(setActiveGroup(sigID) == false) return;
    csc::UINT32 regValue = (polarity == POSITIVE) ? 0x0400 : 0x0004;
    setChannelReg(TmuSetupReg, regValue);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

CSC::DMD::CSCPolarity CSCVIS16CardImp::tmsIcGetStartSlope(csc::UINT32 channel)
{
  csc::UINT32 rc = firstRawChannel(channel);
  csc::UINT32 regValue;
  readReg(ChannelBaseAddr[rc] + TmuSetupReg, regValue);
  return (regValue & 0x0002) ? NEGATIVE : POSITIVE;
}

CSC::DMD::CSCPolarity CSCVIS16CardImp::tmsIcGetStopSlope(csc::UINT32 channel)
{
  csc::UINT32 rc = firstRawChannel(channel);
  csc::UINT32 regValue;
  readReg(ChannelBaseAddr[rc] + TmuSetupReg, regValue);
  return (regValue & 0x0004) ? NEGATIVE : POSITIVE;
}

void CSCVIS16CardImp::tmsSetArm(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state) 
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::tmsSetArm slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", state=" << state << endl;
  }
#endif
   setGate(sigGroupID, TmuBase, state);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



void CSCVIS16CardImp::tmsGetArm(csc::UINT32 channel, vis16::CSCVIS16GateState &state) 
{
    getGate(channel, TmuBase, state);
}



void CSCVIS16CardImp::tmsSetArmTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger) 
{
    setTriggerLine(sigGroupID, TmuBase, trigger);
}


void CSCVIS16CardImp::tmsSetArmTriggerChannel(csc::UINT32 channel, vis16::CSCVIS16TriggerLine trigger) 
{
   setTriggerLineChannel(channel, TmuBase, trigger);
}



void CSCVIS16CardImp::tmsGetArmTrigger(csc::UINT32 channel, vis16::CSCVIS16TriggerLine &trigger) 
{
   getTriggerLine(channel, TmuBase, trigger);
}



void CSCVIS16CardImp::tmsSetArmTimer(csc::SignalID sigGroupID,  csc::UINT32 delay, csc::UINT32 duration, vis16::CSCVIS16TriggerSource source)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::tmsSetArmTimer slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << ", delay=" << delay << ", duration=" << duration;
    cout << ", source" << source << endl;
  }
#endif
    setGateTimer(sigGroupID, TmuBase, delay, duration, source);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}



void CSCVIS16CardImp::tmsGetArmTimer(csc::UINT32 channel,  csc::UINT32& delay, csc::UINT32& duration, vis16::CSCVIS16TriggerSource& source)
{
    getGateTimer(channel, TmuBase, delay, duration, source);
}

void CSCVIS16CardImp::tmsTriggerArmTimer(csc::SignalID sigGroupID)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::tmsTriggerArmTimer slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << endl;
  }
#endif
    if(setActiveGroup(sigGroupID) == false) return;
	// Add 10uS delay to delay register.
    setChannelReg(0x654, 0x0064);
    setChannelReg(SoftTriggerReg, 0x0100);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}

void CSCVIS16CardImp::tmsStopArmTimer(csc::SignalID sigGroupID)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::tmsStopArmTimer slot=" << m_uiSlot << ", sigGroupID=" << sigGroupID;
    cout << endl;
  }
#endif
    if(setActiveGroup(sigGroupID) == false) return;
    setChannelReg(SoftTriggerStopReg, 0x0100);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}
   


#if 0
//##ModelId=411BF28D0055
void CSCVIS16CardImp::setPowerSupply(StPwrSupply pos, StPwrSupply neg)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setPowerSupply slot=" << m_uiSlot;
    cout << ",  pos="<< pos << ", neg=" << neg << endl;
    }
#endif
   const csc::UINT32 v30Mask = 0x000a;
   const csc::UINT32 v70Mask = 0x0005;
   const csc::UINT32 v30ModMask = 0x000c;
   const csc::UINT32 v70ModMask = 0x0003;


   csc::UINT32 onRegVal = m_shadowReg[SupplyEnableShadowReg];
   csc::UINT32 dnRegVal = m_shadowReg[SupplyModifyShadowReg];
   // generate new reg values
   csc::UINT32 onReg = SupplyEnableValuesPON[pos] | SupplyEnableValuesNON[neg];
   csc::UINT32 dnReg = SupplyEnableValuesPDN[pos] | SupplyEnableValuesNDN[neg];
   // merge in parts of reg that are not changed in this method
   onReg = mergeReg(onRegVal, onReg, 0x00f0);
   if(pos == StVDNC) { // revert change of pos supply part of value
      onReg = mergeReg(onRegVal, onReg, 0x00fc);
      dnReg = mergeReg(dnRegVal, dnReg, 0x0005);
   }
   if(neg == StVDNC) { // revert change of pos supply part of value
      onReg = mergeReg(onRegVal, onReg, 0x00f3);
      dnReg = mergeReg(dnRegVal, dnReg, 0x000a);
   }

   // determine wait times, depending if x70 and x30 bits both must be changed
   bool on30Change = (onRegVal ^ onReg) & v30Mask;
   bool on70Change = (onRegVal ^ onReg) & v70Mask;
   bool dn30Change = (dnRegVal ^ dnReg) & v30ModMask;
   bool dn70Change = (dnRegVal ^ dnReg) & v70ModMask;
   int waitTime = -1;

   // if any of 70 and 30 v supplies are changed together, wait 50ms
   if( (on30Change || dn30Change) && (on70Change || dn70Change) ) {
      waitTime = 50000;
   }

   if(on30Change || dn30Change) {
      writeReg(SupplyEnableReg, mergeReg(onRegVal, onReg, v30Mask));
      writeReg(SupplyModifyReg, mergeReg(dnRegVal, dnReg, v30ModMask), waitTime);
   }
   if(on70Change || dn70Change) {
      writeReg(SupplyEnableReg, onReg);
      writeReg(SupplyModifyReg, dnReg, 50e-3);
      // FIXME wait after this, because the next method could change the 30V supplies
      // this is very unlikely but possible, maybe this can be removed later
   }
   m_shadowReg[SupplyEnableShadowReg] = onReg;
   m_shadowReg[SupplyModifyShadowReg] = dnReg;
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
    }
#endif
}
#endif

//##ModelId=411BF28D0073
void CSCVIS16CardImp::setDMMToCalSBus(CSCVIS16GateState hiFOn, CSCVIS16GateState hiSOn, CSCVIS16GateState hiGuardOn,
                       CSCVIS16GateState loFOn, CSCVIS16GateState loSOn, CSCVIS16GateState loGuardOn)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setDMMToCalSBus slot=" << m_uiSlot;
    cout << ", hiFOn=" << hiFOn << ", hiSOn=" << hiSOn << ", hiGuardOn=" << hiGuardOn;
    cout << ", loFOn=" << loFOn << ", loSOn=" << loSOn << ", loGuardOn=" << loGuardOn << endl;
  }
#endif
   csc::UINT32 regVal = m_shadowReg[CalToDMMShadowReg];
   regVal = setBit(regVal, 3, hiFOn==On);
   regVal = setBit(regVal, 4, hiSOn==On);
   regVal = setBit(regVal, 5, hiGuardOn==On);
   regVal = setBit(regVal, 2, loFOn==On);
   regVal = setBit(regVal, 1, loSOn==On);
   regVal = setBit(regVal, 0, loGuardOn==On);
   writeReg(CalToDMMReg, regVal);
   m_shadowReg[CalToDMMShadowReg] = regVal;
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif

    // VIS16 services allows independent control of each cal bus relay, so we
    // will do the same with the D-adapter relays.  There is no single input
    // arg to setDMMToCalSBus() that can be used to deduce whether the overall
    // state is "connect" or "disconnect".

   PhxUtils::controlPhoenixAdapterRelays(m_uiSlot,
         (hiFOn     == On),
         (hiSOn     == On), 
         (loFOn     == On),
         (loSOn     == On),
         (hiGuardOn == On));  // There is no guard_low on Phoenix cal bus

   PhxUtils::controlDVMRelays(m_uiSlot,
         (hiFOn     == On),
         (hiSOn     == On), 
         (loFOn     == On),
         (loSOn     == On),
         (hiGuardOn == On));  // There is no guard_low on Phoenix cal bus

}


void CSCVIS16CardImp::setDMMCalSToCalBus(CSCVIS16GateState hiSTSOn, CSCVIS16GateState hiFTSOn, CSCVIS16GateState hiFTFOn,
                        CSCVIS16GateState loSTSOn, CSCVIS16GateState loFTSOn, CSCVIS16GateState loFTFOn)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setDMMCalSToCalBus slot=" << m_uiSlot;
    cout << ", hiSTSOn=" << hiSTSOn << ", hiFTSOn=" << hiFTSOn << ", hiFTFOn=" << hiFTFOn;
    cout << ", loSTSOn=" << loSTSOn << ", loFTSOn=" << loFTSOn << ", loFTFOn=" << loFTFOn << endl;
  }
#endif
   csc::UINT32 regVal = m_shadowReg[CalToCalSShadowReg];
   regVal = setBit(regVal, 3, hiSTSOn==On);
   regVal = setBit(regVal, 5, hiFTSOn==On);
   regVal = setBit(regVal, 2, hiFTFOn==On);
   regVal = setBit(regVal, 1, loSTSOn==On);
   regVal = setBit(regVal, 4, loFTSOn==On);
   regVal = setBit(regVal, 0, loFTFOn==On);
   writeReg(CalToCalSReg, regVal);
   m_shadowReg[CalToCalSShadowReg] = regVal;
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28D00CE
void CSCVIS16CardImp::setCalibrationLoads(CSCVIS16StCalLoad load)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setCalibrationLoads slot=" << m_uiSlot << ", load="<< load << endl;
  }
#endif
   csc::UINT32 regVal = 0x00;
   switch(load) {
      case St10R:
         regVal = 0x0a1;
         break;
      case St100R:
         regVal = 0x0a2;
         break;
      case St1K:
         regVal = 0x2a0;
         break;
      case St10K:
         regVal = 0x0a4;
         break;
      case St1M:
         regVal = 0x148;
         break;
      case St10M:
         regVal = 0x150;
         break;
      default: {
         regVal = 0x00;
      }
   }
   writeReg(LSCalLoadsReg, regVal, 1e-3);
   m_shadowReg[LSCalLoadsShadowReg] = regVal;
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28D010A
void CSCVIS16CardImp::setChannelToCalBus(csc::UINT32 channel, CSCVIS16GateState hiF, CSCVIS16GateState hiS,
                          CSCVIS16GateState hiG, CSCVIS16GateState loS, bool exclusive)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setChannelToCalBus slot=" << m_uiSlot << ", channel" << channel;
    cout << ", hiF="<< hiF << ", hiS=" << hiS << ",hiG=" << hiG << ", loS=" << loS;
    cout << ", exclusive=" << exclusive << endl;
  }
#endif

   // The following structs contain the bitmasks and register masks
   // this definition is also in getChannelToCalBus().
   // be aware to change both locations if changes are reauired.
   struct regs_t
   {
      csc::UINT32 regs[3];
   };

   struct entry_t
   {
      regs_t entry[3];
      csc::UINT32 mask[3];
   };
   static entry_t channelToReg[16] = {
       {{{{0, 0x0400, 0}}, {{0, 0x0100, 0}}, {{0, 0x0200, 0}}}, {0, 0x0700, 0}}, //CH 0
       {{{{0, 0x2000, 0}}, {{0, 0x0800, 0}}, {{0, 0x1000, 0}}}, {0, 0x3800, 0}}, //CH 1
       {{{{0, 0x0001, 0}}, {{0, 0x4000, 0}}, {{0, 0x8000, 0}}}, {0, 0xc001, 0}}, //CH 2
       {{{{0, 0x0008, 0}}, {{0, 0x0002, 0}}, {{0, 0x0004, 0}}}, {0, 0x000e, 0}}, //CH 3
       {{{{0, 0x0040, 0}}, {{0, 0x0010, 0}}, {{0, 0x0020, 0}}}, {0, 0x0070, 0}}, //CH 4
       {{{{0x0200, 0, 0}}, {{0, 0x0080, 0}}, {{0x0100, 0, 0}}}, {0x0300, 0x0080, 0}}, //CH 5
       {{{{0x1000, 0, 0}}, {{0x0400, 0, 0}}, {{0x0800, 0, 0}}}, {0x1c00, 0, 0}}, //CH 6
       {{{{0x8000, 0, 0}}, {{0x2000, 0, 0}}, {{0x4000, 0, 0}}}, {0xe000, 0, 0}}, //CH 7
       {{{{0x0004, 0, 0}}, {{0x0001, 0, 0}}, {{0x0002, 0, 0}}}, {0x000e, 0, 0}}, //CH 8
       {{{{0x0020, 0, 0}}, {{0x0008, 0, 0}}, {{0x0010, 0, 0}}}, {0x0038, 0, 0}}, //CH 9
       {{{{0, 0, 0x0080}}, {{0x0040, 0, 0}}, {{0x0080, 0, 0}}}, {0x00c0, 0, 0x0080}}, //CH 10
       {{{{0, 0, 0x0001}}, {{0, 0, 0x0004}}, {{0, 0, 0x0002}}}, {0, 0, 0x0007}}, //CH 11
       {{{{0, 0, 0x0008}}, {{0, 0, 0x0020}}, {{0, 0, 0x0010}}}, {0, 0, 0x0038}}, //CH 12
       {{{{0, 0, 0x0040}}, {{0, 0, 0x0100}}, {{0, 0, 0x8000}}}, {0, 0, 0x8140}}, //CH 13
       {{{{0, 0, 0x0200}}, {{0, 0, 0x0800}}, {{0, 0, 0x0400}}}, {0, 0, 0x0e00}}, //CH 14
       {{{{0, 0, 0x1000}}, {{0, 0, 0x4000}}, {{0, 0, 0x2000}}}, {0, 0, 0x7000}}  //CH 15
      };


   if(channel <= 15)
   {
      csc::UINT32  regVal1 = m_shadowReg[LSCalChannel1ShadowReg];
      csc::UINT32  regVal2 = m_shadowReg[LSCalChannel2ShadowReg];
      csc::UINT32  regVal3 = m_shadowReg[LSCalChannel3ShadowReg];
      if(exclusive)
      {
         regVal1 &= channelToReg[channel].mask[0];
         regVal2 &= channelToReg[channel].mask[1];
         regVal3 &= channelToReg[channel].mask[2];
      }

      if(hiF == Off) {
         regVal1 &= ~(channelToReg[channel].entry[0].regs[0]);
         regVal2 &= ~(channelToReg[channel].entry[0].regs[1]);
         regVal3 &= ~(channelToReg[channel].entry[0].regs[2]);
      }
      if(hiS == Off) {
         regVal1 &= ~(channelToReg[channel].entry[1].regs[0]);
         regVal2 &= ~(channelToReg[channel].entry[1].regs[1]);
         regVal3 &= ~(channelToReg[channel].entry[1].regs[2]);
      }
      if(loS == Off) {
         regVal1 &= ~(channelToReg[channel].entry[2].regs[0]);
         regVal2 &= ~(channelToReg[channel].entry[2].regs[1]);
         regVal3 &= ~(channelToReg[channel].entry[2].regs[2]);
      }
      // first switch off everything that sould be switched off
      // if hiG is switched on for a channel it is switched off
      // for all channels first.
      // hiG is always exclusive, no matter if the flag is set or not
      if(hiG == On) {
         setActiveGroup(loadInitSigID);
         setChannelReg(CalHiGuardReg, 0);
      } else if(hiG == Off) {
         writeReg(ChannelBaseAddr[channel] + CalHiGuardReg, 0);
      }

      writeReg(LSCalChannel1Reg, regVal1, 20e-6);
      writeReg(LSCalChannel2Reg, regVal2, 20e-6);
      writeReg(LSCalChannel3Reg, regVal3, 500e-6);

      if(hiF == On) {
         regVal1 |= channelToReg[channel].entry[0].regs[0];
         regVal2 |= channelToReg[channel].entry[0].regs[1];
         regVal3 |= channelToReg[channel].entry[0].regs[2];
      }
      if(hiS == On) {
         regVal1 |= channelToReg[channel].entry[1].regs[0];
         regVal2 |= channelToReg[channel].entry[1].regs[1];
         regVal3 |= channelToReg[channel].entry[1].regs[2];
      }
      if(loS == On) {
         regVal1 |= channelToReg[channel].entry[2].regs[0];
         regVal2 |= channelToReg[channel].entry[2].regs[1];
         regVal3 |= channelToReg[channel].entry[2].regs[2];
      }
      // now switch on what has to be switche on
      if(hiG == On) {
         writeReg(ChannelBaseAddr[channel] + CalHiGuardReg, 1);
      }
      writeReg(LSCalChannel1Reg, regVal1, 20e-6);
      writeReg(LSCalChannel2Reg, regVal2, 20e-6);
      writeReg(LSCalChannel3Reg, regVal3, 500e-6);

      m_shadowReg[LSCalChannel1ShadowReg] = regVal1;
      m_shadowReg[LSCalChannel2ShadowReg] = regVal2;
      m_shadowReg[LSCalChannel3ShadowReg] = regVal3;
   }

#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28D016E
void CSCVIS16CardImp::setStMux(CSCVIS16StMux sel)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setStMux slot=" << m_uiSlot << ", sel=" << sel << endl;
  }
#endif

   writeReg(LSStMux1Reg, 0x0, 20e-6);
   writeReg(LSStMux2Reg, 0x0, 20e-6);

   csc::UINT32 regVal1 = 0x0;
   csc::UINT32 regVal2 = 0x0;
   m_mux = sel;
   switch(sel) {
      case StP3V3:
         regVal1 = 0x0001;
         break;
      case StP2V5:
         regVal1 = 0x0002;
         break;
      case StP1V8:
         regVal1 = 0x0004;
         break;
      case StP1V2:
         regVal1 = 0x0008;
         break;
      case StPCI_GND:
         regVal1 = 0x0010;
         break;
      case StP72V:
         regVal1 = 0x0100;
         break;
      case StP36V:
         regVal1 = 0x0200;
         break;
      case StP24V:
         regVal1 = 0x0400;
         break;
      case StN72V:
         regVal1 = 0x0800;
         break;
      case StN36V:
         regVal1 = 0x1000;
         break;
      case StN24V:
         regVal1 = 0x2000;
         break;
      case StP15V0:
         regVal1 = 0x4000;
         break;
      case StN15V0:
         regVal1 = 0x8000;
         break;
      case StP6V0:
         regVal2 = 0x0001;
         break;
      case StREF2V5:
         regVal2 = 0x0002;
         break;
      case StSPCAL:
         regVal2 = 0x0004;
         break;
      case StDAC_CH0:
         regVal2 = 0x0008;
         break;
      case StN6V0_CH0_3:
         regVal2 = 0x0010;
         break;
      case StN6V0_CH4_7:
         regVal2 = 0x0020;
         break;
      case StN6V0_CH8_11:
         regVal2 = 0x0040;
         break;
      case StN6V0_CH12_15:
         regVal2 = 0x0080;
         break;
      case StREF3V0:
         regVal1 = 0x0080;
         break;
      default:
         {
            regVal1 = 0;
         }
   }
   writeReg(LSStMux1Reg, regVal1, 20e-6);
   writeReg(LSStMux2Reg, regVal2, 100e-6);
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


//##ModelId=411BF28D0182
double CSCVIS16CardImp::getStMuxFactor()
{
       // StMuxNone, StP3V3, StP2V5, StP1V8, StP1V2, StPCI_GND,
       // StP72V, StP36V, StP24V, StN72V, StN36V, StN24V,
       // StP15V0, StN15V0, StP6V0, StREF2V5, StSPCAL, StDAC_CH0,
       // StN6V0_CH0_3, StN6V0_CH4_7, StN6V0_CH8_11,
       // StN6V0_CH12_15, StP3V0
   static double muxFactor [] =   { 1.0, 1.54937, 1.54937, 1.00027, 1.00027, 37.4333,
                                    37.4333, 19.21667, 13.41793, 37.4333, 19.21667, 13.41793,
                                    8.30127, 8.30127, 2.821667, 1.00001, 1.00027, 1.00274,
                                    2.821667, 2.821667, 2.821667, 2.821667, 1.24999};
   return muxFactor[m_mux];
}


//##ModelId=411BF28D01B4
void CSCVIS16CardImp::setAGNDToCalBus(bool force, bool guard)
{
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "CSCVIS16CardImp::setAGNDToCalBus slot=" << m_uiSlot
          << ", force=" << force << ", guard=" << guard << endl;
  }
#endif
   csc::UINT32 regVal = (force ? 0x001 : 0x00) | (guard ? 0x002 : 0x00);
   writeReg(LSCalFSLinkReg, regVal, 1e-3 );
#ifdef VISDEBUG
  if (m_debugLevel > 1) {
    cout << "------------------------------------------------------------"<< endl;
  }
#endif
}


/**
\brief Merge two register values.

\param oldVal   First merge parameter.
\param newVal   Second merge parameter.
\param mask     Defines which bits are taken form oldVal and which from new val

\returns        The merged value.

Merges the two values oldVal and newVal where all bits that are 0 in mask are taken from
oldVal and all bits that are 1 are taken from newVal.
******************************************************************************/
//##ModelId=411BF28D01C8
csc::UINT32 CSCVIS16CardImp::mergeReg(csc::UINT32 oldVal, csc::UINT32 newVal, csc::UINT32 mask)
{
   csc::UINT32 ret;
   ret = newVal & mask;  // clear all bits in newVal which are not set in mask
   ret ^= (oldVal & (~mask));
   return ret;

   // return (newVal & mask) ^ (oldVal & (~mask));
}


/**
\brief Set or clear a bit in a 32 bit word.

\param regValue   Value where one bit shoud be changed
\param bitNum     Number of the bit to be changed 0..31.
\param set        True if bit should be set, false if it should be cleared (Default is true).

Set or clear a single bit in a 32bit word. there is no range check for bitNum, also if the
last parameter is omitted the bit is set.
***************************************************************************************/
//##ModelId=411BF28D0204
csc::UINT32 CSCVIS16CardImp::setBit(csc::UINT32 regValue, csc::UINT32 bitNum, bool set)
{
   if(set) {
      regValue |= 0x01 << bitNum;
   } else {
      regValue &= ~(0x01 << bitNum);
   }
   return regValue;
}


//##ModelId=411BF28D02AE
double CSCVIS16CardImp::valueToDelay(csc::UINT32 value)
{
    double delay;
      delay = ((double)value + 1.0) * 100e-9;
   return delay;
}


//##ModelId=41EC44260104
double CSCVIS16CardImp::dacToSampleTime(csc::UINT32 value)
{
   const double mult =  67108864.0 / 10e6;
   return mult / static_cast<double>(value);
}


//##ModelId=41DDCAAA01C9
// Args:
//   address - EEPROM starting address
//   data    - data to be written to EEPROM
//   count   - number of 16-bit words to be written
void CSCVIS16CardImp::eepromWrite(csc::UINT32 address, csc::UINT16* data, csc::UINT32 count)
{
   csc::UINT32 start = address;
   csc::UINT32 pos = 0;
   csc::UINT32 d = 0;
	 csc::UINT32 dummy = 0;
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());
   reg.setRegisterBus( m_dmdBus );

   // SPR 154732:  Initial delay to clear out anything in the FIFO before
   // eepromWrite was called.
   Cosmos::MicroSecDelay::wait(reg.getTag(40).get());

   while(pos < count)
   {
      writeReg(CalEepromAddressReg, start);
      readReg(ClkShiftTstReg, dummy, 0);         // synchronizing read
      // SPR 154732:  wait after changing address register and before changing
      // mode register.
      Cosmos::MicroSecDelay::wait(reg.getTag(40).get());
      //  SPR 134365:  add synchronizing read for all writes to EEPROM.
      // Set to write mode, wait 15 usec
      writeReg(CalEepromModeReg, 0x0001, 0);       // 0x50
      readReg(ClkShiftTstReg, dummy, 0);         // synchronizing read
      Cosmos::MicroSecDelay::wait(reg.getTag(100).get());

      do
      {
         d = data[pos];
         // Write 1 word to EEPROM, then wait 6.5 usec (per Sierra bit
         // charts).
         writeReg(CalEepromDataReg, d, 0);         // 0x58
         readReg(ClkShiftTstReg, dummy, 0);         // synchronizing read
         // Sierra says wait for 6.5 usec, legacy code waits for 15 us.
         Cosmos::MicroSecDelay::wait(reg.getTag(40).get());

         pos++;
         start++;
      } while((start%16 != 0) && (pos < count));
      // Turn off write mode.
      writeReg(CalEepromModeReg, 0x0000, 0);
      readReg(ClkShiftTstReg, dummy, 0);         // synchronizing read
      // Sierra does not require a delay here, legacy code waits 15 us.
      Cosmos::MicroSecDelay::wait(reg.getTag(40).get());


      // After every 16 words, poll the status register to wait for EEPROM
      // write to finish.  This can take up to 10 msec.
      int timeout=10000;   // in microseconds
      if(m_testerMode == csc::keOnline) {
         csc::UINT32 status;
         do
         {
            readReg(CalEepromStatusReg, status, 0);         // 0x5C
            Cosmos::MicroSecDelay::wait(reg.getTag(30).get());
            timeout -= 10;
         } while(((status & 0x0001) != 0) && (timeout > 0));
#if defined(DEBUG_BUILD)
         if (timeout <= 0) {
            cout << "EEPROM write timed out for slot " << m_uiSlot
              << " at position " << pos << endl;
         }
#endif
      }
   }
}


//##ModelId=41DDCAAA020F
void CSCVIS16CardImp::eepromRead(csc::UINT32 address, csc::UINT16* data, csc::UINT32 count)
{
   csc::UINT32 d;
   csc::UINT32 pos = 0;
   csc::UINT32 dummy = 0;
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::Register &reg(hwc.getRegister());
   reg.setRegisterBus( m_dmdBus );

   writeReg(CalEepromAddressReg, address);
   readReg(ClkShiftTstReg, dummy, 0);         // synchronizing read
   // SPR 154732:  wait after changing address register and before changing
   // mode register.
   Cosmos::MicroSecDelay::wait(reg.getTag(40).get());
   //  SPR 134365:  add synchronizing read for all writes to EEPROM.
   writeReg(CalEepromModeReg, 0x0002, 0);
   readReg(ClkShiftTstReg, dummy, 0);         // synchronizing read
   Cosmos::MicroSecDelay::wait(reg.getTag(40).get());

   while(pos < count)
   {
      readReg(CalEepromDataReg, d, 0);
      // Sierra specifies 6.5 usec delay, so round up to 7.
      Cosmos::MicroSecDelay::wait(reg.getTag(20).get());
      data[pos] = d;
      pos++;
   }
   writeReg(CalEepromModeReg, 0x0000);
   readReg(ClkShiftTstReg, dummy, 0);         // synchronizing read
   // Sierra bit charts require no delay here.
   Cosmos::MicroSecDelay::wait(reg.getTag(20).get());
}


void CSCVIS16CardImp::getTriggerLine(csc::UINT32 channel, csc::UINT32 baseAddress,  CSCVIS16TriggerLine &trigger)
{
   csc::UINT32 rc = firstRawChannel(channel);
   csc::UINT32 regValue = 0;
   readReg(ChannelBaseAddr[rc] + baseAddress + ExtSelectOffset, regValue);
   trigger = regValueToTriggerLine(regValue & 0x1f);
}

void CSCVIS16CardImp::setTriggerLine(csc::SignalID sigGroupID, csc::UINT32 baseAddress, CSCVIS16TriggerLine trigger)
{
   if(setActiveGroup(sigGroupID) == false) return;
   csc::UINT32 regValue = triggerLineToRegVal(trigger);
   regValue += 0x8000; // do not set stop lines (only Version 4 or above)
   // inverted is no longer supported so this is now obsolete (06/23/2006)
   setChannelReg(baseAddress + ExtSelectOffset, regValue);
}

void CSCVIS16CardImp::setTriggerLineChannel(csc::UINT32 channel, csc::UINT32 baseAddress, CSCVIS16TriggerLine trigger)
{
   if((channel >=0) && (channel <=15)) {
      csc::UINT32 regValue = triggerLineToRegVal(trigger);
      regValue += 0x8000; // do not set stop lines (only Version 4 or above)
      writeReg(ChannelBaseAddr[channel] + baseAddress + ExtSelectOffset, regValue);
   }
}

void CSCVIS16CardImp::setGate(csc::SignalID sigGroupID, csc::UINT32 baseAddress, vis16::CSCVIS16GateState mode)
{
   if(mode == DNC) {
      return;
   }
   if(setActiveGroup(sigGroupID) == false) return;
   csc::UINT32 regVal = 0;
   regVal = SelectValues[mode];
   setChannelReg(baseAddress + SelectOffset, regVal);
}


void CSCVIS16CardImp::getGate (csc::UINT32 channel, csc::UINT32 baseAddress, vis16::CSCVIS16GateState &mode)
{
   csc::UINT32 regVal;
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + baseAddress + SelectOffset, regVal);

      switch(regVal&0x07){
         case 1:
            mode = On;
            break;
         case 0:
            mode = Off;
            break;
         case 4:
            mode = External;
            break;
         case 2:
            mode = Timer;
            break;
         case 5:
            mode = ExternalInverted;
            break;
         case 3:
            mode = TimerInverted;
            break;
         default: {
            mode = Off;
         }
      }
}


void CSCVIS16CardImp::setGateTimer(csc::SignalID sigGroupID,  csc::UINT32 baseAddress, csc::UINT32 delay, csc::UINT32 duration, vis16::CSCVIS16TriggerSource source)
{
   if(setActiveGroup(sigGroupID) == false) return;
   csc::UINT32 delayHigh= delay >> 16;
   csc::UINT32 delayLow = delay & 0x0000ffff;
   csc::UINT32 durationHigh = duration >> 16;
   csc::UINT32 durationLow = duration & 0x0000ffff;
   setChannelReg(baseAddress + TimerDelayLowOffset, delayLow);
   setChannelReg(baseAddress + TimerDelayHighOffset, delayHigh);
   setChannelReg(baseAddress + TimerPulseLowOffset, durationLow);
   setChannelReg(baseAddress + TimerPulseHighOffset, durationHigh);
   //setChannelReg(MgtPolarityReg, (inverted?0x01:0x00)); // inverted is no longer supported (06/23/2006)
   
   if(source != T_DNC) {
         csc::UINT32 regVal = 0;
         switch(source) {
           case T_Soft:
              regVal = 0x0300;
              break;
           case T_Rising:
              regVal = 0x0102;
              break;
           case T_Falling:
              regVal = 0x0003;
              break;
           case T_Any:
              regVal = 0x0201;
              break;
           default: {
              regVal = 0;
           }
         }
         setChannelReg(baseAddress + TimerInOffset, regVal);
   }
}


void CSCVIS16CardImp::getGateTimer(csc::UINT32 channel,  csc::UINT32 baseAddress, csc::UINT32 &delay, csc::UINT32 &duration, vis16::CSCVIS16TriggerSource &source)
{
   csc::UINT32 delayHighReg;
   csc::UINT32 delayLowReg;
   csc::UINT32 durationHighReg;
   csc::UINT32 durationLowReg;
   csc::UINT32 confReg;
   csc::UINT32 rc = firstRawChannel(channel);

   readReg(ChannelBaseAddr[rc] + baseAddress + TimerDelayLowOffset, delayLowReg);
   readReg(ChannelBaseAddr[rc] + baseAddress + TimerDelayHighOffset, delayHighReg);
   readReg(ChannelBaseAddr[rc] + baseAddress + TimerPulseLowOffset, durationLowReg);
   readReg(ChannelBaseAddr[rc] + baseAddress + TimerPulseHighOffset, durationHighReg);
   //readReg(ChannelBaseAddr[rc] + MgtPolarityReg, polReg);
   readReg(ChannelBaseAddr[rc] + baseAddress + TimerInOffset, confReg);

   delay = delayLowReg + (delayHighReg << 16);
   duration = durationLowReg + (durationHighReg << 16);
      switch(confReg & 0x3) {
         case 0:
            source = T_Soft;
            break;
         case 1:
            source = T_Any;
            break;
         case 2:
            source = T_Rising;
            break;
         case 3:
            source = T_Falling;
            break;
      }
   //inverted = polReg & 0x0001;
}


void CSCVIS16CardImp::resetAlarms(csc::SignalID sigGroupID)
{
   writeReg(IFClearAlarmReg, 0x0001);
   setChannelReg(ClearAlarmsReg, 0x0001);
}

unsigned int CSCVIS16CardImp::getAlarmStatus(csc::UINT32 channel)
{
   csc::UINT32 regVal, regVal2;
   csc::UINT32 rc = firstRawChannel(channel);
   csc::UINT32 const lastChannel = rc + gangCount(channel) - 1;

#ifdef VISDEBUG
   if (m_debugLevel > 1) {
     cout << "CSCVIS16CardImp::getAlarmStatus channel=" << channel << ", rawChan="<< rc << ", lastChannel=" << lastChannel << endl;
   }
#endif
   readReg(IFReadStoredAlarmReg, regVal2);
   unsigned int result = (regVal2 & 0x0005) ? 0x04 : 0;

   for ( ; rc <= lastChannel; ++rc ) {
     readReg(ChannelBaseAddr[rc] + ReadStoredAlarmReg, regVal);
  
     result |= (regVal & 0x0001)?0x01:0;
     result |= (regVal & 0x0002)?0x02:0;
     result |= (regVal & 0x0008)?0x04:0;
     result |= (regVal & 0x0010)?0x08:0;
     result |= (regVal & 0x0020)?0x10:0;
     result |= (regVal & 0x1000)?0x20:0;
   }

#ifdef VISDEBUG
   if (m_debugLevel > 1) {
     cout << "------------------------------------------------------------"<< endl;
   }
#endif

   return result;
}


csc::UINT16 CSCVIS16CardImp::doubleToUINT16(double value, double reference, double range)
{
   double offset = reference - value;
   double const referenceInRange(reference * range);
   if (offset > referenceInRange || offset < -referenceInRange)
   {
      if(offset > 0) return (csc::UINT16)32767;
      else return (csc::UINT16)-32768;
   }
   else
   {
      double res = (offset / referenceInRange) * 32768.0;
      //short r = (short) res;
      return (csc::UINT16)res;
   }
}


double CSCVIS16CardImp::UINT16ToDouble(csc::UINT16 value, double reference, double range)
{
   double offset = (short)value;
   return (reference - ((offset / 32768.0) * range * reference));
}


double CSCVIS16CardImp::getSampleTime(csc::UINT32 channel)
{
   csc::UINT32 lo, hi, timeVal;
   csc::UINT32 rc = firstRawChannel(channel);
   readReg(ChannelBaseAddr[rc] + MeasFrequLoReg, lo);
   readReg(ChannelBaseAddr[rc] + MeasFrequHiReg, hi);
   timeVal = lo + (hi << 16);
   return ((timeVal > 0) ? dacToSampleTime(timeVal) : 0.0);
}


csc::UINT32 CSCVIS16CardImp::getMinSampleMemSize(csc::SignalID sigGroupID)
{
  csc::UINT32 size = 8192;
  if(setActiveGroup(sigGroupID) == false) return size;
  FOR_EACH_CHANNEL
    if (size > m_channels[ch]->getSampleMemSize())
      size = m_channels[ch]->getSampleMemSize();
  return size;
}

void CSCVIS16CardImp::memConfRegToVal(csc::UINT32 config, unsigned int& measureMemBase, unsigned int& measureMemSize,
                                      unsigned int& waveMemBase, unsigned int& waveMemSize, unsigned int& tmuMemBase,
                                      unsigned int& tmuMemSize, unsigned int& sampleMemBase,  unsigned int& sampleMemSize)
{
  measureMemBase = 8191;
  measureMemSize = 0;
  waveMemBase = 0;
  waveMemSize = 0;
  tmuMemSize = 0;
  sampleMemSize = 0;
  // calculate memory sizes and start addresses
  csc::UINT32 memConf;
  for (int idx = 0; idx < 8; ++idx) {
    memConf = (config >> (idx << 1)) & 0x3;
    switch (memConf) {
    case 2:
      waveMemSize += 1024;
      break;
    case 3:
      tmuMemSize += 1024;
      break;
    case 0:
      sampleMemSize += 1024;
      break;
    default: { // value is 01, meassure mem
      measureMemSize += 1024;
    }
    }
  }
  tmuMemBase = waveMemBase + waveMemSize;
  sampleMemBase = tmuMemBase + tmuMemSize;
}

csc::UINT32 CSCVIS16CardImp::triggerLineToRegVal(CSCVIS16TriggerLine trigger)
{
   int idx = 0;
   if((trigger >= CompV1Trg) && (trigger <= CompHysITrg)) {
      idx = ((trigger - CompV1Trg) + Trg15 + 1) - Trg0;
   } else if(trigger == Sync100kHz) {
      idx = 0x16;
   } else if(trigger == Sync100Hz) {
      idx = 0x17;
   } else {
      idx = trigger - Trg0;
   }
   return ExtTrigValues[idx];
}


CSCVIS16TriggerLine CSCVIS16CardImp::regValueToTriggerLine(csc::UINT32 regValue)
{
   const CSCVIS16TriggerLine lines[] = {Trg0, Trg1, Trg2, Trg3, Trg4, Trg5, Trg6, Trg7,
                                 Trg8, Trg9, Trg10, Trg11, Trg12, Trg13, Trg14, Trg15,
                                 CompV1Trg, CompV2Trg, CompI1Trg, CompI2Trg, CompHysVTrg, CompHysITrg,
                                 Sync100kHz, Sync100Hz};
   csc::UINT32 reg = regValue & 0x001f;
   if(reg > 23) {
      reg = 23;
   }
   return lines[reg];
}



CSCVIS16TriggerLine CSCVIS16CardImp::allocateTriggerLine()
{
   std::set<CSCVIS16TriggerLine>::iterator pos = m_freeTriggerLines.begin();
   if(pos != m_freeTriggerLines.end()) {
      CSCVIS16TriggerLine line = *pos;
      m_allocatedTriggerLines.insert(line);
      m_freeTriggerLines.erase(pos);
      return line;
   } else {
     return TrgNone;
   }
}


bool CSCVIS16CardImp::freeTriggerLine(CSCVIS16TriggerLine line)
{
   std::set<CSCVIS16TriggerLine>::iterator pos = m_allocatedTriggerLines.find(line);
   if(pos != m_allocatedTriggerLines.end()) {
      CSCVIS16TriggerLine line = *pos;
      m_freeTriggerLines.insert(line);
      m_allocatedTriggerLines.erase(pos);
      return true;
   } else {
      return false;
   }
}

vis16::CSCVIS16ExtTriggerLine CSCVIS16CardImp::allocateExtTriggerLine(const std::set<vis16::CSCVIS16ExtTriggerLine>& eventLines)
{
   std::set<CSCVIS16ExtTriggerLine>::iterator pos = m_freeExtTriggerLines.begin();
   while((pos != m_freeExtTriggerLines.end()) && (eventLines.count(*pos) == 0)) {
     ++pos;
   }
   if(pos != m_freeExtTriggerLines.end()) {
      CSCVIS16ExtTriggerLine line = *pos;
      m_allocatedExtTriggerLines.insert(line);
      m_freeExtTriggerLines.erase(pos);
      if((line >= Trig_Out0) && (line <= Trig_Out7)) {
         m_triggerOutMask |= (0x01 << (line-Trig_Out0));
      }
      return line;
   } else {
     return Trig_OutNone;
   }
}


bool CSCVIS16CardImp::freeExtTriggerLine(vis16::CSCVIS16ExtTriggerLine line)
{
   std::set<CSCVIS16ExtTriggerLine>::iterator pos = m_allocatedExtTriggerLines.find(line);
   if(pos != m_allocatedExtTriggerLines.end()) {
      CSCVIS16ExtTriggerLine line = *pos;
      m_freeExtTriggerLines.insert(line);
      m_allocatedExtTriggerLines.erase(pos);
      if((line >= Trig_Out0) && (line <= Trig_Out7)) {
         m_triggerOutMask &= ~((0x01 << (line-Trig_Out0)));
      }
      return true;
   } else {
      return false;
   }
}


void CSCVIS16CardImp::routeEvents(const std::map<const CSCEvent, csc::RouteID, CSCEvent>& mapEvents, 
      const std::set<csc::UINT32>& setEventLines, 
      std::multimap<csc::UINT32, const CSCEvent*>& mapConnections)
{
#ifdef VISDEBUG
  if (m_debugLevel > 0) {
    cout << "CSCVIS16CardImp::VIS16CardImp::Entering routeEvents"<< endl;
       std::map<const CSCEvent, csc::RouteID, CSCEvent>::const_iterator pos;
       for(pos = mapEvents.begin();pos != mapEvents.end();++pos) {
          cout << "Event=" << CSCEventTypeUtils::getEventTypeName((*pos).first.getEventType());
          cout << ", Channel=" << (*pos).first.getChannel() << ",  RouteID=" << (*pos).second << endl;
       }
       std::set<csc::UINT32>::const_iterator pos2;
       cout << "Lines ";
       bool first = true;
       for(pos2 = setEventLines.begin();pos2 != setEventLines.end();++pos2) {
          if(!first) {
             cout << ", ";
          }
          cout << *pos2;
          first = false;
       }
       cout << endl;
   }
#endif

   std::map<const CSCEvent, csc::RouteID, CSCEvent>::const_iterator evIt;
   // copy the set of available event lines since they need to be modified during processing
   if(mapEvents.begin() != mapEvents.end()) {
      // if the first event is a source event, all events are.
      bool isSrc = CSCEventTypeUtils::isSrcEventType((*mapEvents.begin()).first.getEventType());
      // clear existing routes, before applying new ones
      // no longer necessary, is now expicitely called
//      if(isSrc) {
//         clearSrcRoutes();
//      } else {
//         clearDestRoutes();
//      }
      std::set<CSCVIS16ExtTriggerLine> tmpEventLines;
      convertEventLines(setEventLines, isSrc, tmpEventLines);
      // go through all events
      CSCVIS16ExtTriggerLine eventLine = Trig_OutNone; // event input/output line of the board
      for(evIt = mapEvents.begin();evIt != mapEvents.end();++evIt) {
            csc::RouteID rt = (*evIt).second + (isSrc?0x80000000UL:0x0UL);
            eventLine = routeEvent((*evIt).first, rt, tmpEventLines);
         if(eventLine != Trig_OutNone) {
            mapConnections.insert(make_pair(eventLineToInt(eventLine), &((*evIt).first)));
         }
#ifdef VISDEBUG
      if (m_debugLevel > 0) {
        cout << "Routed Event=" << CSCEventTypeUtils::getEventTypeName((*evIt).first.getEventType())
             << ", Channel=" << (*evIt).first.getChannel() << ",  Event Line=" << eventLine << "(" << eventLineToInt(eventLine) << ")" <<endl;
      }
#endif
    }
  }
#ifdef VISDEBUG
  if (m_debugLevel > 0) {
    cout <<  "MapConnections output:" << endl;
    std::map<csc::UINT32, const CSCEvent*>::const_iterator pos3;
    for(pos3 = mapConnections.begin();pos3 != mapConnections.end();++pos3) {
      cout << "Event=" << CSCEventTypeUtils::getEventTypeName((*pos3).second->getEventType())
           << ", Channel=" << (*pos3).second->getChannel() << ",  Event Line=" << (*pos3).first << endl;
    }
    printRoutingState();
    cout << "VIS16CardImp::Leaving routeEvents"<< endl;
  }
#endif
}


void CSCVIS16CardImp::clearRoutes()
{
   CSCVIS16ExtTriggerLine extLine;
   CSCVIS16TriggerLine triggerLine;
   std::map<csc::RouteID, Route>::iterator pos;
   std::vector<csc::RouteID> routeIds;
   for(pos = m_routes.begin();pos != m_routes.end();++pos) {
      routeIds.push_back((*pos).first);
      extLine = (*pos).second.getExtLine();
      triggerLine = (*pos).second.getTriggerLine();
      freeExtTriggerLine(extLine);
      freeTriggerLine(triggerLine);
      setTriggerSource((extLine - Trig_Out0) + Trg0, extLine, 0);
      if(CSCEventTypeUtils::isSrcEventType((*pos).second.getEvents()[0].getEventType())) {
         setTriggerOut(extLine, triggerLine);
         if(!m_hasNewBPM) {
            setTriggerOutDrivers(m_triggerOutMask); // set with freeExtTriggerLine
         }
      }
   }
   std::vector<csc::RouteID>::iterator rpos;
   for(rpos = routeIds.begin();rpos != routeIds.end();++rpos) {
      m_routes.erase((*rpos));
   }
   //clearSrcRoutes();
   //clearDestRoutes();
}


/**
\brief Add a single event.
\param[in] e Event to be added.
\param[in] r RoutID of the route, the event belongs to.
\param[inout] setEventLines Set of event lines that can be used. If a new event line
              is used by this function, it is removed from the set.

The event is added to the route specified with """r""" If this is the first event
of a route, a new route is created using one of the lines given in eventLines. 
The consumed line is removed from eventLines since source events do not share resource.
****************************************************************************/
CSCVIS16ExtTriggerLine CSCVIS16CardImp::routeEvent(const CSCEvent& e, csc::RouteID r, std::set<CSCVIS16ExtTriggerLine>& eventLines)
{
    CSCVIS16ExtTriggerLine extLine = Trig_OutNone;
    // Get the route with id r
    std::map<csc::RouteID, Route>::iterator rIt = m_routes.find(r);
    // If route does not exist
    if(rIt == m_routes.end()) {
      extLine = allocateExtTriggerLine(eventLines);
      if(extLine != Trig_OutNone) {
         eventLines.erase(extLine);
         CSCVIS16TriggerLine triggerLine = allocateTriggerLine();
         if(triggerLine != TrgNone) {
            Route newRoute;
            newRoute.setTriggerLine(triggerLine);
            newRoute.setExtLine(extLine);
            m_routes[r] = newRoute;
            if(CSCEventTypeUtils::isSrcEventType(e.getEventType())) {
               setTriggerOut(extLine, triggerLine);
               if(!m_hasNewBPM) {
                  setTriggerOutDrivers(m_triggerOutMask);
               }
            } else {
               setTriggerSource(triggerLine, extLine, 0);
            }
            rIt = m_routes.find(r);
         } else {
            freeExtTriggerLine(extLine);
            CSCErrorServicesHardwareNoFoundException e("VIS16Type::routeEvent() - no external event line available on this board!");
            e.setFormattedMessage(e.getFormat(), "no external event line available on this board" );
            THROW_FORMAT(e);
         }
      } else {
          CSCErrorServicesHardwareNoFoundException e("VIS16Type::routeEvent() - no more internal event lines available on this board!");
          e.setFormattedMessage(e.getFormat(), "no more internal event lines available on this board" );
          THROW_FORMAT(e);
      }
    } else {
       // we already have a line for this route, so get the ext line of it.
       extLine = (*rIt).second.getExtLine();
    }
    // so we have a valid route now
    // now apply it to the hardware.
    (*rIt).second.addEvent(e);
    connectEvent(e, (*rIt).second.getTriggerLine());
    return extLine;
}


void CSCVIS16CardImp::connectEvent(const CSCEvent& e, CSCVIS16TriggerLine line)
{
   switch(e.getEventType()) {
      case EVTTYPE_VIS16_COMP_V_HI:
         setTriggerSource(line, CompV1Trg, e.getChannel());
         break;
      case EVTTYPE_VIS16_COMP_V_LO:
         setTriggerSource(line, CompV2Trg, e.getChannel());
         break;
      case EVTTYPE_VIS16_COMP_V_HYST:
         setTriggerSource(line, CompHysVTrg, e.getChannel());
         break;
      case EVTTYPE_VIS16_COMP_I_HI:
         setTriggerSource(line, CompI1Trg, e.getChannel());
         break;
      case EVTTYPE_VIS16_COMP_I_LO:
         setTriggerSource(line, CompI2Trg, e.getChannel());
         break;
      case EVTTYPE_VIS16_COMP_I_HYST:
         setTriggerSource(line, CompHysITrg, e.getChannel());
         break;
       //  VIS16 destinations
      case EVTTYPE_VIS16_OGT_HI:
         setOGateHighTriggerChannel(e.getChannel(), line);
         break;
      case EVTTYPE_VIS16_OGT_LO:
         setOGateLowTriggerChannel(e.getChannel(), line);
         break;
      case EVTTYPE_VIS16_V_GATE:
         setVGateTriggerChannel(e.getChannel(), line);
         break;
      case EVTTYPE_VIS16_I_GATE:
         setIGateTriggerChannel(e.getChannel(), line);
         break;
      case EVTTYPE_VIS16_M_GATE:
         setMGateTriggerChannel(e.getChannel(), line);
         break;
      case EVTTYPE_VIS16_GENERATOR:
         setGeneratorTriggerChannel(e.getChannel(), line);
         break;
      case EVTTYPE_VIS16_STEP_TRIG:
         setGeneratorStepTriggerChannel(e.getChannel(), line);
         break;
      case EVTTYPE_VIS16_ADC_TRIG:
         setMeasTriggerLineChannel(e.getChannel(), line);
         break;
      case EVTTYPE_VIS16_TMU_START:
         tmsSetStartLineChannel(e.getChannel(), line);
         break;
      case EVTTYPE_VIS16_TMU_STOP:
         tmsSetStopLineChannel(e.getChannel(), line);
         break;
      case EVTTYPE_VIS16_TMU_ARM:
         tmsSetArmTriggerChannel(e.getChannel(), line);
         break;
      default : {
      }
   }
}

bool CSCVIS16CardImp::connectSyncEvent(csc::Channel channel, CSC::DMD::CSCEventType eventType, int syncLine)
{
    CSCEvent syncEvent(channel, eventType);
    std::vector<Route>::iterator pos;
	CSCVIS16TriggerLine triggerLine;
    for (pos = m_vecRoutes.begin(); pos != m_vecRoutes.end(); ++pos) 
	{
	    if ((*pos).getExtLine() == syncLine)
		    break;
	}
	if (pos == m_vecRoutes.end())
	{
        triggerLine = allocateTriggerLine();
        if(triggerLine != TrgNone) {
            Route newRoute;
            newRoute.setTriggerLine(triggerLine);
            newRoute.setExtLine((vis16::CSCVIS16ExtTriggerLine)syncLine);
            setTriggerSource(triggerLine, (vis16::CSCVIS16ExtTriggerLine)syncLine, 0);
			newRoute.addEvent(syncEvent);
			m_vecRoutes.push_back(newRoute);
        } else {
            CSCErrorServicesHardwareNoFoundException e("VIS16Type::connectSyncEvent() - no more internal event lines available on this board!");
            e.setFormattedMessage(e.getFormat(), "no more internal event lines available on this board" );
            THROW_FORMAT(e);
        }
	}
	else
	{
	    triggerLine = (*pos).getTriggerLine();
	    (*pos).addEvent(syncEvent);
	}
    switch(eventType) 
	{
        case EVTTYPE_VIS16_GENERATOR:
           setGeneratorTriggerChannel(channel, triggerLine);
           break;
        case EVTTYPE_VIS16_STEP_TRIG:
           setGeneratorStepTriggerChannel(channel, triggerLine);
           break;
        case EVTTYPE_VIS16_ADC_TRIG:
           setMeasTriggerLineChannel(channel, triggerLine);
           break;
        case EVTTYPE_VIS16_TMU_ARM:
           tmsSetArmTriggerChannel(channel, triggerLine);
           break;
        default : {
        }
    }
	return true;
}

bool CSCVIS16CardImp::disconnectSyncEvent(csc::Channel channel, CSC::DMD::CSCEventType eventType, int syncLine)
{
    std::vector<Route>::iterator pos;
    
    for(pos = m_vecRoutes.begin(); pos != m_vecRoutes.end();++pos) 
	{
	    if ((*pos).getExtLine() == syncLine)
		{
            CSCVIS16TriggerLine triggerLine = (*pos).getTriggerLine();
			freeTriggerLine(triggerLine);
            m_vecRoutes.erase(pos);
            setTriggerSource((syncLine - Trig_In0) + Trg0, syncLine, 0);
			break;
		}
	}
	
	return true;
}

csc::UINT32 CSCVIS16CardImp::eventLineToInt(CSCVIS16ExtTriggerLine line)
{
   if(line <= Trig_In7) {
      return line - Trig_In0;
   } else if(line <= Trig_Out7) {
      return line - Trig_Out0;
   } else {
      CSCErrorInvalidParam e("VIS16Type::routeEvent() - invalid event line!");
      e.setFormattedMessage(e.getFormat() );
      THROW_FORMAT(e);
      return 0;
   }
}

void CSCVIS16CardImp::disconnectAllSyncEvents()
{
    clearRoutes();
	m_vecRoutes.clear();
}

void CSCVIS16CardImp::convertEventLines(const std::set<csc::UINT32>&setEventLines, bool isSrc, 
                                        std::set<CSCVIS16ExtTriggerLine>& tmpEventLines)
{
   int lineOffset = isSrc?Trig_Out0:Trig_In0;
   std::set<csc::UINT32>::const_iterator it;
   int value;
#ifdef VISDEBUG
  if (m_debugLevel > 1)
    cout << "Converting event lines: ";
#endif
   for(it = setEventLines.begin();it != setEventLines.end();++it) {
      value = (*it);
      tmpEventLines.insert(static_cast<CSCVIS16ExtTriggerLine>(value+lineOffset));
#ifdef VISDEBUG
    if (m_debugLevel > 1)
      cout << " " << value << "=" << (value+lineOffset);
#endif
  }
#ifdef VISDEBUG
  if (m_debugLevel > 1)
    cout << endl;
#endif
}

void CSCVIS16CardImp::printRoutingState()
{
   cout << endl;
   cout << "Routing Overview - slot=" << m_uiSlot << endl ; 
   cout << "***************************************************************************************" << endl;
   cout << "Allocated Trigger Lines =";
   std::set<vis16::CSCVIS16TriggerLine>::iterator pTrgLines;
   for(pTrgLines = m_allocatedTriggerLines.begin(); pTrgLines != m_allocatedTriggerLines.end();++pTrgLines) {
      cout << " " << *pTrgLines;
   }
   cout << endl;
   cout << "Free Trigger Lines =";
   for(pTrgLines = m_freeTriggerLines.begin(); pTrgLines != m_freeTriggerLines.end();++pTrgLines) {
      cout << " " << *pTrgLines;
   }
   cout << endl;
   cout << "Allocated External Event Lines =";
   std::set<vis16::CSCVIS16ExtTriggerLine>::iterator pEl;
   for(pEl = m_allocatedExtTriggerLines.begin(); pEl != m_allocatedExtTriggerLines.end();++pEl) {
      cout << " " << *pEl;
   }
   cout << endl;
   cout << "Free External Event Lines =";
   for(pEl = m_freeExtTriggerLines.begin(); pEl != m_freeExtTriggerLines.end();++pEl) {
      cout << " " << *pEl;
   }
   cout << endl;
   
}

int CSCVIS16CardImp::getBoardVersion()
{
   return m_boardVersion;
}

void CSCVIS16CardImp::getVRangeStored(csc::UINT32 channel, VRange &range)
{
  csc::UINT32 rc = firstRawChannel(channel);
  range = m_channels[rc]->getVRange();
}

void CSCVIS16CardImp::getIClampRangeStored(csc::UINT32 channel, IRange &range)
{
  csc::UINT32 rc = firstRawChannel(channel);
  range = m_channels[rc]->getIRange();
}

void CSCVIS16CardImp::getMeasModeStored(csc::UINT32 channel, vis16::CSCVIS16MeasMode &source)
{
  csc::UINT32 rc = firstRawChannel(channel);
  source = m_channels[rc]->getMeasMode();
}

void CSCVIS16CardImp::getMultipleStored(csc::UINT32 channel, csc::UINT32 &multiple)
{
  csc::UINT32 rc = firstRawChannel(channel);
  multiple = m_channels[rc]->getSampleCount();
}

bool CSCVIS16CardImp::compareVRange(VRange val)
{
  FOR_EACH_CHANNEL
    if (val != m_channels[ch]->getVRange())
      return false;
  return true;
}

double CSCVIS16CardImp::compareIRange(IRange val)
{
  static double delayLong = 3e-3, delayshort = 7.5e-4;
  double delay = 0.0;
  FOR_EACH_CHANNEL {
    IRange oldRange = m_channels[ch]->getIRange();
    if (val != oldRange) {
      // delay is delayLong if range changes from or to 300nA and 3uA, otherwise delayshort
      double newDelay = (val == I300n || val == I3u || oldRange == I300n || oldRange == I3u) ? delayLong : delayshort;
      if (newDelay > delay)
        delay = newDelay; // keep max of delay
      if (delay >= delayLong)
        break; // no need to continue looping, already got longest delay
    }
  }
  return delay;
}
