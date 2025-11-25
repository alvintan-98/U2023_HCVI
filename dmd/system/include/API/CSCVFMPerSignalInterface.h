#ifndef INCLUDE_RTOM_CSCVFMPERSIGNALINTERFACE_H_HEADER_INCLUDED_BF3EFA5C
#define INCLUDE_RTOM_CSCVFMPERSIGNALINTERFACE_H_HEADER_INCLUDED_BF3EFA5C

#include "CscDmdApi.h"
#include <vector>
/**
 Description:
 \n CSCVFMPerSignalInterface is the abstract class with which the user can
 access the Virtual Fail Memory (VFM) information represented in the test program.
 This class documents the contract between the user and the system for VFM access.
 */
//##ModelId=4165EE37026F
class CSCVFMPerSignalInterface
{
 public:
     virtual ~CSCVFMPerSignalInterface() {}

   /**
      Gets the measured and expected values for the associated signal on the specified site.
      \n
      \n Note: If a signal group is specified, the first signal element for specified site in the group is used.
      \par Synopsis cscTester->VFM()->Signal()->getMeasData(const unsigned long siteNum, CSCCompareState & actual, CSCCompareState & expected)
      \param[in] siteNum The desired site number
      \param[out] actual The actual value (measured)
      \param[out] expected The expected value (programmed)
      \arg CMPSTATE_H        high
      \arg CMPSTATE_L        low
      \arg CMPSTATE_Z        tri-state
      \arg CMPSTATE_V        valid
      \arg CMPSTATE_X        don't care
      \arg CMPSTATE_UNKNOWN  unknown
      \n
      \par Notes:
      If the signal for the specified site did not fail, the actual and
      expected states are returned as CMPSTATE_UNKNOWN.
      \n \n If the VFM data source is from DCM (see cscTester->VFM()->setCaptureSource),
      the actual and expected states are also returned as CMPSTATE_UNKNOWN, therefore,
      use the overloaded definition of this API that includes the PASS/FAIL result parameter
      in order to get the return status.
      \return void
      \pre Dependencies - This function must be called after cscTester->VFM()->acquireFailData() and cscTester->VFM()->setIndex()
      \par Example
      \code
      CSCVFMInterface *vfm = cscTester->VFM();
      vfm->setCaptureDepth(100);
      ...
      cscExec->Test()->func();
      vfm->acquireFailStatus();
      vfm->acquireFailData();

      vector<std::string> failSignals;
      vector<std::string>::iterator sigItr;
      vector<unsigned long> siteList;
      vector<unsigned long>::iterator siteItr;

      vfm->getFailSites(siteList);
      for (siteItr = siteList.begin(); siteItr != siteList.end(); ++siteItr) {
        unsigned int failCount = vfm->getFailCount(*siteItr);
  for (unsigned int failIndex=0; failIndex < failCount; failIndex++) {
    vfm->setIndex(*siteItr, failIndex);
    CSCCompareState actual, expected;
    vfm->getFailSignals(*siteItr, failSignals);
    for (sigItr = failSignals.begin(); sigItr != failSignals.end(); ++sigItr) {
        vfm->Signal(*sigItr)->getMeasData(*siteItr, actual, expected);
        cout << "Site: " << *siteItr << "; Signal: " << *sigItr <<
                "; Actual/Expected = " << getState(actual) << "/" << getState(expected) << endl;
    }
        }
      }
      ...

      // Convert the compare state to an ASCII character
      const char getState(const CSCCompareState& value)
      {
        static char retState;
  if      (value == CMPSTATE_H) retState = 'H';
  else if (value == CMPSTATE_L) retState = 'L';
  else if (value == CMPSTATE_X) retState = 'X';
  else if (value == CMPSTATE_Z) retState = 'Z';
  else if (value == CMPSTATE_V) retState = 'V';
  else retState = '?'; // UNKNOWN
  return (retState);
      }
      \endcode
      Output:
      \n Site 0: SignalC (L/H)
      \n Site 0: SignalE (Z/L)
      \n Site 2: SignalB (H/L)
    */
   //##ModelId=4165EE390128
   virtual void getMeasData(
      // Description: The site number is from 0 and up to job site count.
      // Direction: Pass-In
      // Unit: N/A
      const unsigned long siteNum,
      // Description: The actual measured state
      // Direction: Pass-Out
      // Enum: CSCCompareState
      // {
      //       CMPSTATE_H,   // high
      //       CMPSTATE_L,    // low
      //       CMPSTATE_Z,   //  tri-state
      //       CMPSTATE_V,   //  valid
      //       CMPSTATE_X,   //  do'nt care
      //       CMPSTATE_UNKNOWN  // unknown
      // }
      CSC::DMD::CSCCompareState &actual,
      // Description: The expected state
      // Direction: Pass-Out
      // Enum: CSCCompareState
      // {
      //       CMPSTATE_H,   // high
      //       CMPSTATE_L,    // low
      //       CMPSTATE_Z,   //  tri-state
      //       CMPSTATE_V,   //  valid
      //       CMPSTATE_X,   //  do'nt care
      //       CMPSTATE_UNKNOWN  // unknown
      // }
      CSC::DMD::CSCCompareState &expected) = 0;

   /**
      Gets the measured and expected values for the associated signal on the specified site.
      \n
      \n Note: If a signal group is specified, the first signal element for specified site in the group is used.
      \par Synopsis cscTester->VFM()->Signal()->getMeasData(const unsigned long siteNum, CSCCompareState & actual, CSCCompareState & expected, CSCControlFlag result)
      \param[in] siteNum The desired site number
      \param[out] actual The actual value (measured)
      \param[out] expected The expected value (programmed)
      \arg CMPSTATE_H        high
      \arg CMPSTATE_L        low
      \arg CMPSTATE_Z        tri-state
      \arg CMPSTATE_V        valid
      \arg CMPSTATE_X        don't care
      \arg CMPSTATE_UNKNOWN  unknown
      \param[out] result The PASS/FAIL result
      \arg PASS  signal passed
      \arg FAIL  signal failed
      \n
      \par Note:
      If the signal for the specified site did not fail, the actual and
      expected states are returned as CMPSTATE_UNKNOWN. If the VFM data source is from DCM,
      (see cscTester->VFM()->setCaptureSource) the actual and expected states are also
      CMPSTATE_UNKNOWN, therefore the result parameter must be checked to determine the
      PASS/FAIL status.
      \return void
      \pre Dependencies - This function must be called after cscTester->VFM()->acquireFailData() and cscTester->VFM()->setIndex()
   **/
   virtual void getMeasData(
      // Description: The site number is from 0 and up to job site count.
      // Direction: Pass-In
      // Unit: N/A
      const unsigned long siteNum,
      // Description: The actual measured state
      // Direction: Pass-Out
      // Enum: CSCCompareState
      // {
      //       CMPSTATE_H,   // high
      //       CMPSTATE_L,    // low
      //       CMPSTATE_Z,   //  tri-state
      //       CMPSTATE_V,   //  valid
      //       CMPSTATE_X,   //  do'nt care
      //       CMPSTATE_UNKNOWN  // unknown
      // }
      CSC::DMD::CSCCompareState &actual,
      // Description: The expected state
      // Direction: Pass-Out
      // Enum: CSCCompareState
      // {
      //       CMPSTATE_H,   // high
      //       CMPSTATE_L,    // low
      //       CMPSTATE_Z,   //  tri-state
      //       CMPSTATE_V,   //  valid
      //       CMPSTATE_X,   //  do'nt care
      //       CMPSTATE_UNKNOWN  // unknown
      // }
      CSC::DMD::CSCCompareState &expected,
      CSC::DMD::CSCControlFlags &result) = 0;
   /**
      Gets the measured and expected values for the associated signal on the specified site.
      \n
      \n Note: If a signal group is specified, the first signal element for specified site in the group is used.
      \par Synopsis cscTester->VFM()->Signal()->getMeasDataPerEvent(const unsigned long siteNum,
      const unsigned long eventNum, CSCCompareState & actual, CSCCompareState & expected)
      \param[in] siteNum The desired site number
      \param[in] eventNum The event number. There are four events. The valid value is from 0 to 3.
      \param[out] actual The actual value (measured)
      \param[out] expected The expected value (programmed)
      \arg CMPSTATE_H        high
      \arg CMPSTATE_L        low
      \arg CMPSTATE_Z        tri-state
      \arg CMPSTATE_V        valid
      \arg CMPSTATE_X        don't care
      \arg CMPSTATE_UNKNOWN  unknown
      \n
      \n Note: If there is no fail detected for given edge, the function returns CMPSTATE_X for both expected and
      actual states.
      \return void
      \pre Dependencies - This function must be called after cscTester->VFM()->acquireFailData() and cscTester->VFM()->setIndex()
      \par Example see detail example from getMeasData()
      \code
          cscTester->VFM()->Signal(*sigItr)->getMeasDataPerEvent(*siteItr, 3, actual, expected);
      \endcode
    */
   virtual void getMeasDataPerEvent(
      const unsigned long siteNum,
      const unsigned long eventNum,
      CSC::DMD::CSCCompareState &actual,
      CSC::DMD::CSCCompareState &expected) = 0;


};



#endif /* INCLUDE_RTOM_CSCVFMPERSIGNALINTERFACE_H_HEADER_INCLUDED_BF3EFA5C */
