/*************************************************************************\
* (c) Copyright 2018-2018, Xcerra                                         *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Xcerra.  Unless otherwise agreed to in       *
*   writing by Xcerra, you have no license to use or exploit this         *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Xcerra.                 *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "mp_digital.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/mp_digital/pattern_support/MP_Pattern.h"
#include "support_lib/port_support/PortRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "config/phx_mp1/MP1BoardCalData.h"
#include "dcvFindLib.h"
#include "utl_PinML.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"  // for use in diag mode only

//#define DEBUG_MP_FIXTURE_CAL
#ifdef DEBUG_MP_FIXTURE_CAL
static int showDebug(1);
#else
static int showDebug(0);
#endif

//static MP_DIGITAL_DRIVER *mp_digital_driver = NULL;
//static UTL_PROPERTY_MANAGER *prop_manager = NULL;
//extern int MP_DIGITAL_DRIVER::MP1_HWType;
//extern MP_DIGITAL_DRIVER *MP_DIGITAL_DRIVER::driver;
using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;
using namespace std;

namespace {
  const double _Port2Port_RANGE(5.0e-9);
  const double _Port2Port_LSB (_Port2Port_RANGE/(TX_PORT2PORT_DESKEW_VAL+1)); // each LSB is approximately 1.220703125pS (5.0e-9/4096)
 
  // Fixture cal limits.
  const double _Port2Port_Delta_Max(1.0e-9); // maximum Port2Port trace differences within a board
  const double _Pin2Pin_Delta_Max(450.0e-12);// maximum Pin2Pin trace differences within a Port
  // TODO:  discuss what max trace length value should be.  3.0ns is not
  // enough.
  const double _TraceLength_Max(5.0e-9);// maximum trace length
  const double _Pin2Pin_HWVal_Max(900.0e-12);// maximum value that can be programmed on the Pin2Pin delay registers(Tx, Rx, Ena).
  const double tdr_accuracy(50.0e-12); // one-sided accuracy of the TDR measurement (i.e. +/- 100ps)

  struct MPT_pinGroupInfoComp {
     std::map<int, signed int> clkDly;       //Current RX_PORT2PORT_DELAY values per group
     std::map<int, signed int> initFailCnt;  //Initial fail count values per group
     std::map<int, signed int> failCnt;      //Current fail count per group
     std::map<int, signed int> numPins;      //Number of pins in the current group
     std::map<int, unsigned int> failMask;  //Mask used for fail counter per group
     std::map<int, unsigned int> maxFails;   //Max fails expected per group
     std::map<int, unsigned int> firstTrans; //Port delay where first transition found
     std::map<int, unsigned int> lastTrans; //Port delay where last transition found
     std::map<int, bool> dlogDone; //Has this pin been datalogged?
     std::map<int, bool> portDone; //Is this port done?
     std::map<int, bool> bitCellTweak; //Is this port done?
     utl_IPinML pinSet;
  };

  typedef map <int, MPT_pinGroupInfoComp > sltGrp;
  sltGrp & getSlotGroups() {
    static sltGrp _slotGroups;
    return _slotGroups;
  }
  //This will be used to access pin groups with each
  //group[x] having all group[x] pins for all slots.
  //                     slot  0       1,        etc.
  //   slotGroups[0].pinSet =  0..11,   84..95,  etc.
  //   slotGroups[1].pinSet = 12..23,   96..107, etc.
  //   slotGroups[2].pinSet = 24..35,  108..119, etc.
  //   slotGroups[3].pinSet = 36..47,  120..131, etc.
  //   slotGroups[4].pinSet = 48..59,  132..143, etc.
  //   slotGroups[5].pinSet = 60..71,  144..155, etc.
  //   slotGroups[6].pinSet = 72..83,  156..167, etc.

  struct MPT_pinDlyInfo {
    std::map<int, signed int> pathFD;   //Current FD values per pin
    std::map<int, signed int> pathFEA;  //Current FEA values per pin
    std::map<int, signed int> failCnt;  //Current fail count values per pin
    std::map<int, bool> dlogDone; //Has this pin been datalogged?
    std::map<int, bool> pinOK;    //Is pin OK?
    std::map<int, bool> pinDone;  //Is pin Done?
    std::map<int, unsigned> rx_t0_offset_cm;  //Coarse search result
    std::map<int, bool> rx_port2port_deskew;  //Coarse search result
    std::map<int, signed int> transPt;  //Transition point
    utl_IPinML pinSet;
  };

  typedef map < int, MPT_pinDlyInfo > pinDat;
  pinDat & getPinDelayData() {
    static pinDat _pinDelayData;
    return _pinDelayData;
  }
  //This will be used to keep track of the fail
  //counts and vernier delay values
  //The pins are in the same groups as
  //slotGroups above.

  const unsigned int RX_PORT2PORT_DEFAULT = 0x333;  //approx 1nS
  const unsigned int RX_PORT2PORT_MAX = 0x1000;  //approx 5nS
  const unsigned int RX_T0_OFFSET_CM_MAX = 0xFFFF;  //approx 80nS
  unsigned capMemAddr = 0;
  //unsigned capMemDepth = 4096;
  unsigned capMemDepth = 0;
  const unsigned EXPECT_FAILS = 30;
  const double COMP_ALIGN_COMP_LEVEL = 2.25;
  const double COMP_ALIGN_VIH_PULSE = 3.00;
  const double COMP_ALIGN_VIL_LEVEL = 0.00;
  const double COMP_ALIGN_VTT_LEVEL = COMP_ALIGN_COMP_LEVEL;
  unsigned int COMP_ALIGN_RTD = 39;
  double timeSysLSB = 1.220703125e-12;   // in seconds

  // Channels to skip for fixture cal.  The negative side of each
  // differential pair is skipped, and there are also some pins that are
  // disabled for user patterns.
  std::set<int> skipList = {9, 11, 21, 23, 33, 35, 45, 47,
      57, 59, 68, 69, 71, 80, 81, 83};

  // Key is slot, channel, and VOH flag.  Second is the TDR measurement at
  // that VOH level.  VOH is stored as an int (enum, 0 == incident, 1 ==
  // reflected), to avoid rounding error.
  typedef enum {
      incidentEdge = 0,
      reflectedEdge = 1
  } edgeType;
  typedef std::tuple<int,int,edgeType> mapkey;
  typedef std::map<mapkey, double> tdrPerPinMap;
  tdrPerPinMap & tdrPerPin() {
    static tdrPerPinMap _tdrPerPin;
    return _tdrPerPin;
  };
  tdrPerPinMap & loadboardRemovedTDR()  {
    static tdrPerPinMap _loadboardRemovedTDR;
    return _loadboardRemovedTDR;
  }
  tdrPerPinMap & loadboardInstalledTDR() {
    static tdrPerPinMap _loadboardInstalledTDR;
    return _loadboardInstalledTDR;
  }

  // wait for a hardware-synchronized delay.
  // Args:
  //   rsrc - resources (channels or slots) that need the delay
  //   dly  - delay in microseconds
  void hdwDelay(Core::Resource rsrc, unsigned dly)
  {
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
          const Core::ResourceItem &rItem((*sItr).getFirstResourceItem());
          // need to get the regBus for the current slot & segment
          Core::RegisterBus &regBus(rItem.getRegisterBus());
          Core::Register &reg(hwc.getRegister());
          reg.setRegisterBus( regBus );
          hwc.usDelay() |= reg.getTag(dly).get();
      }
      hwc.usDelay().wait();  // wait for queued delays on all segments
  }

  bool isSim()
  {
    return (Core::TesterBus::TesterItf::isSimMode());
  }

}

// ---------------------------------------------------------------------------
// MP_CAL_FIXTURE property handler class
// ---------------------------------------------------------------------------

// Define data structures used for caching register values for save & restore.
// Key is testerbus resource num, second is register data (value).
typedef std::map<int, int> perPinRegDataMap;
// Key is testerbus resource num, second is hydrant data (value array).
typedef std::map<int, std::vector<unsigned int> > hydrantDataMap;


class MP_BASE_CAL_FIXTURE : public UTL_PROPERTY_STRUCT_PINML
{
public:
    MP_BASE_CAL_FIXTURE (DIGITAL_PR propertyType) :
  UTL_PROPERTY_STRUCT_PINML (propertyType, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE))
    {}

    ~MP_BASE_CAL_FIXTURE() {}
   
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) {}
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) {}
        void loadCalfileV(const utl_IPinML &iPins);
    void savePatternMem(const utl_IPinML &pins);
    void restorePatternMem(const utl_IPinML &pins);
    void saveLevelsAndTiming(const utl_IPinML &pins);
    void restoreLevelsAndTiming(const utl_IPinML &pins);
    bool notifyToRemoveLB();
    bool notifyToInstallLB();

    void initPinGroups(const utl_IPinML& iPins);
    void seqSetup(Core::Resource &rsrc);
    void loadPat(const utl_IPinML& iPins);
    void initPE(const utl_IPinML& iPins);
    void startPat(LTXC::Core::HWContext &hwc, char const *seqName);
    void stopPat(LTXC::Core::HWContext &hwc);
    void edgeSearch(const utl_IPinML& iPins, int cmpFlag,
        double cmpLevel,
        bool LBstatus);
    tdrPerPinMap computePathLengths(const utl_IPinML& iPins);
    void computeLoadboardLengths(const utl_IPinML& iPins,
				 tdrPerPinMap& LBRemovedLengths,
				 tdrPerPinMap& LBInstalledLengths,
				 UTL::FloatM1D& Values,
				 UTL::BoolM1D& PinStats);
    void PreTDRInit(const utl_IPinML &iPins);
    void ExecuteEdgeSearch(const utl_IPinML &iPins, int loadBoard);
    void PostTDR(const utl_IPinML &iPins, UTL::FloatM1D& Values, UTL::BoolM1D& PinStats);
    void LoadToHW (const utl_IPinML &pins, UTL::FloatM1D& Values, UTL::BoolM1D& PinStats);

protected:
    // Caches used for Save and Restore
    hydrantDataMap fixtCalSeqTableData;
    hydrantDataMap pipeAlignSeqTableData;
    hydrantDataMap ioSetData;
    hydrantDataMap fixtCalPatternData;
    hydrantDataMap pipeAlignPatternData;
    hydrantDataMap jumpCache;
    hydrantDataMap rptiData;

    perPinRegDataMap rx_t0_offset_cm_cache;
    perPinRegDataMap t0_offset_cm_cache;
    perPinRegDataMap startup_dly_cache;
    perPinRegDataMap st_lat_dly_cache;
    perPinRegDataMap rt_delay_cache;
    perPinRegDataMap cgen_csr_cache;
    perPinRegDataMap pe_tx_frc_mode_cache;
    perPinRegDataMap vgen_csr_cache;
    perPinRegDataMap cgen_input_filt_csr_cache;
    perPinRegDataMap mpat_csr_cache;
    perPinRegDataMap csc_csr_cache;
    perPinRegDataMap clc_csr_cache;
    perPinRegDataMap csc_data_ptr_cache;
    perPinRegDataMap cgen_data_len_cache;

    perPinRegDataMap rx_t0_offset_pe_cache;
    perPinRegDataMap rx_port2port_deskew_cache;

    perPinRegDataMap pe_tx_frc_cache;
    perPinRegDataMap pin_state_cache;
    perPinRegDataMap pe_ch_da_path_ctl_cache;
    perPinRegDataMap pe_ch_cmp_dly_cache;
    perPinRegDataMap pe_ch_cmp_path_ctl_cache;

    FloatM1D vih_Saved;
    FloatM1D vil_Saved;
    FloatM1D voh_Saved;
    FloatM1D vol_Saved;
    FloatM1D vtt_Saved;
    DigitalDrvModeM1D  DriveMode_Saved;
    DigitalDrvModeM1D  DriveState_Saved;
    DigitalLoadModeM1D load_Mode_Saved;
    ConnectStateM1D    ConnectState_Saved;
    DigitalCmpModeM1D  compare_Mode_Saved;


};
    
class MP_CAL_FIXTURE : public MP_BASE_CAL_FIXTURE
{
public:
    MP_CAL_FIXTURE () : MP_BASE_CAL_FIXTURE(DIGITAL_PR_CAL_FIXTURE)
    {}

    ~MP_CAL_FIXTURE () {}
    
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);


};


class MP_PHASED_FIXTURE_CAL : public MP_BASE_CAL_FIXTURE
{
public:
    MP_PHASED_FIXTURE_CAL () : MP_BASE_CAL_FIXTURE(DIGITAL_PR_PHASED_FIXTURE_CAL)
    {}

    ~MP_PHASED_FIXTURE_CAL() {}
    
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) { /* intentionally blank */ }
};

namespace {
  // These constants come from the pattern file (fixtureCal.pat).  If the
  // pattern changes, this must be updated.
  const unsigned fixtCalSeqTableAddr = 0;      // SegmentList::LoadAddress, must be modulo 4
  const unsigned fixtCalPatternAddr = 0x1500;  // Pattern::LoadAddress, must be modulo 84 decimal
  const unsigned pipeAlignSeqTableAddr = 0x1FD40000;      // SegmentList::LoadAddress, must be modulo 4
  const unsigned pipeAlignPatternAddr = 0x1500;  // Pattern::LoadAddress, must be modulo 84 decimal
};

//This property will load the TDR path lengths to the MP1 HW.
//The MP1 instrument has a per port (common) and a per-pin register .
//The per-Port register will have the common TDR length (which is the max delay for the pins on that port).
//The per-pin will be loaded with the rest of the delays.

void MP_CAL_FIXTURE::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
 UTL_CalibrateFixtureStruct &CS = (UTL_CalibrateFixtureStruct &)value;
 // make a modifiable copy of the cal value struct.
 FloatM1D calValues = CS.Values;
 Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
 Core::Register &reg(hwc.getRegister());

 double calVal(0.0);
 int slot, chan, slotChan;

 utl_IPinMLIter pinItr;
 utl_IRFloatM1DIter FD(calValues, pinItr);

 std::map<int, double> calValMap; // int is the slot# shifted left 16bits | Chan#, path length Value

 //Step1: Loop on all the pins and store the dly values into a map of slot and channel.
 for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {            // transfer length offsets

   const LTXC::Core::ResourceItem &rsrc((*pinItr).GetTesterBusResourceItem());
   slot = rsrc.getSlotId();
   chan = rsrc.getInstrRelativeId();
   calVal = *FD; // TDR length/delay in Seconds
   slotChan=(slot<<16)|chan;
   calValMap[slotChan] = calVal; // LSB=5pS

   if ((calVal < 0.0) || ( calVal > _TraceLength_Max)) {
      CS.PinStats[(*pinItr).GetSite()][(*pinItr).GetPinIndex()] = false;
      CS.Values[(*pinItr).GetSite()][(*pinItr).GetPinIndex()] = UTL_VOID_VALUE;
       char buff[1024];
       snprintf(buff, sizeof(buff),
         "MP_CAL_FIXTURE:: Trace Length is not within loadboard spec.  "
         "Slot=%d, Chan=%d, limits are %ss to %ss, requested trace length is %ss\n",
         slot, chan, feng(0.0), feng(_TraceLength_Max), feng(calVal));
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
         buff, NO_SITES, UTL_VOID, __FILE__, __LINE__);
   }
 }// (pinItr = pins.Begin();

 //Step2: normalize the ports. Determine the common port delay value and program to the per port delay.
 // Then the left over delays goes into the per pin delay.
 // Write the TDR value to HW
   const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
   Core::Resource allClocksRsrcs("MP1_CLOCK");

   for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
     {
       slot    = slotItr.getSlotId();
       Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
       //  Core::Resource firstRsrc =rsrcs.getFirstResourceItem();
       LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(slotItr.getInstrInfo(), Core::InstrCal::FIELD_CAL));

       const Core::Resource &thisSlotRsrcs (*slotItr);
       //thisSlotRsrcs -=allClocksRsrcs;
       //    for (PortRsrcIter portItr(thisSlotRsrcs); !portItr.atEnd(); ++portItr) 

       //Loop on every port and determine the common values for Tx, Atx, Rx ports.
       for (PortRsrcIter pItr(*slotItr); !pItr.atEnd(); ++pItr) 
         {

           bool WroteTxPortToHW=false, WroteATxPortToHW=false; // to keep track if the Port value got written to HW so we don't rewrite again.
           int portNum ( pItr.getInstrRelativeId());
           int portTxAtxNum=portNum*2;
           int txPort2PortStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.drivePort.getElement()[portTxAtxNum].getD()));
           int aTxPort2PortStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.drivePort.getElement()[portTxAtxNum+1].getD()));
           int rxPort2PortStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.comparePort.getElement()[portNum].getD()));
           //const Core::CalData::Element *vernSpanCalAccess = &calData.timing.vernierSpan.drive.getElement()[portNum];

           double maxTraceDlyForThisPortTx= -std::numeric_limits<double>::min();
           double maxTraceDlyForThisPortAtx= -std::numeric_limits<double>::min();
           double minTraceDlyForThisPort= std::numeric_limits<double>::max();
           double minTraceDlyForThisPortAtx= std::numeric_limits<double>::max(); // for limits checking only
          
           //
           //find the common values that will go to the port skew.
           // /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
           // Loop on the Tx pins (0..9) and determine the maximum and the minimum pin delay (common delay) for this port.
           Core::Resource txChanRsrcs(*pItr);
           txChanRsrcs -= allClocksRsrcs;  //remove clock resources (pins 10,11, etc.)
           for (Core::RsrcItemIter rItr(txChanRsrcs); !rItr.atEnd(); ++rItr) {
             slot = rItr.getSlotId();
             chan = rItr.getInstrRelativeId();
             slotChan=(slot<<16)|chan;
             double calTmp = calValMap[slotChan];

            if (maxTraceDlyForThisPortTx < calValMap[slotChan])
               maxTraceDlyForThisPortTx=calValMap[slotChan];
             if (minTraceDlyForThisPort > calValMap[slotChan])
               minTraceDlyForThisPort=calValMap[slotChan];

            if (showDebug)
            {
              printf("MP_CAL_FIXTURE::Write -- Fixture cal value for slot %d chan %d = %e\n", slot, chan, calValMap[slotChan]);
            }
           }

           // check the delta between pins within a port:
           if ((maxTraceDlyForThisPortTx -minTraceDlyForThisPort) > _Pin2Pin_Delta_Max){
             char buff[1024];
             snprintf(buff, sizeof(buff), 
               "MP_CAL_FIXTURE:: Delta between Data pins within a port is too large.  "
               "The MP1 instrument supports a finite variance trace length across the data pins of a port.  "
               "The MP1 board in slot: %d, port: %d, exceeds the maximum allowed variance of: %ss.  "
               "Shortest trace length found: %ss, longest trace length found: %ss, variance: %ss.  "
               "Note the trace length value is a combination of the internal trace length of the "
               "instrument and user trace length provided by fixture calibration.\n",
               slot, portNum, feng(_Pin2Pin_Delta_Max),
               feng(minTraceDlyForThisPort), feng(maxTraceDlyForThisPortTx),
               feng(maxTraceDlyForThisPortTx -minTraceDlyForThisPort));
             UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
               buff, NO_SITES, UTL_VOID, __FILE__, __LINE__);
           }

          // Loop on the ATx pins (10,11 or 22,23..) and determine the maximum and the minimum pin delay (common delay) for this port.
           // The minimum is for the whole port (pins: 0-11,..). It is carried over from the ATx channels.
           Core::Resource aTxChanRsrcs(*pItr);
           aTxChanRsrcs &= allClocksRsrcs;  //remove clock resources (pins 10,11, etc.)
           for (Core::RsrcItemIter rItr(aTxChanRsrcs); !rItr.atEnd(); ++rItr) {
             slot = rItr.getSlotId();
             chan = rItr.getInstrRelativeId();
             slotChan=(slot<<16)|chan;
             double calTmp = calValMap[slotChan];

             if (maxTraceDlyForThisPortAtx < calValMap[slotChan])
               maxTraceDlyForThisPortAtx=calValMap[slotChan];
             if (minTraceDlyForThisPort > calValMap[slotChan])
               minTraceDlyForThisPort=calValMap[slotChan];
             if (minTraceDlyForThisPortAtx > calValMap[slotChan])
               minTraceDlyForThisPortAtx=calValMap[slotChan];

             if (showDebug)
             {
               printf("MP_CAL_FIXTURE::Write -- Fixture cal value for slot %d chan %d = %e\n", slot, chan, calValMap[slotChan]); 
             }
           }

           // check the delta between pins within a port:
           if ((maxTraceDlyForThisPortAtx -minTraceDlyForThisPortAtx) > _Pin2Pin_Delta_Max){
             char buff[1024];
             snprintf(buff, sizeof(buff), 
               "MP_CAL_FIXTURE:: Delta between clock pins within a port is too large.  "
               "The MP1 instrument supports a finite variance trace length across the clock pins of a port.  "
               "The MP1 board in slot: %d, port: %d, exceeds the maximum allowed variance of: %ss.  "
               "Shortest trace length found: %ss, longest trace length found: %ss, variance: %ss.  "
               "Note the trace length value is a combination of the internal trace length of the "
               "instrument and user trace length provided by fixture calibration.\n",
               slot, portNum, feng(_Pin2Pin_Delta_Max),
               feng(minTraceDlyForThisPortAtx), feng(maxTraceDlyForThisPortAtx),
               feng(maxTraceDlyForThisPortAtx - minTraceDlyForThisPortAtx));
             UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
               buff, NO_SITES, UTL_VOID, __FILE__, __LINE__);
           }
           // end find common values////////////////////////////////////////////////////////////////////////////////////////////////////
                     
           // convert to HW value.
           int maxTraceDlyForThisPortHwTx = int ((maxTraceDlyForThisPortTx/_Port2Port_LSB) + 0.5);
           int maxTraceDlyForThisPortHwAtx = int ((maxTraceDlyForThisPortAtx/_Port2Port_LSB) + 0.5);
           int minTraceDlyForThisPortHw = int ((minTraceDlyForThisPort/_Port2Port_LSB) + 0.5); 
           
           int val_TX_PORT2PORT_DESKEW = txPort2PortStoredCalVal - maxTraceDlyForThisPortHwTx;
           int val_ATX_PORT2PORT_DESKEW = aTxPort2PortStoredCalVal - maxTraceDlyForThisPortHwAtx;
	   //printf("rxPort2PortStoredCalVal = %d\n", rxPort2PortStoredCalVal);
           int val_RX_PORT2PORT_DESKEW = rxPort2PortStoredCalVal + minTraceDlyForThisPortHw;

	   //printf("plus minTraceDlyForThisPortHw of %d, val_RX_PORT2PORT_DESKEW = %d\n", minTraceDlyForThisPortHw, val_RX_PORT2PORT_DESKEW);

	   // sanity check the per port value.
           // fail if the value of port2port is not valid.
           if(( (val_TX_PORT2PORT_DESKEW <=TX_PORT2PORT_DESKEW_VAL) && (val_TX_PORT2PORT_DESKEW  >=0x0) )&&
              ( (val_ATX_PORT2PORT_DESKEW<=TX_PORT2PORT_DESKEW_VAL) && (val_ATX_PORT2PORT_DESKEW >=0x0) )&&
              ( (val_RX_PORT2PORT_DESKEW <=RX_PORT2PORT_DESKEW_VAL) && (val_RX_PORT2PORT_DESKEW >=0x0) ))
             { 
               reg.setResource(txChanRsrcs);
               reg.write( TX_PORT2PORT_DESKEW,  val_TX_PORT2PORT_DESKEW);
               reg.write( RX_PORT2PORT_DESKEW,  val_RX_PORT2PORT_DESKEW);

               reg.setResource(aTxChanRsrcs);
               reg.write( TX_PORT2PORT_DESKEW,  val_ATX_PORT2PORT_DESKEW);

	       calData.timing.fixtureCalCache.fixtureTxPortToPort.accessElement()[portNum].setI(val_TX_PORT2PORT_DESKEW);
	       calData.timing.fixtureCalCache.fixtureAtxPortToPort.accessElement()[portNum].setI(val_ATX_PORT2PORT_DESKEW);
	       calData.timing.fixtureCalCache.fixtureRxPortToPort.accessElement()[portNum].setI(val_RX_PORT2PORT_DESKEW);

               if (showDebug){
                 std::cout <<"\nS"<< slot<<".Port"<<portNum<< " Port2Port Caldata Read from Cal File:"
                           <<std::hex <<" txPort2PortStoredCalVal =0x" <<txPort2PortStoredCalVal<<"("<<std::dec<<txPort2PortStoredCalVal
                           <<std::hex <<") aTxPort2PortStoredCalVal =0x" <<aTxPort2PortStoredCalVal<<"("<<std::dec<<aTxPort2PortStoredCalVal
                           <<std::hex <<") rxPort2PortStoredCalVal =0x" <<rxPort2PortStoredCalVal<<"("<<std::dec<<rxPort2PortStoredCalVal<<")"
                           <<std::endl;
                 std::cout <<"\nS"<< slot<<".Port"<<portNum<< " Port2Port Trace Length in Sec Max and Min:"
                           <<" maxTraceDlyForThisPortTx =" <<maxTraceDlyForThisPortTx
                           <<" maxTraceDlyForThisPortAtx =" <<maxTraceDlyForThisPortAtx
                           <<" minTraceDlyForThisPort =" <<minTraceDlyForThisPort
                           <<std::endl;
                 std::cout <<"\nS"<< slot<<".Port"<<portNum<< " Port2Port Trace Length Hw Max and Min:"
                           <<std::hex <<" maxTraceDlyForThisPortHwTx =0x" <<maxTraceDlyForThisPortHwTx<<"("<<std::dec<<maxTraceDlyForThisPortHwTx
                           <<std::hex <<") maxTraceDlyForThisPortHwAtx =0x" <<maxTraceDlyForThisPortHwAtx<<"("<<std::dec<<maxTraceDlyForThisPortHwAtx
                           <<std::hex <<") minTraceDlyForThisPortHw =0x" <<minTraceDlyForThisPortHw<<"("<<std::dec<<minTraceDlyForThisPortHw<<")"
                           <<std::endl;
                 std::cout <<"\nS"<< slot<<".Port"<<portNum<< " Port2Port saved to HW:"
                           <<std::hex <<"  val_TX_PORT2PORT_DESKEW=0x" <<val_TX_PORT2PORT_DESKEW<<"("<<std::dec<<val_TX_PORT2PORT_DESKEW
                           <<std::hex <<") val_ATX_PORT2PORT_DESKEW =0x" <<val_ATX_PORT2PORT_DESKEW<<"("<<std::dec<<val_ATX_PORT2PORT_DESKEW
                           <<std::hex <<") val_RX_PORT2PORT_DESKEW =0x" <<val_RX_PORT2PORT_DESKEW<<"("<<std::dec<<val_RX_PORT2PORT_DESKEW<<")"
                           <<std::endl;
               }

//=================================== 
	       int rxMin = 10000;
	       int minRxChan = -1;
	       //printf("min trace delay = %e\n", minTraceDlyForThisPort);

	       //Loop on all pins in the port and find which RX pin goes the
	       //most negative
               for (Core::RsrcItemIter rItr(*pItr); !rItr.atEnd(); ++rItr) {
		   slot = rItr.getSlotId();
		   chan = rItr.getInstrRelativeId();
		   slotChan=(slot<<16)|chan;
		   int modChan = chan % 12;
		   int portNum = chan / 12;
		   if ((modChan == 11) || ((modChan == 9) && (portNum < 5)))
		       continue;
		   Core::Resource ChanRsrc(*rItr);

		   double rxValuePerPin =  calValMap[slotChan] - minTraceDlyForThisPort; // remove the Min port common dly for this pin

		   // Read the current values from the Cal file:
		   int rxPin2PinStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.compare.getElement()[chan].getD()));

		   double rxVernSpanVal= calData.timing.vernierSpan.compare.getElement()[chan].getD();

		   //convert value to PIN vernier bits
		   int rxTraceValuePerPinHw= static_cast<unsigned int> (static_cast<int>((rxValuePerPin/rxVernSpanVal) + 0.5));
		   int rxCombinedValuePerPinHw= (rxPin2PinStoredCalVal & PE_CH_CMP_DLY_CA_FD) - rxTraceValuePerPinHw ;

		   //printf("slot %d, channel %d trace length = %e,  delta from min = %e or %d pin LSBs (%e), RX pin deskew value = %d pin LSBs, combined value = %d\n",
		   //  slot, chan,
		   //  calValMap[slotChan],
		   //  rxValuePerPin,
		   //  rxTraceValuePerPinHw,
		   //  rxVernSpanVal,
		   //  rxPin2PinStoredCalVal & PE_CH_CMP_DLY_CA_FD,
		   //  rxCombinedValuePerPinHw);

                   //Check to see if new minimum
		   if (rxCombinedValuePerPinHw < rxMin)
		   {
		       rxMin = rxCombinedValuePerPinHw;
		       minRxChan = chan;
		       //printf("Found new rxMin 0f %d\n", rxMin);
		   }
	       }  //pin loop
	       //printf("Port RX Min = %d on channel %d\n", rxMin, minRxChan);

	       //get value of RX min in min pin LSBs
	       double dbl_rxMinVal  = (-rxMin) * calData.timing.vernierSpan.compare.getElement()[minRxChan].getD();

	       //convert to port LSbs
	       int rxPortTweek = dbl_rxMinVal / 1.220703125e-12;

	       //printf("ORIG val_RX_PORT2PORT_DESKEW = %d\n", val_RX_PORT2PORT_DESKEW);

	       //add into currenet port-to-port deskew and update HW
	       val_RX_PORT2PORT_DESKEW += rxPortTweek;
	       //printf("RX Min Value = %e, rxPortTweek = %d\n", dbl_rxMinVal, rxPortTweek);
	       //printf("NEW val_RX_PORT2PORT_DESKEW = %d\n", val_RX_PORT2PORT_DESKEW);
               reg.setResource(txChanRsrcs);
               reg.write( RX_PORT2PORT_DESKEW,  val_RX_PORT2PORT_DESKEW);
	       calData.timing.fixtureCalCache.fixtureRxPortToPort.accessElement()[portNum].setI(val_RX_PORT2PORT_DESKEW);
//=================================== 

               //loop on the pins on this port again and save the perpin data to the HW.
               //The data will be the (maxDly - pindly).
               for (Core::RsrcItemIter rItr(*pItr); !rItr.atEnd(); ++rItr) {
                 slot = rItr.getSlotId();
                 chan = rItr.getInstrRelativeId();
                 slotChan=(slot<<16)|chan;
                 int modChan = chan % 12;
                 int portNum = chan / 12;
                 if ((modChan == 11) || ((modChan == 9) && (portNum < 5)))
                     continue;
                 Core::Resource ChanRsrc(*rItr);
                 double maxTraceDlyForThisPort(maxTraceDlyForThisPortTx);

                 if (aTxChanRsrcs.fullyContains(ChanRsrc))
                   maxTraceDlyForThisPort=maxTraceDlyForThisPortAtx;

                 double txValuePerPin = maxTraceDlyForThisPort - calValMap[slotChan]; // remove the Max port common dly for this pin
                 double rxValuePerPin =  calValMap[slotChan] - minTraceDlyForThisPort; // remove the Min port common dly for this pin

                 // Read the current values from the Cal file:
                 int txPin2PinStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.drive.getElement()[chan].getD()));
                 int txEnaPin2PinStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.enable.getElement()[chan].getD()));
                 int rxPin2PinStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.compare.getElement()[chan].getD()));

                 double txVernSpanVal= calData.timing.vernierSpan.drive.getElement()[chan].getD();
                 double enVernSpanVal= calData.timing.vernierSpan.enable.getElement()[chan].getD();
                 double rxVernSpanVal= calData.timing.vernierSpan.compare.getElement()[chan].getD();

                 //convert value to vernier bits
                 int txTraceValuePerPinHw= static_cast<unsigned int> (static_cast<int>((txValuePerPin/txVernSpanVal) + 0.5)); 
                 int rxTraceValuePerPinHw= static_cast<unsigned int> (static_cast<int>((rxValuePerPin/rxVernSpanVal) + 0.5));
                 
                 int txCombinedValuePerPinHw= txPin2PinStoredCalVal + txTraceValuePerPinHw ;
                 int txEnaCombinedValuePerPinHw= (txEnaPin2PinStoredCalVal & PE_CH_EN_DLY_EN_FD) + txTraceValuePerPinHw ; // add the trace value to the enable also
                 int rxCombinedValuePerPinHw= (rxPin2PinStoredCalVal & PE_CH_CMP_DLY_CA_FD) - rxTraceValuePerPinHw ;
		 //add RX min value to rxPin2PinStoredCalVal
		 if (rxMin < 0)
		 {
		     //printf("Adding %e (%d) to channel %d value of %d\n", dbl_rxMinVal, rxMin, chan, rxCombinedValuePerPinHw);
		     rxCombinedValuePerPinHw += (-rxMin);
		 }

		 //printf("Channel %d final rxCombinedValuePerPinHw = %d\n", chan, rxCombinedValuePerPinHw);
                
               if (showDebug){
                 std::cout <<"\nS"<< slot<<"."<<chan<< " Pin2Pin Caldata Read from Cal File:"
                           <<std::hex <<"  txPin2PinStoredCalVal=0x" <<txPin2PinStoredCalVal<<"("<<std::dec<<txPin2PinStoredCalVal
                           <<std::hex <<") txEnaPin2PinStoredCalVal =0x" <<txEnaPin2PinStoredCalVal<<"("<<std::dec<<txEnaPin2PinStoredCalVal
                           <<std::hex <<") rxPin2PinStoredCalVal =0x" <<rxPin2PinStoredCalVal<<"("<<std::dec<<rxPin2PinStoredCalVal<<")"
                           <<std::endl;
                 std::cout <<"\nS"<< slot<<"."<<chan<< " Pin2Pin Trace Length:"
                           <<" txVernSpanVal =" << txVernSpanVal
                           <<" rxVernSpanVal =" << rxVernSpanVal
                           <<" trace length =" <<calValMap[slotChan]
                           <<" Normalized txValuePerPin =" <<txValuePerPin<<" Normalized rxValuePerPin =" <<rxValuePerPin
                           <<" maxDlyPortTx=" << maxTraceDlyForThisPortTx <<" maxTraceDlyForThisPortAtx=" << maxTraceDlyForThisPortAtx<<" minDlyPort="<< minTraceDlyForThisPort
                           <<" Normalized txTraceValuePerPinHw =0x" <<txTraceValuePerPinHw<<"("<<std::dec<<txTraceValuePerPinHw
                           <<std::hex <<") Normalized rxTraceValuePerPinHw =0x" <<rxTraceValuePerPinHw<<"("<<std::dec<<rxTraceValuePerPinHw<<")"
                           <<std::endl;

                 std::cout <<"\nS"<< slot<<"."<<chan<< " Pin2Pin saved to HW:"
                           <<std::hex <<"  TX_PIN2PIN_DESKEW=0x" <<txCombinedValuePerPinHw<<"("<<std::dec<<txCombinedValuePerPinHw
                           <<std::hex <<") PE_CH_EN_DLY =0x" <<txEnaCombinedValuePerPinHw<<"("<<std::dec<<txEnaCombinedValuePerPinHw
                           <<std::hex <<") PE_CH_CMP_DLY =0x" <<rxCombinedValuePerPinHw<<"("<<std::dec<<rxCombinedValuePerPinHw<<")"
                           <<std::endl;
               }
                 
                 // convert the HW values to float to check the limits in seconds.
                 double txCombinedValuePerPinSec= (txCombinedValuePerPinHw * txVernSpanVal);
                 double txEnaCombinedValuePerPinSec= (txEnaCombinedValuePerPinHw * enVernSpanVal);
                 double rxCombinedValuePerPinSec= (rxCombinedValuePerPinHw * rxVernSpanVal);

                 if ( ((txCombinedValuePerPinSec<=_Pin2Pin_HWVal_Max) &&(txCombinedValuePerPinSec>=0)) &&
                      ((txEnaCombinedValuePerPinSec<=_Pin2Pin_HWVal_Max) &&(txEnaCombinedValuePerPinSec>=0)) &&
                      ((rxCombinedValuePerPinSec<=_Pin2Pin_HWVal_Max) &&(rxCombinedValuePerPinSec>=0x0)))
                   { 
                     Core::HWContext::ResourcePusher pushit(hwc, *rItr);
                     reg.setResource(hwc.getResource());

                     reg.write( TX_PIN2PIN_DESKEW,  txCombinedValuePerPinHw);
                     reg.write( PE_CH_EN_DLY,  txEnaCombinedValuePerPinHw | PE_CH_EN_DLY_EN_FD_WE );
                     reg.write( PE_CH_CMP_DLY,  rxCombinedValuePerPinHw |  PE_CH_CMP_DLY_CA_FD_WE);

                   }
                 else{
                   char buff[1024];
                   snprintf(buff, sizeof(buff),
                     "MP_CAL_FIXTURE:: Hardware adjustment limits exceeded.  "
                     " Slot=%d Chan=%d limit=%ss"
                     ", requested TX pin-to-pin adjustment=%ss"
                     ", requested Enable pin-to-pin adjustment=%ss"
                     ", requested Compare pin-to-pin adjustment=%ss"
                     ", max trace delay for port=%ss, min trace delay for port=%ss"
                     ", TX per pin=%ss, RX per pin=%ss, TX Vernier span value=%ss"
		     ", EN Vernier span value=%ss, RX Vernier span value=%ss.  \n",
                     slot, chan,
                     feng(_Pin2Pin_HWVal_Max), feng(txCombinedValuePerPinSec),
                     feng(txEnaCombinedValuePerPinSec), feng(rxCombinedValuePerPinSec),
                     feng(maxTraceDlyForThisPort ), feng(minTraceDlyForThisPort),
		     feng(txValuePerPin), feng(rxValuePerPin), feng(txVernSpanVal),
		     feng(enVernSpanVal), feng(rxVernSpanVal)
                     );
                   UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                     buff, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                 }
               }
             }// if(( (maxTraceDlyForThisPort<)..
         }
       calData.timing.fixtureCalCache.writeFixtureDataToHw(hwc);
       // This prevents complaints from cal expiration checker.  Since the
       // DateStamp is set only when the cal file is written, and fixture cal
       // data are not written to the cal file, we mark the fixture cal cache
       // as Inactive (i.e  cal expiration checking is n/a).
       calData.timing.fixtureCalCache.markForUpdate(Core::CalData::Element::Inactive);
     }
}

void MP_BASE_CAL_FIXTURE::loadCalfileV(const utl_IPinML &iPins)
{
  if (showDebug)
    cout << __PRETTY_FUNCTION__ << endl;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, (*sItr));
    LTXC::MP1::MP1BoardCalData *calData = 0;
    calData = &MP1::MP1BoardCalData::reference(*(sItr.currInstrInfo()), Core::InstrCal::READONLY_CAL, false /*force reload? */);
    calData->writeDataToHw(hwc);  // load cal data to hardware
  }

}

void MP_BASE_CAL_FIXTURE::LoadToHW (const utl_IPinML &pins,
				    UTL::FloatM1D& Values,
				    UTL::BoolM1D& PinStats)
{
    FloatM1D calValues = Values;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    double calVal(0.0);
    int slot, chan, slotChan;

    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter FD(calValues, pinItr);

    std::map<int, double> calValMap; // int is the slot# shifted left 16bits | Chan#, path length Value
    
    //Step1: Loop on all the pins and store the dly values into a map of slot and channel.
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {            // transfer length offsets

	const LTXC::Core::ResourceItem &rsrc((*pinItr).GetTesterBusResourceItem());
	slot = rsrc.getSlotId();
	chan = rsrc.getInstrRelativeId();
	calVal = *FD; // TDR length/delay in Seconds
	slotChan=(slot<<16)|chan;
	calValMap[slotChan] = calVal; // LSB=5pS
	
	if ((calVal < 0.0) || ( calVal > _TraceLength_Max)) {
	    PinStats[(*pinItr).GetSite()][(*pinItr).GetPinIndex()] = false;
	    Values[(*pinItr).GetSite()][(*pinItr).GetPinIndex()] = UTL_VOID_VALUE;
	    char buff[1024];
	    snprintf(buff, sizeof(buff),
		     "MP_CAL_FIXTURE:: Trace Length is not within loadboard spec.  "
		     "Slot=%d, Chan=%d, limits are %ss to %ss, requested trace length is %ss\n",
		     slot, chan, feng(0.0), feng(_TraceLength_Max), feng(calVal));
	    UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
			     buff, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}
    }// (pinItr = pins.Begin();
    
    //Step2: normalize the ports. Determine the common port delay value and program to the per port delay.
    // Then the left over delays goes into the per pin delay.
    // Write the TDR value to HW
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    Core::Resource allClocksRsrcs("MP1_CLOCK");
    
    for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)	{
	slot    = slotItr.getSlotId();
	Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
	//  Core::Resource firstRsrc =rsrcs.getFirstResourceItem();
	LTXC::MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(slotItr.getInstrInfo(), Core::InstrCal::FIELD_CAL));
	
	const Core::Resource &thisSlotRsrcs (*slotItr);
	//thisSlotRsrcs -=allClocksRsrcs;
	//    for (PortRsrcIter portItr(thisSlotRsrcs); !portItr.atEnd(); ++portItr) 
	
	//Loop on every port and determine the common values for Tx, Atx, Rx ports.
	for (PortRsrcIter pItr(*slotItr); !pItr.atEnd(); ++pItr)    {
	    
	    bool WroteTxPortToHW=false, WroteATxPortToHW=false; // to keep track if the Port value got written to HW so we don't rewrite again.
	    int portNum ( pItr.getInstrRelativeId());
	    int portTxAtxNum=portNum*2;
	    int txPort2PortStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.drivePort.getElement()[portTxAtxNum].getD()));
	    int aTxPort2PortStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.drivePort.getElement()[portTxAtxNum+1].getD()));
	    int rxPort2PortStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.comparePort.getElement()[portNum].getD()));
	    //const Core::CalData::Element *vernSpanCalAccess = &calData.timing.vernierSpan.drive.getElement()[portNum];
	    
	    double maxTraceDlyForThisPortTx= -std::numeric_limits<double>::min();
	    double maxTraceDlyForThisPortAtx= -std::numeric_limits<double>::min();
	    double minTraceDlyForThisPort= std::numeric_limits<double>::max();
	    double minTraceDlyForThisPortAtx= std::numeric_limits<double>::max(); // for limits checking only
	    
	    //
	    //find the common values that will go to the port skew.
	    // /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	    // Loop on the Tx pins (0..9) and determine the maximum and the minimum pin delay (common delay) for this port.
	    Core::Resource txChanRsrcs(*pItr);
	    txChanRsrcs -= allClocksRsrcs;  //remove clock resources (pins 10,11, etc.)
	    for (Core::RsrcItemIter rItr(txChanRsrcs); !rItr.atEnd(); ++rItr) {
		slot = rItr.getSlotId();
		chan = rItr.getInstrRelativeId();
		slotChan=(slot<<16)|chan;
		double calTmp = calValMap[slotChan];
		
		if (maxTraceDlyForThisPortTx < calValMap[slotChan])
		    maxTraceDlyForThisPortTx=calValMap[slotChan];
		if (minTraceDlyForThisPort > calValMap[slotChan])
		    minTraceDlyForThisPort=calValMap[slotChan];
		
		if (showDebug)    {
		    printf("MP_CAL_FIXTURE::Write -- Fixture cal value for slot %d chan %d = %e\n", slot, chan, calValMap[slotChan]);
		}
	    }
	    
	    // check the delta between pins within a port:
	    if ((maxTraceDlyForThisPortTx -minTraceDlyForThisPort) > _Pin2Pin_Delta_Max){
		char buff[1024];
		snprintf(buff, sizeof(buff), 
			 "MP_CAL_FIXTURE:: Delta between Data pins within a port is too large.  "
			 "The MP1 instrument supports a finite variance trace length across the data pins of a port.  "
			 "The MP1 board in slot: %d, port: %d, exceeds the maximum allowed variance of: %ss.  "
			 "Shortest trace length found: %ss, longest trace length found: %ss, variance: %ss.  "
			 "Note the trace length value is a combination of the internal trace length of the "
			 "instrument and user trace length provided by fixture calibration.\n",
			 slot, portNum, feng(_Pin2Pin_Delta_Max),
			 feng(minTraceDlyForThisPort), feng(maxTraceDlyForThisPortTx),
			 feng(maxTraceDlyForThisPortTx -minTraceDlyForThisPort));
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
				 buff, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    }
	    
	    // Loop on the ATx pins (10,11 or 22,23..) and determine the maximum and the minimum pin delay (common delay) for this port.
	    // The minimum is for the whole port (pins: 0-11,..). It is carried over from the ATx channels.
	    Core::Resource aTxChanRsrcs(*pItr);
	    aTxChanRsrcs &= allClocksRsrcs;  //remove clock resources (pins 10,11, etc.)
	    for (Core::RsrcItemIter rItr(aTxChanRsrcs); !rItr.atEnd(); ++rItr) {
		slot = rItr.getSlotId();
		chan = rItr.getInstrRelativeId();
		slotChan=(slot<<16)|chan;
		double calTmp = calValMap[slotChan];
		
		if (maxTraceDlyForThisPortAtx < calValMap[slotChan])
		    maxTraceDlyForThisPortAtx=calValMap[slotChan];
		if (minTraceDlyForThisPort > calValMap[slotChan])
		    minTraceDlyForThisPort=calValMap[slotChan];
		if (minTraceDlyForThisPortAtx > calValMap[slotChan])
		    minTraceDlyForThisPortAtx=calValMap[slotChan];
		
		if (showDebug)    {
		    printf("MP_CAL_FIXTURE::Write -- Fixture cal value for slot %d chan %d = %e\n", slot, chan, calValMap[slotChan]); 
		}
	    }
	    
	    // check the delta between pins within a port:
	    if ((maxTraceDlyForThisPortAtx -minTraceDlyForThisPortAtx) > _Pin2Pin_Delta_Max){
		char buff[1024];
		snprintf(buff, sizeof(buff), 
			 "MP_CAL_FIXTURE:: Delta between clock pins within a port is too large.  "
			 "The MP1 instrument supports a finite variance trace length across the clock pins of a port.  "
			 "The MP1 board in slot: %d, port: %d, exceeds the maximum allowed variance of: %ss.  "
			 "Shortest trace length found: %ss, longest trace length found: %ss, variance: %ss.  "
			 "Note the trace length value is a combination of the internal trace length of the "
			 "instrument and user trace length provided by fixture calibration.\n",
			 slot, portNum, feng(_Pin2Pin_Delta_Max),
			 feng(minTraceDlyForThisPortAtx), feng(maxTraceDlyForThisPortAtx),
			 feng(maxTraceDlyForThisPortAtx - minTraceDlyForThisPortAtx));
		UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
				 buff, NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    }
	    // end find common values////////////////////////////////////////////////////////////////////////////////////////////////////
	    
	    // convert to HW value.
	    int maxTraceDlyForThisPortHwTx = int ((maxTraceDlyForThisPortTx/_Port2Port_LSB) + 0.5);
	    int maxTraceDlyForThisPortHwAtx = int ((maxTraceDlyForThisPortAtx/_Port2Port_LSB) + 0.5);
	    int minTraceDlyForThisPortHw = int ((minTraceDlyForThisPort/_Port2Port_LSB) + 0.5); 
	    
	    int val_TX_PORT2PORT_DESKEW = txPort2PortStoredCalVal - maxTraceDlyForThisPortHwTx;
	    int val_ATX_PORT2PORT_DESKEW = aTxPort2PortStoredCalVal - maxTraceDlyForThisPortHwAtx;
	    //printf("rxPort2PortStoredCalVal = %d\n", rxPort2PortStoredCalVal);
	    int val_RX_PORT2PORT_DESKEW = rxPort2PortStoredCalVal + minTraceDlyForThisPortHw;
	    
	    //printf("plus minTraceDlyForThisPortHw of %d, val_RX_PORT2PORT_DESKEW = %d\n", minTraceDlyForThisPortHw, val_RX_PORT2PORT_DESKEW);
	    
	    // sanity check the per port value.
	    // fail if the value of port2port is not valid.
	    if(( (val_TX_PORT2PORT_DESKEW <=TX_PORT2PORT_DESKEW_VAL) && (val_TX_PORT2PORT_DESKEW  >=0x0) )&&
	       ( (val_ATX_PORT2PORT_DESKEW<=TX_PORT2PORT_DESKEW_VAL) && (val_ATX_PORT2PORT_DESKEW >=0x0) )&&
	       ( (val_RX_PORT2PORT_DESKEW <=RX_PORT2PORT_DESKEW_VAL) && (val_RX_PORT2PORT_DESKEW >=0x0) ))	{ 
		reg.setResource(txChanRsrcs);
		reg.write( TX_PORT2PORT_DESKEW,  val_TX_PORT2PORT_DESKEW);
		reg.write( RX_PORT2PORT_DESKEW,  val_RX_PORT2PORT_DESKEW);
		
		reg.setResource(aTxChanRsrcs);
		reg.write( TX_PORT2PORT_DESKEW,  val_ATX_PORT2PORT_DESKEW);
		
		calData.timing.fixtureCalCache.fixtureTxPortToPort.accessElement()[portNum].setI(val_TX_PORT2PORT_DESKEW);
		calData.timing.fixtureCalCache.fixtureAtxPortToPort.accessElement()[portNum].setI(val_ATX_PORT2PORT_DESKEW);
		calData.timing.fixtureCalCache.fixtureRxPortToPort.accessElement()[portNum].setI(val_RX_PORT2PORT_DESKEW);
		
		if (showDebug){
		    std::cout <<"\nS"<< slot<<".Port"<<portNum<< " Port2Port Caldata Read from Cal File:"
			      <<std::hex <<" txPort2PortStoredCalVal =0x" <<txPort2PortStoredCalVal<<"("<<std::dec<<txPort2PortStoredCalVal
			      <<std::hex <<") aTxPort2PortStoredCalVal =0x" <<aTxPort2PortStoredCalVal<<"("<<std::dec<<aTxPort2PortStoredCalVal
			      <<std::hex <<") rxPort2PortStoredCalVal =0x" <<rxPort2PortStoredCalVal<<"("<<std::dec<<rxPort2PortStoredCalVal<<")"
			      <<std::endl;
		    std::cout <<"\nS"<< slot<<".Port"<<portNum<< " Port2Port Trace Length in Sec Max and Min:"
			      <<" maxTraceDlyForThisPortTx =" <<maxTraceDlyForThisPortTx
			      <<" maxTraceDlyForThisPortAtx =" <<maxTraceDlyForThisPortAtx
			      <<" minTraceDlyForThisPort =" <<minTraceDlyForThisPort
			      <<std::endl;
		    std::cout <<"\nS"<< slot<<".Port"<<portNum<< " Port2Port Trace Length Hw Max and Min:"
			      <<std::hex <<" maxTraceDlyForThisPortHwTx =0x" <<maxTraceDlyForThisPortHwTx<<"("<<std::dec<<maxTraceDlyForThisPortHwTx
			      <<std::hex <<") maxTraceDlyForThisPortHwAtx =0x" <<maxTraceDlyForThisPortHwAtx<<"("<<std::dec<<maxTraceDlyForThisPortHwAtx
			      <<std::hex <<") minTraceDlyForThisPortHw =0x" <<minTraceDlyForThisPortHw<<"("<<std::dec<<minTraceDlyForThisPortHw<<")"
			      <<std::endl;
		    std::cout <<"\nS"<< slot<<".Port"<<portNum<< " Port2Port saved to HW:"
			      <<std::hex <<"  val_TX_PORT2PORT_DESKEW=0x" <<val_TX_PORT2PORT_DESKEW<<"("<<std::dec<<val_TX_PORT2PORT_DESKEW
			      <<std::hex <<") val_ATX_PORT2PORT_DESKEW =0x" <<val_ATX_PORT2PORT_DESKEW<<"("<<std::dec<<val_ATX_PORT2PORT_DESKEW
			      <<std::hex <<") val_RX_PORT2PORT_DESKEW =0x" <<val_RX_PORT2PORT_DESKEW<<"("<<std::dec<<val_RX_PORT2PORT_DESKEW<<")"
			      <<std::endl;
		}
		
		//=================================== 
		int rxMin = 10000;
		int minRxChan = -1;
		//printf("min trace delay = %e\n", minTraceDlyForThisPort);
		
		//Loop on all pins in the port and find which RX pin goes the
		//most negative
		for (Core::RsrcItemIter rItr(*pItr); !rItr.atEnd(); ++rItr) {
		    slot = rItr.getSlotId();
		    chan = rItr.getInstrRelativeId();
		    slotChan=(slot<<16)|chan;
		    int modChan = chan % 12;
		    int portNum = chan / 12;
		    if ((modChan == 11) || ((modChan == 9) && (portNum < 5)))
			continue;
		    Core::Resource ChanRsrc(*rItr);
		    
		    double rxValuePerPin =  calValMap[slotChan] - minTraceDlyForThisPort; // remove the Min port common dly for this pin
		    
		    // Read the current values from the Cal file:
		    int rxPin2PinStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.compare.getElement()[chan].getD()));
		    
		    double rxVernSpanVal= calData.timing.vernierSpan.compare.getElement()[chan].getD();
		    
		    //convert value to PIN vernier bits
		    int rxTraceValuePerPinHw= static_cast<unsigned int> (static_cast<int>((rxValuePerPin/rxVernSpanVal) + 0.5));
		    int rxCombinedValuePerPinHw= (rxPin2PinStoredCalVal & PE_CH_CMP_DLY_CA_FD) - rxTraceValuePerPinHw ;
		    
		    //printf("slot %d, channel %d trace length = %e,  delta from min = %e or %d pin LSBs (%e), RX pin deskew value = %d pin LSBs, combined value = %d\n",
		    //  slot, chan,
		    //  calValMap[slotChan],
		    //  rxValuePerPin,
		    //  rxTraceValuePerPinHw,
		    //  rxVernSpanVal,
		    //  rxPin2PinStoredCalVal & PE_CH_CMP_DLY_CA_FD,
		    //  rxCombinedValuePerPinHw);
		    
		    //Check to see if new minimum
		    if (rxCombinedValuePerPinHw < rxMin) {
			rxMin = rxCombinedValuePerPinHw;
			minRxChan = chan;
			//printf("Found new rxMin 0f %d\n", rxMin);
		    }
		}  //pin loop
		//printf("Port RX Min = %d on channel %d\n", rxMin, minRxChan);
		
		//get value of RX min in min pin LSBs
		double dbl_rxMinVal  = (-rxMin) * calData.timing.vernierSpan.compare.getElement()[minRxChan].getD();
		
		//convert to port LSbs
		int rxPortTweek = dbl_rxMinVal / 1.220703125e-12;
		
		//printf("ORIG val_RX_PORT2PORT_DESKEW = %d\n", val_RX_PORT2PORT_DESKEW);
		
		//add into currenet port-to-port deskew and update HW
		val_RX_PORT2PORT_DESKEW += rxPortTweek;
		//printf("RX Min Value = %e, rxPortTweek = %d\n", dbl_rxMinVal, rxPortTweek);
		//printf("NEW val_RX_PORT2PORT_DESKEW = %d\n", val_RX_PORT2PORT_DESKEW);
		reg.setResource(txChanRsrcs);
		reg.write( RX_PORT2PORT_DESKEW,  val_RX_PORT2PORT_DESKEW);
		calData.timing.fixtureCalCache.fixtureRxPortToPort.accessElement()[portNum].setI(val_RX_PORT2PORT_DESKEW);
		//=================================== 
		
		//loop on the pins on this port again and save the perpin data to the HW.
		//The data will be the (maxDly - pindly).
		for (Core::RsrcItemIter rItr(*pItr); !rItr.atEnd(); ++rItr) {
		    slot = rItr.getSlotId();
		    chan = rItr.getInstrRelativeId();
		    slotChan=(slot<<16)|chan;
		    int modChan = chan % 12;
		    int portNum = chan / 12;
		    if ((modChan == 11) || ((modChan == 9) && (portNum < 5)))
			continue;
		    Core::Resource ChanRsrc(*rItr);
		    double maxTraceDlyForThisPort(maxTraceDlyForThisPortTx);
		    
		    if (aTxChanRsrcs.fullyContains(ChanRsrc))
			maxTraceDlyForThisPort=maxTraceDlyForThisPortAtx;
		    
		    double txValuePerPin = maxTraceDlyForThisPort - calValMap[slotChan]; // remove the Max port common dly for this pin
		    double rxValuePerPin =  calValMap[slotChan] - minTraceDlyForThisPort; // remove the Min port common dly for this pin
		    
		    // Read the current values from the Cal file:
		    int txPin2PinStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.drive.getElement()[chan].getD()));
		    int txEnaPin2PinStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.enable.getElement()[chan].getD()));
		    int rxPin2PinStoredCalVal = static_cast<unsigned int>(static_cast<int>(calData.timing.deskew.compare.getElement()[chan].getD()));
		    
		    double txVernSpanVal= calData.timing.vernierSpan.drive.getElement()[chan].getD();
		    double enVernSpanVal= calData.timing.vernierSpan.enable.getElement()[chan].getD();
		    double rxVernSpanVal= calData.timing.vernierSpan.compare.getElement()[chan].getD();
		    
		    //convert value to vernier bits
		    int txTraceValuePerPinHw= static_cast<unsigned int> (static_cast<int>((txValuePerPin/txVernSpanVal) + 0.5)); 
		    int rxTraceValuePerPinHw= static_cast<unsigned int> (static_cast<int>((rxValuePerPin/rxVernSpanVal) + 0.5));
		    
		    int txCombinedValuePerPinHw= txPin2PinStoredCalVal + txTraceValuePerPinHw ;
		    int txEnaCombinedValuePerPinHw= (txEnaPin2PinStoredCalVal & PE_CH_EN_DLY_EN_FD) + txTraceValuePerPinHw ; // add the trace value to the enable also
		    int rxCombinedValuePerPinHw= (rxPin2PinStoredCalVal & PE_CH_CMP_DLY_CA_FD) - rxTraceValuePerPinHw ;
		    //add RX min value to rxPin2PinStoredCalVal
		    if (rxMin < 0) {
			//printf("Adding %e (%d) to channel %d value of %d\n", dbl_rxMinVal, rxMin, chan, rxCombinedValuePerPinHw);
			rxCombinedValuePerPinHw += (-rxMin);
		    }
		    
		    //printf("Channel %d final rxCombinedValuePerPinHw = %d\n", chan, rxCombinedValuePerPinHw);
		    
		    if (showDebug){
			std::cout <<"\nS"<< slot<<"."<<chan<< " Pin2Pin Caldata Read from Cal File:"
				  <<std::hex <<"  txPin2PinStoredCalVal=0x" <<txPin2PinStoredCalVal<<"("<<std::dec<<txPin2PinStoredCalVal
				  <<std::hex <<") txEnaPin2PinStoredCalVal =0x" <<txEnaPin2PinStoredCalVal<<"("<<std::dec<<txEnaPin2PinStoredCalVal
				  <<std::hex <<") rxPin2PinStoredCalVal =0x" <<rxPin2PinStoredCalVal<<"("<<std::dec<<rxPin2PinStoredCalVal<<")"
				  <<std::endl;
			std::cout <<"\nS"<< slot<<"."<<chan<< " Pin2Pin Trace Length:"
				  <<" txVernSpanVal =" << txVernSpanVal
				  <<" rxVernSpanVal =" << rxVernSpanVal
				  <<" trace length =" <<calValMap[slotChan]
				  <<" Normalized txValuePerPin =" <<txValuePerPin<<" Normalized rxValuePerPin =" <<rxValuePerPin
				  <<" maxDlyPortTx=" << maxTraceDlyForThisPortTx <<" maxTraceDlyForThisPortAtx=" << maxTraceDlyForThisPortAtx<<" minDlyPort="<< minTraceDlyForThisPort
				  <<" Normalized txTraceValuePerPinHw =0x" <<txTraceValuePerPinHw<<"("<<std::dec<<txTraceValuePerPinHw
				  <<std::hex <<") Normalized rxTraceValuePerPinHw =0x" <<rxTraceValuePerPinHw<<"("<<std::dec<<rxTraceValuePerPinHw<<")"
				  <<std::endl;
			
			std::cout <<"\nS"<< slot<<"."<<chan<< " Pin2Pin saved to HW:"
				  <<std::hex <<"  TX_PIN2PIN_DESKEW=0x" <<txCombinedValuePerPinHw<<"("<<std::dec<<txCombinedValuePerPinHw
				  <<std::hex <<") PE_CH_EN_DLY =0x" <<txEnaCombinedValuePerPinHw<<"("<<std::dec<<txEnaCombinedValuePerPinHw
				  <<std::hex <<") PE_CH_CMP_DLY =0x" <<rxCombinedValuePerPinHw<<"("<<std::dec<<rxCombinedValuePerPinHw<<")"
				  <<std::endl;
		    }
		    
		    // convert the HW values to float to check the limits in seconds.
		    double txCombinedValuePerPinSec= (txCombinedValuePerPinHw * txVernSpanVal);
		    double txEnaCombinedValuePerPinSec= (txEnaCombinedValuePerPinHw * enVernSpanVal);
		    double rxCombinedValuePerPinSec= (rxCombinedValuePerPinHw * rxVernSpanVal);
		    
		    if ( ((txCombinedValuePerPinSec<=_Pin2Pin_HWVal_Max) &&(txCombinedValuePerPinSec>=0)) &&
			 ((txEnaCombinedValuePerPinSec<=_Pin2Pin_HWVal_Max) &&(txEnaCombinedValuePerPinSec>=0)) &&
			 ((rxCombinedValuePerPinSec<=_Pin2Pin_HWVal_Max) &&(rxCombinedValuePerPinSec>=0x0)))	{ 
			Core::HWContext::ResourcePusher pushit(hwc, *rItr);
			reg.setResource(hwc.getResource());
			
			reg.write( TX_PIN2PIN_DESKEW,  txCombinedValuePerPinHw);
			reg.write( PE_CH_EN_DLY,  txEnaCombinedValuePerPinHw | PE_CH_EN_DLY_EN_FD_WE );
			reg.write( PE_CH_CMP_DLY,  rxCombinedValuePerPinHw |  PE_CH_CMP_DLY_CA_FD_WE);
			
		    }
		    else{
			char buff[1024];
			snprintf(buff, sizeof(buff),
				 "MP_CAL_FIXTURE:: Hardware adjustment limits exceeded.  "
				 " Slot=%d Chan=%d limit=%ss"
				 ", requested TX pin-to-pin adjustment=%ss"
				 ", requested Enable pin-to-pin adjustment=%ss"
				 ", requested Compare pin-to-pin adjustment=%ss"
				 ", max trace delay for port=%ss, min trace delay for port=%ss"
				 ", TX per pin=%ss, RX per pin=%ss, TX Vernier span value=%ss"
				 ", EN Vernier span value=%ss, RX Vernier span value=%ss.  \n",
				 slot, chan,
				 feng(_Pin2Pin_HWVal_Max), feng(txCombinedValuePerPinSec),
				 feng(txEnaCombinedValuePerPinSec), feng(rxCombinedValuePerPinSec),
				 feng(maxTraceDlyForThisPort ), feng(minTraceDlyForThisPort),
				 feng(txValuePerPin), feng(rxValuePerPin), feng(txVernSpanVal),
				 feng(enVernSpanVal), feng(rxVernSpanVal)
				 );
			UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
					 buff, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		    }
		}
	    }// if(( (maxTraceDlyForThisPort<)..
	}
	calData.timing.fixtureCalCache.writeFixtureDataToHw(hwc);
	// This prevents complaints from cal expiration checker.  Since the
	// DateStamp is set only when the cal file is written, and fixture cal
	// data are not written to the cal file, we mark the fixture cal cache
	// as Inactive (i.e  cal expiration checking is n/a).
	calData.timing.fixtureCalCache.markForUpdate(Core::CalData::Element::Inactive);
    }
}



// Save the user patterns, segment order tables, and IO sets, before loading
// the fixture cal pattern.  Restore them afterward.  This does not use
// dmaRead, because most of the hydrants that must be saved don't support it.
void MP_BASE_CAL_FIXTURE::savePatternMem(const utl_IPinML &iPins)
{
  // Save pattern memory for fixture cal pattern
  // (/vobs/diags/instruments/mpt/patterns/fixtureCal.pat) and also for DCV
  // pipe alignment pattern
  // (/vobs/idrivers/support_lib/mp_digital/patterns/searchRxBitShift.pat)

  using namespace std;
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    reg.setResource(sItr.getFirstResourceItem());
    int rnum = sItr.getFirstResourceItem().getRsrcNum();

    // Save sequence table(s).
    {
      // Each SOT entry is 64 bits, so 2 words should be enough for fixture
      // cal.  Using 8 for debug purposes.
      unsigned const SZ = 8;
      reg.write(TXR_DIR_ADR, TXR_DIR_ADR_ADDR & (fixtCalSeqTableAddr << TXR_DIR_ADR_ADDR_OFFSET));
      std::vector<unsigned int> data;
      for (int i=0; i<SZ; ++i)
        data.push_back(static_cast<unsigned int>(reg.read(TXR_DIR_DAT)));
      fixtCalSeqTableData[rnum] = std::move(data);

      // No Scan Segment order tables involved in fixture cal
    }
    {
      // Each SOT entry is 64 bits, so 2 words should be enough for fixture
      // cal.  Using 8 for debug purposes.
      unsigned const SZ = 8;
      reg.write(TXR_DIR_ADR, TXR_DIR_ADR_ADDR & (pipeAlignSeqTableAddr << TXR_DIR_ADR_ADDR_OFFSET));
      std::vector<unsigned int> data;
      for (int i=0; i<SZ; ++i)
        data.push_back(static_cast<unsigned int>(reg.read(TXR_DIR_DAT)));
      pipeAlignSeqTableData[rnum] = std::move(data);

      // No Scan Segment order tables involved in fixture cal
    }

    // Save IO Sets
    {
      // 2 IO sets * 3 words per set = 6 ints
      unsigned const SZ = 6;
      reg.write(IOS_MAP_P, IOS_MAP_P_INC_WE | (IOS_MAP_P_INC_RESET << IOS_MAP_P_INC_OFFSET) |
                           IOS_MAP_P_PTR_WE);// | (IOS_MAP_P_PTR & (0 << IOS_MAP_P_PTR_OFFSET)));
      std::vector<unsigned int> data;
      for (int i=0; i<SZ; ++i)
        data.push_back(static_cast<unsigned int>(reg.read(IOS_MAP_DAT0)));
      ioSetData[rnum] = std::move(data);
    }

    {
      // 164 words per vector set, 72 vectors set.  136 vectors in
      // fixtureCal.pat = 2 vector sets required, or 328 words.
      unsigned const SZ = 328;
      std::vector<unsigned int> dat;
      reg.write(TXR_DIR_ADR, TXR_DIR_ADR_ADDR & (fixtCalPatternAddr << TXR_DIR_ADR_ADDR_OFFSET));
      for (int i=0; i<SZ; ++i)
        dat.push_back(static_cast<unsigned int>(reg.read(TXR_DIR_DAT)));
      fixtCalPatternData[rnum] = std::move(dat);
    }
    {
      // 164 words per vector set, 72 vectors set.  136 vectors in
      // fixtureCal.pat = 2 vector sets required, or 328 words.
      unsigned const SZ = 328;
      std::vector<unsigned int> dat;
      reg.write(TXR_DIR_ADR, TXR_DIR_ADR_ADDR & (pipeAlignPatternAddr << TXR_DIR_ADR_ADDR_OFFSET));
      for (int i=0; i<SZ; ++i)
        dat.push_back(static_cast<unsigned int>(reg.read(TXR_DIR_DAT)));
      pipeAlignPatternData[rnum] = std::move(dat);
    }

    // Save jump table.  JMP per load, not per burst because in a burst,
    // can't know how many of the opcode are used.
    {
      unsigned const SZ = 12;
      std::vector<unsigned int> dat;
      for (int idx=4; idx < SZ+4; ++idx) {
        {
          reg.write(SEQ_GOTO_PTR_P, SEQ_GOTO_PTR_P_CNUM & (idx << SEQ_GOTO_PTR_P_CNUM_OFFSET));
          dat.push_back(static_cast<unsigned int>(reg.read(SEQ_GOTO_PTR)));
        }
      }
			jumpCache[rnum] = std::move(dat);
    }

    // RPTi per load, not per burst because in a burst, can't know how many of
    // the opcode are used
    {
      unsigned const SZ = 16;
      std::vector<unsigned int> dat;
      reg.write(RPTI_MEM_P, 0);
      for (int i=0; i<SZ; ++i)
        dat.push_back(static_cast<unsigned int>(reg.read(RPTI_MEM)));
      rptiData[rnum] = std::move(dat);
    }
  }  // for SlotRsrcIter
}

// See comments for savePatternMem
void MP_BASE_CAL_FIXTURE::restorePatternMem(const utl_IPinML &iPins)
{
  using namespace std;
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(*sItr);
    int rnum = sItr.getFirstResourceItem().getRsrcNum();

    // Restore sequence table(s).
    if (fixtCalSeqTableData[rnum].size() > 0) {
      // Main Parallel Segment order tables
      reg.write(TXR_DIR_ADR, TXR_DIR_ADR_ADDR & (fixtCalSeqTableAddr << TXR_DIR_ADR_ADDR_OFFSET));
      for (unsigned i=0; i < fixtCalSeqTableData[rnum].size(); ++i) {
        reg.write(TXR_DIR_DAT, fixtCalSeqTableData[rnum][i]);
      }

      // No Scan Segment order tables involved in fixture cal
    }
    if (pipeAlignSeqTableData[rnum].size() > 0) {
      // Main Parallel Segment order tables
      reg.write(TXR_DIR_ADR, TXR_DIR_ADR_ADDR & (pipeAlignSeqTableAddr << TXR_DIR_ADR_ADDR_OFFSET));
      for (unsigned i=0; i < pipeAlignSeqTableData[rnum].size(); ++i) {
        reg.write(TXR_DIR_DAT, pipeAlignSeqTableData[rnum][i]);
      }

      // No Scan Segment order tables involved in fixture cal
    }

    // Restore IO Sets
    if (ioSetData[rnum].size() > 0) {
      // Auto-increment IOS addr pointer, and set initial addr = 0.
      reg.write(IOS_MAP_P, IOS_MAP_P_INC_WE | (IOS_MAP_P_INC_RESET << IOS_MAP_P_INC_OFFSET) |
                           IOS_MAP_P_PTR_WE);// | (IOS_MAP_P_PTR & (0 << IOS_MAP_P_PTR_OFFSET)));
      for (unsigned i=0; i < ioSetData[rnum].size(); ++i)
        reg.write(IOS_MAP_DAT0, ioSetData[rnum][i]);
    }

    if (fixtCalPatternData[rnum].size() > 0) {
      reg.write(TXR_DIR_ADR, TXR_DIR_ADR_ADDR & (fixtCalPatternAddr << TXR_DIR_ADR_ADDR_OFFSET));
      for (unsigned i=0; i < fixtCalPatternData[rnum].size(); ++i)
        reg.write(TXR_DIR_DAT, fixtCalPatternData[rnum][i]);
    }
    if (pipeAlignPatternData[rnum].size() > 0) {
      reg.write(TXR_DIR_ADR, TXR_DIR_ADR_ADDR & (pipeAlignPatternAddr << TXR_DIR_ADR_ADDR_OFFSET));
      for (unsigned i=0; i < pipeAlignPatternData[rnum].size(); ++i)
        reg.write(TXR_DIR_DAT, pipeAlignPatternData[rnum][i]);
    }


    // Restore jump table.  JMP per load, not per burst because in a burst,
    // can't know how many of the opcode are used.
    if (jumpCache[rnum].size() > 0) {
      for (int idx=4; idx < 16; ++idx) {
        reg.write(SEQ_GOTO_PTR_P, SEQ_GOTO_PTR_P_CNUM & (idx << SEQ_GOTO_PTR_P_CNUM_OFFSET));
        reg.write(SEQ_GOTO_PTR, jumpCache[rnum][idx-4]);
      }
    }

    // RPTi per load, not per burst because in a burst, can't know how many of the opcode are used
    if (rptiData[rnum].size() > 0) {
      reg.write(RPTI_MEM_P, 0);
      for (unsigned i=0; i < rptiData[rnum].size(); ++i)
        reg.write(RPTI_MEM, rptiData[rnum][i]);
    }
  }  // for SlotRsrcIter
}

// Save levels, pin states, timing registers, etc.
void MP_BASE_CAL_FIXTURE::saveLevelsAndTiming(const utl_IPinML &iPins)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(*sItr);
    int rnum = sItr.getFirstResourceItem().getRsrcNum();

    // Save global timing registers.
    rx_t0_offset_cm_cache[rnum]     = reg.read(RX_T0_OFFSET_CM);
    t0_offset_cm_cache[rnum]        = reg.read(T0_OFFSET_CM);
    startup_dly_cache[rnum]         = reg.read(STARTUP_DLY);
    st_lat_dly_cache[rnum]          = reg.read(ST_LAT_DLY);
    rt_delay_cache[rnum]            = reg.read(RT_DELAY);
    cgen_csr_cache[rnum]            = reg.read(CGEN_CSR);
    pe_tx_frc_mode_cache[rnum]      = reg.read(PE_TX_FRC_MODE);
    vgen_csr_cache[rnum]            = reg.read(VGEN_CSR);
    csc_csr_cache[rnum]             = reg.read(CSC_CSR);
    clc_csr_cache[rnum]             = reg.read(CLC_CSR);
    csc_data_ptr_cache[rnum]        = reg.read(CSC_DATA_PTR);
    cgen_data_len_cache[rnum]       = reg.read(CGEN_DATA_LEN);
    cgen_input_filt_csr_cache[rnum] = reg.read(CGEN_INPUT_FILT_CSR);
    mpat_csr_cache[rnum]            = reg.read(MPAT_CSR);

    // Save per-port timing registers.
    for (PortRsrcIter pItr(*sItr); !pItr.atEnd(); ++pItr) {
      int rnum = pItr.getFirstResourceItem().getRsrcNum();
      reg.setResource(*pItr);
      rx_t0_offset_pe_cache[rnum]     = reg.read(RX_T0_OFFSET_PE);
      rx_port2port_deskew_cache[rnum] = reg.read(RX_PORT2PORT_DESKEW);
    }

    // Save per-pin timing registers.
    for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
      int rnum = rItr.getFirstResourceItem().getRsrcNum();
      reg.setResource(*rItr);
      pe_tx_frc_cache[rnum]          = reg.read(PE_TX_FRC);
      pin_state_cache[rnum]          = reg.read(PIN_STATE);
      pe_ch_da_path_ctl_cache[rnum]  = reg.read(PE_CH_DA_PATH_CTL);
      pe_ch_cmp_dly_cache[rnum]      = reg.read(PE_CH_CMP_DLY);
      pe_ch_cmp_path_ctl_cache[rnum] = reg.read(PE_CH_CMP_PATH_CTL);
    }
  }  // for SlotRsrcIter

  // Save levels, modes, and pin states in SV's, using digital driver
  // properties to simplify the task.
  //using namespace LTXC::PHX_MP1::SEG1;
  UTL_DRIVER_MANAGER *const driverMgr(UTL_DRIVER_MANAGER::GetDriverManager());
  UTL_PROPERTY_MANAGER *const digitalPropMgr(driverMgr->GetPropertyManager("digital"));
  // Setup the property manager for multi-threaded operation.
  UTL_PROPERTY_MANAGER::StuffContext stuffer
    (digitalPropMgr, DIGITAL_PR_VOL, MP_DIGITAL_DRIVER::Get_MP_HWType());

  // Temporary Local copies.
  vih_Saved.Resize(iPins.GetNumPins(), 0.0);
  vil_Saved.Resize(iPins.GetNumPins(), 0.0);
  voh_Saved.Resize(iPins.GetNumPins(), 0.0);
  vol_Saved.Resize(iPins.GetNumPins(), 0.0);
  vtt_Saved.Resize(iPins.GetNumPins(), 0.0);

  digitalPropMgr->GetProperty(DIGITAL_PR_VIH, iPins, vih_Saved);
  digitalPropMgr->GetProperty(DIGITAL_PR_VIL, iPins, vil_Saved);
  digitalPropMgr->GetProperty(DIGITAL_PR_VOH, iPins, voh_Saved);
  digitalPropMgr->GetProperty(DIGITAL_PR_VOL, iPins, vol_Saved);
  digitalPropMgr->GetProperty(DIGITAL_PR_VREF, iPins, vtt_Saved);

  DriveMode_Saved.Resize(iPins.GetNumPins(), 0); 
  DriveState_Saved.Resize(iPins.GetNumPins(), 0); 
  load_Mode_Saved.Resize(iPins.GetNumPins(), 0);
  ConnectState_Saved.Resize(iPins.GetNumPins(), CONNECT_ON);
  compare_Mode_Saved.Resize(iPins.GetNumPins(), 0);

  digitalPropMgr->GetProperty(DIGITAL_PR_DRVMODE, iPins, DriveMode_Saved); 
  digitalPropMgr->GetProperty(DIGITAL_PR_DRVSTATE, iPins, DriveState_Saved);
  digitalPropMgr->GetProperty(DIGITAL_PR_LOADMODE, iPins, load_Mode_Saved);
  digitalPropMgr->GetProperty(DIGITAL_PR_DCL_PATH, iPins, ConnectState_Saved);
  digitalPropMgr->GetProperty(DIGITAL_PR_CMPMODE, iPins, compare_Mode_Saved);
}

// See comments for saveLevelsAndTiming.
void MP_BASE_CAL_FIXTURE::restoreLevelsAndTiming(const utl_IPinML &iPins)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(*sItr);
    int rnum = sItr.getFirstResourceItem().getRsrcNum();

    // Restore global timing registers.
    // When restoring register values, all write-enable bits must be set --
    // the cached value is not guaranteed to have the WE bit(s) set.
    reg.write(RX_T0_OFFSET_CM, rx_t0_offset_cm_cache[rnum]);
    reg.write(T0_OFFSET_CM, t0_offset_cm_cache[rnum]);
    reg.write(STARTUP_DLY, startup_dly_cache[rnum]);
    reg.write(ST_LAT_DLY, st_lat_dly_cache[rnum]);
    reg.write(RT_DELAY, rt_delay_cache[rnum]);
    reg.write(CGEN_CSR, cgen_csr_cache[rnum] | CGEN_CSR_TCI_MD_WE);
    reg.write(PE_TX_FRC_MODE, pe_tx_frc_mode_cache[rnum]);
    reg.write(VGEN_CSR, vgen_csr_cache[rnum] | 
        VGEN_CSR_AUX_MEM_LB_WE |
        VGEN_CSR_AUX_MEM_LEN_WE |
        VGEN_CSR_AUX_MEM_WE |
        VGEN_CSR_EN_KAP_WE |
        VGEN_CSR_MODE_WE );
    reg.write(CSC_CSR, csc_csr_cache[rnum]);
    reg.write(CLC_CSR, clc_csr_cache[rnum] | CLC_CSR_HS_RC_WE );
    reg.write(CSC_DATA_PTR, csc_data_ptr_cache[rnum]);
    reg.write(CGEN_DATA_LEN, cgen_data_len_cache[rnum]);
    reg.write(CGEN_INPUT_FILT_CSR, cgen_input_filt_csr_cache[rnum] |
        CGEN_INPUT_FILT_CSR_QUAL_WE |
        CGEN_INPUT_FILT_CSR_ARM_TRIG_WE);
    reg.write(MPAT_CSR, mpat_csr_cache[rnum] |
        MPAT_CSR_MAINT_ZQS_WE |
        MPAT_CSR_HS_RC_WE );

    // Restore per-port timing registers.
    for (PortRsrcIter pItr(*sItr); !pItr.atEnd(); ++pItr) {
      int rnum = pItr.getFirstResourceItem().getRsrcNum();
      reg.setResource(*pItr);
      reg.write(RX_T0_OFFSET_PE, rx_t0_offset_pe_cache[rnum]);
      reg.write(RX_PORT2PORT_DESKEW, rx_port2port_deskew_cache[rnum]);
    }

    // Restore per-pin timing registers.
    for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
      int rnum = rItr.getFirstResourceItem().getRsrcNum();
      reg.setResource(*rItr);
      reg.write(PE_TX_FRC, pe_tx_frc_cache[rnum]);
      reg.write(PIN_STATE, pin_state_cache[rnum] |
        PIN_STATE_CMP_EN_WE |
        PIN_STATE_DRV_EN_WE |
        PIN_STATE_DRV_DAT_WE );
      reg.write(PE_CH_DA_PATH_CTL, pe_ch_da_path_ctl_cache[rnum] |
        PE_CH_DA_PATH_CTL_1_2_POL_WE  |
        PE_CH_DA_PATH_CTL_HIZ_MD_WE  |
        PE_CH_DA_PATH_CTL_HOLD_DATA_WE  |
        PE_CH_DA_PATH_CTL_HOLD_EN_WE  |
        PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE  |
        PE_CH_DA_PATH_CTL_SEL_FD_DA_WE  |
        PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE  |
        PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE  |
        PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE  |
        PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE  |
        PE_CH_DA_PATH_CTL_SEL_T_CK_WE  |
        PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE  |
        PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE  |
        PE_CH_DA_PATH_CTL_SP_D_WE );
      reg.write(PE_CH_CMP_DLY, pe_ch_cmp_dly_cache[rnum] |
        PE_CH_CMP_DLY_CA_FEA_WE |
        PE_CH_CMP_DLY_CA_FD_WE);
      reg.write(PE_CH_CMP_PATH_CTL, pe_ch_cmp_path_ctl_cache[rnum] |
        PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE  |
        PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_WE  |
        PE_CH_CMP_PATH_CTL_TOGGLE_MODE_WE  |
        PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE  |
        PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_WE  |
        PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE  |
        PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE  |
        PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE  |
        PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE  |
        PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE  |
        PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE  |
        PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE  |
        PE_CH_CMP_PATH_CTL_SEL_CA_WE  |
        PE_CH_CMP_PATH_CTL_SP_CA_WE );
    }
  }  // for SlotRsrcIter

  // Restore levels, modes, and pin states in SV's, using digital driver
  // properties to simplify the task.
  //using namespace LTXC::PHX_MP1::SEG1;
  UTL_DRIVER_MANAGER *const driverMgr(UTL_DRIVER_MANAGER::GetDriverManager());
  UTL_PROPERTY_MANAGER *const digitalPropMgr(driverMgr->GetPropertyManager("digital"));
  // Setup the property manager for multi-threaded operation.
  UTL_PROPERTY_MANAGER::StuffContext stuffer
      (digitalPropMgr, DIGITAL_PR_VOH, MP_DIGITAL_DRIVER::Get_MP_HWType());

  digitalPropMgr->WriteProperty(DIGITAL_PR_VIH, iPins, vih_Saved);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VIL, iPins, vil_Saved);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VOH, iPins, voh_Saved);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VOL, iPins, vol_Saved);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VREF, iPins, vtt_Saved);

  digitalPropMgr->WriteProperty(DIGITAL_PR_DRVMODE, iPins, DriveMode_Saved); 
  digitalPropMgr->WriteProperty(DIGITAL_PR_DRVSTATE, iPins, DriveState_Saved);
  digitalPropMgr->WriteProperty(DIGITAL_PR_LOADMODE, iPins, load_Mode_Saved);
  digitalPropMgr->WriteProperty(DIGITAL_PR_DCL_PATH, iPins, ConnectState_Saved);
  digitalPropMgr->WriteProperty(DIGITAL_PR_CMPMODE, iPins, compare_Mode_Saved);
}

bool MP_BASE_CAL_FIXTURE::notifyToRemoveLB()
{
  UTL_ERR_DIALOG_ANSWER ans = UTL_ReportError(UTL_ERR_GENERIC_YES_NO_DIALOG, "Please remove Loadboard (if any) from the testhead, then click 'Yes'.");
  if (ans == UTL_ERR_DIALOG_ANSWER_YES)
    return true;

  return false;
}

bool MP_BASE_CAL_FIXTURE::notifyToInstallLB()
{
  UTL_ERR_DIALOG_ANSWER ans = UTL_ReportError(UTL_ERR_GENERIC_YES_NO_DIALOG, "Please re-install Loadboard , then click 'Yes'.");
  if (ans == UTL_ERR_DIALOG_ANSWER_YES)
    return true;

  return false;
}

// TODO:  needs to be cleaned up.
void MP_BASE_CAL_FIXTURE::initPinGroups(const utl_IPinML& iPins)
{
    PinML pinDelayGroups_PinMl[LTXC::MAX_PORT_PER_BOARD_MP1];
    PinML slotGroups_PinMl[LTXC::MAX_PORT_PER_BOARD_MP1];
    int chNum, slotNum, grpNum = 0;

    //look for loadboard(s) and finger card(s)
    Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());

    for(Core::SlotRsrcIter slotItr(slotRsrc); !slotItr.atEnd(); ++slotItr)
    {
    slotNum = slotItr.getSlotId();
    int modNum = (slotNum < 32) ? 0 : 1;

    if (showDebug)
        printf("slot = %d, modNum = %d\n", slotNum, modNum);

    }

    std::set<int> chSlotSet;

    //Iterate over the IPinML to build a sub-groups
    for (utl_IPinMLIter tempIter (iPins.Begin()); !tempIter.End(); ++tempIter)
    {
      Core::Resource rsrc((*tempIter).GetTesterBusResourceItem());
      slotNum = rsrc.getSlotId();
      chNum = rsrc.getInstrRelativeId();

      //Shift slot to upper 16 bits so our set contains slot | channel in UPPER | LOWER 16 bits
      int slotGrpNum = (slotNum << 16) | (chNum);

      if (chSlotSet.find(slotGrpNum) == chSlotSet.end())
      {
          // we don't want to add the channel if it has been added before
          PinM tempPinM(utl_PinMCast((*tempIter).GetPgid()));
          if (tempPinM.ValidPin())
          {
              // Add the pin to the 2 pin groups.
              grpNum = (chNum % MAX_CHANNELS_PER_BOARD_MP1) / MAX_CHANNELS_PER_PORT_MP1;
              if (showDebug) {
                cout << "Add grpNum " << grpNum << " to pinDelayGroups_PinMl and slotGroups_PinMl." << endl;
              }
              pinDelayGroups_PinMl[grpNum] += tempPinM;
              slotGroups_PinMl[grpNum] += tempPinM;
          }
      }
      if (showDebug) {
        cout << "Add slotGrpNum 0x" << hex << slotGrpNum << dec << " to chSlotSet." << endl;
      }
      chSlotSet.insert(slotGrpNum);
    }  //end pin group setup loop


    //   //Copy pin groups into structures
    for (int grpCnt = 0; grpCnt < MAX_PORT_PER_BOARD_MP1; grpCnt++)
    {
      getSlotGroups()[grpCnt].pinSet = UTL_GetInternalPinML(slotGroups_PinMl[grpCnt]);
      getPinDelayData()[grpCnt].pinSet = UTL_GetInternalPinML(pinDelayGroups_PinMl[grpCnt]);
    }

    // ========== End of pin group creation ==========
}  //MPT_FixtureCal::initPinGroups

// Setup drive & compare levels, modes, and data path
void MP_BASE_CAL_FIXTURE::initPE(const utl_IPinML& iPins)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);

    //Populate allPinRsrc from allMptPins
    Core::Resource allPinRsrc(iPins.GetFilteredTesterBusResource());

    //Loop on all slots -
    for(Core::SlotRsrcIter slotItr(allPinRsrc); !slotItr.atEnd(); ++slotItr)
    {
        reg.setResource(*slotItr);  //Set reg to current resource

        //configure the Drive Data Differential N channels to receive the data from the P channels.
        //For example in PE0, pin channel 9 and 11 will get the data from pin channel 8 and 10.
        // This is needed because there is no MemCh for ch9,11,21,.. With the folling setting we will be able to
        // get the pattern out using the patterns from the channels neighbor.(ie: ch9 will get the pattern from ch8)
        Core::Resource diffNegRsrcs("MP1_IODIFF_NEG");//9,11,21,23,33,35,45,47,57,59,71,83
        diffNegRsrcs &= hwc.getResource(); // only select this segment.
        reg.setResource(diffNegRsrcs);
        // Data Path Ctl
        reg.write(PE_CH_DA_PATH_CTL,
                  PE_CH_DA_PATH_CTL_1_2_POL_WE          |
                  PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE   | (0x1 << PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET)
                  );
    }

    PinML  tempPinML = UTL_GetPinMLFromPgid(iPins.GetPgid());
    DIGITAL.Connect(tempPinML, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetVih(tempPinML, COMP_ALIGN_VIH_PULSE);
    DIGITAL.SetVil(tempPinML, COMP_ALIGN_VIL_LEVEL);
    DIGITAL.SetVref(tempPinML, COMP_ALIGN_VTT_LEVEL);
    DIGITAL.SetVoh(tempPinML, COMP_ALIGN_COMP_LEVEL);   // will be changed later

    // driver is on, data from pattern mem.
    DIGITAL.SetDriveMode(tempPinML, DIGITAL_DRV_MODE_PATTERN );
    // No load for TDR measurement.
    DIGITAL.SetLoadMode(tempPinML, DIGITAL_LD_MODE_OFF);

    // DIGITAL_DRV_STATE_OFF turns the driver off.
    // DIGITAL_DRV_STATE_LOW sets the driver to the logic low level (Vil).
    // DIGITAL_DRV_STATE_HIGH sets the driver to the logic high level (Vih).
    DIGITAL.SetDriveState(tempPinML, DIGITAL_DRV_STATE_OFF);

    loadPat(iPins);  //NOTE: This calls set period.

    Core::HWContext::ResourcePusher pushit2(hwc, rsrc);  //Populate hwc with slotItr contents
    reg.setResource(hwc.getResource());  //Set reg to current resource

    reg.write(STARTUP_DLY, 0);  //Slot-to-slot skew, Make sure this is 0
    reg.write(ST_LAT_DLY, 0);  // Pat start latency relative to other digital boards.  Make sure this is 0

    //Loop on all slots - setup clock delays
    for(Core::SlotRsrcIter slotItr(allPinRsrc); !slotItr.atEnd(); ++slotItr)
    {
        reg.setResource(*slotItr);  //Set reg to current resource

        reg.write(T0_OFFSET_CM, 0);  //Zero out per-port T0 common-mode offset
        reg.write(RX_T0_OFFSET_CM, 0);  //Zero out per-port T0 common-mode offset

        reg.write(RX_T0_OFFSET_PE, 0);  //Zero out per-port T0 offset
        reg.write(RX_PORT2PORT_DESKEW, 0);  //Zero out per-port fixture cal offset

        reg.write(PE_CH_CMP_DLY, PE_CH_CMP_DLY_CA_FD_WE);  //Set FD to 0

        //is this still needed?
        reg.write(RT_DELAY, COMP_ALIGN_RTD);

        //Disable CMP FEA for now, make sure FD is engaged.
        unsigned int wrDat = PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE;

        wrDat |= (PE_CH_CMP_PATH_CTL_SEL_CA | PE_CH_CMP_PATH_CTL_SEL_CA_WE);
        wrDat |= (PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE);
        wrDat |= (PE_CH_CMP_PATH_CTL_SEL_CA_SRC | PE_CH_CMP_PATH_CTL_SEL_CA_SRC);

        reg.write(PE_CH_CMP_PATH_CTL, wrDat);

#if 0
        // Connect PE DCL to DUT and write all pending state changes to the
        // PE.  I'm not sure why DIGITAL.Connect doesn't do this.
        // TODO:  Now that the RSRC_MSK bug in MP1BusSM.cpp is fixed, this is
        // probably not necessary.
        unsigned dat = PE_DRV_CTL_DIG_CON_WE | PE_DRV_CTL_DIG_CON;
        reg.write(PE_DRV_CTL, PE_DRV_CTL_DIG_CON_WE | PE_DRV_CTL_DIG_CON);
#endif
    }  //slot loop
}


void MP_BASE_CAL_FIXTURE::seqSetup(Core::Resource &rsrc)
{
  // Sequencer setup
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register  &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    reg.setResource(*rItr);

    reg.write(CGEN_CSR, CGEN_CSR_HARD_RST);

    //Disable force mode if in effect
    reg.write(PE_TX_FRC_MODE, 0);
    reg.write(PE_TX_FRC, 0);

    // Halt the CPU and turn off AUX_MEM, clear the error bits
    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
    reg.write(VGEN_CSR, VGEN_CSR_ADR_ERR|VGEN_CSR_CACHE_ERR|VGEN_CSR_FRM_ERR);
    reg.write(VGEN_CSR, VGEN_CSR_AUX_MEM_WE    |
                        VGEN_CSR_AUX_MEM_LB_WE |
                        VGEN_CSR_AUX_MEM_LEN_WE);

    //Set up data capture
    reg.write(CGEN_INPUT_FILT_CSR,
          CGEN_INPUT_FILT_CSR_QUAL_WE                |
          0 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // disable FC
          2 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // DC range set by SEQ
          CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
          2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
          1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always

    reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);
    reg.write(CLC_CSR, CLC_CSR_FLUSH_NOW);

    reg.write(CSC_DATA_PTR, 0);
    reg.write(CGEN_DATA_LEN, 2720);  // limit how many vectors to capture -- data capture
  }
}

void MP_BASE_CAL_FIXTURE::loadPat(const utl_IPinML& iPins)
{
    Core::Resource slotRsrc(iPins.GetFilteredTesterBusResource());
    MP1DiagPatternLoader * loader = MP1DiagPatternLoader::instance();

    std::string fileName;
    fileName = GetPatternFilePath("mpt","fixtureCal.pat");

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());  //Used in resource loop
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());  //Used for register access

    for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
      // Diag pattern loader requires 72 channel 800 MHz vector mode.
      reg.setResource(*slotItr);  //Set reg to current resource
      reg.write(MPAT_CSR, MPAT_CSR_HS_RC_WE | 0 );
    }

    seqSetup(slotRsrc);
    Core::HWContext::ResourcePusher pushit(hwc, slotRsrc);
    loader->load(fileName.c_str(), hwc, true);
}

void MP_BASE_CAL_FIXTURE::startPat(LTXC::Core::HWContext &hwc, char const *seqName)
{
    Core::Resource rsrc(hwc.getResource());
    Core::Register  &reg(hwc.getRegister());
    MP1DiagPatternLoader * loader = MP1DiagPatternLoader::instance();

    for (Core::SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
      reg.setResource(*rItr);
      reg.write(CGEN_CSR, CGEN_CSR_HARD_RST);

      // Halt the CPU and turn off AUX_MEM, clear the error bits
      reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
      reg.write(VGEN_CSR, VGEN_CSR_ADR_ERR|VGEN_CSR_CACHE_ERR|VGEN_CSR_FRM_ERR);
      reg.write(VGEN_CSR, VGEN_CSR_AUX_MEM_WE    |
            VGEN_CSR_AUX_MEM_LB_WE |
            VGEN_CSR_AUX_MEM_LEN_WE);

      //Set up FAIL capture
      reg.write(CGEN_INPUT_FILT_CSR,

            CGEN_INPUT_FILT_CSR_QUAL_WE                |
            0 << CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET |  // FC disabled
            1 << CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET |  // DC mode always
            CGEN_INPUT_FILT_CSR_ARM_TRIG_WE            |
            2 << CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET    |  // trig immediate
            1 << CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET);      // arm always

      reg.write(CSC_CSR, CSC_CSR_FLUSH_NOW);
      reg.write(CLC_CSR, CLC_CSR_FLUSH_NOW);

      reg.write(CSC_DATA_PTR, capMemAddr);
      reg.write(CGEN_DATA_LEN, capMemDepth);  // limit how many vectors to capture
    }

    for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr)
    {
#if 0
        // temporary debug code
        for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
            reg.setResource(*rItr);  //Set reg to current resource
            unsigned data = 0;
            cout << "Chan " << (*rItr).getInstrRelativeId()
                << hex << endl;
            cout << "PE_CH_FLG_STAT             = 0x" <<  reg.read(PE_CH_FLG_STAT) << endl;
            cout << "PE_CH_F0_LVL               = 0x" <<  reg.read(PE_CH_F0_LVL)   << endl;
            cout << "PE_CH_F1_LVL               = 0x" <<  reg.read(PE_CH_F1_LVL)   << endl;
            cout << "PE_CH_F2_LVL               = 0x" <<  reg.read(PE_CH_F2_LVL)   << endl;
            cout << "PE_CH_LVL_SEL_PMU_CTL      = 0x" <<  reg.read(PE_CH_LVL_SEL_PMU_CTL) << endl;
            cout << "PE_CH_EN_PATH_CTL          = 0x" <<  reg.read(PE_CH_EN_PATH_CTL) << endl;
            cout << "PE_CH_DA_PATH_CTL          = 0x" <<  reg.read(PE_CH_DA_PATH_CTL) << endl;
            cout << "PE_CH_CMP_PATH_CTL         = 0x" <<  reg.read(PE_CH_CMP_PATH_CTL) << endl;
            cout << "PE_CH_RAF_CTL              = 0x" <<  reg.read(PE_CH_RAF_CTL) << endl;
            cout << "PE_CH_RNG_OSC              = 0x" <<  reg.read(PE_CH_RNG_OSC) << endl;
            cout << "PE_CH_ICLAMP_DPC_CTL       = 0x" <<  reg.read(PE_CH_ICLAMP_DPC_CTL) << endl;
            cout << "PE_CH_PWR_DN1              = 0x" <<  reg.read(PE_CH_PWR_DN1) << endl;
            cout << "PE_CH_PWR_DN2              = 0x" <<  reg.read(PE_CH_PWR_DN2) << endl;
            cout << "PE_CH_PWR_DN3              = 0x" <<  reg.read(PE_CH_PWR_DN3) << endl;
            cout << "PE_CH_MON_CTL              = 0x" <<  reg.read(PE_CH_MON_CTL) << endl;
            cout << "PE_CH_ANALOG_CTL_REV7      = 0x" <<  reg.read(PE_CH_ANALOG_CTL_REV7) << endl;
            cout << "PE_CH_LVL_SEL_PMU_CTL_REV7 = 0x" <<  reg.read(PE_CH_LVL_SEL_PMU_CTL_REV7) << endl;
            cout << "CAL_SWITCH_CTL             = 0x" <<  reg.read(CAL_SWITCH_CTL) << endl;
            cout << "CAL_LOAD_CTL               = 0x" <<  reg.read(CAL_LOAD_CTL)  << endl;
            cout << "PE_FAULT                   = 0x" <<  reg.read(PE_FAULT) << endl;
            cout << "PE_DRV_CTL                 = 0x" <<  reg.read(PE_DRV_CTL) << endl;
            cout << "DUT_PIN_CFG                = 0x" <<  reg.read(DUT_PIN_CFG) << endl;
            cout << dec;
        }
#endif

#if 0
        // TODO:  Make sure HOLD_DATA and HOLD_EN are in "transparent" mode when
        // running the fixture cal pattern.
        reg.setResource(*sItr);  //Set reg to current resource
        // Data Path Ctl
        reg.write(PE_CH_DA_PATH_CTL,
                  PE_CH_DA_PATH_CTL_HOLD_DATA_WE | 0 |
                  PE_CH_DA_PATH_CTL_HOLD_EN_WE | 0
                  );
#endif
    }

    Core::SegmentRsrcIter rItr(rsrc);
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    //                          timeout, doStartBurst
    loader->start(seqName, hwc, 0,     true);
}

void MP_BASE_CAL_FIXTURE::stopPat(LTXC::Core::HWContext &hwc)
{
    MP1DiagPatternLoader * loader = MP1DiagPatternLoader::instance();
    loader->abort(hwc);
}


// Measure each pin using RX_T0_OFFSET_CM as the coarse knob.
// Measure by pin, not by port.
//
// For the coarse search, increase RX_T0_OFFSET_CM until the pin starts to
// transition from a ALL_FAILS to NOT ALL_FAILS as seen in PFC_FAIL_COUNT The
// number of 1s (fails) is determined by how many repeats are in the pattern.
// For all subsequent searches, look for the 50% fails (approx) point.
// The final search is done using RX_PORT2PORT_DESKEW, mainly because Compare
// Align did it that way.  RX_T0_OFFSET_CM could be used (and would probably
// simplify the code).  The per-pin FD vernier in the PE has the resolution
// needed for this search, but not the accuracy.
//
// Args:
//   iPins    - pins to calibrate
//   cmpFlag  - 0 == incident edge, 1 == reflected edge
//   cmpLevel - comparator threshold (volts)
//   LBstatus - 0 == loadboard removed, 1 == loadboard installed (used for
//              simulation only)
void MP_BASE_CAL_FIXTURE::edgeSearch(const utl_IPinML& iPins,
    int intCmpFlag, double cmpLevel, bool LBstatus)
{
    edgeType cmpFlag = static_cast<edgeType>(intCmpFlag);

    //Set once here - used for whole function
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    MP1SetPeriod *mp1per = MP1SetPeriod::instance();

    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());  //Used in resource loop
    Core::Resource firstRsrc =rsrc.getFirstResourceItem();

    PinML  tempPinML = UTL_GetPinMLFromPgid(iPins.GetPgid());
    //set all pins in all groups to pulse
    DIGITAL.SetDriveMode(tempPinML, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetLoadMode(tempPinML, DIGITAL_LD_MODE_OFF);

    //loop over all ports and init RX_PORT2PORT_DESKEW
    for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
    {
        int slot = portItr.getSlotId();
        Core::Resource firstChan((*portItr).getFirstResourceItem());
        int chan = firstChan.getInstrRelativeId();
        int portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
        getSlotGroups()[portNum].dlogDone[slot] = false;

        reg.setResource(firstChan);  //Set resource for current port
        // RX_PORT2PORT_DESKEW resources=0,12..83    0 to 5.0nsec in 1.22psec steps
        reg.write(RX_PORT2PORT_DESKEW, RX_PORT2PORT_DEFAULT);  //Approx 1nS

        if (showDebug) {
          cout << "MPAT_FPGA_REV = " << reg.read(MPAT_FPGA_REV) << endl;
          cout << "MPAT_CSR[0] = " << ((reg.read(MPAT_CSR) & 0x1) ? " HS 48 chan" : " 84 chan") << endl;
        }

        for(Core::RsrcItemIter chItr(*portItr); !chItr.atEnd(); ++chItr)
        {
            int slot = chItr.getSlotId();
            int chan = chItr.getInstrRelativeId();

            reg.setResource(*chItr);  //Set resource for current port
            if (showDebug) {
              cout << "Enable PIN_STATE_CMP_EN for slot,chan " << slot << ", " << chan << endl;
            }

            reg.write(PIN_STATE, PIN_STATE_CMP_EN | PIN_STATE_CMP_EN_WE);  //enable fail counting
            // Set pinOK = true only on the first pass (incident edge).  If
            // there's a problem on the 1st pass, we don't want to set it true
            // again on the 2nd pass.
            if (cmpFlag == incidentEdge)
                getPinDelayData()[slot].pinOK[chan] = true;
            getPinDelayData()[slot].pinDone[chan] = false;
        }
    }  //Port Itr

    //Increase RX_T0_OFFSET_CM until any pin on any port shows a change in
    //PFC_FAIL_CNT.  This is currenly set up to expect max fails (30) to start
    //with.  If we need to start with 0 fails, change failExp init value.  To
    //reiterate, we are not looking for a specific fail count, just something
    //other than our original failExp value.
    //
    //Because of the nature of the test, i.e. looking for the first transition
    //over multiple ports on a card, we cannot do a binary search.  Instead
    //we do a multi-phase linear search.  There are three step sizes: 256, 64,
    //and 16.

    unsigned cmDly =  0x500;

    reg.setResource(rsrc);  //Set resource for current slot
    reg.write(RX_T0_OFFSET_CM, cmDly);  // 0 to 80 nsec in 1.22psec steps
    Core::HWContext::ResourcePusher slipPush4(hwc, rsrc);  //Populate hwc with slotItr contents
    mp1per->check4UiSlip(hwc);

    if (!isSim())
    { hdwDelay(rsrc, 2000); } //10mS


    int cmInc = -1;
    int previousCmInc = -1;
    // Do just the coarse search using RX_T0_OFFSET_CM.  We'll use
    // RX_PORT2PORT_DESKEW later to do the fine search.
    for (int srchLoop = 0; srchLoop < 3; ++srchLoop) {
        // Coarse / medium / fine
        previousCmInc = cmInc;
        switch(srchLoop) {
        case 0: cmInc = 0x100; break;
        case 1: cmInc = 0x40; break;
        default: cmInc = 0x10;
        }

        int slot = firstRsrc.getSlotId();
        if (!isSim())
        {
            //Wait after setup
            hdwDelay(rsrc, 2000);  //10mS

            Core::HWContext::ResourcePusher patPush(hwc, rsrc);
            if (capMemDepth > 0) {
                mp1per->setupCaptureMemory(hwc, capMemAddr, capMemDepth);
            }
            startPat(hwc, "myCompSeq10");
            hdwDelay(rsrc, 2000);  //10mS
            {
                //__HACK__HACK__  have to re-execute the first time
                if (capMemDepth > 0) {
                    mp1per->setupCaptureMemory(hwc, capMemAddr, capMemDepth);
                }
                startPat(hwc, "myCompSeq10");
                hdwDelay(rsrc, 2000);  //10mS
            }
        }

        bool allDone = false;
        //Iterate over all pins
        for (Core::RsrcItemIter chItr(rsrc); !chItr.atEnd(); ++chItr)
        {
            // Start with allDone == true, if any pin has not
            // found a transition, then set it to false.
            allDone = true;
            int slot = chItr.getSlotId();
            int chan = chItr.getInstrRelativeId();
            if (srchLoop == 0) {
                // For the first search step, choose search start point based
                // on empirical values for known Voh levels.
                if (cmpFlag == incidentEdge)
                    cmDly = 0x1900;
                        // I saw search result of 0x1680 on systst05
                else if (cmpFlag == reflectedEdge)
                    cmDly = 0x2000;
                else {
                    stringstream buff;
                    buff << "MP1 Fixture Cal:  edge type " << cmpFlag << " unknown, " <<
                        __FILE__ << " line " << __LINE__ ;
                    if (showDebug)
                      cout << buff.str() << endl;
                }
            }
            else {
                // For 2nd and subsequent search steps, back off slightly from
                // previous search result.  This avoids incorrect search
                // decisions due to jitter.
                cmDly = getPinDelayData()[slot].rx_t0_offset_cm[chan] - 2*previousCmInc;
                getPinDelayData()[slot].pinDone[chan] = false;
            }
            if ((chan < 0) || (chan > 83)) {
                stringstream buff;
                buff << "MP1 Fixture Cal:  channel " << chan << " out of range, " <<
                    __FILE__ << " line " << __LINE__ ;
                if (showDebug)
                  cout << buff.str() << endl;
            }
            int modChan = chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
            int portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
            if (getPinDelayData()[slot].pinDone[chan] == true) 
                continue;
            if (getPinDelayData()[slot].pinOK[chan] == false) 
                continue;

            //For ports 0 - 4 neither pin 9 or 11 have a RX connection from the PEIC to MPAT
            if (skipList.find(chan) != skipList.end())
                continue;

#if 0
            // TODO:  Enable DIGITAL_DRV_MODE_PATTERN here for the pin under
            // test, and set it to DIGITAL_DRV_MODE_OFF at end of the pin
            // loop.
            int pgid = (utl_PinSRec::Lookup(chItr.getResourceItem())).GetPgid();
            //int pgid = srec.GetPgid();
            PinML  tempPinML = UTL_GetPinMLFromPgid(pgid);
            DIGITAL.SetDriveMode(tempPinML, DIGITAL_DRV_MODE_PATTERN );
#endif

            if (showDebug)
                printf("Checking slot %d chan %d for first fail at CM delay of 0x%X, increment = %d\n", slot, chan, cmDly, cmInc);

            unsigned tryNum = 0;
            do {
                reg.setResource(*chItr);  //Set resource for current pin
                reg.write(RX_T0_OFFSET_CM, cmDly);
                // Program RX_PORT2PORT_DESKEW to 12 psec, so when
                // the fine search is done later, it will start at
                // zero and be assured to start in the failing region.
                unsigned const rx_port2port_offset = 10;
                reg.write(RX_PORT2PORT_DESKEW, rx_port2port_offset);
                Core::HWContext::ResourcePusher slipPush4(hwc, *chItr);
                mp1per->check4UiSlip(hwc);
                if ((capMemDepth > 0)) {
                    mp1per->setupCaptureMemory(hwc, capMemAddr, capMemDepth);
                }
		if (!isSim()) {
		    startPat(hwc, "myCompSeq10");
		    hdwDelay(*chItr, 2000);  //10mS
		}
                if ((capMemDepth > 0) && (tryNum == 0)) {
                    mp1per->dumpCaptureMemory(hwc, capMemAddr, capMemDepth);
                }
                reg.setResource(*chItr);
                int failCnt = reg.read(PFC_FAIL_CNT);
                if (failCnt == EXPECT_FAILS)
                {
                    // If failCnt == 30, this pin has not found
                    // its transition point.  Continue searching.
                    getPinDelayData()[slot].pinDone[chan] = false;
                    allDone = false;
                    if (showDebug) {
                        ostringstream dlogMsg;
                        dlogMsg << "DEBUG: max fails found at RX_T0_OFFSET_CM = " << hex << showbase << cmDly
                        << ", increment = " << dec << cmInc << ", slot "
                        << slot << " chan " << chan;
                        cout << dlogMsg.str() << endl;
                    }
                    cmDly += cmInc;

                    if (cmDly >= RX_T0_OFFSET_CM_MAX) {
                        getPinDelayData()[slot].pinOK[chan] = false;
                        if (showDebug)
                          cout << "exceeded range of RX_T0_OFFSET_CM, slot " <<
                            slot << " chan " << chan << endl;
                        allDone = true;
                    }

                    reg.write(RX_T0_OFFSET_CM, cmDly);
                    Core::HWContext::ResourcePusher slipPush4(hwc, *chItr);  //Populate hwc with slotItr contents
                }
                else
                {
                    if ((tryNum == 0) /*&& (srchLoop == 0)*/ ) {
                      ostringstream dlogMsg;
                      dlogMsg << "Found less than max fails in first iteration: "
                        << "RX_T0_OFFSET_CM = " << hex << showbase << cmDly
                        << ", increment = " << dec << cmInc << ", slot "
                        << slot << " chan " << chan
                        << " PFC_FAIL_CNT = " << failCnt;
                      if (showDebug)
                        cout << dlogMsg.str() << endl;
                      getPinDelayData()[slot].pinOK[chan] = false;
                    }
                    else
                    {
                        getPinDelayData()[slot].pinDone[chan] = true;
                        getPinDelayData()[slot].rx_t0_offset_cm[chan] = cmDly;
                        tdrPerPin()[make_tuple(slot, chan, cmpFlag)] = cmDly*timeSysLSB;
                        if (showDebug)
                            cout << "set tdrPerPin = " << cmDly*timeSysLSB << endl; 
                        // Also, account for the 10 LSB (12 psec)
                        // offset in RX_PORT2PORT_DESKEW.
                        tdrPerPin()[make_tuple(slot, chan, cmpFlag)] -= rx_port2port_offset*timeSysLSB;
                        if (showDebug)
                            cout << "set tdrPerPin = " << tdrPerPin()[make_tuple(slot, chan, cmpFlag)] << endl;
                        allDone = true;
                        if (showDebug)
                        {
                          ostringstream dlogMsg;
                          dlogMsg << "PFC_FAIL_CNT check for NOT max fails, "
                            << "RX_T0_OFFSET_CM = " << hex << showbase << getPinDelayData()[slot].rx_t0_offset_cm[chan]
                            << ", increment = " << dec << cmInc << ", slot "
                            << slot << " chan " << chan;
                          cout << dlogMsg.str() << endl;
                        }
                    }
                }
                ++tryNum;
            } while ((!allDone) && (cmDly < RX_T0_OFFSET_CM_MAX));
#if 0
            DIGITAL.SetDriveMode(tempPinML, DIGITAL_DRV_MODE_OFF );
#endif
        }  //rsrc iter
    }  //srchLoop

    // unregister the event folder
    
    
    // end of RX_T0_OFFSET_CM search

    //Now that we have the common delay set, do the following:
    //
    //For cal:
    //1) Program RX_PORT2PORT_DESKEW to zero
    //1a) Set RX_T0_OFFSET_CM to the saved search result.
    //    (backup by cmInc to ensure start in failing region)
    //2) Burst the pattern
    //3) Check for fail values on all pins
    //4) Repeat step 3 for all pins
    //5) If any pin shows more than 50% fails then increment RX_PORT2PORT_DESKEW
    //6) Repeat steps 2 - 5 until all pins show less than 50% fails
    // RX_PORT2PORT_DESKEW is a per-port timing adjustment.  The reason we use
    // this as the search variable, rather than the per-pin delay verniers in
    // the PE, is because it is much more linear / accurate.

    signed int maxClkDly = -1;
    int lastTransFound = 0;
    unsigned tryNum = 0;
    //bool allDone = true;
    //Loop over all ports and write the HW with the current delay setting for those not done

    if (showDebug)
        printf("RX_PORT2PORT_DESKEW search - Examining all pins for fails\n");

    if (!isSim()) {
        Core::HWContext::ResourcePusher patPush(hwc, rsrc);
        startPat(hwc, "myCompSeq10");
        { hdwDelay(rsrc, 2000); }  //10mS
    }

    //Loop over all pins and check the appropriate pin for max fails
    // Start with allDone = true, and if any pin has > 50%
    // fails, set it to false.
    //allDone = true;
    int failCnt = 0;
    int clkDly = 0;
    //Iterate over all pins
    for (Core::RsrcItemIter chItr(rsrc); !chItr.atEnd(); ++chItr) {
        int chan = chItr.getInstrRelativeId();
        int slot = chItr.getSlotId();
        int modChan = chan % LTXC::MAX_CHANNELS_PER_PORT_MP1;
        int portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;
        if ((chan < 0) || (chan > 83)) {
            stringstream buff;
            buff << "MP1 Fixture Cal:  channel " << chan <<
                " out of range, slot " << slot << " " <<
                __FILE__ << " line " << __LINE__ ;
            if (showDebug)
              cout << buff.str() << endl;
        }

        // The RX_T0_OFFSET_CM search (the coarse search) finished by
        // marking all pins as done.  Before running the fine search, mark
        // all pins as not done.
        getPinDelayData()[slot].pinDone[chan] = false;

        //For ports 0 - 4 neither pin 9 or 11 have a RX connection from the PEIC to MPAT
        if (skipList.find(chan) != skipList.end())
            continue;

        if (isSim()) {
            if (cmpFlag == 0)
              tdrPerPin()[make_tuple(slot, chan, cmpFlag)] = 1.0e-9;
            else
              tdrPerPin()[make_tuple(slot, chan, cmpFlag)] = 6.0e-9;

            if (LBstatus == 1)
              tdrPerPin()[make_tuple(slot, chan, cmpFlag)] *= 2.0;

            getPinDelayData()[slot].pinOK[chan]   = true;
            getPinDelayData()[slot].pinDone[chan] = true;
        }
        else if ((getPinDelayData()[slot].pinOK[chan]) && (!getPinDelayData()[slot].pinDone[chan]))
        {
            // Back off RX_T0_OFFSET_CM slightly, to ensure we
            // start in a failing region.
            unsigned rx_t0_offset_cm = getPinDelayData()[slot].rx_t0_offset_cm[chan];
            rx_t0_offset_cm -= cmInc;
            tdrPerPin()[make_tuple(slot, chan, cmpFlag)] -= (cmInc * timeSysLSB);
            //if (showDebug)
            if ((chan == 0) && showDebug)
                cout << "set tdrPerPin = " << tdrPerPin()[make_tuple(slot, chan, cmpFlag)] << endl;
            reg.setResource(*chItr);  //Set resource for current pin
            reg.write(RX_T0_OFFSET_CM, rx_t0_offset_cm);

            for (clkDly = 0; (clkDly < RX_PORT2PORT_MAX); ) {
                if (showDebug) {
                    printf("Set RX_T0_OFFSET_CM = 0x%x, RX_PORT2PORT_DESKEW = %d\n", rx_t0_offset_cm, clkDly);
                }
                reg.setResource(*chItr);  //Set resource for current pin
                reg.write(RX_PORT2PORT_DESKEW, clkDly);
                Core::HWContext::ResourcePusher slipPush4(hwc, *chItr);
                mp1per->check4UiSlip(hwc);
                if (!isSim()) {
                    { hdwDelay(*chItr, 100); }  //100uS
		    startPat(hwc, "myCompSeq10");
		}
                { hdwDelay(*chItr, 2000); }  //10mS

                reg.setResource(*chItr);  //Set resource for current pin
                int locFailCnt = reg.read(PFC_FAIL_CNT);

                if (showDebug)
                {
                    printf("slot %d chan %d found pin fail value of %d for a clock delay of %d \n", slot, chan, locFailCnt, clkDly);
                }

                if (locFailCnt > (EXPECT_FAILS/2)) {
                    //If we see > 50% fails, mark port as not done and
                    //update overall done as false
                    //allDone = false;
                    ++failCnt;
                    clkDly += 0x01;
                    if (maxClkDly < clkDly)
                        maxClkDly = clkDly;
                    if (clkDly >= RX_PORT2PORT_MAX) {
                        getPinDelayData()[slot].pinOK[chan] = false;
                        if (showDebug)
                          cout << "exceeded range of RX_PORT2PORT_DESKEW, slot " <<
                            slot << " chan " << chan << endl;
                        continue;
                    }
                }  // locFailCnt > (EXPECT_FAILS/2)
                else {
                    // locFailCnt < 50% fails, search is done for this pin.
                    if (showDebug)
                        printf("First transition found on slot %d pin %d at a clock delay of 0x%X, fail cnt = %d\n",
                            slot, chan, clkDly, locFailCnt);

                    // Mark pin as done, and store the delay value.
                    getPinDelayData()[slot].rx_port2port_deskew[chan] = clkDly;
                    getPinDelayData()[slot].pinDone[chan] = true;
                    tdrPerPin()[make_tuple(slot, chan, cmpFlag)] += clkDly*timeSysLSB;
                    if (showDebug)
                        cout << "set tdrPerPin = " << tdrPerPin()[make_tuple(slot, chan, cmpFlag)] << endl;
                    //allDone = true;
                    if (showDebug)
                      cout << "RX port-to-port search result for slot " <<
                        slot << " chan " << chan << " = " << clkDly*timeSysLSB << endl;
                    break;  // skip to next chan
                }
            } // for clkDly
        }  // if (getPinDelayData()[slot].pinOK[chan]) ...
    }  // chItr

    if (maxClkDly >= 0x2000)
    {
        // The 'do' loop above exits when maxClkDly is > 0x1000.  We should never
        // get here.
        cout << "Unexpected:  maxClkDly = " << maxClkDly << endl;
        //Loop over all ports and find ports that didn't transition
        for (PortRsrcIter portItr(rsrc); !portItr.atEnd(); ++portItr)
        {
            int slot = portItr.getSlotId();
            Core::Resource firstChan((*portItr).getFirstResourceItem());
            int chan = firstChan.getInstrRelativeId();
            int portNum = chan / LTXC::MAX_CHANNELS_PER_PORT_MP1;  //PEIC port number
            signed int &clkDly = getSlotGroups()[portNum].clkDly[slot];

            if (!getSlotGroups()[portNum].portDone[slot])
            {
                ostringstream dlogMsg;
                dlogMsg << "RX port-to-port de-skew not found for slot "
                  << slot << " chan " << chan << " clkDly " << clkDly;
                cout << dlogMsg.str() << endl;
            }
        }  //port loop
    }  //if maxClyDly >= 0x2000

    if (showDebug)
      cout << "Done with " << __func__ << endl;
}

// This computes the path length for a single set of TDR measurements
// (reflected - incident / 2).  So, this function must be called once for the
// loadboard-removed configuration, and again with the loadboard installed.
//
// It returns a complete tdrPerPinMap, not a reference -- the caller must make
// a copy.  The edgeType index of the returned map (i.e. the 3rd element of
// the map key) is arbitrarily set to zero (incidentEdge).
tdrPerPinMap MP_BASE_CAL_FIXTURE::computePathLengths(const utl_IPinML& iPins)
{
  // Compute path length from TDR at 2.25V minus TDR at 0.75V.
  tdrPerPinMap lengths;
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  utl_IPinMLIter pItr = iPins.Begin();

  //for (Core::RsrcItemIter chItr(rsrc); !chItr.atEnd(); ++chItr, ++pItr)
  for (pItr = iPins.Begin(); !pItr.End(); ++pItr)
  {
    Core::ResourceItem const &rsrcItem(pItr->GetTesterBusResourceItem());
    int slot = rsrcItem.getSlotId();
    int chan = rsrcItem.getInstrRelativeId();

    if (skipList.find(chan) != skipList.end())
        continue;

    if (tdrPerPin().find(make_tuple(slot, chan, incidentEdge)) == tdrPerPin().end()) {
        if (showDebug)
          cout << "Could not find incident edge map entry for slot,chan "
          << slot << ", " << chan << endl;
        getPinDelayData()[slot].pinOK[chan] = false;
        lengths[make_tuple(slot, chan, incidentEdge)] = 0.0;
    }
    if (tdrPerPin().find(make_tuple(slot, chan, reflectedEdge)) == tdrPerPin().end()) {
        if (showDebug)
          cout << "Could not find reflected edge map entry for slot,chan "
          << slot << ", " << chan << endl;
        getPinDelayData()[slot].pinOK[chan] = false;
        lengths[make_tuple(slot, chan, incidentEdge)] = 0.0;
    }
    if (! getPinDelayData()[slot].pinOK[chan]) {
      ostringstream buff;
      buff << 
         "MP_CAL_FIXTURE:: Loadboard trace cannot be calibrated for " <<
         (*pItr).GetPinName() << 
         " slot " << slot << " chan " << chan <<
         " -- possible shorted pin or active component? ",
      UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
         buff.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
      continue;
    }

    double incident  = tdrPerPin()[make_tuple(slot, chan, incidentEdge)];
    double reflected = tdrPerPin()[make_tuple(slot, chan, reflectedEdge)];
    double trace_len = (reflected - incident) / 2.0;
    lengths[make_tuple(slot, chan, incidentEdge)] = trace_len;

    if (showDebug)
      cout << "Trace Length for slot,chan "
          << slot << ", " << chan
          << " = " << trace_len << endl;
  }  // pItr
  return lengths;
}


// This is similar to computePathLengths(), but here we subtract the loadboard
// removed path length from the loadboard installed path length to obtain the
// path length of traces on the loadboard itself.
// Results are stored in the CalStruct.
//
// Args:
//   iPins              - pin list to calibrate
//   LBRemovedLengths   - trace lengths per pin with loadboard removed
//   LBInstalledLengths - trace lengths per pin with loadboard installed
//   CalStruct          - results returned here (installed len - removed len)
void MP_BASE_CAL_FIXTURE::computeLoadboardLengths(const utl_IPinML& iPins,
						  tdrPerPinMap& LBRemovedLengths,
						  tdrPerPinMap& LBInstalledLengths,
						  UTL::FloatM1D& Values,
						  UTL::BoolM1D& PinStats)
{
  double previous_val = -100.0;
  utl_IPinMLIter pItr = iPins.Begin();
  utl_IRWFloatM1DIter valItr (Values, pItr);
  utl_IRWBoolM1DIter  statItr(PinStats, pItr);
  for (pItr = iPins.Begin(); !pItr.End(); ++pItr) {
    Core::ResourceItem const &rsrcItem(pItr->GetTesterBusResourceItem());
    int slot = rsrcItem.getSlotId();
    int chan = rsrcItem.getInstrRelativeId();
    UTL::SITE site = (*pItr).GetSite();
    int pinIndex   = (*pItr).GetPinIndex();
    if ((*statItr) == false) continue;  // this pin does not need to be calibrated.
    
    *statItr = true;      // pin is calibrated (tenatively)
    *valItr = 0.0;

    // Post-process the data to define realistic values for the pins in the
    // skip list.  This is necessary because the fixture cal "write" property
    // expects all pins within a port to be within 200 psec of each other, and
    // has other similar restrictions.  Since the write property behavior has
    // been released for quite some time, the read property (fixture TDR
    // measurement) must adapt to it.
    if (skipList.find(chan) != skipList.end()) {
      // By assigning the previous value to the current pin, differential
      // negative pins will have the same TDR value as the diff positive pin.
      // For non-user accessible pins, any value is fine.
      *valItr  = previous_val;
      *statItr = true;      // pin okay
      continue;             // skip to next pin
    }

    if (LBRemovedLengths.find(make_tuple(slot, chan, incidentEdge)) == LBRemovedLengths.end()) {
        if (showDebug)
          cout << "Could not find LB removed map entry for slot,chan "
          << slot << ", " << chan << endl;
        getPinDelayData()[slot].pinOK[chan] = false;
        *valItr  = 0.0;
        *statItr = false;      // fixture cal failed for this pin
    }
    if (LBInstalledLengths.find(make_tuple(slot, chan, incidentEdge)) == LBInstalledLengths.end()) {
        if (showDebug)
          cout << "Could not find LB installed map entry for slot,chan "
          << slot << ", " << chan << endl;
        getPinDelayData()[slot].pinOK[chan] = false;
        *valItr  = 0.0;
        *statItr = false;      // fixture cal failed for this pin
    }
    if ((*statItr) == false) {
      ostringstream buff;
      buff << 
         "MP_CAL_FIXTURE:: Loadboard trace cannot be calibrated for " <<
         (*pItr).GetPinName() << 
         " slot " << slot << " chan " << chan <<
         " -- possible shorted pin or active component? ",
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
         buff.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }

    if (! getPinDelayData()[slot].pinOK[chan])
        continue;

    // The 3rd element of the map key is always "incidentEdge" at this point
    // in the algorithm.
    double removed   = LBRemovedLengths[make_tuple(slot, chan, incidentEdge)];
    double installed = LBInstalledLengths[make_tuple(slot, chan, incidentEdge)];
    double trace_len = (installed - removed);

    if (trace_len < (-1.0 * tdr_accuracy)) {
      // If trace length is a large negative value (< -50 psec), something has
      // gone wrong, and treat it as an error.
      ostringstream buff;
      buff << 
         "MP_CAL_FIXTURE:: Negative trace length measured for " <<
         (*pItr).GetPinName() << 
         " slot " << slot << " chan " << chan ,
       UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
         buff.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
       *valItr  = 0.0;
       *statItr = false;      // pin failed
       getPinDelayData()[slot].pinOK[chan] = false;
       continue;
    }
    else if (trace_len < 0.0) {
      // Allow up to -50 psec negative trace length, for cases of broken or
      // not connected pins, where jitter in successive measurements of the
      // same trace can result in a negative trace length.  In this case,
      // reset the computed value to zero.
      trace_len = 0.0;
    }

    if (isSim())
	// TDR result for simulate 60ps
	*valItr = 60e-12;
    else
	*valItr  = previous_val = trace_len;
    *statItr = true;      // pin okay

    if (showDebug)
      cout << "Final trace length for slot,chan "
          << slot << ", " << chan
          << " = " << trace_len << endl;
  }  // for pItr
}

void MP_BASE_CAL_FIXTURE::PreTDRInit(const utl_IPinML &iPins)
{
  // Save patterns, levels, and timing.
  savePatternMem(iPins);
  saveLevelsAndTiming(iPins);

  // Equivalent to "Deskew Setup" task in SMC+
  loadCalfileV(iPins);
  // Initialize data structures and hardware settings.
  initPinGroups(iPins);
  initPE(iPins);
}

void MP_BASE_CAL_FIXTURE::ExecuteEdgeSearch(const utl_IPinML &iPins, int loadBoard)
{
    // Run edge search for all selected pins, to obtain trace length to pogo
    // pin.
    // TODO: Set DIGITAL_DRV_MODE_LOW on all pins except pin being searched.
    UTL_DRIVER_MANAGER *const driverMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    UTL_PROPERTY_MANAGER *const digitalPropMgr(driverMgr->GetPropertyManager("digital"));
    // Setup the property manager for multi-threaded operation.
    UTL_PROPERTY_MANAGER::StuffContext stuffer
        (digitalPropMgr, DIGITAL_PR_VOH, MP_DIGITAL_DRIVER::Get_MP_HWType());

    int cmpFlag = incidentEdge;
    double cmpLevel = 0.75;
    {
	FloatM1D voh(iPins.GetNumPins(), cmpLevel);
	digitalPropMgr->WriteProperty(DIGITAL_PR_VOH, iPins, voh);
	if (showDebug)
	    cout << "VOH set to " << cmpLevel << " Volts." << endl;
    }
    // TODO: For improved accuracy, run a level search for actual 0 and 3V
    // levels, then do the TDR at 25% and 75% of the actual Vil and Vih.
    edgeSearch(iPins, cmpFlag, cmpLevel, loadBoard);
    
    // Run edge search again for all selected pins.
    cmpFlag = reflectedEdge;
    cmpLevel = 2.25;
    {
	FloatM1D voh(iPins.GetNumPins(), cmpLevel);
	digitalPropMgr->WriteProperty(DIGITAL_PR_VOH, iPins, voh);
	if (showDebug)
	    cout << "VOH set to " << cmpLevel << " Volts." << endl;
    }
    edgeSearch(iPins, cmpFlag, cmpLevel, loadBoard);

    if (loadBoard == 0) {
	loadboardRemovedTDR() = computePathLengths(iPins);
    }
    else {
	loadboardInstalledTDR() = computePathLengths(iPins);
    }
}

void MP_BASE_CAL_FIXTURE::PostTDR(const utl_IPinML &iPins, UTL::FloatM1D& Values, UTL::BoolM1D& PinStats)
{
    // Calculate loadboard installed line lengths.
    // Calculate trace lengths as (LB_installed_len - LB_removed_len).
    // Copy trace lengths to calStruct.Values, and set calStruct.PinStats
    // = false for any failing pins.
    computeLoadboardLengths(iPins, loadboardRemovedTDR(), loadboardInstalledTDR(), Values, PinStats);
    
    // Restore pattern, levels, and timing values.
    restorePatternMem(iPins);
    restoreLevelsAndTiming(iPins);
}



void MP_CAL_FIXTURE::Read (const utl_IPinML& iPins,UTL_GENERIC_STRUCT& value)
{
  // The intention of this property read is to measure the DUT loadboard
  // lengths and store them.
  if (showDebug)
    printf("MP_CAL_FIXTURE::READ\n");

  UTL_CalibrateFixtureStruct &calStruct = (UTL_CalibrateFixtureStruct &)value;
  PreTDRInit(iPins);
  

  // 0 == loadboard removed, 1 == loadboard installed.
  for (int loadBoard = 0; loadBoard < 2; ++loadBoard)
  {
    if (loadBoard == 0) {
      // Prompt to remove loadboard (DUT already removed by generic driver).
      if (!getenv("ev_TcalNoPrompt")) {
          bool LBRemoved = notifyToRemoveLB();
          if (LBRemoved == false) {
              cout << "Skipping DIGITAL.CalibrateFixture at user request " << endl;
              return;
          }
      }
    }
    else if (loadBoard == 1) {
      // Prompt to re-install loadboard.
      if (!getenv("ev_TcalNoPrompt")) {
          bool LBRemoved = notifyToInstallLB();
          if (LBRemoved == false) {
              cout << "Skipping DIGITAL.CalibrateFixture at user request " << endl;
              return;
          }
      }
    }
    ExecuteEdgeSearch(iPins, loadBoard);
  }  // for loadBoard

  PostTDR(iPins, calStruct.Values, calStruct.PinStats);
  if (showDebug)
    std::cout <<"\n  ***********MP_CAL_FIXTURE::Read. EOM. ******* \n\n  "<<std::endl;
}

void MP_PHASED_FIXTURE_CAL::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    UTL_PhasedFixtureCalStruct &CS = (UTL_PhasedFixtureCalStruct &)value;
    switch (CS.Task) {
    case FIXTURE_CAL_REQUIREMENTS: {
	std::vector taskList = {FixtureCalRemoveDUT, FixtureCalPreTDRNoLB, FixtureCalRemoveLB, FixtureCalExecuteTDRNoLB, FixtureCalReplaceLB, FixtureCalPostTDRNoLB, FixtureCalLoadToHW,  FixtureCalCheckErrors, FixtureCalReplaceDUT};
	CS.RequiredPhases[std::string(LTXC::UTL_PHX_DIGITAL_TYPE_MP1)] = taskList;
    }
	break;
	
    case FIXTURE_CAL_PRE_TDR_NOLB:
	PreTDRInit(pins);
	break;
	
    case FIXTURE_CAL_TDR_NOLB:
	ExecuteEdgeSearch(pins, 0);
	break;
	
    case FIXTURE_CAL_POST_TDR_NOLB:
	ExecuteEdgeSearch(pins, 1);
	PostTDR(pins, CS.Values, CS.PinStats);
	break;
	
    case FIXTURE_CAL_LOAD_HW:
	LoadToHW(pins, CS.Values, CS.PinStats);
	break;
	
    default:
	break;
    }

}

void MP_DIGITAL_DRIVER::InitializeFixtureCal()
{
  RegisterProperty(new MP_CAL_FIXTURE);
  RegisterProperty(new MP_PHASED_FIXTURE_CAL);
}

