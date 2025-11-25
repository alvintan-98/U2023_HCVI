#include "Mainstreet_Checker.h"                                       // Class definition (must be first #include""
#include "UnisonDlog.h" 
#include "Mainstreet_ck.h" 

using namespace LTXC;
using namespace DCV;
using namespace LTXC::Core;
using namespace LTXC::Cosmos;
using namespace LTXC::DCVAPI;


LTXC::DCVAPI::DiagStatus Mainstreet_Power_Chk::Execute(const utl_IPinML& iPins)
{
     for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
     int slot = (*iPinItr).GetBoardSlot();
     if (slot > 30) 
         DCV::GenericDlog::DLogAbortMessage(slot,0,0, "Execution supported for crate 0 only", "Abort");
     }
  
     bool testPassed(true);
     testPassed = MainstreetPowerTest();
     return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}; 

LTXC::DCVAPI::DiagStatus Power_Cycle_Chk::Execute(const utl_IPinML& iPins)
{
     for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
     int slot = (*iPinItr).GetBoardSlot();
     if (slot > 30) 
         DCV::GenericDlog::DLogAbortMessage(slot,0,0, "Execution supported for crate 0 only", "Abort");
     }
     
     bool testPassed(true);
     testPassed = PowerCycleTest();
     return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
     
}; 
LTXC::DCVAPI::DiagStatus Dac_Level_Chk::Execute(const utl_IPinML& iPins)
{
     for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
     int slot = (*iPinItr).GetBoardSlot();
     if (slot > 30) 
         DCV::GenericDlog::DLogAbortMessage(slot,0,0, "Execution supported for crate 0 only", "Abort");
     }
     
     bool testPassed(true);
     testPassed = dacLevelTest();
     return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}; 
LTXC::DCVAPI::DiagStatus Finger_Board_Chk::Execute(const utl_IPinML& iPins)
{
     for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
     int slot = (*iPinItr).GetBoardSlot();
     if (slot > 30) 
         DCV::GenericDlog::DLogAbortMessage(slot,0,0, "Execution supported for crate 0 only", "Abort");
     }
     
     bool testPassed(true);
     testPassed = FingerBoardTest(1, 19);
     return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}; 
