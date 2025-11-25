// *****************************************************************************
// at1x_fixtureCal.cpp
// This is the physical driver for the Fixture Cal functionality of the AT1x digital.
// *****************************************************************************
#include "UnisonDriver.h"
#include "at1x_digital.h"
#include "support_lib/at1x_config_support/cal_applicator/AT1xCalApplicatorMrg.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "include/dev/UTLDigitalSupport.h"

using namespace LTXC;
using namespace Core;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;

//#define SWITCH_STATE_DEBUG

namespace {
  // *****************************************************************************
  // general service
  static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
  {
    int ret = (UTL_PROPERTY_WITHOUT_GLOBAL_SS);
    if (RD == false)
      ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
      ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
      ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
      {
        ret |= UTL_PROPERTY_CACHE_ONLY;
      }
    else if (DC)
      ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
      ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND)
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "The Round property method is no longer supported.",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
  }

  static bool _FCaldebugPrint = false;
}

// *****************************************************************************
// *****************************************************************************
class AT1x_CAL_FIXTURE : public UTL_PROPERTY_STRUCT_PINML
{
public:
  AT1x_CAL_FIXTURE () :
    UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CAL_FIXTURE,
                              GetUsageFlags(true, true, false, true, false, true, false))
  {
            _FCaldebugPrint = (getenv("AT1x_FixtureCal_Debug") != NULL);
  }

  void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);

};

void AT1x_CAL_FIXTURE::Write(const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value)
{
  if (_FCaldebugPrint)
    std::cout <<"\n\n  ***********AT1x_CAL_FIXTURE::Write. *******   "<<std::endl;
  
  UTL_CalibrateFixtureStruct &CS = (UTL_CalibrateFixtureStruct &)value;
  
  AT1xCalApplicatorMrg *calApplicatorMrg(AT1xCalApplicatorMrg::getInstance());
  
  utl_IPinMLIter p1;
  utl_IRFloatM1DIter FD(CS.Values, p1);
  for (p1 = iPins.Begin(); !p1.End(); ++p1) {    	// transfer length offsets
    
    if ((*FD < -1e-6) || (*FD > 1e-6)) {
      CS.PinStats[(*p1).GetSite()][(*p1).GetPinIndex()] = false;
      CS.Values[(*p1).GetSite()][(*p1).GetPinIndex()] = UTL_VOID_VALUE;
    }
    else if (calApplicatorMrg != NULL) {
      calApplicatorMrg->setFixtureCalValue((*p1).GetTesterBusResourceItem(), *FD);
      
      if (_FCaldebugPrint){
        int slot   = (*p1).GetBoardSlot();
        int chan   = (*p1).GetBoardChannel();
        int inst = (*p1).GetInstance();
        std::cout<<" S"<<slot<<"."<<chan<<"(Inst="<<inst<<")= " <<*FD<<std::endl;
      }
    }
  }
  // update the CalApplicator from the CalData structure
  if (calApplicatorMrg != NULL) {
    const Core::Resource &chezRsrcs(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, chezRsrcs);
    calApplicatorMrg->update(hwc);
  }
} 

void AT1x_CAL_FIXTURE::Read(const utl_IPinML &iPins, UTL_GENERIC_STRUCT &value)
{
  // The intention of this property read is to return a default 0 if it gets called.
  // Basically the user should be supplying these values. If the user does not supply the
  // FixtureCal values then 0 will be used.
  
  if (_FCaldebugPrint)	
    printf("AT1x_CAL_FIXTURE::READ\n");
  
  UTL_CalibrateFixtureStruct &CalStruct = (UTL_CalibrateFixtureStruct &)value;
  
  
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter FD(CalStruct.Values, pinItr);
  utl_IRWBoolM1DIter FStat(CalStruct.PinStats, pinItr);
  
  bool printOnce(false), foundMaxError(false);
  int numResourceError (0);

  // loop on every pin and collect the pass fail data
  for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
    
    if (*FStat==false) // skip if this pin does not require measurments.
      continue;       

    if (!printOnce){ // only print once if there is any pin that requires measurements.
      std::cout <<"\n\n  ***********AT1x_CAL_FIXTURE::Read. Measuring the TDR is not yet supported. Defaulting to 0.0 trace length. *******   "<<std::endl;
      std::cout <<"  ***********AT1x_CAL_FIXTURE::Read. Please provide the trace lengths in the una or an xml file. *******  "<<std::endl;
      std::cout <<"  ***********AT1x_CAL_FIXTURE::Read. The following Slot.Channel fixtureCal value was not found in the adapter board or in the fixtureCalfile. *******  "<<std::endl;
      printOnce=true;
    }

    double tdrVals(0.0);
    
    if (UTL_DRIVER_MANAGER::isSimulator() == true)
      tdrVals=250.0e-12;
    
    if (_FCaldebugPrint){
      int slot   = (*pinItr).GetBoardSlot();
      int chan   = (*pinItr).GetBoardChannel();
      std::cout<<"S"<<slot<<"."<<chan<<", " ;
    }
    
    if (!foundMaxError){ // keep logging until max error found  
      if (++numResourceError > 5){
        std::cout<< "..." << std::endl << std::endl;
        foundMaxError = true;
      }
      else
        std::cout<< "Pin " << (*pinItr).GetPinName()
                 << ", Site: " << (*pinItr).GetSite()
                 << ", Resource: " << (*pinItr).GetResourceName() << std::endl;
    }//if (!foundMaxError)
    
    *FD = tdrVals;
    *FStat=false; // this pin has been measured.
  }
 
  if (_FCaldebugPrint)	
    std::cout <<"\n  ***********AT1x_CAL_FIXTURE::Read. EOM. ******* \n\n  "<<std::endl;
}

// *****************************************************************************

class AT1x_CALFILE_STATUS : public UTL_PROPERTY_STRUCT_PINML
{
public:
  AT1x_CALFILE_STATUS() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CALFILE_STATUS, GetUsageFlags(/*RD=*/true, /*WR=*/false, /*VL=*/false, /*DC=*/true, /*CO=*/false, /*WCC=*/true, /*RND=*/false))
  { /* Intentionally left blank */ }
  virtual ~AT1x_CALFILE_STATUS() { /* Intentionally left blank */ }
  void Read(utl_IPinML const &iPins, UTL_GENERIC_STRUCT &value);
};

// *****************************************************************************

void AT1x_CALFILE_STATUS::Read(const utl_IPinML &iPins, UTL_GENERIC_STRUCT &value)
{
  UTL_CalFileStatusStruct &CS = (UTL_CalFileStatusStruct &)value;
  
  //Check related file time stamps here
  if (CS.FixtureCal) {
    //Check files related to fixture cal
    struct stat stbuf;
    if (stat(CS.FileName, &stbuf) == -1) { // file not found
      CS.Result = false;
      return;
    }
  }
  else {
    // No check for files related to timing cal for AT1x
  }
  
  CS.Result = true;
}
// *****************************************************************************

class AT1x_CAL_TIMING : public UTL_PROPERTY_STRUCT_PINML
{
public:
  AT1x_CAL_TIMING () : UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_CAL_TIMING, GetUsageFlags(false, true, false, true, false, true, false))
  { /* Intentionally left blank */ }
  
  void Write(const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value);
};

void AT1x_CAL_TIMING::Write(const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value)
{
  UTL_CalibrateTimingStruct &CalStruct = (UTL_CalibrateTimingStruct &)value;
  UTLCalibration CalObj(CalStruct.CalObjID);
  CalObj.SetToFocusCal();

#if 0
  // update the CalApplicator from the CalData structure
  AT1xCalApplicatorMrg *calApplicatorMrg(AT1xCalApplicatorMrg::getInstance());
  if (calApplicatorMrg != NULL) {
    const Core::Resource &chezRsrcs(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, chezRsrcs);
    calApplicatorMrg->update(hwc);
  }  
#endif

}

// *****************************************************************************

void AT1x_DIGITAL_DRIVER::ProccessFixtureCalEvent(int switchCommand)
{
  Core::Resource at1xRsrc("AT1x");
  if (at1xRsrc.any()) {
    for (Core::SlotRsrcIter slotItr(at1xRsrc); !slotItr.atEnd(); ++slotItr) {
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      int const slot(slotItr.getSlotId());
      Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());  // Assure HWC references our instrument.
      if (switchCommand & FIXTURE_CAL_SWITCH_COMMAND_SAVE) {
        int const calSwState(reg.read(DBG_CALSW_STATE) & DBG_CALSW_STATE_TREF_CONNECT);
        fixtureCalSwitchStateMap[slot] = calSwState ? FIXTURE_CAL_SWITCH_STATE_CLOSE : FIXTURE_CAL_SWITCH_STATE_OPEN;
#ifdef SWITCH_STATE_DEBUG
        std::cout << "ProccessFixtureCalEvent: Save State, slot=" << slot
          << ", switchState=" << fixtureCalSwitchStateMap[slot]
          << std::endl;
#endif
      }
      if (switchCommand & FIXTURE_CAL_SWITCH_COMMAND_OPEN) {
        reg.write(DBG_CALSW_STATE, DBG_CALSW_STATE_TREF_CONNECT_WE);
#ifdef SWITCH_STATE_DEBUG
        int const calSwState(reg.read(DBG_CALSW_STATE) & DBG_CALSW_STATE_TREF_CONNECT);
        std::cout << "ProccessFixtureCalEvent: Open State, slot=" << slot
          << ", switchState=" << (calSwState ? FIXTURE_CAL_SWITCH_STATE_CLOSE : FIXTURE_CAL_SWITCH_STATE_OPEN)
          << std::endl;
#endif
      }
      if (switchCommand & FIXTURE_CAL_SWITCH_COMMAND_RESTORE) {
        FIXTURE_CAL_SWITCH_STATE switchState(FIXTURE_CAL_SWITCH_STATE_OPEN);
        FixtureCalSwitchStateMap::iterator fixtureCalSwitchStateItr(fixtureCalSwitchStateMap.find(slot));
        if (fixtureCalSwitchStateItr != fixtureCalSwitchStateMap.end())
          switchState = fixtureCalSwitchStateItr->second;
        reg.write(DBG_CALSW_STATE,
          DBG_CALSW_STATE_TREF_CONNECT_WE |
          (switchState == FIXTURE_CAL_SWITCH_STATE_CLOSE ? DBG_CALSW_STATE_TREF_CONNECT : 0));
#ifdef SWITCH_STATE_DEBUG
        std::cout << "ProccessFixtureCalEvent: Restore State, slot=" << slot
          << ", switchState=" << switchState
          << std::endl;
#endif
      }
    }
  }
}

// *****************************************************************************

void AT1x_DIGITAL_DRIVER::InitializeFixtureCal()
{
  // RegisterProperty calls should start here.
  RegisterProperty (new AT1x_CAL_TIMING());
  RegisterProperty (new AT1x_CALFILE_STATUS());
  RegisterProperty (new AT1x_CAL_FIXTURE());
}


