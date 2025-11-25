//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2010 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: system_x_diag.cpp
// Created: September 23, 2010
// Description:
//             Implementation of physical driver functions fpr dispatcher related to
//             CCV programs for legacy X-Series instruments.
//
// History:
//            2010/09/23  -mpb-  Created dispatcher for legacy TestScape instruments.
//            2011/01/20  -mpb-  SPR 133203 - Added HSIO dispatcher.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <ostream>


//These are testscape headers - must include before UTL headers

//This is for StiInstrumentConfig
#include "InstrumentConfig.h" 




//This is for AWGHSB
#include "AwgHsb/AwgHsb.h"

//This is for DIGHSB

//This is for VI16B


//#include "UTLDMDHelpers.h" // DMD Stuff - including UnisonDriver.h


#include "system_x.h"

#include "dev/UTLSystem.h"


#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

#define USE_NEW_SLOT_LOOP 1

static StiInstrumentConfig empty;

typedef void (*BOARDDRIVERLOAD) (int, TESTHEAD_SLOT_TYPE, void*);
typedef void (*BOXDRIVERLOAD)   (int, BOX_TYPE,           void*);

extern IDRIVERS_API StiInstrumentConfig* GetIDriverTesterConfig (void);

DRIVER_API int CheckCalWriteAccess(char *driverName, UINT slot);
DRIVER_API void EnvisionGetDlogDir(char * dir);
DRIVER_API void SetDLogFile(FILE* fp);
DRIVER_API void EnvisionGetVarDir(char * dir);

DRIVER_API TESTHEAD_SLOT_TYPE GetSlotType(int slot);

DRIVER_API int StartDiag (char *diag_name, int slot, VERIFY_TYPE vtype,unsigned int * extm_abort_flag);


#undef  DEBUG_PRINT
//#define DEBUG_PRINT 1



// for Testscape enumerations






#include "support_lib/dcv_support/xseries_dcv_task.h"




#undef  DEBUG_PRINT
//#define DEBUG_PRINT 1



// *****************************************************************************

// This is ported from SYSTEM_PR_DCV_TEMP_SENSOR_PHX
// It is used to support temp sensors on the I2C bus for Xseries and works with UTL_SYSTEMDIAG::GetTempSensor 
class SYSTEM_PR_DCV_TEMP_SENSOR_XS : public UTL_PROPERTY_STRUCT
  {
    // This property supports reading of temperature sensor data from
    // Xseries boards.

  public:
    SYSTEM_PR_DCV_TEMP_SENSOR_XS() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_TEMP_SENSOR,  // generic driver property id
                          // 
                          // Stored states (SS) are used in conjunction with the data
                          // sequencer; we don't need them for low-level register read /
                          // write.  Because of the nature of diags using register read /
                          // write, we do not want the driver to cache the data; we want to
                          // always read from hardware.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS )) {
      // initialize member data here.
    }

    virtual ~SYSTEM_PR_DCV_TEMP_SENSOR_XS() {}
    // void Write(UTL_GENERIC_STRUCT const &Temperature_Struct);
    void Read(UTL_GENERIC_STRUCT &Temperature_Struct);
    // Constraints are N/A.

  private:
    // Private class member data and internal-use functions.
  };


void SYSTEM_PR_DCV_TEMP_SENSOR_XS::Read(UTL_GENERIC_STRUCT &Value)
{
	SYSTEM_DCV_TEMPERATURE_STRUCT &v     = static_cast<SYSTEM_DCV_TEMPERATURE_STRUCT &> (Value);
	SYSTEM_DCV_TEMPERATURE_STRUCT &value = v;

   unsigned int slot = value.getSlot();

   LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
   std::ostringstream slotName;
   // Compose slot # as a string, to identify the resource (board) we want to
   // talk to via the TesterBus library.
   slotName << "Slot" << slot ;
   const LTXC::Core::Resource       rsrc(slotName.str());
   LTXC::Core::HWContext::ResourcePusher pusher(hwc, rsrc);
   LTXC::Core::InstrumentBase *iBase(rsrc.currInstrumentBase());
   if (!iBase) {
      std::cerr << "Can't get InstrumentBase, file " <<
         __FILE__ << ", line " << __LINE__ << std::endl;
      return;
   }
   std::string const &instrName(iBase->getName()); // should return instr name, D. Lam

   // Future optimization:  Instrument Type ID is an integer, and comparing an
   // int would be faster than comparing strings.
#if 0
   const LTXC::Core::InstrumentInfo &instrInfo( rsrc.getInstrInfo());
   int instrTypeId = instrInfo.getInstrTypeId();
#endif

   // SDU, or any other instrument with temp sensors on the I2C bus.

   // For SDU, we can use the CoreLib approach suggested by Bill Fritzsche.
   // Actually, this approach should work for any intrument, including
   // THCTL, once getTemp has been enhanced to support more than 2 sensors.
   LTXC::Core::Instrument &instr(iBase->getInstrument());


   bool sensor = value.getSensor();   // true = sensor 1 (hot), false = sensor 0 (cold)
   LTXC::Core::InstrumentBusSM &bus = instr.getBus();
   double temp = bus.getTemp(hwc, sensor);

   value.setData(temp);

   return;
}

namespace {
  // This function returns instrument name as a string, for the specified slot.
  // Example return values:  PHX_THCTL, PHX_SDU, DD1096_16, etc.  The return value is
  // std::string, and not std::string& because the stack area reserved for
  // function return values is temporary storage.
  std::string getInstrumentNameForSlot(unsigned int slot)
  {
    LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    std::ostringstream slotName;
    // Compose slot # as a string, to identify the resource (board) we want to
    // talk to via the TesterBus library.
    slotName << "Slot" << slot;
    const LTXC::Core::Resource       rsrc(slotName.str());
    LTXC::Core::HWContext::ResourcePusher pusher(hwc, rsrc);
    LTXC::Core::InstrumentBase *iBase(rsrc.currInstrumentBase());
    if (!iBase) {
      // Empty string means no instrument object found.
      return "";
    }
    std::string const &instrName(iBase->getName());

    return instrName;
  }

  // This function returns instrument part number as a string, for the
  // specified slot.  'slot' must specify a single instrument instance.
  const std::string getInstrumentPartNumber(unsigned int slot)
  {
    LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    std::ostringstream slotName;
    // Compose slot # as a string, to identify the resource (board) we want to
    // talk to via the TesterBus library.
    slotName << "Slot" << slot;
    const LTXC::Core::Resource       rsrc(slotName.str());
    LTXC::Core::HWContext::ResourcePusher pusher(hwc, rsrc);

    // Use class InstrumentBase for detecting instrument presence,
    // but use class Instrument for obtaining the part number.
    LTXC::Core::InstrumentBase *iBase(rsrc.currInstrumentBase());
    if (! iBase) {
      // Empty string means no instrument object found.
      return "";
    }

    LTXC::Core::Instrument *instr(&rsrc.getInstrument());
    if (! instr) {
      // Should not get here; this is an error condition.
      return "";
    }
    const std::string partNum(instr->getId().partNum());

    return partNum;
  }

  // This function returns instrument serial number as a string, for the
  // specified slot.  'slot' must specify a single instrument instance.
  const std::string getInstrumentSerialNumber(unsigned int slot)
  {
    LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    std::ostringstream slotName;
    // Compose slot # as a string, to identify the resource (board) we want to
    // talk to via the TesterBus library.
    slotName << "Slot" << slot;
    const LTXC::Core::Resource       rsrc(slotName.str());
    LTXC::Core::HWContext::ResourcePusher pusher(hwc, rsrc);

    // Use class InstrumentBase for detecting instrument presence,
    // but use class Instrument for obtaining the part number.
    LTXC::Core::InstrumentBase *iBase(rsrc.currInstrumentBase());
    if (! iBase) {
      // Empty string means no instrument object found.
      return "";
    }

    LTXC::Core::Instrument *instr(&rsrc.getInstrument());
    if (! instr) {
      // Should not get here; this is an error condition.
      return "";
    }
    const std::string serialNum(instr->getId().serialNum());

    return serialNum;
  }
}// end of namespace

class SYSTEM_PR_DCV_INSTRUMENT_INFO_XS : public UTL_PROPERTY_STRUCT
{
  // This property is used to obtain Instrument-specific information.  At
  // this time, instrument name is the only data returned.

  public:
    SYSTEM_PR_DCV_INSTRUMENT_INFO_XS() :  // xtor
      UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_INSTRUMENT_INFO,  // generic driver property id
                          // Instrument info is a read-only property.
                          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
      // initialize member data here.
    }
  
    virtual ~SYSTEM_PR_DCV_INSTRUMENT_INFO_XS() {}
    // void Write(UTL_GENERIC_STRUCT  const &info_struct);  // Write does not apply for Instrument Info.
    void Read(UTL_GENERIC_STRUCT  &info_struct);
  
  private:
  // Private class member data and internal-use functions.
};


void SYSTEM_PR_DCV_INSTRUMENT_INFO_XS::Read(UTL_GENERIC_STRUCT &Value)
{
  SYSTEM_DCV_INSTRUMENT_INFO_STRUCT &value = static_cast<SYSTEM_DCV_INSTRUMENT_INFO_STRUCT &> (Value);

  std::string name = getInstrumentNameForSlot(value.getSlot());
  value.setName(name);
  std::string partNum = getInstrumentPartNumber(value.getSlot());
  value.setPartNum(partNum);
  std::string serialNum = getInstrumentSerialNumber(value.getSlot());
  value.setSerialNum(serialNum);
}

void SYSTEM_X_DRIVER::InitializeDiags()
{

   // Here are the diag driver properties.  By convention, the trailing "XS"
   // in the name indicates the property belongs to the XS physical driver.
   // The "XS_MS" in the middle is carried over from the generic driver property
   // ID.

   // Make sure you only register diag properties in the physical driver when
   // the diag generic driver is loaded (registration will fail if the apps
   // driver is loaded instead). 
   if ( UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG )
   {
      RegisterProperty(new SYSTEM_PR_DCV_XS_MS_TASK_XS());
      RegisterProperty(new SYSTEM_PR_DCV_HSIO_TASK_XS());
			// SPR 164324: If we ever need to run legacy DMD diags on Xseries, then
			// uncomment the line below.
      // RegisterProperty(new SYSTEM_PR_DCV_DMD_TASK_DMD());
	  RegisterProperty(new SYSTEM_PR_DCV_TEMP_SENSOR_XS());
      RegisterProperty(new SYSTEM_PR_DCV_INSTRUMENT_INFO_XS());

   }
}

// ***************************************************************************** 
