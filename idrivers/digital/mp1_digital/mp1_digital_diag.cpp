/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "mp1_digital.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "config/phx_mp1/MP1BoardCalData.h"
#include "dev/UTLDigitalSupport.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "config/phx_lbrd_mainstreet/MP1_TcalFB.h"  // for MP1_TcalFB
#include "utl_PinML.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"
#include <math.h>       // floor() 
#include "dev/UnisonDriver.h"
#include "dcvFindLib.h"

using namespace UTL;
using namespace LTXC;
using namespace PHX_MP1;
using namespace PHX_MP1::SEG1;

namespace {
  bool isCalMode=false;
  double calOffsetFromFile=0.0;
  unsigned initialStartupDelay=0;
  const double LSB_VERNIER_STARTUP_DLY = 1.220703125;

};

// *****************************************************************************
// S2S Property classes
// *****************************************************************************

class MP1_PR_S2S_INIT : public UTL_PROPERTY_INT_PINML
{
	public:
     MP1_PR_S2S_INIT() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_INIT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~MP1_PR_S2S_INIT() {}
    void Write(const utl_IPinML& pins, int const& initlvl);
};

void MP1_PR_S2S_INIT::Write(const utl_IPinML& pins, int const & clnlvl )
{

}

////////////////////////////////////////////////////////////////////////
class MP1_PR_S2S_SETUPFORTEST: public UTL_PROPERTY_INT_PINML
{
	public:
     MP1_PR_S2S_SETUPFORTEST() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_SETUPFORTEST,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~MP1_PR_S2S_SETUPFORTEST() {}
    void Write(const utl_IPinML& pins, int const& initlvl);
};

//The following gets called once per cage.
void MP1_PR_S2S_SETUPFORTEST::Write(const utl_IPinML& pins, int const & lvl )
{
 
  isCalMode = (lvl ==0) ? true: false;// save the current setting if it is cal or verify

  /////////////////////////////////////
  // Create a filtered pins
  ///////////////////////////////////////
    
  PinML drivePins_pinMl; //pins 0~5
  PinML termPins_pinMl; //pins 6~11
 //  We need to iterate over the IPinML to build a PinML
  for (utl_IPinMLIter pinIter (pins.Begin()); !pinIter.End(); pinIter++){
    int chNum= (*pinIter).GetBoardChannel();
    PinM tempPinM(utl_PinMCast((*pinIter).GetPgid()));
    if (tempPinM.ValidPin()) {
      // int modChan = chNum % MAX_CHANNELS_PER_PORT_MP1;
      if (chNum < 6)
        drivePins_pinMl+=tempPinM;
      else if (chNum < 12)
        termPins_pinMl += tempPinM; // ch 9 does exist on port 5 and 6
    }
  }

  utl_IPinML  iPinsDrivePins=UTL_GetInternalPinML(drivePins_pinMl); //0,1,2,3,4,5 
  utl_IPinML  iPinsTermPins=UTL_GetInternalPinML(termPins_pinMl); //6,7,8,9,10,11

  Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  Core::Register &reg(hwc.getRegister());  

 //loop per segment.
  for(Core::SegmentRsrcIter segItr(rsrcs);!segItr.atEnd();++segItr) 
    { 
      using namespace PAT;
      int slot    = segItr.getSlotId();
      reg.setResource(*segItr);
      reg.write(PAT::CAL_FB_CTL, PAT::CAL_FB_CTL_CON_FB3V3); // turn on the finger card power
      // Shift Tref edge in 5 nsec increments.
      unsigned const trefVal = 0;  // 0*5 = 0 nsec
      unsigned regDat = ((trefVal << TGEN_CTL_T0_SYNC_SEL_OFFSET) & TGEN_CTL_T0_SYNC_SEL);
      reg.write(TGEN_CTL, regDat |  TGEN_CTL_T0_SYNC_SEL_WE); 
      int wrDat = 19;
      //TODO: Remove; this is now done in S2S_LOAD_PATTERN.
      reg.write(TGEN_MOON_TREF_CNT, wrDat);  //Set Tref period to 200nS
      
      Cosmos::MicroSecDelay::wait(30000);   //30 msec dly for the power to settle.
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      if (UTL_DRIVER_MANAGER::isSimulator() != true)    
        MP1_TcalFB::instance(slot)->connectPhaseDetector(hwc, true /*closed*/);   // close relay on Finger board
      Cosmos::MicroSecDelay::wait(30000);   //30 msec dly for the relay to settle.
      
      // load Cal from Calfile to HW
      Core::Instrument *instr(0);
      instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
      MP1::MP1BoardCalData *calData = 0;
      //calfile mode needs to be changed in order to force reload from file
      calData= &MP1::MP1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL);
      calData = &MP1::MP1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL);
      calData->writeDataToHw(hwc);  //cal data written to HW
    }
  
  /////////////////////////////////////
  // levels
  ///////////////////////////////////////

  UTL_DRIVER_MANAGER *const driverMgr(UTL_DRIVER_MANAGER::GetDriverManager());
  UTL_PROPERTY_MANAGER *const digitalPropMgr(driverMgr->GetPropertyManager("digital"));
  double dVih = 1.5;
  double dVil = 0;
  double dVoh=-0.5, dVol=-0.5;

  FloatM1D vih (pins.GetNumPins(), dVih);
  FloatM1D vil (pins.GetNumPins(), dVil);
  FloatM1D voh (pins.GetNumPins(), dVoh);
  FloatM1D vol (pins.GetNumPins(), dVol);

  digitalPropMgr->WriteProperty(DIGITAL_PR_VIH, pins, vih);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VIL, pins, vil);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VOH, pins, voh);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VOL, pins, vol);

  DigitalDrvModeM1D drv_Mode (pins.GetNumPins(), DIGITAL_DRV_MODE_HIGH);
  digitalPropMgr->WriteProperty(DIGITAL_PR_DRVMODE, pins, drv_Mode);

  ConnectStateM1D ConnectState(pins.GetNumPins(), CONNECT_ON);
  digitalPropMgr->WriteProperty(DIGITAL_PR_DCL_PATH, pins, ConnectState);

  // set the drive pins to drive a pattern 0 to 3v swing.
  FloatM1D drvVih (pins.GetNumPins(), 3.0);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VIH, iPinsDrivePins, drvVih);
  DigitalDrvModeM1D drv_Mode1 (pins.GetNumPins(), DIGITAL_DRV_MODE_PATTERN);
  digitalPropMgr->WriteProperty(DIGITAL_PR_DRVMODE, iPinsDrivePins, drv_Mode1);
  
}

class MP1_PR_S2S_LOAD_PATTERN : public UTL_PROPERTY_INT_PINML
{
	public:
     MP1_PR_S2S_LOAD_PATTERN () : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_LOAD_PATTERN,  // generic driver property id
                           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
                           UTL_PROPERTY_WITHOUT_VALIDATE |
                           UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                           UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~MP1_PR_S2S_LOAD_PATTERN () {}
    void Write(const utl_IPinML& pins, int const& unused1);
};

void MP1_PR_S2S_LOAD_PATTERN::Write(const utl_IPinML& pins, int const & unused1 )
{
  // Load the pattern(s) on all the MPT boards.

  // TODO:  A different pattern (which does not loop infinitely) is required
  // for S2S Startup Delay characterization.
  std::string fileName = GetPatternFilePath("mpt","S2SDiagPattern.pat");
  Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  Core::Register &reg(hwc.getRegister());  

  for (Core::SegmentRsrcIter rItr(rsrcs); !rItr.atEnd(); ++rItr)    
  {
    reg.setResource(*rItr);

    // Halt the CPU and turn off AUX_MEM, clear the error bits    2
    reg.write(PAT::VGEN_CSR, PAT::VGEN_CSR_CPU_HALT);
    reg.write(PAT::VGEN_CSR, PAT::VGEN_CSR_CLR_PAT);
    reg.write(PAT::VGEN_CSR, PAT::VGEN_CSR_ADR_ERR|PAT::VGEN_CSR_CACHE_ERR|PAT::VGEN_CSR_FRM_ERR);
    reg.write(PAT::VGEN_CSR, PAT::VGEN_CSR_AUX_MEM_WE    | 
                        PAT::VGEN_CSR_AUX_MEM_LB_WE | 
              PAT::VGEN_CSR_AUX_MEM_LEN_WE);

    // TREF period must be programmed after MP1SetPeriod, because moon alignment
    // uses a different period.
    int wrDat = 19;  // 200 nsec
    reg.write(PAT::TGEN_MOON_TREF_CNT, wrDat);
  }
  MP1DiagPatternLoader *loader = MP1DiagPatternLoader::instance();
  loader->load(fileName.c_str(), hwc, true);

	// Precondition the driver to low.  This must be done after loading the
	// pattern.
  UTL_DRIVER_MANAGER *const driverMgr(UTL_DRIVER_MANAGER::GetDriverManager());
  UTL_PROPERTY_MANAGER *const digitalPropMgr(driverMgr->GetPropertyManager("digital"));
  DigitalDrvStateM1D a_State (pins.GetNumPins(), DIGITAL_DRV_STATE_LOW);
  digitalPropMgr->WriteProperty (DIGITAL_PR_DRVSTATE, pins, a_State);
  
};

////////////////////////////////////////////////////////////////////////

class  MP1_PR_S2S_CHECKCAL: public  UTL_PROPERTY_BOOL_PM1D 
{
public:
     MP1_PR_S2S_CHECKCAL() : 
       UTL_PROPERTY_BOOL_PM1D(DIGITAL_PR_S2S_CHECKCAL,// generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_CACHE ), 0, true )
     {}
                                                                                              
    void Read(const utl_IPinML& pins, BoolM1D & value);
};

namespace LTXC {
namespace Core {
  // The enum list and the following string names must match.
  enum { calLevels, calDeskew, CalBitCellVern0, calBitCellPhaser, slotOffset };
  char const *calNames[] = {
    "Levels",
    "Deskew",
    "Bit Cell Vern0",
    "Bit Cell Phaser",
    "Deskew Slot Offset",
    };
  unsigned const NUM_CALS = sizeof(calNames) / sizeof(calNames[0]);

#if 0
  // TODO:  figure out how to create an array of function pointers to the
  // "isValid" functions.  I suspect reinterpret_cast is necessary.
  typedef bool (LTXC::Core::InstrCal::*isValidFunction)() const;
  isValidFunction p1 = dynamic_cast<isValidFunction>(&MP1::MP1BoardCalData::Levels::isValid);
  isValidFunction funcPtrs[] = {
    &MP1::MP1BoardCalData::calData.levels.isValid,
    &MP1::MP1BoardCalData::calData.timing.deskew.isValid,
    &MP1::MP1BoardCalData::calData.timing.bitCellVern0.isValid,
    &MP1::MP1BoardCalData::calData.timing.bitCellPhaserMod.isValid,
  };
#endif
};
};

void MP1_PR_S2S_CHECKCAL::Read(const utl_IPinML& pins, BoolM1D& value)
{
   BoolM1D  &isCalOk = value;
   using namespace LTXC::Core;

   utl_IPinMLIter pinIter(pins.Begin()); // this contains the first pin.
   int slot = (*pinIter).GetBoardSlot(); //The pins are for one slot. Just get the slot from first pin. 
   //std::cout<<"slot = "<<slot<<std::endl;
   Core::Instrument *instr(0);
   instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
   MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
   bool overallStatus = true;
   for (unsigned i=0; i < NUM_CALS; ++i) {
     // TODO:  figure out how to refer to the various isValid functions using
     // an array of function pointers.
     bool calOk = true;
     switch (i) {
       case calLevels:
         calOk = calData.levels.isValid();
         break;
       case calDeskew:
         calOk = calData.timing.deskew.drive.isValid();
         break;
      case CalBitCellVern0:
         calOk = calData.timing.bitCellVern0.isValid() ;
         break;
      case calBitCellPhaser:;
         calOk = calData.timing.bitCellPhaserMod.isValid();
         break;
      case slotOffset:;
         if (!isCalMode) {
           // In verify mode we do want to have the Slot cal to be valid.
           calOk = calData.timing.deskewSlotOffset.isValid();
         }
         break;
     }  // switch
     if (! calOk) {
       cout << "\nWarning: MP1_PR_S2S_CHECKCAL::Read():  " << calNames[i]
         << " cal for slot " << slot << " is not valid" << endl;
       overallStatus = false;
     }
   }  // for i

   BoolM1D tmpp (pins.GetNumPins(), overallStatus);
   isCalOk=tmpp;
}
////////////////////////////////////////////////////////////////////////

class  MP1_PR_S2S_GETSTARTSTOP_REF: public  UTL_PROPERTY_STRUCT_PINML 
{
public:
     MP1_PR_S2S_GETSTARTSTOP_REF() : 
       UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_S2S_GETSTARTSTOP_REF,// generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_CACHE )){ 
     }
                                                                                              
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT  & value);
};

void MP1_PR_S2S_GETSTARTSTOP_REF::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT & value)
{
	UTL_DiagS2SInfoStruct &ds2sInfo = ( UTL_DiagS2SInfoStruct&) value;

  double startPt=0, stopPt=180.0e-09, bestFind=90.0e-09, vernierLsb = LSB_VERNIER_STARTUP_DLY;
  int width=10000; // Not used in MPT

  // instrument->diagS2SSetupAndGetStartStopPt_Ref(sigId,startPt, stopPt, width, bestFind);

  ds2sInfo.startPt=startPt;
  ds2sInfo.stopPt=stopPt;
  ds2sInfo.width=width;
  ds2sInfo.bestFind=bestFind;
  ds2sInfo.vernierLsb = vernierLsb;

}
////////////////////////////////////////////////////////////////////////

class  MP1_PR_S2S_GETSTARTSTOP: public  UTL_PROPERTY_STRUCT_PINML
{
public:
     MP1_PR_S2S_GETSTARTSTOP() : 
       UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_S2S_GETSTARTSTOP,// generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_CACHE )){ 
     }
                                                                                              
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT  & value);
};

void MP1_PR_S2S_GETSTARTSTOP::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT & value)
{
	UTL_DiagS2SInfoStruct &ds2sInfo = ( UTL_DiagS2SInfoStruct&) value;

  double startPt=0, stopPt=180.0e-09, bestFind=90.0e-09, vernierLsb = LSB_VERNIER_STARTUP_DLY;
  int width=100000; // Not used in MPT

  //get the slot offset value from the Cal file if it is a verify
  //For Tornado the cal correction is in the same register that is used to search for the edge(startup_dly).
  //
  if (!isCalMode)
    {
      utl_IPinMLIter pinIter(pins.Begin()); // this contains the first pin.
      int slot = (*pinIter).GetBoardSlot(); //The pins are for one slot. Just get the slot from first pin. 
      //std::cout<<"slot = "<<slot<<std::endl;
      Core::Instrument *instr(0);
      instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
      MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
      calOffsetFromFile = calData.timing.deskewSlotOffset.accessElement().getD();
    }

  ds2sInfo.startPt=startPt;
  ds2sInfo.stopPt=stopPt;
  ds2sInfo.width=width;
  ds2sInfo.bestFind=bestFind;
  ds2sInfo.vernierLsb = vernierLsb;
  
}

////////////////////////////////////////////////////////////////////////
class MP1_PR_S2S_SETUP_FINAL_REF: public UTL_PROPERTY_INT_PINML
{
	public:
     MP1_PR_S2S_SETUP_FINAL_REF() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_SETUP_FINAL_REF,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~MP1_PR_S2S_SETUP_FINAL_REF() {}
    void Write(const utl_IPinML& pins, int const& initlvl);
};


void MP1_PR_S2S_SETUP_FINAL_REF::Write(const utl_IPinML& pins, int const & lvl )
{

}

////////////////////////////////////////////////////////////////////////

class  MP1_PR_S2S_SET_EDGE_START: public  UTL_PROPERTY_STRUCT_PINML 
{
public:
     MP1_PR_S2S_SET_EDGE_START() : 
       UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_S2S_SET_EDGE_START,// generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_CACHE )){ 
     }
                                                                                              
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT  & value);
};

void MP1_PR_S2S_SET_EDGE_START::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT & value)
{
	UTL_DiagS2SSetEdgeStruct &ds2sInfo = ( UTL_DiagS2SSetEdgeStruct&) value;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  
  //loop per segment.
  for(Core::SegmentRsrcIter segItr(rsrc);!segItr.atEnd();++segItr) {
        
    reg.setResource(*segItr);
    int dlyVal =  int ((ds2sInfo.offset / LSB_VERNIER_STARTUP_DLY)+0.5); 
    dlyVal += MP1SetPeriod::instance()->getStartupDelayAdjustment((*segItr).getSlotId());
    if (!isCalMode) 
      dlyVal +=calOffsetFromFile; //In Verify mode add the cal offset. Basically we want to end up with 0 correction.

    reg.write( PAT::STARTUP_DLY, dlyVal); 
    // std::cout<< "MP1_PR_S2S_SET_EDGE_START:: PAT::STARTUP_DLY ="<<dlyVal<<" ds2sInfo.offset ="<<ds2sInfo.offset<<endl;
  }


}
////////////////////////////////////////////////////////////////////////
class MP1_PR_S2S_SETUPSTART_PAT: public UTL_PROPERTY_INT_PINML
{
	public:
     MP1_PR_S2S_SETUPSTART_PAT() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_SETUPSTART_PAT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~MP1_PR_S2S_SETUPSTART_PAT() {}
    void Write(const utl_IPinML& pins, int const& startAddr);
};


void MP1_PR_S2S_SETUPSTART_PAT::Write(const utl_IPinML& pins, int const & startAddr )
{
 
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(pins.GetFilteredTesterBusResource());

  Core::HWContext::ResourcePusher pushit(hwc,rsrc );
  Cosmos::MicroSecDelay::wait(5000);   //5mSec sec Settling time.

  MP1DiagPatternLoader *loader = MP1DiagPatternLoader::instance();
  loader->start("mySeq1", hwc, 0.0/*0=Don't wait for pattern to finish*/, false /*doStartBurst*/);
  Cosmos::MicroSecDelay::wait(5000);   //5mSec sec Settling time.

}
////////////////////////////////////////////////////////////////////////
class MP1_PR_S2S_POSTSETUPSTART_PAT: public UTL_PROPERTY_INT_PINML
{
	public:
     MP1_PR_S2S_POSTSETUPSTART_PAT() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_POSTSETUPSTART_PAT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~MP1_PR_S2S_POSTSETUPSTART_PAT() {}
    void Write(const utl_IPinML& pins, int const& startAddr);
};


void MP1_PR_S2S_POSTSETUPSTART_PAT::Write(const utl_IPinML& pins, int const & startAddr )
{
}

////////////////////////////////////////////////////////////////////////
class MP1_PR_S2S_SETUPSTOP_PAT: public UTL_PROPERTY_INT_PINML
{
	public:
     MP1_PR_S2S_SETUPSTOP_PAT() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_SETUPSTOP_PAT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~MP1_PR_S2S_SETUPSTOP_PAT() {}
    void Write(const utl_IPinML& pins, int const& val);
};


void MP1_PR_S2S_SETUPSTOP_PAT::Write(const utl_IPinML& pins, int const & val )
{
  Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  MP1DiagPatternLoader *loader = MP1DiagPatternLoader::instance();
  loader->clearFlag(hwc, 0);
  Cosmos::MicroSecDelay::wait(5000);   //5mSec sec Settling time for the loop to stop
}
////////////////////////////////////////////////////////////////////////
class MP1_PR_S2S_POSTSETUPSTOP_PAT: public UTL_PROPERTY_INT_PINML
{
	public:
     MP1_PR_S2S_POSTSETUPSTOP_PAT() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_POSTSETUPSTOP_PAT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~MP1_PR_S2S_POSTSETUPSTOP_PAT() {}
    void Write(const utl_IPinML& pins, int const& val);
};


void MP1_PR_S2S_POSTSETUPSTOP_PAT::Write(const utl_IPinML& pins, int const & val )
{

}

////////////////////////////////////////////////////////////////////////

class  MP1_PR_S2S_SAVE_CAL: public  UTL_PROPERTY_STRUCT_PINML 
{
public:
     MP1_PR_S2S_SAVE_CAL() : 
       UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_S2S_SAVE_CAL,// generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_CACHE )){ 
     }
                                                                                              
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT  & value);
};

void MP1_PR_S2S_SAVE_CAL::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT & value)
{
	 UTL_DiagS2SSaveCalInfoStruct &ds2sSaveCalInfo = (UTL_DiagS2SSaveCalInfoStruct &) value;
   utl_IPinMLIter pinIter(pins.Begin()); // this contains the first pin.
   int slot = (*pinIter).GetBoardSlot(); //The pins are for one slot. Just get the slot from first pin. 

   //std::cout<<"slot = "<<slot<<std::endl;
   Core::Instrument *instr(0);
   instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
      MP1::MP1BoardCalData &calData(MP1::MP1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

   double tmpValOffset = ((ds2sSaveCalInfo.offset * 1.0e12) / LSB_VERNIER_STARTUP_DLY);
   tmpValOffset+=0.5;

   double valOffset = floor(tmpValOffset); // the Value saved in the cal file is the register value for STARTUP_DLY

   int slotRef = ds2sSaveCalInfo.refSlot;
   std::string  slotsUsedToCal = ds2sSaveCalInfo.SlotsUsedToCal;

   calData.timing.deskewSlotOffset.accessElement().setD(valOffset);
   calData.timing.deskewSlotOffset.setSlotId(slot);
   calData.timing.deskewSlotOffset.setRefSlotId(slotRef);
   LTXC::Cosmos::BitMask slotsUsed(slotsUsedToCal);
   calData.timing.deskewSlotOffset.setSlotsUsed(slotsUsed);

   Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
   Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
   calData.writeDataToHw(hwc);

   calData.save();
   
}

////////////////////////////////////////////////////////////////////////

class MP1_PR_S2S_CLEANUP: public UTL_PROPERTY_INT_PINML
{
	public:
     MP1_PR_S2S_CLEANUP() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_CLEANUP,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~MP1_PR_S2S_CLEANUP() {}
    void Write(const utl_IPinML& pins, int const& initlvl);
};


void MP1_PR_S2S_CLEANUP::Write(const utl_IPinML& pins, int const & initlvl )
{

  Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  //loop per segment.
  for(Core::SegmentRsrcIter segItr(rsrcs);!segItr.atEnd();++segItr) 
    {
      int slot    = segItr.getSlotId();
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      if (UTL_DRIVER_MANAGER::isSimulator() != true)    
        MP1_TcalFB::instance(slot)->connectPhaseDetector(hwc, false /*closed*/);  // open relay on Finger board
      Cosmos::MicroSecDelay::wait(30000);   //30 msec dly for the relay to settle.
      reg.setResource(*segItr);
      reg.write(PAT::CAL_FB_CTL, PAT::CAL_FB_CTL_CON_FB3V3_RESET); // turn Off the finger card power
    }

  Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  MP1DiagPatternLoader *loader = MP1DiagPatternLoader::instance();
  loader->abort(hwc);
  loader->unload(hwc);
}
  
///////////////////////////////End of S2S/////////////////////////////////////////

void MP1_DRIVER::InitializeDiags()
{
  // Make sure you only register diag properties in the physical driver when
  // the diag generic driver is loaded (registration will fail if the apps
  // driver is loaded instead). 
  if (UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) != UTL_DRIVER_TYPE_GENERIC_DIAG)
    return;

  RegisterProperty(new MP1_PR_S2S_INIT());
  RegisterProperty(new MP1_PR_S2S_SETUPFORTEST());
  RegisterProperty(new MP1_PR_S2S_LOAD_PATTERN());
  RegisterProperty(new MP1_PR_S2S_CHECKCAL());
  RegisterProperty(new MP1_PR_S2S_GETSTARTSTOP_REF());
  RegisterProperty(new MP1_PR_S2S_GETSTARTSTOP());
  RegisterProperty(new MP1_PR_S2S_SETUP_FINAL_REF());
  RegisterProperty(new MP1_PR_S2S_SET_EDGE_START());
  RegisterProperty(new MP1_PR_S2S_SETUPSTART_PAT());
  RegisterProperty(new MP1_PR_S2S_POSTSETUPSTART_PAT());
  RegisterProperty(new MP1_PR_S2S_SETUPSTOP_PAT());
  RegisterProperty(new MP1_PR_S2S_POSTSETUPSTOP_PAT());
  RegisterProperty(new MP1_PR_S2S_SAVE_CAL());
  RegisterProperty(new MP1_PR_S2S_CLEANUP());  


}
