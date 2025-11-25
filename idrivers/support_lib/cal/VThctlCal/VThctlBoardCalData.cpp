//
// VThctlBoardCalData.cxx
// 
// The classes declared here provide access to the calibration data
// for one VTHCTL board through the Unison XML infrastructure
// 

#include "dev/UnisonDriver.h"
#include "dev/VThctlBoardCalData.h"
#include "VFile.hxx"                    // For calpath()
#include "core/testerbus/manager/TesterBusIf.h"                 // for TesterBusIf().isSimMode()

#define DEBUG_PRINT 1
#undef DEBUG_PRINT

using namespace UTL;
using namespace std;


std::string VThctlBoardCalData::FilePath (int slot)
{
    char path[2048];
    std::ostringstream buff;
    if (slot>31)   // VTref will always be on slot 31 or 63 in VTAP.  
      slot=63; 
    else
      slot=31;

    calpath(path);
	if (LTXC::Core::TesterBusIf().isSimMode() ||
       (getSerialNumber(slot) == "") ||
       (getSerialNumber(slot) == "0")) {
       buff << path << "/VTRef_slot_" << slot << ".xml";
    }
    else {
       buff << path << "/VTRef_SN_" <<  getSerialNumber(slot) << ".xml" ;
    }
#if defined(DEBUG_PRINT)
    cout << "Using cal file:  " << buff.str() << endl;
#endif
    return buff.str();
}


// File-global pointer to an instance of this class, ThctlBoardCalData.
// The pointer is used by the GetCalObject() function, as part of the
// singleton pattern.
const unsigned int MAX_NUM_THCTL = 2;
static VThctlBoardCalData *instance = 0;

// Returns a pointer to the cal class object.  Used (for example) by the
// Unison system driver.
// 'isCalibration' indicates if a calibration task (program) is running, as
// opposed to checker, verify, or a user program.  If cal is running, it is
// okay for there to be no previous existing cal file.
VThctlBoardCalData *VThctlBoardCalData::GetCalObject(int slot, bool isCalibration)
{
   // Convert VTRef slot # (31, 63 ) to instance number (0,1 ), for use as
   // an array index.  Integer division rounds down (e.g. 30/32 == 0).
   unsigned int idx = slot / 32;

   if (idx > MAX_NUM_THCTL) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "VTREF slot number out of bounds.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return(0);
   }

   if (instance == 0) {
      instance = new VThctlBoardCalData();
      // Load the cal data from file at this time.
      instance->loadFile(slot, isCalibration);
   }

   return(instance);
}

VThctlBoardCalData::full_list *
VThctlBoardCalData::GetFullList()
{
   return (&flist);
}


