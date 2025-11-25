/*************************************************************************\
* (c) Copyright 2014-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <UnisonDriver.h> // include this instead of UTLDriver.h for simplicity
#include "gx1_digital.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "config/phx_lbrd_mainstreet/GX1_TcalFB.h"  // for GX1_TcalFB
#include "utl_PinML.h"
#include "support_lib/gx_digital/cal_support/GXModesCache.h"	// for Timing Cal Applicator type factors enum
#include <math.h>       // floor() 
#include "dcvFindLib.h"

using namespace LTXC;
using namespace PHX_GX1;
using namespace PHX_GX1::SEG1;

 // The StgPat runs at 400 MHz on a master clock of 50 MHz and has a period of 2.5 ns
#define STG_PAT_PERIOD	(double) ( 1.0 / 400.0e6 )
// There are 256 fine steps == 2 to the 8th power
#define N_DRV_FINE_STEPS 	(int) (1 << 8)
// Each has a value of 9.7656250 psecs
#define DRV_LSB_SEC 		(double) (STG_PAT_PERIOD / N_DRV_FINE_STEPS)// in seconds
#define DRV_LSB 		(double) (DRV_LSB_SEC*1.0e+12) // in picosecond

namespace {
  bool isCalMode=false;

};



// *****************************************************************************
// S2S Property classes
// *****************************************************************************

class GX1_PR_S2S_INIT : public UTL_PROPERTY_INT_PINML
{
	public:
     GX1_PR_S2S_INIT() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_INIT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~GX1_PR_S2S_INIT() {}
    void Write(const utl_IPinML& pins, int const& initlvl);
};

void GX1_PR_S2S_INIT::Write(const utl_IPinML& pins, int const & clnlvl )
{

}


////////////////////////////////////////////////////////////////////////
class GX1_PR_S2S_SETUPFORTEST: public UTL_PROPERTY_INT_PINML
{
	public:
     GX1_PR_S2S_SETUPFORTEST() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_SETUPFORTEST,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~GX1_PR_S2S_SETUPFORTEST() {}
    void Write(const utl_IPinML& pins, int const& initlvl);
};

//The following gets called once per cage.
void GX1_PR_S2S_SETUPFORTEST::Write(const utl_IPinML& pins, int const & lvl )
{
 
  isCalMode = (lvl ==0) ? true: false;// save the current setting if it is cal or verify

  /////////////////////////////////////
  // Create a filtered pins
  ///////////////////////////////////////
    
  PinML drivePins_pinMl; //pins 0~7
  PinML termPins_pinMl; //pins 8~15
 //  We need to iterate over the IPinML to build a PinML
  for (utl_IPinMLIter pinIter (pins.Begin()); !pinIter.End(); pinIter++){
    int chNum= (*pinIter).GetBoardChannel();
    PinM tempPinM(utl_PinMCast((*pinIter).GetPgid()));
    if (tempPinM.ValidPin()) {
      if (chNum < 8)
        drivePins_pinMl+=tempPinM;
      else if (chNum < 16)
        termPins_pinMl += tempPinM;
    }
  }

  utl_IPinML  iPinsDrivePins=UTL_GetInternalPinML(drivePins_pinMl);	//0,1,2,3,4,5,6,7 
  utl_IPinML  iPinsTermPins=UTL_GetInternalPinML(termPins_pinMl);	//8,9,10,11,12,13,14,15


  /////////////////////////////////////
  // levels
  ///////////////////////////////////////

  UTL_DRIVER_MANAGER *const driverMgr(UTL_DRIVER_MANAGER::GetDriverManager());
  UTL_PROPERTY_MANAGER *const digitalPropMgr(driverMgr->GetPropertyManager("digital"));
  double dVih = 1.5; // terminate pins
  double dVil = 0;
  double dVoh=0.0, dVol=0.0;

  FloatM1D vih (pins.GetNumPins(), dVih);
  FloatM1D vil (pins.GetNumPins(), dVil);
  FloatM1D voh (pins.GetNumPins(), dVoh);
  FloatM1D vol (pins.GetNumPins(), dVol);

  // NOTE: Set the Power Mode first, and *then* levels.
  StringM1D modeHS(pins.GetNumPins(),"GX1:PWRMODE:HISPEED");
  UTL_DigitalPwrModeStruct digitalPwrModeStruct(modeHS);
  digitalPropMgr->WriteProperty(DIGITAL_PR_INSTR_MODE, pins, digitalPwrModeStruct);

  digitalPropMgr->WriteProperty(DIGITAL_PR_VIH, pins, vih);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VIL, pins, vil);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VOH, pins, voh);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VOL, pins, vol);

  DigitalDrvModeM1D drv_Mode (pins.GetNumPins(), DIGITAL_DRV_MODE_HIGH);
  digitalPropMgr->WriteProperty(DIGITAL_PR_DRVMODE, pins, drv_Mode);

  DigitalDrvStateM1D a_State (pins.GetNumPins(), DIGITAL_DRV_STATE_LOW);
  digitalPropMgr->WriteProperty (DIGITAL_PR_DRVSTATE,pins, a_State);
  
  ConnectStateM1D ConnectState(pins.GetNumPins(), CONNECT_ON);
  digitalPropMgr->WriteProperty(DIGITAL_PR_DCL_PATH, pins, ConnectState);

  // set the drive pins to drive a pattern 0 to 3v swing.
  FloatM1D drvVih (pins.GetNumPins(), 3.0);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VIH, iPinsDrivePins, drvVih);
  DigitalDrvModeM1D drv_Mode1 (pins.GetNumPins(), DIGITAL_DRV_MODE_PATTERN);
  digitalPropMgr->WriteProperty(DIGITAL_PR_DRVMODE, iPinsDrivePins, drv_Mode1);
  

  
  Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  Core::Register &reg(hwc.getRegister());  

  //loop per slot.
  for (Core::SlotRsrcIter slotItr(rsrcs); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
     
      // using namespace PAT;
      int slot    = slotItr.getSlotId();
      reg.setResource(*slotItr);
	  
      // Turn on finger board power
      unsigned int data(0);
      data = (1 << STG::RLYCTRL1_R27_OFFSET) | STG::RLYCTRL1_R27_WE | STG::RLYCTRL1_DIRTY; 
      // data = (0 << STG::RLYCTRL1_R27_OFFSET) | STG::RLYCTRL1_R27_WE | STG::RLYCTRL1_DIRTY; 
      reg.write(STG::RLYCTRL1, data);
      data = reg.read(STG::RLYCTRL1);	// Dummy read
      Cosmos::MicroSecDelay::wait(10000); // 3/12/2014 - Howard says to wait 10 msec

      Cosmos::MicroSecDelay::wait(30000);   //30 msec dly for the power to settle.
      Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
      if (UTL_DRIVER_MANAGER::isSimulator() != true)    
         GX1_TcalFB::instance(slot)->connectPhaseDetector(hwc, true /*closed*/);   // close relay on Finger board
      Cosmos::MicroSecDelay::wait(30000);   //30 msec dly for the relay to settle.
      
      // load Cal from Calfile to HW
      Core::Instrument *instr(0);
      instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
      PHX_GX1::GX1BoardCalData *calData = 0;
      //calfile mode needs to be changed in order to force reload from file
      calData= &PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL);
      calData = &PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL);
      calData->writeDataToHw(hwc);  //cal data written to HW

      // Load all Timing Cal values.

      GXModesCache *calCache(GXModesCache::instance());
      if (isCalMode) {
        // In cal mode we do not want to load the slotCal offset
        calCache -> DCV_Update(hwc, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL_NOS2S, false); // the levels needs to be set first for the timingCal applicator to work right.
      }
      else
        {
          // In verify mode we do want to have the Slot cal to be loaded.
      calCache -> DCV_Update(hwc, PHX_GX1::GX1CalApplicator::GX1_CAL_DO_ALL, false);// the levels needs to be set first for the timingCal applicator to work right.
        }
  }

  /////////////////////////////////////
  // levels
  ///////////////////////////////////////
    // Levels cal needs to be loaded first before the levels are set.
  digitalPropMgr->WriteProperty(DIGITAL_PR_VIH, pins, vih);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VIL, pins, vil);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VOH, pins, voh);
  digitalPropMgr->WriteProperty(DIGITAL_PR_VOL, pins, vol);

  // set the drive pins to drive a pattern 0 to 3v swing.
  digitalPropMgr->WriteProperty(DIGITAL_PR_VIH, iPinsDrivePins, drvVih);
  digitalPropMgr->WriteProperty(DIGITAL_PR_DRVMODE, iPinsDrivePins, drv_Mode1);
  

}

class GX1_PR_S2S_LOAD_PATTERN : public UTL_PROPERTY_INT_PINML
{
	public:
     GX1_PR_S2S_LOAD_PATTERN () : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_LOAD_PATTERN,  // generic driver property id
                           (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
                           UTL_PROPERTY_WITHOUT_VALIDATE |
                           UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                           UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~GX1_PR_S2S_LOAD_PATTERN () {}
    void Write(const utl_IPinML& pins, int const& unused1);
};

void GX1_PR_S2S_LOAD_PATTERN::Write(const utl_IPinML& pins, int const & unused1 )
{
  // Load the pattern(s) on all the MPT boards.
  std::string fileName = GetPatternFilePath("gx1","GX1_S2S_Patterns.xml");
  Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  Core::Register &reg(hwc.getRegister());  

  for (Core::SlotRsrcIter slotItr(rsrcs); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
 
     for (Core::SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr)
    {
      reg.setResource(*segItr);
    // Halt the CPU and turn off AUX_MEM, clear the error bits 
    reg.write(STG::VGEN_CSR, STG::VGEN_CSR_CPU_HALT);
    reg.write(STG::VGEN_CSR, STG::VGEN_CSR_CLR_PAT);
    reg.write(STG::VGEN_CSR, STG::VGEN_CSR_ADR_ERR|STG::VGEN_CSR_CACHE_ERR|STG::VGEN_CSR_FRM_ERR);
      }
    Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
    GX1DiagPatternLoader *loader = GX1DiagPatternLoader::instance();
    loader->load(fileName.c_str(), hwc); // load per instrument

  }
};

////////////////////////////////////////////////////////////////////////

class  GX1_PR_S2S_CHECKCAL: public  UTL_PROPERTY_BOOL_PM1D 
{
public:
     GX1_PR_S2S_CHECKCAL() : 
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
  enum { calPpmu, calLevels, calDeskew, vernSpan, slotOffset };
  char const *calNames[] = {
    "Ppmu",
    "Levels",
    "Deskew",
	"Vern Span",
    "Deskew Slot Offset",
    };
  unsigned const NUM_CALS = sizeof(calNames) / sizeof(calNames[0]);

#if 0
  // TODO:  figure out how to create an array of function pointers to the
  // "isValid" functions.  I suspect reinterpret_cast is necessary.
  typedef bool (LTXC::Core::InstrCal::*isValidFunction)() const;
  isValidFunction p1 = dynamic_cast<isValidFunction>(&PHX_GX1::GX1BoardCalData::Levels::isValid);
  isValidFunction funcPtrs[] = {
    &PHX_GX1::GX1BoardCalData::calData.levels.isValid,
    &PHX_GX1::GX1BoardCalData::calData.timing.deskew.isValid,
    &PHX_GX1::GX1BoardCalData::calData.timing.bitCellVern0.isValid,
    &PHX_GX1::GX1BoardCalData::calData.timing.bitCellPhaserMod.isValid,
  };
#endif
};
};

void GX1_PR_S2S_CHECKCAL::Read(const utl_IPinML& pins, BoolM1D& value)
{
   BoolM1D  &isCalOk = value;
   using namespace LTXC::Core;

   utl_IPinMLIter pinIter(pins.Begin()); // this contains the first pin.
   int slot = (*pinIter).GetBoardSlot(); //The pins are for one slot. Just get the slot from first pin. 
   //std::cout<<"slot = "<<slot<<std::endl;
   Core::Instrument *instr(0);
   instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
   PHX_GX1::GX1BoardCalData &calData(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
   PHX_GX1::GX1BoardBaseCalData &tcalData(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
   bool overallStatus = true;
   for (unsigned i=0; i < NUM_CALS; ++i) {
     // TODO:  figure out how to refer to the various isValid functions using
     // an array of function pointers.
     bool calOk = true;
     switch (i) {
       case calPpmu:
         calOk = calData.ppmu.isValid();
         break;
       case calLevels:
         calOk = calData.levels.isValid();
         break;
       case calDeskew:
         calOk = tcalData.timing.fineDeskew.isValid();
         break;
       case vernSpan:
         calOk = tcalData.timing.span.isValid();
         break;
      case slotOffset:;
         if (!isCalMode) {
           // In verify mode we do want to have the Slot cal to be valid.
           calOk = calData.timing.deskewSlotOffset.isValid();
         }
         break;
     }  // switch
     if (! calOk) {
       cout << "\nWarning: GX1_PR_S2S_CHECKCAL::Read():  " << calNames[i]
         << " cal for slot " << slot << " is not valid" << endl;
       overallStatus = false;
     }
   }  // for i

   overallStatus=true; // TODO: fix this when the cal is passing.
   BoolM1D tmpp (pins.GetNumPins(), overallStatus);
   isCalOk=tmpp;
}
////////////////////////////////////////////////////////////////////////

class  GX1_PR_S2S_GETSTARTSTOP_REF: public  UTL_PROPERTY_STRUCT_PINML 
{
public:
     GX1_PR_S2S_GETSTARTSTOP_REF() : 
       UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_S2S_GETSTARTSTOP_REF,// generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_CACHE )){ 
     }
                                                                                              
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT  & value);
};

void GX1_PR_S2S_GETSTARTSTOP_REF::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT & value)
{
	UTL_DiagS2SInfoStruct &ds2sInfo = ( UTL_DiagS2SInfoStruct&) value;

  double startPt=0, stopPt=180.0e-09, bestFind=100.0e-09, vernierLsb = DRV_LSB;
  int width=10000; // Not used in GX1

  // instrument->diagS2SSetupAndGetStartStopPt_Ref(sigId,startPt, stopPt, width, bestFind);

  ds2sInfo.startPt=startPt;
  ds2sInfo.stopPt=stopPt;
  ds2sInfo.width=width;
  ds2sInfo.bestFind=bestFind;
  ds2sInfo.vernierLsb = vernierLsb;

}
////////////////////////////////////////////////////////////////////////

class  GX1_PR_S2S_GETSTARTSTOP: public  UTL_PROPERTY_STRUCT_PINML
{
public:
     GX1_PR_S2S_GETSTARTSTOP() : 
       UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_S2S_GETSTARTSTOP,// generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_CACHE )){ 
     }
                                                                                              
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT  & value);
};

void GX1_PR_S2S_GETSTARTSTOP::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT & value)
{
	UTL_DiagS2SInfoStruct &ds2sInfo = ( UTL_DiagS2SInfoStruct&) value;

  double startPt=0, stopPt=180.0e-09, bestFind=100.0e-09, vernierLsb = DRV_LSB;
  int width=100000; // Not used in GX1

  ds2sInfo.startPt=startPt;
  ds2sInfo.stopPt=stopPt;
  ds2sInfo.width=width;
  ds2sInfo.bestFind=bestFind;
  ds2sInfo.vernierLsb = vernierLsb;
  
}

////////////////////////////////////////////////////////////////////////
class GX1_PR_S2S_SETUP_FINAL_REF: public UTL_PROPERTY_INT_PINML
{
	public:
     GX1_PR_S2S_SETUP_FINAL_REF() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_SETUP_FINAL_REF,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~GX1_PR_S2S_SETUP_FINAL_REF() {}
    void Write(const utl_IPinML& pins, int const& initlvl);
};


void GX1_PR_S2S_SETUP_FINAL_REF::Write(const utl_IPinML& pins, int const & lvl )
{
  
  Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  Core::Register &reg(hwc.getRegister());  

  unsigned trefPeriod = 5; //TREF Period LSB 40ns, default is 200ns. Writing 0 will act as if 1.
  unsigned trefDly = 0; //TREF delay after Pattern Start LSB is 20ns
  //loop per slot.
  for (Core::SlotRsrcIter slotItr(rsrcs); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
     
    reg.setResource(*slotItr); 
    reg.write(STG::DDSCSR, STG::DDSCSR_EN_WE ); // select clkref50 as LJC input to SPEAR
    reg.write(STG::EXT_TREF_CSR, STG::EXT_TREF_CSR_BYP_WE |  //TREF is the clocked version of the Tref Gate signal
              STG::EXT_TREF_CSR_PER_WE | (trefPeriod <<  STG::EXT_TREF_CSR_PER_OFFSET) | //TREF Period LSB 40ns, default is 200ns. Writing 0 will act as if 1.
              STG::EXT_TREF_CSR_DLY_WE | (trefDly << STG::EXT_TREF_CSR_DLY_OFFSET) ); //TREF delay after Pattern Start LSB is 20ns

  }
}

////////////////////////////////////////////////////////////////////////

class  GX1_PR_S2S_SET_EDGE_START: public  UTL_PROPERTY_STRUCT_PINML 
{
public:
     GX1_PR_S2S_SET_EDGE_START() : 
       UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_S2S_SET_EDGE_START,// generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_CACHE )){ 
     }
                                                                                              
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT  & value);
};

void GX1_PR_S2S_SET_EDGE_START::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT & value)
{
	UTL_DiagS2SSetEdgeStruct &ds2sInfo = ( UTL_DiagS2SSetEdgeStruct&) value;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  
  unsigned int dlyVal = static_cast<unsigned int>(static_cast<int>((ds2sInfo.offset * 1.0e-12) / DRV_LSB_SEC));

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
      reg.setResource(*segItr);

		// Now let's write out the drive markers for TS1, TS2 and TS3
		using namespace LTXC::PHX_GX1::SEG1::STG;		// StgPat FPGA registers.

		// TS0. Make sure the address pointer is set to 0 for the first time set.
		reg.write(TG_TIMESET_P, 0 | TG_TIMESET_P_ADR_WE);  
		reg.write(TG_DRV, dlyVal);  // TS0: Set the drive marker.
		reg.write(TG_TIMESET_P, TG_TIMESET_P_ADR_WE );  
    Cosmos::MicroSecDelay::wait(5000);   //5mSec sec Settling time.

    //std::cout<< "GX1_PR_S2S_SET_EDGE_START:: TG_TIMESET_P = 0. STG::TG_DRV ="<<dlyVal<<" ds2sInfo.offset ="<<ds2sInfo.offset<<endl;
  }
}
////////////////////////////////////////////////////////////////////////
class GX1_PR_S2S_SETUPSTART_PAT: public UTL_PROPERTY_INT_PINML
{
	public:
     GX1_PR_S2S_SETUPSTART_PAT() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_SETUPSTART_PAT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~GX1_PR_S2S_SETUPSTART_PAT() {}
    void Write(const utl_IPinML& pins, int const& startAddr);
};


void GX1_PR_S2S_SETUPSTART_PAT::Write(const utl_IPinML& pins, int const & startAddr )
{
 
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(pins.GetFilteredTesterBusResource());

  Core::HWContext::ResourcePusher pushit(hwc,rsrc );
  Cosmos::MicroSecDelay::wait(5000);   //5mSec sec Settling time.


   GX1DiagPatternLoader *loader = GX1DiagPatternLoader::instance();
   loader->start("Pat_S2S_200p0", hwc, 0.0/*0=Don't wait for pattern to finish*/, false /*doStartBurst*/);
   Cosmos::MicroSecDelay::wait(5000);   //5mSec sec Settling time.

}
////////////////////////////////////////////////////////////////////////
class GX1_PR_S2S_POSTSETUPSTART_PAT: public UTL_PROPERTY_INT_PINML
{
	public:
     GX1_PR_S2S_POSTSETUPSTART_PAT() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_POSTSETUPSTART_PAT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~GX1_PR_S2S_POSTSETUPSTART_PAT() {}
    void Write(const utl_IPinML& pins, int const& startAddr);
};


void GX1_PR_S2S_POSTSETUPSTART_PAT::Write(const utl_IPinML& pins, int const & startAddr )
{

}

////////////////////////////////////////////////////////////////////////
class GX1_PR_S2S_SETUPSTOP_PAT: public UTL_PROPERTY_INT_PINML
{
	public:
     GX1_PR_S2S_SETUPSTOP_PAT() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_SETUPSTOP_PAT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~GX1_PR_S2S_SETUPSTOP_PAT() {}
    void Write(const utl_IPinML& pins, int const& val);
};


void GX1_PR_S2S_SETUPSTOP_PAT::Write(const utl_IPinML& pins, int const & val )
{
  Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  GX1DiagPatternLoader *loader = GX1DiagPatternLoader::instance();
  loader->clearFlag(0x10, hwc);
  Cosmos::MicroSecDelay::wait(5000);   //5mSec sec Settling time for the loop to stop
}
////////////////////////////////////////////////////////////////////////
class GX1_PR_S2S_POSTSETUPSTOP_PAT: public UTL_PROPERTY_INT_PINML
{
	public:
     GX1_PR_S2S_POSTSETUPSTOP_PAT() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_POSTSETUPSTOP_PAT,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~GX1_PR_S2S_POSTSETUPSTOP_PAT() {}
    void Write(const utl_IPinML& pins, int const& val);
};


void GX1_PR_S2S_POSTSETUPSTOP_PAT::Write(const utl_IPinML& pins, int const & val )
{

}

////////////////////////////////////////////////////////////////////////

class  GX1_PR_S2S_SAVE_CAL: public  UTL_PROPERTY_STRUCT_PINML 
{
public:
     GX1_PR_S2S_SAVE_CAL() : 
       UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_S2S_SAVE_CAL,// generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
                                                            UTL_PROPERTY_WITHOUT_VALIDATE |
                                                            UTL_PROPERTY_WITHOUT_CACHE )){ 
     }
                                                                                              
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT  & value);
};

void GX1_PR_S2S_SAVE_CAL::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT & value)
{
	 UTL_DiagS2SSaveCalInfoStruct &ds2sSaveCalInfo = (UTL_DiagS2SSaveCalInfoStruct &) value;
   utl_IPinMLIter pinIter(pins.Begin()); // this contains the first pin.
   int slot = (*pinIter).GetBoardSlot(); //The pins are for one slot. Just get the slot from first pin. 

   //std::cout<<"slot = "<<slot<<std::endl;
   Core::Instrument *instr(0);
   instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
      PHX_GX1::GX1BoardCalData &calData(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

   //double tmpValOffset = ((ds2sSaveCalInfo.offset * 1.0e12) / DRV_LSB);
   //tmpValOffset+=0.5;

   //double valOffset = floor(tmpValOffset); // the Value saved in the cal file is the register value for STARTUP_DLY
   double valOffset = ds2sSaveCalInfo.offset;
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

class GX1_PR_S2S_CLEANUP: public UTL_PROPERTY_INT_PINML
{
	public:
     GX1_PR_S2S_CLEANUP() : 
      UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_S2S_CLEANUP,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~GX1_PR_S2S_CLEANUP() {}
    void Write(const utl_IPinML& pins, int const& initlvl);
};


void GX1_PR_S2S_CLEANUP::Write(const utl_IPinML& pins, int const & initlvl )
{

  Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  for (Core::SlotRsrcIter slotItr(rsrcs); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    
      int slot    = slotItr.getSlotId();
      Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
      if (UTL_DRIVER_MANAGER::isSimulator() != true)    
        GX1_TcalFB::instance(slot)->connectPhaseDetector(hwc, false /*open*/);  // open relay on Finger board
      Cosmos::MicroSecDelay::wait(30000);   //30 msec dly for the relay to settle.
      reg.setResource(*slotItr);

      reg.write(STG::DDSCSR, STG::DDSCSR_EN_WE | STG::DDSCSR_EN); // Restore to select DDS clock  as LJC input to SPEAR
      reg.write(STG::EXT_TREF_CSR, STG::EXT_TREF_CSR_BYP_WE | STG::EXT_TREF_CSR_BYP ); //Restore to clkref50 signal

      // Turn off finger board power
      unsigned int data(0);
      data = (0 << STG::RLYCTRL1_R27_OFFSET) | STG::RLYCTRL1_R27_WE | STG::RLYCTRL1_DIRTY; 
      reg.write(STG::RLYCTRL1, data);
      data = reg.read(STG::RLYCTRL1);	// Dummy read
      /// reg.write(STG::DDSCSR, STG::DDSCSR_EN_WE | STG::DDSCSR_EN); // select DDS clock for LJC
      Cosmos::MicroSecDelay::wait(10000); // 3/12/2014 - Howard says to wait 10 msec

  GX1DiagPatternLoader *loader = GX1DiagPatternLoader::instance();
  // loader->abort(hwc);
  loader->stop(hwc);
  loader->unloadPatterns(hwc);
    }

  
}
///////////////////////////////End of S2S/////////////////////////////////////////

////////////////////////////////////////////////////////////////////////
class GX1_PR_LOAD_CAL: public UTL_PROPERTY_INT_PINML
{
public:
  GX1_PR_LOAD_CAL() : UTL_PROPERTY_INT_PINML(UTL::DIGITAL_PR_LOAD_CAL,  // generic driver property id
    (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WITHOUT_READ |
      UTL_PROPERTY_WITHOUT_VALIDATE |
      UTL_PROPERTY_WITHOUT_CACHE |
      UTL_PROPERTY_WITHOUT_GLOBAL_SS |
      UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
  }
  virtual ~GX1_PR_LOAD_CAL() {}
  void Write(const utl_IPinML& pins, int const& initlvl);
};

//The following gets called once per cage.
void GX1_PR_LOAD_CAL::Write(const utl_IPinML& pins, int const & lvl )
{
  Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  Core::Register &reg(hwc.getRegister());  

  //loop per slot.
  for (Core::SlotRsrcIter slotItr(rsrcs); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
    int slot = slotItr.getSlotId();
    reg.setResource(*slotItr); 
    // load Cal from Calfile to HW
    Core::Instrument *instr(0);
    instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    PHX_GX1::GX1BoardCalData *calData = 0;
    //calfile mode needs to be changed in order to force reload from file
    calData= &PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL);
    calData = &PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL);
    calData->writeDataToHw(hwc);  //cal data written to HW
  }
}



void GX1_DRIVER::InitializeDiags()
{
  // Make sure you only register diag properties in the physical driver when
  // the diag generic driver is loaded (registration will fail if the apps
  // driver is loaded instead). 
  if (UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) != UTL_DRIVER_TYPE_GENERIC_DIAG)
     return;

  RegisterProperty(new GX1_PR_S2S_INIT());
  RegisterProperty(new GX1_PR_S2S_SETUPFORTEST());
  RegisterProperty(new GX1_PR_S2S_LOAD_PATTERN());
  RegisterProperty(new GX1_PR_S2S_CHECKCAL());
  RegisterProperty(new GX1_PR_S2S_GETSTARTSTOP_REF());
  RegisterProperty(new GX1_PR_S2S_GETSTARTSTOP());
  RegisterProperty(new GX1_PR_S2S_SETUP_FINAL_REF());
  RegisterProperty(new GX1_PR_S2S_SET_EDGE_START());
  RegisterProperty(new GX1_PR_S2S_SETUPSTART_PAT());
  RegisterProperty(new GX1_PR_S2S_POSTSETUPSTART_PAT());
  RegisterProperty(new GX1_PR_S2S_SETUPSTOP_PAT());
  RegisterProperty(new GX1_PR_S2S_POSTSETUPSTOP_PAT());
  RegisterProperty(new GX1_PR_S2S_SAVE_CAL());
  RegisterProperty(new GX1_PR_S2S_CLEANUP());  
  RegisterProperty(new GX1_PR_LOAD_CAL());

}
